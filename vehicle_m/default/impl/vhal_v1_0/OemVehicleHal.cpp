/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "DefaultVehicleHal_v1_0"
#include <android/log.h>
#include <android-base/macros.h>
#include <android-base/parsedouble.h>
#include <android-base/properties.h>
#include <android-base/strings.h>
#include <honda/oem/modules/HondaKeyInject.h>
#include <log/log.h>
#include <algorithm>
#include <atomic>
#include <unordered_set>
#include <VehiclePropertyStore.h>
#include <VehicleHalTypes.h>
#include <cerrno>
#include "OemVehicleHal.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {

#define UNUSED(x) ((void)(x))

using ::android::base::EqualsIgnoreCase;
using ::android::base::ParseFloat;
using ::android::base::Error;
using ::android::base::Result;
using ::android::base::StartsWith;
using ::android::base::StringPrintf;

const std::unordered_set<std::string> SET_PROP_OPTIONS = {
        // integer.
        "-i",
        // 64bit integer.
        "-i64",
        // float.
        "-f",
        // string.
        "-s",
        // bytes in hex format, e.g. 0xDEADBEEF.
        "-b",
        // Area id in integer.
        "-a"};

/**
 * @fn OemVehicleHal::OemVehicleHal(VehiclePropertyStore* propStore)
 * @brief  Constructs for OemVehicleHal.
 * @param  propStore[in] : Pointer to the VehiclePropertyStore.
 */
OemVehicleHal::OemVehicleHal()
    : mValuePool(std::make_shared<VehiclePropValuePool>()),
      mPropStore(std::make_shared<VehiclePropertyStore>(mValuePool)),
      mRecurrentTimer(new RecurrentTimer()),
      mPendingGetValueRequests(this),
      mPendingSetValueRequests(this)
{
    mDataParser = new OemVehicleDataParser();
    mOemVehicleHalFunctions = {};
    mOemVehicleHalFunctionStore = new OemVehicleHalFunctionStore(mPropStore.get(), this);
    mOemVehicleHalFunctionStore->initialize();
    for (const auto oemVehicleHalFunction: mOemVehicleHalFunctionStore->getAllFunctions()) {
        ALOGI("[%s](%d) Loaded function: %s", __func__, __LINE__, oemVehicleHalFunction->getName().c_str());
        mOemVehicleHalFunctions.push_back(std::move(oemVehicleHalFunction));
    }
    /* Give each component the owner dispatch above, so one that decodes a
     * property another component registered can hand the value over
     * rather than writing it itself. The default implementation ignores
     * it, so only a component that asked for it is affected. */
    for (OemVehicleHalCommon* const oemVehicleHalFunc : mOemVehicleHalFunctions) {
        oemVehicleHalFunc->setVehicleRouter(
                [this](const VehiclePropValue& v) {
                    return this->setPropertyFromVehicle(v);
                });
    }
    onCreate();
}

/**
 * @fn OemVehicleHal::~OemVehicleHal()
 * @brief  Destructs an OemVehicleHal object.
 */
OemVehicleHal::~OemVehicleHal()
{
    releaceThread();
    delete mOemVehicleHalFunctionStore;
    mOemVehicleHalFunctions.clear();
    mPendingGetValueRequests.stop();
    mPendingSetValueRequests.stop();
}

void OemVehicleHal::onCreate()
{
    makeThread();
    for(OemVehicleHalCommon* const oemVehicleHalFunc : mOemVehicleHalFunctions) {
        oemVehicleHalFunc->onCreate();
    }
    initFrameData();

    mPropStore->setOnValueChangeCallback(
            [this](const VehiclePropValue& value) { return onValueChangeCallback(value); });
}

void OemVehicleHal::initFrameData()
{
    unordered_multimap<uint32_t, OemVehicleCanFrameData> mFrameData_map;
    // Get CAN Frame Map Data.
    mFrameData_map = mDataParser->getCanFrameConfig();
    // Check all frame data.
    for(auto itr = mFrameData_map.begin(); itr != mFrameData_map.end(); itr++){
        auto tmpData = itr->second;
        // When Frame's dir is DIR_OUT.
        if(DIR_OUT == tmpData.data_dir){
            std::vector<VehiclePropValue> requestedPropValue{};
            std::vector<VehiclePropValue> getPropValue;
            StatusCode outStatus = StatusCode::OK;
            // Set the SignalID stored in the frame data.
            for(auto sigdata = tmpData.signal_data.begin(); sigdata != tmpData.signal_data.end(); sigdata++){
                VehiclePropValue PropValue;
                PropValue.prop = sigdata->second.signal_id;
                PropValue.areaId = 0;
                PropValue.timestamp = 0;
                PropValue.status = VehiclePropertyStatus::AVAILABLE;
                requestedPropValue.push_back(PropValue);
            }
            // Get the initial value of each Signal ID.
            for (const auto oemVehicleHalFunction: mOemVehicleHalFunctionStore->getAllFunctions()) {
                if( HAL_FUNC_ID_CAN == oemVehicleHalFunction->getName()) {
                    getPropValue = oemVehicleHalFunction->getValues(requestedPropValue, &outStatus);
                }
            }
            if(StatusCode::OK != outStatus){
                ALOGE("%s(%d):[ERR] getValues failed :%d", __FUNCTION__, __LINE__, outStatus);
                continue;
            }
            // updates the CAN Frame data held according to the acquired initial value.
            for(auto itr = getPropValue.begin(); itr != getPropValue.end(); itr++){
                // If the value is not empty.
                if(false == itr->value.stringValue.empty()){
                    StatusCode status = StatusCode::OK;
                    struct canfd_frame candata;
                    (void)memset(&candata, 0x00, sizeof(canfd_frame));
                    status = mDataParser->ConvertVehiclePropValueToCanFrame(*itr, candata);
                    if(StatusCode::OK != status){
                        ALOGE("%s(%d):[ERR] ConvertVehiclePropValueToCanFrame failed :%d", __FUNCTION__, __LINE__, status);
                        continue;
                    }else{
                        canid_t can_id = 0U;
                        can_id = candata.can_id & CAN_ERR_MASK;
                        status = mDataParser->setCanframeData(can_id, candata);
                        if(StatusCode::OK != status){
                            ALOGE("%s(%d):[ERR] setCanframeData failed :%d", __FUNCTION__, __LINE__, status);
                            continue;
                        }
                    }
                }
            }
        }
    }
    return;
}

std::vector<VehiclePropConfig> OemVehicleHal::getAllPropertyConfigs() const
{
    return mPropStore->getAllConfigs();
}

bool OemVehicleHal::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    bool ret = false;

    for(OemVehicleHalCommon* const oemVehicleHalFunc : mOemVehicleHalFunctions) {
        if(true == claimsProperty(oemVehicleHalFunc, propValue.prop)){
            ret = oemVehicleHalFunc->setPropertyFromVehicle(propValue);
            break;
        }
    }
    return ret;
}

StatusCode OemVehicleHal::getValues(std::shared_ptr<const GetValuesCallback> callback,
                                          const std::vector<GetValueRequest>& requests) const {
    for (auto& request : requests) {
        mPendingGetValueRequests.addRequest(request, callback);
    }
    return StatusCode::OK;
}

GetValueResult OemVehicleHal::handleGetValueRequest(const GetValueRequest& request) {
    GetValueResult getValueResult;
    getValueResult.requestId = request.requestId;

    const auto result = getValue(request.prop);
    if (!result.ok()) {
        ALOGE("failed to get value, error: %s, code: %d", getErrorMsg(result).c_str(),
              getIntErrorCode(result));
        getValueResult.status = getErrorCode(result);
    } else {
        getValueResult.status = StatusCode::OK;
        getValueResult.prop = *result.value();
    }
    return getValueResult;
}

VhalResult<VehiclePropValuePtr> OemVehicleHal::getValue(const VehiclePropValue& value) const {
    StatusCode status = StatusCode::OK;
    VehiclePropValuePtr v;
    for (OemVehicleHalCommon* const oemVehicleHalFunc : mOemVehicleHalFunctions) {
        if (isOwnedProperty(oemVehicleHalFunc, value.prop)) {
            v = oemVehicleHalFunc->get(value, &status);
            break;
        }
    }

    if (status == StatusCode::OK) {
        return v;
    } else {
        return StatusError(status)<< "failed to get value.";
    }
}

StatusCode OemVehicleHal::setValues(std::shared_ptr<const SetValuesCallback> callback,
                                          const std::vector<SetValueRequest>& requests) {
    for (auto& request : requests) {
        mPendingSetValueRequests.addRequest(request, callback);
    }

    return StatusCode::OK;
}

VhalResult<void> OemVehicleHal::setValue(const VehiclePropValue& value)
{
    StatusCode ret = StatusCode::OK;
    for(OemVehicleHalCommon* const oemVehicleHalFunc : mOemVehicleHalFunctions) {
        if(true == isOwnedProperty(oemVehicleHalFunc, value.prop)){
            ret = oemVehicleHalFunc->set(value);
            break;
        }
    }

    
    if (ret == StatusCode::OK) {
        return {};
    } else {
        //PATCH - Will provide SUCCESS as all properties setValue is not implemented yet.
        return {};
        //return StatusError(ret)<< "failed to write value.";        
    }
}

SetValueResult OemVehicleHal::handleSetValueRequest(const SetValueRequest& request) {
    SetValueResult setValueResult;
    setValueResult.requestId = request.requestId;

    if (auto result = setValue(request.value); !result.ok()) {
        ALOGE("failed to set value, error: %s, code: %d", getErrorMsg(result).c_str(),
              getIntErrorCode(result));
        setValueResult.status = getErrorCode(result);
    } else {
        setValueResult.status = StatusCode::OK;
    }

    return setValueResult;
}

void OemVehicleHal::registerOnPropertyChangeEvent(std::unique_ptr<const PropertyChangeCallback> callback)
{
    std::scoped_lock<std::mutex> lockGuard(mCommonLock);
    mOnPropertyChangeCallback = std::move(callback);
}

void OemVehicleHal::registerOnPropertySetErrorEvent(std::unique_ptr<const PropertySetErrorCallback> callback)
{
    std::scoped_lock<std::mutex> lockGuard(mCommonLock);
    mOnPropertySetErrorCallback = std::move(callback);
}

StatusCode OemVehicleHal::updateSampleRate(int32_t propId, int32_t areaId, float sampleRate) {
    if (sampleRate == 0) {
        return StatusCode::OK;
    }

    PropIdAreaId propIdAreaId{
            .propId = propId,
            .areaId = areaId,
    };

    int64_t interval = static_cast<int64_t>(1'000'000'000. / sampleRate);
    auto action = std::make_shared<RecurrentTimer::Callback>([this, propId, areaId] {
        // Refresh the property value. In real implementation, this should poll the latest value
        // from vehicle bus. Here, we are just refreshing the existing value with a new timestamp.
        auto result = getValue(VehiclePropValue{
            .areaId = areaId,
            .prop = propId,
        });
        if (!result.ok()) {
            // Failed to read current value, skip refreshing.
            return;
        }
        result.value()->timestamp = elapsedRealtimeNano();
        // For continuous properties, we must generate a new onPropertyChange event periodically
        // according to the sample rate.
        mPropStore->writeValue(std::move(result.value()), /*updateStatus=*/true,
                                         VehiclePropertyStore::EventMode::ALWAYS);
    });

    std::scoped_lock<std::mutex> lockGuard(mCommonLock);
    if (mRecurrentActions.find(propIdAreaId) != mRecurrentActions.end()) {
        mRecurrentTimer->unregisterTimerCallback(mRecurrentActions[propIdAreaId]);
    }

    mRecurrentTimer->registerTimerCallback(interval, action);
    mRecurrentActions[propIdAreaId] = action;
    return StatusCode::OK;
}

DumpResult OemVehicleHal::dump(const std::vector<std::string>& options) {
    DumpResult result;
    result.callerShouldDumpState = false;
    if (options.size() == 0) {
        // We only want caller to dump default state when there is no options.
        result.callerShouldDumpState = true;
        result.buffer = dumpAllProperties();
        return result;
    }
    std::string option = options[0];
    if (EqualsIgnoreCase(option, "--help")) {
        result.buffer = dumpHelp();
        return result;
    } else if (EqualsIgnoreCase(option, "--list")) {
        result.buffer = dumpListProperties();
    } else if (EqualsIgnoreCase(option, "--get")) {
        result.buffer = dumpSpecificProperty(options);
    } else if (EqualsIgnoreCase(option, "--set")) {
        result.buffer = dumpSetProperties(options);
    } else if (android::base::StartsWith(option, "--inject-")) {
        // Key input injected on the GVM, for debuggable builds only.
        if (!android::base::GetBoolProperty("ro.debuggable", false)) {
            result.buffer = "--inject-* is available on debuggable builds only\n";
        } else if (!honda::oem::modules::hondaKeyDebugCommand(options, &result.buffer)) {
            result.buffer = StringPrintf("Invalid option: %s\n", option.c_str());
        }
    // } else if (EqualsIgnoreCase(option, kUserHalDumpOption)) {
        //TODO: dump UserHal
    } else {
        result.buffer = StringPrintf("Invalid option: %s\n", option.c_str());
    }
    return result;
}

std::string OemVehicleHal::dumpHelp() {
    return "Usage: \n\n"
           "[no args]: dumps (id and value) all supported properties \n"
           "--help: shows this help\n"
           "--list: lists the ids of all supported properties\n"
           "--get <PROP1> [PROP2] [PROPN]: dumps the value of specific properties \n"
           "--set <PROP> [-i INT_VALUE [INT_VALUE ...]] [-i64 INT64_VALUE [INT64_VALUE ...]] "
           "[-f FLOAT_VALUE [FLOAT_VALUE ...]] [-s STR_VALUE] "
           "[-b BYTES_VALUE] [-a AREA_ID] : sets the value of property PROP. "
           "Notice that the string, bytes and area value can be set just once, while the other can"
           " have multiple values (so they're used in the respective array), "
           "BYTES_VALUE is in the form of 0xXXXX, e.g. 0xdeadbeef.\n" +
           honda::oem::modules::hondaKeyDebugHelp();
}

std::string OemVehicleHal::dumpAllProperties() {
    auto configs = mPropStore->getAllConfigs();
    if (configs.size() == 0) {
        return "no properties to dump\n";
    }
    std::string msg = StringPrintf("dumping %zu properties\n", configs.size());
    int rowNumber = 1;
    for (const VehiclePropConfig& config : configs) {
        msg += dumpOnePropertyByConfig(rowNumber++, config);
    }
    return msg;
}

std::string OemVehicleHal::dumpOnePropertyByConfig(int rowNumber, const VehiclePropConfig& config) {
    size_t numberAreas = config.areaConfigs.size();
    std::string msg = "";
    if (numberAreas == 0) {
        msg += StringPrintf("%d: ", rowNumber);
        msg += dumpOnePropertyById(config.prop, /* areaId= */ 0);
        return msg;
    }
    for (size_t j = 0; j < numberAreas; ++j) {
        if (numberAreas > 1) {
            msg += StringPrintf("%d-%zu: ", rowNumber, j);
        } else {
            msg += StringPrintf("%d: ", rowNumber);
        }
        msg += dumpOnePropertyById(config.prop, config.areaConfigs[j].areaId);
    }
    return msg;
}

std::string OemVehicleHal::dumpOnePropertyById(const int32_t propId, const int32_t areaId) {
    auto result = getValue(VehiclePropValue{
        .areaId = areaId,
        .prop = propId,
    });
    if (!result.ok()) {
        return StringPrintf("failed to read property value: %d, error: %s, code: %d\n", propId,
                            getErrorMsg(result).c_str(), getIntErrorCode(result));

    } else {
        return result.value()->toString() + "\n";
    }
}

std::string OemVehicleHal::dumpListProperties() {
    auto configs = mPropStore->getAllConfigs();
    if (configs.size() == 0) {
        return "no properties to list\n";
    }
    int rowNumber = 1;
    std::string msg = StringPrintf("listing %zu properties\n", configs.size());
    for (const auto& config : configs) {
        msg += StringPrintf("%d: %d\n", rowNumber++, config.prop);
    }
    return msg;
}

Result<void> OemVehicleHal::checkArgumentsSize(const std::vector<std::string>& options, size_t minSize) {
    size_t size = options.size();
    if (size >= minSize) {
        return {};
    }
    return Error() << StringPrintf("Invalid number of arguments: required at least %zu, got %zu\n", minSize, size);
}

std::string OemVehicleHal::dumpSpecificProperty(const std::vector<std::string>& options) {
    if (auto result = checkArgumentsSize(options, /*minSize=*/2); !result.ok()) {
        return getErrorMsg(result);
    }

    // options[0] is the command itself...
    int rowNumber = 1;
    size_t size = options.size();
    std::string msg = "";
    for (size_t i = 1; i < size; ++i) {
        auto propResult = safelyParseInt<int32_t>(i, options[i]);
        if (!propResult.ok()) {
            msg += getErrorMsg(propResult);
            continue;
        }
        int32_t prop = propResult.value();
        auto result = mPropStore->getConfig(prop);
        if (!result.ok()) {
            msg += StringPrintf("No property %d\n", prop);
            continue;
        }
        msg += dumpOnePropertyByConfig(rowNumber++, *result.value());
    }
    return msg;
}

std::vector<std::string> OemVehicleHal::getOptionValues(const std::vector<std::string>& options, size_t* index) {
    std::vector<std::string> values;
    while (*index < options.size()) {
        std::string option = options[*index];
        if (SET_PROP_OPTIONS.find(option) != SET_PROP_OPTIONS.end()) {
            return std::move(values);
        }
        values.push_back(option);
        (*index)++;
    }
    return std::move(values);
}

Result<VehiclePropValue> OemVehicleHal::parseSetPropOptions(const std::vector<std::string>& options) {
    // Options format:
    // --set PROP [-f f1 f2...] [-i i1 i2...] [-i64 i1 i2...] [-s s1 s2...] [-b b1 b2...] [-a a]
    size_t optionIndex = 1;
    auto result = safelyParseInt<int32_t>(optionIndex, options[optionIndex]);
    if (!result.ok()) {
        return Error() << StringPrintf("Property value: \"%s\" is not a valid int: %s\n",
                                       options[optionIndex].c_str(), getErrorMsg(result).c_str());
    }
    VehiclePropValue prop = {};
    prop.prop = result.value();
    prop.status = VehiclePropertyStatus::AVAILABLE;
    optionIndex++;
    std::unordered_set<std::string> parsedOptions;

    while (optionIndex < options.size()) {
        std::string type = options[optionIndex];
        optionIndex++;
        size_t currentIndex = optionIndex;
        std::vector<std::string> values = getOptionValues(options, &optionIndex);
        if (parsedOptions.find(type) != parsedOptions.end()) {
            return Error() << StringPrintf("Duplicate \"%s\" options\n", type.c_str());
        }
        parsedOptions.insert(type);
        if (EqualsIgnoreCase(type, "-i")) {
            if (values.size() == 0) {
                return Error() << "No values specified when using \"-i\"\n";
            }
            prop.value.int32Values.resize(values.size());
            for (size_t i = 0; i < values.size(); i++) {
                auto int32Result = safelyParseInt<int32_t>(currentIndex + i, values[i]);
                if (!int32Result.ok()) {
                    return Error()
                           << StringPrintf("Value: \"%s\" is not a valid int: %s\n",
                                           values[i].c_str(), getErrorMsg(int32Result).c_str());
                }
                prop.value.int32Values[i] = int32Result.value();
            }
        } else if (EqualsIgnoreCase(type, "-i64")) {
            if (values.size() == 0) {
                return Error() << "No values specified when using \"-i64\"\n";
            }
            prop.value.int64Values.resize(values.size());
            for (size_t i = 0; i < values.size(); i++) {
                auto int64Result = safelyParseInt<int64_t>(currentIndex + i, values[i]);
                if (!int64Result.ok()) {
                    return Error()
                           << StringPrintf("Value: \"%s\" is not a valid int64: %s\n",
                                           values[i].c_str(), getErrorMsg(int64Result).c_str());
                }
                prop.value.int64Values[i] = int64Result.value();
            }
        } else if (EqualsIgnoreCase(type, "-f")) {
            if (values.size() == 0) {
                return Error() << "No values specified when using \"-f\"\n";
            }
            prop.value.floatValues.resize(values.size());
            for (size_t i = 0; i < values.size(); i++) {
                auto floatResult = safelyParseFloat(currentIndex + i, values[i]);
                if (!floatResult.ok()) {
                    return Error()
                           << StringPrintf("Value: \"%s\" is not a valid float: %s\n",
                                           values[i].c_str(), getErrorMsg(floatResult).c_str());
                }
                prop.value.floatValues[i] = floatResult.value();
            }
        } else if (EqualsIgnoreCase(type, "-s")) {
            if (values.size() != 1) {
                return Error() << "Expect exact one value when using \"-s\"\n";
            }
            prop.value.stringValue = values[0];
        } else if (EqualsIgnoreCase(type, "-b")) {
            if (values.size() != 1) {
                return Error() << "Expect exact one value when using \"-b\"\n";
            }
            auto bytesResult = parseHexString(values[0]);
            if (!bytesResult.ok()) {
                return Error() << StringPrintf("value: \"%s\" is not a valid hex string: %s\n",
                                               values[0].c_str(), getErrorMsg(bytesResult).c_str());
            }
            prop.value.byteValues = std::move(bytesResult.value());
        } else if (EqualsIgnoreCase(type, "-a")) {
            if (values.size() != 1) {
                return Error() << "Expect exact one value when using \"-a\"\n";
            }
            auto int32Result = safelyParseInt<int32_t>(currentIndex, values[0]);
            if (!int32Result.ok()) {
                return Error() << StringPrintf("Area ID: \"%s\" is not a valid int: %s\n",
                                               values[0].c_str(), getErrorMsg(int32Result).c_str());
            }
            prop.areaId = int32Result.value();
        } else {
            return Error() << StringPrintf("Unknown option: %s\n", type.c_str());
        }
    }

    return prop;
}

std::string OemVehicleHal::dumpSetProperties(const std::vector<std::string>& options) {
    if (const auto result = checkArgumentsSize(options, 3U); !result.ok()) {
        return getErrorMsg(result);
    }

    auto parseResult = parseSetPropOptions(options);
    if (!parseResult.ok()) {
        return getErrorMsg(parseResult);
    }
    VehiclePropValue prop = std::move(parseResult.value());
    ALOGD("Dump: Setting property: %s", prop.toString().c_str());

    prop.timestamp = elapsedRealtimeNano();
    const auto setResult = setValue(prop);

    if (setResult.ok()) {
        return StringPrintf("Set property: %s\n", prop.toString().c_str());
    }
    return StringPrintf("failed to set property: %s, error: %s\n", prop.toString().c_str(),
                        getErrorMsg(setResult).c_str());
}

StatusCode OemVehicleHal::checkHealth() {
    // Always return OK for checkHealth.
    return StatusCode::OK;
}

namespace {
// The events held for the frame this thread is decoding, each with the
// number it was raised under.
struct FrameEvents {
    int depth = 0;
    std::vector<OemVehicleHal::NumberedEvent> held;
};
thread_local FrameEvents tFrameEvents;
std::atomic<uint64_t> gEventNumber{0};

// The input properties: every value is an event of its own, never merged
// with or replaced by a later one.
bool isEventStream(int32_t prop) {
    return prop == 0x11410A10      // HW_KEY_INPUT
           || prop == 0x11410A20   // HW_ROTARY_INPUT
           || prop == 0x11410A30;  // HW_CUSTOM_INPUT
}

int64_t eventKey(const VehiclePropValue& value) {
    return static_cast<int64_t>((static_cast<uint64_t>(static_cast<uint32_t>(value.prop)) << 32) |
                                static_cast<uint32_t>(value.areaId));
}
}  // namespace

void OemVehicleHal::beginFrameEvents() {
    ++tFrameEvents.depth;
}

void OemVehicleHal::endFrameEvents() {
    if (tFrameEvents.depth == 0 || --tFrameEvents.depth > 0) {
        return;
    }
    std::vector<NumberedEvent> held;
    held.swap(tFrameEvents.held);
    if (!held.empty()) {
        deliverNumbered(std::move(held));
    }
}

void OemVehicleHal::onValueChangeCallback(const VehiclePropValue& value) {
    const uint64_t number = ++gEventNumber;
    if (tFrameEvents.depth > 0) {
        std::vector<NumberedEvent>& held = tFrameEvents.held;
        const auto same = isEventStream(value.prop)
                ? held.end()
                : std::find_if(held.begin(), held.end(), [&value](const NumberedEvent& e) {
                      return e.second.prop == value.prop && e.second.areaId == value.areaId;
                  });
        if (same != held.end()) {
            *same = {number, value};
        } else {
            held.emplace_back(number, value);
        }
        return;
    }
    deliverNumbered({{number, value}});
}

void OemVehicleHal::deliverNumbered(std::vector<NumberedEvent> events) {
    {
        const std::scoped_lock<std::mutex> lockGuard(mCommonLock);
        if (mOnPropertyChangeCallback == nullptr) {
            return;
        }
    }
    // One delivery at a time, so an event raised later on another thread
    // is not overtaken by an older one held for a frame: that one is
    // dropped instead.
    const std::scoped_lock<std::mutex> deliver(mDeliverLock);
    std::vector<VehiclePropValue> values;
    for (NumberedEvent& e : events) {
        if (!isEventStream(e.second.prop)) {
            uint64_t& last = mDelivered[eventKey(e.second)];
            if (e.first < last) {
                continue;
            }
            last = e.first;
        }
        values.push_back(std::move(e.second));
    }
    if (!values.empty()) {
        (*mOnPropertyChangeCallback)(std::move(values));
    }
}

Result<float> OemVehicleHal::safelyParseFloat(int index, const std::string& s) {
    float out;
    if (!ParseFloat(s, &out)) {
        return Error() << StringPrintf("non-float argument at index %d: %s\n", index, s.c_str());
    }
    return out;
}

Result<std::vector<uint8_t>> OemVehicleHal::parseHexString(const std::string& s) {
    std::vector<uint8_t> bytes;
    if (s.size() % 2 != 0) {
        return Error() << StringPrintf("invalid hex string: %s, should have even size\n",
                                       s.c_str());
    }
    if (!StartsWith(s, "0x")) {
        return Error() << StringPrintf("hex string should start with \"0x\", got %s\n", s.c_str());
    }
    std::string subs = s.substr(2);
    std::transform(subs.begin(), subs.end(), subs.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    bool highDigit = true;
    for (size_t i = 0; i < subs.size(); i++) {
        char c = subs[i];
        uint8_t v;
        if (c >= '0' && c <= '9') {
            v = c - '0';
        } else if (c >= 'a' && c <= 'f') {
            v = c - 'a' + 10;
        } else {
            return Error() << StringPrintf("invalid character %c in hex string %s\n", c,
                                           subs.c_str());
        }
        if (highDigit) {
            bytes.push_back(v * 16);
        } else {
            bytes[bytes.size() - 1] += v;
        }
        highDigit = !highDigit;
    }
    return bytes;
}

void OemVehicleHal::execDoHalEvent(const VehiclePropValue& propValue)
{
    onValueChangeCallback(propValue);
}

void OemVehicleHal::execSetErrorEvent(const int32_t propId, const int32_t areaId,
                                      const StatusCode code)
{
    PropertySetErrorCallback callback;
    {
        const std::scoped_lock<std::mutex> lockGuard(mCommonLock);
        if (mOnPropertySetErrorCallback == nullptr) {
            return;
        }
        callback = *mOnPropertySetErrorCallback;
    }
    std::vector<::android::hardware::automotive::vehicle::SetValueErrorEvent> errors(1);
    errors[0].errorCode = code;
    errors[0].propId = propId;
    errors[0].areaId = areaId;
    callback(std::move(errors));
}

bool OemVehicleHal::isOwnedProperty(OemVehicleHalCommon* const funcHal, const int32_t propId) const
{
    if(NULL == funcHal){
        return false;
    }

    return funcHal->isOwnedProperty(propId);
}

/* Whether a component answers for propId, by either declaration.
 *
 * Used by setPropertyFromVehicle() only. The inbound path needs the
 * owning module because that is where handleInbound() runs the value
 * table, the error actions and setStatus(AVAILABLE). getValue() and
 * setValue() dispatch on isOwnedProperty() alone. */
bool OemVehicleHal::claimsProperty(OemVehicleHalCommon* const funcHal, const int32_t propId) const
{
    if(NULL == funcHal){
        return false;
    }

    /* isOwnedProperty() first so a component that already answered for a
     * property keeps answering for it, unchanged. */
    if(true == funcHal->isOwnedProperty(propId)){
        return true;
    }

    return funcHal->isManagedProperty(propId);
}

std::vector<OemVehicleHalCommon*> OemVehicleHal::getAllFunctions()
{
    return mOemVehicleHalFunctions;
}

template <class CallbackType, class RequestType>
OemVehicleHal::PendingRequestHandler<CallbackType, RequestType>::PendingRequestHandler(
        OemVehicleHal* hardware)
    : mHardware(hardware) {
    // Don't initialize mThread in initialization list because mThread depends on mRequests and we
    // want mRequests to be initialized first.
    mThread = std::thread([this] {
        while (mRequests.waitForItems()) {
            handleRequestsOnce();
        }
    });
}

template <class CallbackType, class RequestType>
void OemVehicleHal::PendingRequestHandler<CallbackType, RequestType>::addRequest(
        RequestType request, std::shared_ptr<const CallbackType> callback) {
    mRequests.push({
            request,
            callback,
    });
}

template <class CallbackType, class RequestType>
void OemVehicleHal::PendingRequestHandler<CallbackType, RequestType>::stop() {
    mRequests.deactivate();
    if (mThread.joinable()) {
        mThread.join();
    }
}

template <>
void OemVehicleHal::PendingRequestHandler<OemVehicleHal::GetValuesCallback, GetValueRequest>::handleRequestsOnce() {
    std::unordered_map<std::shared_ptr<const GetValuesCallback>, std::vector<GetValueResult>> callbackToResults;
    for (const auto& rwc : mRequests.flush()) {
        auto result = mHardware->handleGetValueRequest(rwc.request);
        callbackToResults[rwc.callback].push_back(std::move(result));
    }
    for (const auto& [callback, results] : callbackToResults) {
        (*callback)(std::move(results));
    }
}

template <>
void OemVehicleHal::PendingRequestHandler<OemVehicleHal::SetValuesCallback, SetValueRequest>::handleRequestsOnce() {
    std::unordered_map<std::shared_ptr<const SetValuesCallback>, std::vector<SetValueResult>> callbackToResults;
    for (const auto& rwc : mRequests.flush()) {
        auto result = mHardware->handleSetValueRequest(rwc.request);
        callbackToResults[rwc.callback].push_back(std::move(result));
    }
    for (const auto& [callback, results] : callbackToResults) {
        (*callback)(std::move(results));
    }
}

void OemVehicleHal::makeThread()
{
    mThread = std::thread(&OemVehicleHal::rx_canThread, this);
    mReadSocketThread = std::thread(&OemVehicleHal::rx_canDaemonThread, this);
    mWriteSocketThread = std::thread(&OemVehicleHal::tx_canDaemonThread, this);
}

void OemVehicleHal::releaceThread()
{
    mExit = true;   // Notify thread to finish and wait for it to terminate.
    if(mThread.joinable()){
        struct canfd_frame candata;
        (void)memset(&candata, 0x00, sizeof(struct canfd_frame));
        SetCanQueue(0, candata);
        mThread.join();
    }
}

// Receive thread.
void OemVehicleHal::rx_canThread()
{
    unique_lock<mutex> lock(mMutex);
    if(mExit){
        return;
    }
    while (!mExit){
        // wait.
        mCv.wait(lock, [this] { return mCanQueue.empty() == false;});
        struct canQueueData QueueData;
        (void)memset(&QueueData, 0x00, sizeof(canQueueData));
        GetCanQueue(QueueData);
        for(OemVehicleHalCommon* const oemVehicleHalCanUser : mOemVehicleHalCanUser) {
            ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHal calling callback");
            oemVehicleHalCanUser->canCallback(QueueData.type, QueueData.candata);
        }
        EraseFirstCanQueue();
    }
    return;
}

//  thread.
void OemVehicleHal::rx_canDaemonThread()
{
    StatusCode ret = StatusCode::OK;
    int i = 0;

    ret = init_vehicle_socket();
    if(StatusCode::OK != ret) {
        ALOGE("%s(%d):[ERR][OUT] ret = %d", __FUNCTION__,__LINE__, ret );
        return;
    }

    char errmsg[256];
    (void)memset(gFds, 0, sizeof(gFds));
    SET_POLL_FDS(EVENT_HANDLER_INDEX_VHAL, POLLIN);

    while (!mExit) {
        int poll_ret = 0;
        poll_ret = poll(gFds, EVENT_HANDLER_INDEX_MAX, INFINITE_TIMEOUT);
        if (poll_ret < 0) {
            if (errno == EINTR) {
                /*
                 * poll() interrupted.
                 * must be keeping wait here.
                 */
            } else {
                (void)strerror_r(errno, errmsg, sizeof(errmsg));
                ALOGE("%s poll() failed (%d, %s).", __FUNCTION__, errno, errmsg);
            }
        }
        for (i = 0; i < EVENT_HANDLER_INDEX_MAX; i++) {
            if ((static_cast<uint16_t>(gFds[i].revents) & static_cast<uint16_t>(POLLIN)) != 0U) {
                if (0 <= poll_ret) {
                    eventDispatcher(gHandler[i].type, gHandler[i].pArg);
                }
            }
            gFds[i].revents = POLL_NO_EVENT;
        }
    }

    return;
}

//  thread.
void OemVehicleHal::tx_canDaemonThread()
{
    if(mExit) {
        return;
    }

    int fd = INVALID_FD;
    char errmsg[256];
    while (!mExit){
        fd = socket_local_client(VEHICLEHAL_WRITE_SOCK_PATH,
                                 ANDROID_SOCKET_NAMESPACE_RESERVED,
                                 SOCK_STREAM);
        if (fd < STDIN_FILENO) {
            /*
             * vehiclehald may have restarted.
             * Wait here until connection can be established.
             */
            if(debug){
                (void)strerror_r(errno, errmsg, sizeof(errmsg));
                ALOGW("%s(%d): connection failed. %d %s", __FUNCTION__,__LINE__,errno, errmsg);
            }
            (void)usleep(WAIT_CONNECT); /* wait 200ms . */
        } else {
            ALOGI("%s(%d): connection success.", __FUNCTION__,__LINE__);
            break;
        }
    }
    mvHALDWriteFd = fd;
    OemVehicleHalCommon::setWriteFd(mvHALDWriteFd);
    return;
}

void OemVehicleHal::reconnected()
{
    std::thread mSocketThread(&OemVehicleHal::tx_canDaemonThread, this);
    mSocketThread.detach();

    return;
}

StatusCode OemVehicleHal::init_vehicle_socket()
{
    StatusCode ret = StatusCode::INTERNAL_ERROR;

    (void)signal(SIGPIPE, SIG_IGN);
    (void)signal(SIGUSR1, SIG_IGN);
    (void)signal(SIGUSR2, SIG_IGN);
    (void)signal(SIGQUIT, SIG_IGN);
    (void)signal(SIGCHLD, SIG_IGN);
    (void)signal(SIGALRM, SIG_IGN);
    (void)signal(SIGINT, SIG_IGN);

    ret = init_vehicled_read(EVENT_HANDLER_INDEX_VHAL);
    if (ret != StatusCode::OK) {
        ALOGE("%s(%d) event initialize failed", __FUNCTION__, __LINE__);
        return ret;
    }
    return ret;
}

StatusCode OemVehicleHal::init_vehicled_read(const int index )
{
    mvHALDReadFd = INVALID_FD;
    mvHALDReadFd = get_control_socket(VEHICLEHAL_READ_SOCK_PATH);
    if (mvHALDReadFd < STDIN_FILENO) {
        ALOGE("%s(%d): failed to get control socket.",__FUNCTION__,__LINE__);
        return StatusCode::INTERNAL_ERROR;
    }
    const StatusCode ret = StatusCode::OK;
    (void)set_handler(index, mvHALDReadFd, NULL);

    return ret;
}

int OemVehicleHal::get_control_socket(const char* const name)
{
    int sock_fd = INVALID_FD;
    char errmsg[256];

     sock_fd = android_get_control_socket(name);

    if (sock_fd < STDIN_FILENO) {
        (void)strerror_r(errno, errmsg, sizeof(errmsg));
        ALOGE("%s (%d)android_get_ctrl_socket() failed. (%d, %s)", __FUNCTION__, __LINE__, errno, errmsg);
        sock_fd = INVALID_FD;
    } else {
        int ret = 0;
        ret = listen(sock_fd, LISTEN_BACKLOG_NUM);
        if (ret < 0) {
            (void)strerror_r(errno, errmsg, sizeof(errmsg));
            ALOGE("%s listen() failed. (%d, %s)", __FUNCTION__, errno, errmsg);
            (void)close(sock_fd);
            sock_fd = INVALID_FD;
        }
    }
    return sock_fd;
}

StatusCode OemVehicleHal::set_handler(const int index, const int fd, void* const arg)
{
    if ((index < 0) || (index >= EVENT_HANDLER_INDEX_MAX))
    {
        return StatusCode::INTERNAL_ERROR;
    }

    gHandler[index].pArg = arg;
    gHandler[index].fd = fd;
    gHandler[index].type = index;

    return StatusCode::OK;
}

void OemVehicleHal::eventDispatcher(const int type, const void* const pArg)
{
    switch(type){
        case EVENT_HANDLER_INDEX_VHAL:
        {
            vehiclehal_handle_read_conn(pArg);
            break;
        }

        case EVENT_HANDLER_INDEX_VHAL_EVENT:
        {
            vehiclehal_event_handler(pArg);
            break;
        }
        default:
            break;
    }
    return;
}

void OemVehicleHal::vehiclehal_handle_read_conn(const void* const pArg)
{
    UNUSED(pArg);

    if (mvHALDReadServiceFd >= STDIN_FILENO) {
        ALOGW("Reconnect from Other function. (%d)", mvHALDReadServiceFd);
        (void)close(mvHALDReadServiceFd);
    }
    if (mvHALDReadFd < STDIN_FILENO) {
        ALOGE("%s failed to get control socket, reconnected.", __FUNCTION__);
        (void)init_vehicled_read(EVENT_HANDLER_INDEX_VHAL);
        return;
    }

    mvHALDReadServiceFd = accept_client_req(mvHALDReadFd);
    if (mvHALDReadServiceFd < STDIN_FILENO) {
        ALOGE("failed to accept vhaldaemon event");
    }

    (void)set_handler(EVENT_HANDLER_INDEX_VHAL_EVENT, mvHALDReadServiceFd, (void *)&mvHALDReadServiceFd);
    set_poll_fds(EVENT_HANDLER_INDEX_VHAL_EVENT);
    return;
}

int OemVehicleHal::accept_client_req(const int server_fd)
{
    int fd = INVALID_FD;
    struct sockaddr_un client;
    socklen_t len = sizeof(client);
    char errmsg[256];

    (void)memset(&client, 0, sizeof(client));

    while (true) {
        fd = accept(server_fd, (struct sockaddr *)&client, &len);
        if (fd < 0) {
            if ((errno != EINTR) && (errno != EAGAIN)) {
                (void)strerror_r(errno, errmsg, sizeof(errmsg));
                ALOGE("%s(%d): accept() failed (%d, %s)",__FUNCTION__, __LINE__, errno, errmsg);
                fd = INVALID_FD;
                break;
            }
        } else {
            break;
        }
    }
    return fd;
}

void OemVehicleHal::set_poll_fds(const int handler_index)
{
    if( INVALID_FD < handler_index ) {
        SET_POLL_FDS(handler_index, POLLIN);
    }
}

void OemVehicleHal::vehiclehal_event_handler(const void* const pArg)
{
    struct canQueueData msg;
    const int fd = *(const int *)pArg;

//    ALOGI("%s start arg %p fd %d", __FUNCTION__, pArg, fd);

    (void)memset(&msg, 0, sizeof(msg));

    if (INVALID_FD == fd) {
        ALOGE("%s failed. vHALDReadFd does not open yet.", __FUNCTION__);
        return ;
    }
    ssize_t len = 0;
    char errmsg[256];
    const MuxGuard g(mReadLock);

    len = read(fd, &msg, sizeof(msg));
    if (len < (ssize_t)sizeof(msg)) {
        (void)strerror_r(errno, errmsg, sizeof(errmsg));
        ALOGE("%s failed to read (%d, %s)", __FUNCTION__, errno, errmsg);
        (void)close(fd);
        return ;
    }

    ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHal received CAN data");
    SetCanQueue(msg.type, msg.candata);
    return;
}

void OemVehicleHal::GetCanQueue(canQueueData &candata)
{
    const MuxGuard g(mLock);
    if(false == mCanQueue.empty()){
        const auto data = mCanQueue.front();
        candata.type = data.type;
        candata.candata.can_id = data.candata.can_id;
        candata.candata.len = data.candata.len;
        for(int i = 0; i < static_cast<int>(candata.candata.len); i++){
            candata.candata.data[i] = data.candata.data[i];
        }
    }
    return;
}

void OemVehicleHal::SetCanQueue(const int type, const canfd_frame candata)
{
    struct canQueueData data;
    (void)memset(&data, 0x00, sizeof(canQueueData));
    data.type = type;
    (void)memcpy(&data.candata, &candata, sizeof(canfd_frame));

    const MuxGuard g(mLock);
    mCanQueue.push(data);
    mCv.notify_one();
    return;
}

void OemVehicleHal::EraseFirstCanQueue()
{
    const MuxGuard g(mLock);
    if(false == mCanQueue.empty()){
        mCanQueue.pop();
    }
    return;
}

std::vector<OemVehicleHalCommon*> OemVehicleHal::getCanUser()
{
    return mOemVehicleHalCanUser;
}

void OemVehicleHal::setCanUser(OemVehicleHalCommon* const user)
{
    mOemVehicleHalCanUser.push_back(user);
}

/* DataParser */
StatusCode OemVehicleHal::ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue,
                                                                      struct canfd_frame &candata)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = mDataParser->ConvertVehiclePropValueToCanFrame(propValue, candata);
    return ret;
}

bool OemVehicleHal::isCanFrameID(const int32_t prop)
{
    bool ret = false;
    ret = mDataParser->isCanFrameID(prop);
    return ret;
}

StatusCode OemVehicleHal::getCanFrameID(const int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = mDataParser->getCanFrameID(prop, frame_id, frame_dlc);
    return ret;
}
StatusCode OemVehicleHal::getSignalTarget(const int32_t signal_id, int32_t &prop, int32_t &index)
{
    return mDataParser->getSignalTarget(signal_id, prop, index);
}
StatusCode OemVehicleHal::ConvertCanFrameToVehiclePropValue(const struct OemVehicleCanSignalData CanSignalData,
                                                            const struct canfd_frame candata,
                                                            struct OemVehicleDataParser::VehiclePropData &PropData)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = mDataParser->ConvertCanFrameToVehiclePropValue(CanSignalData, candata, PropData);
    return ret;
}

StatusCode OemVehicleHal::setVehiclePropValue(const VehiclePropertyType data_type,
                                             const OemVehicleDataParser::VehiclePropData PropData,
                                             VehiclePropValue* const outValue)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = mDataParser->setVehiclePropValue(data_type, PropData, outValue);
    return ret;
}
StatusCode OemVehicleHal::setCanframeData(const uint32_t frame_id, const struct canfd_frame candata)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = mDataParser->setCanframeData(frame_id, candata);
    return ret;
}

int OemVehicleHal::getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata)
{
    int ret = DATA_NG;
    ret = mDataParser->getCanframeData(frame_id, data_dlc, candata);
    return ret;
}

StatusCode OemVehicleHal::get_signal_data_config(const uint32_t frame_id, const int32_t prop, OemVehicleCanSignalData* const data_config)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = mDataParser->get_signal_data_config(frame_id, prop, data_config);
    return ret;
}

std::vector< OemVehicleCanSignalData> OemVehicleHal::get_signal_data_map(const uint32_t frame_id, const uint8_t len)
{
    std::vector<OemVehicleCanSignalData> value;
    value = mDataParser->get_signal_data_map(frame_id, len);
    return value;
}

bool OemVehicleHal::isKeyCodeSignal(const int32_t prop)
{
    bool ret;
    ret = mDataParser->isKeyCodeSignal(prop);
    return ret;
}

StatusCode OemVehicleHal::getKeyMapInfo(const int32_t prop, const int value, struct OemVehicleKeyMapData &KeyMap)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = mDataParser->getKeyMapInfo(prop, value, KeyMap);
    return ret;
}

unordered_multimap<uint32_t, OemVehicleCanFrameData> OemVehicleHal::getCanFrameConfig()
{
    return mDataParser->getCanFrameConfig();
}

bool OemVehicleHal::CheckAnalizeEnd(const OemVehicleCanSignalData SignalData, const uint8_t frame_dlc)
{
    bool ret;
    ret = mDataParser->CheckAnalizeEnd(SignalData, frame_dlc);
    return ret;
}

void queueCanFrameOn(IVehicleHardware* const vehicleHal, const int type,
                     const canfd_frame& candata)
{
    static_cast<OemVehicleHal*>(vehicleHal)->queueCanFrame(type, candata);
}

}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
