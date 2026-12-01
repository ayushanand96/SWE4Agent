/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "OemVehicleHalCommon"
#include <algorithm>
#include <android/log.h>
#include <android-base/macros.h>
#include <log/log.h>
#include <utils/Mutex.h>
#include <VehiclePropertyStore.h>
#include "OemVehicleHal.h"
#include "OemVehicleHalCommon.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {

static Mutex mSetCanDataLock;
static int mvHALDWriteFd = -1;

/**
 * @fn OemVehicleHalCommon::OemVehicleHalCommon(VehiclePropertyStore* propStore, IVehicleHardware* VehicleHal)
 * @brief  Constructs for OemVehicleHalCommon.
 * @param  propStore[in] : Pointer to the VehiclePropertyStore.
 * @param  VehicleHal[in] : Pointer to the VehicleHal.
 */
OemVehicleHalCommon::OemVehicleHalCommon(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
    : mPropStore(propStore), mOemVehicleHal(VehicleHal)
{
    return;
}

/**
 * @fn OemVehicleHalCommon::~OemVehicleHalCommon()
 * @brief  Destructs an OemVehicleHalCommon object.
 */
OemVehicleHalCommon::~OemVehicleHalCommon()
{
    return;
}

void OemVehicleHalCommon::onCreate()
{
    return;
}

// based on /hardware/interfaces/automotive/vehicle/2.0/default/impl/vhal_v2_0/DefaultVehicleHalServer.cpp
void OemVehicleHalCommon::initStaticConfig(
        const ConfigDeclaration* const vehiclePropertyConfigs,
        const size_t size) const {
    if ((vehiclePropertyConfigs == nullptr) || (size == 0U)) {
        ALOGW("%s: No property configurations supplied", __func__);
        return;
    }

    constexpr uint32_t kVehicleAreaTypeMask = 0x0F000000U;
    constexpr uint32_t kUnsupportedAreaType = 0x0F000000U;

    for (size_t i = 0U; i < size; ++i) {
        const ConfigDeclaration& it = vehiclePropertyConfigs[i];
        const VehiclePropConfig& cfg = it.config;

        const uint32_t propId =
                static_cast<uint32_t>(cfg.prop);

        const uint32_t areaType =
                propId & kVehicleAreaTypeMask;

        /*
         * CarService rejects 0x0F000000:
         *
         * Unsupported area type 251658240
         *
         * 251658240 decimal = 0x0F000000
         */
        if (areaType == kUnsupportedAreaType) {
            ALOGE(
                    "%s: Skipping unsupported property "
                    "prop=0x%08X areaType=0x%08X",
                    __func__,
                    propId,
                    areaType);
            continue;
        }

        // If configuration is already registered, skip it.
        if (mPropStore->getConfig(cfg.prop).ok()) {
            if (debug) {
                ALOGW(
                        "%s: Configuration already registered, "
                        "skipping config and initial value "
                        "for prop=0x%08X",
                        __func__,
                        propId);
            }

            continue;
        }

        if (debug) {
            ALOGI(
                    "%s: Registering property "
                    "prop=0x%08X areaType=0x%08X",
                    __func__,
                    propId,
                    areaType);
        }

        mPropStore->registerProperty(cfg);
        storePropInitialValue(it);
    }
}


// based on /hardware/interfaces/automotive/vehicle/aidl/impl/fake_impl/hardware/src/FakeVehicleHardware.cpp
void OemVehicleHalCommon::storePropInitialValue(const ConfigDeclaration& config) const {
    const VehiclePropConfig& vehiclePropConfig = config.config;
    const int propId = vehiclePropConfig.prop;
    const bool globalProp = isGlobalProp(propId);

    // A global property will have only a single area
    const size_t numAreas = globalProp ? 1U : vehiclePropConfig.areaConfigs.size();

    for (size_t i = 0U; i < numAreas; i++) {
        const int32_t curArea = globalProp ? 0 : vehiclePropConfig.areaConfigs[i].areaId;

        // Create a separate instance for each individual zone
        VehiclePropValue prop = {
                .timestamp = elapsedRealtimeNano(),
                .areaId = curArea,
                .prop = propId,
        };

        if (config.initialAreaValues.empty()) {
            if (config.initialValue == RawPropValues{}) {
                // Skip empty initial values.
                continue;
            }
            prop.value = config.initialValue;
        } else if (const auto valueForAreaIt = config.initialAreaValues.find(curArea);
                   valueForAreaIt != config.initialAreaValues.end()) {
            prop.value = valueForAreaIt->second;
        } else {
            ALOGW("failed to get default value for prop 0x%x area 0x%x", propId, curArea);
            continue;
        }

        const auto result = mPropStore->writeValue(getValuePool()->obtain(prop), /*updateStatus=*/true, VehiclePropertyStore::EventMode::NEVER);
        if (!result.ok()) {
            ALOGE("failed to write default config value, error: %s, status: %d",
                  getErrorMsg(result).c_str(), getIntErrorCode(result));
        }
    }
}

bool OemVehicleHalCommon::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    if(mPropStore->writeValue(getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER).ok()){
        doHalEvent(propValue);
        return true;
    }else{
        return false;
    }
}

VehiclePropValuePtr OemVehicleHalCommon::get(
        const VehiclePropValue& requestedPropValue,
        StatusCode* const outStatus)
{
    VehiclePropValuePtr v = nullptr;

    auto internalPropValue = mPropStore->readValue(requestedPropValue);
    if(internalPropValue.ok()){
        v = std::move(internalPropValue.value());
    }

    *outStatus = v != nullptr ? StatusCode::OK : StatusCode::INVALID_ARG;

    return v;

}

std::vector<VehiclePropValue> OemVehicleHalCommon::getValues(
                            const std::vector<VehiclePropValue> requestedPropValue,
                            StatusCode* const outStatus)
{
    std::vector <VehiclePropValue> PropValue;
    for(auto itr = requestedPropValue.begin(); itr != requestedPropValue.end(); itr++){
        StatusCode status;
        const auto value = get(*itr, &status);
        if(StatusCode::OK != status){
            *outStatus = StatusCode::INVALID_ARG;
            return PropValue;
        }
        PropValue.push_back(*value);
    }
    *outStatus = StatusCode::OK;

    return PropValue;
}

// Whether this value carries something for the CAN encoder. A property
// holds its outbound value in the member its type names, so an empty
// stringValue does not mean there is nothing to send.
static bool hasOutboundValue(const VehiclePropValue& propValue)
{
    return (false == propValue.value.stringValue.empty())
        || (false == propValue.value.int32Values.empty())
        || (false == propValue.value.int64Values.empty())
        || (false == propValue.value.byteValues.empty());
}

StatusCode OemVehicleHalCommon::set(const VehiclePropValue& propValue)
{
    StatusCode ret = StatusCode::OK;
    (void)mSetCanDataLock.lock();
    // check the value carries something to encode.
    if(hasOutboundValue(propValue)){
        struct canfd_frame candata;
        (void)memset(&candata, 0x00, sizeof(canfd_frame));
        // Convert VehiclePropValue ->CanFrame.
        ret = ((OemVehicleHal*)mOemVehicleHal)->ConvertVehiclePropValueToCanFrame(propValue, candata);
        if(StatusCode::OK == ret){
            // Write_canFrame.
            ret = write_CanData(candata);
            if(StatusCode::OK != ret){
                mSetCanDataLock.unlock();
                return ret;
            }else{
                // CanData updates when canLib is successfully written.
                canid_t can_id = 0U;
                can_id = candata.can_id & CAN_ERR_MASK;
                ret = ((OemVehicleHal*)mOemVehicleHal)->setCanframeData(can_id, candata);
                if(StatusCode::OK != ret){
                    ALOGE("[ERR] setCanframeData can_id =0x%x",can_id);
                }
            }
        }else if(StatusCode::INVALID_ARG == ret) {
            // not CAN data. perform writeValue() only. then this case sets OK to ret.
            ret = StatusCode::OK;
        }else{
            //internal error.
            mSetCanDataLock.unlock();
            return ret;
        }
    }else{
        // no value to encode. nothing to do.
    }

    VehiclePropValuePool::RecyclableType propValuePointer = getValuePool()->obtain(propValue);
    if (propValuePointer->timestamp == 0L) {
        propValuePointer->timestamp = android::elapsedRealtimeNano();
    }
    const VehiclePropValue callbackValue = *propValuePointer;

    const auto result = mPropStore->writeValue(std::move(propValuePointer), false, VehiclePropertyStore::EventMode::NEVER);
    if (!result.ok()) {
        mSetCanDataLock.unlock();
        ALOGE("failed to write value, error: %s, status: %d",
              getErrorMsg(result).c_str(), getIntErrorCode(result));
        ret = result.error().code();
        return ret;
    }
    doHalEvent(callbackValue);
    mSetCanDataLock.unlock();
    return ret;
}

StatusCode OemVehicleHalCommon::setValues(const std::vector<VehiclePropValue> propValue)
{
    vector<OemVehicleTempFrameData> after_send;
    struct OemVehicleTempFrameData temp;
    StatusCode ret = StatusCode::INVALID_ARG;
    (void)mSetCanDataLock.lock();
    for(auto itr = propValue.begin(); itr != propValue.end(); itr++){
        StatusCode status = StatusCode::OK;
        // check the value carries something to encode.
        if(hasOutboundValue(*itr)){
            struct canfd_frame candata;
            (void)memset(&candata, 0x00, sizeof(canfd_frame));
            // Convert VehiclePropValue ->CanFrame.
            status = ((OemVehicleHal*)mOemVehicleHal)->ConvertVehiclePropValueToCanFrame(*itr, candata);
            if(StatusCode::OK != status){
                if (StatusCode::INVALID_ARG == status) {
                    // not CAN data. perform writeValue() only. then this case sets OK to ret.
                    if(!mPropStore->writeValue(getValuePool()->obtain(*itr), false, VehiclePropertyStore::EventMode::NEVER).ok()){
                        mSetCanDataLock.unlock();
                        return StatusCode::INVALID_ARG;
                    } else {
                        ret = StatusCode::OK;
                    }
                }
                continue;
            }else{
                // Save PropValue.
                if(!mPropStore->writeValue(getValuePool()->obtain(*itr), false, VehiclePropertyStore::EventMode::NEVER).ok()){
                    mSetCanDataLock.unlock();
                    return StatusCode::INVALID_ARG;
                }
                // To store data in a temporary area in order to transmit data collectively.
                // CanData updates.
                canid_t can_id = 0U;
                can_id = candata.can_id & CAN_ERR_MASK;
                status = ((OemVehicleHal*)mOemVehicleHal)->setCanframeData(can_id, candata);
                if(StatusCode::OK != status){
                    mSetCanDataLock.unlock();
                    return status;
                }
                // When vector size is 0, it is stored as it is.
                if(after_send.size() == 0U){
                    temp.frame_id = can_id;
                    (void)memcpy(&temp.candata, &candata, sizeof(canfd_frame));
                    after_send.push_back(temp);
                }else{
                    bool update = false;
                    for(auto itr = after_send.begin(); itr != after_send.end(); itr++){
                        // In the case of registered data.
                        if(itr->frame_id == can_id){
                            // Update the held data.
                            (void)memcpy(&itr->candata, &candata, sizeof(canfd_frame));
                            update = true;
                            break;
                        }
                    } // end loop.
                    // For new data, add it.
                    if(false == update){
                        temp.frame_id = can_id;
                        (void)memcpy(&temp.candata, &candata, sizeof(canfd_frame));
                        after_send.push_back(temp);
                    }
                }
            }
        }else{
            // no value to encode.
            // Save PropValue.
            if(!mPropStore->writeValue(getValuePool()->obtain(*itr), false, VehiclePropertyStore::EventMode::NEVER).ok()){
                mSetCanDataLock.unlock();
                return StatusCode::INVALID_ARG;
            }
        }
    }  // end loop.
    mSetCanDataLock.unlock();
    for (auto& frame : after_send) {
        ret = write_CanData(frame.candata);
        if (ret != StatusCode::OK) {
            ALOGE("[IPC] Failed to send batched CAN frame");
            return ret;
        }
    }
    return ret;
}

VehiclePropValuePool* OemVehicleHalCommon::getValuePool() const {
    return reinterpret_cast<OemVehicleHal*>(mOemVehicleHal)->getValuePool();
}

void OemVehicleHalCommon::doHalEvent(const VehiclePropValue& propValue) const {
    /* Because the AIDL version of VehiclePropertyStore->write
       triggers onValueChangeCallback callback, this function
       should not be called after the write operation. If you
       intend to trigger the callback manually, you should
       specify EventMode::NEVER when calling the writeValue
       method, and then trigger the callback via doHalEvent */
    ((OemVehicleHal*)mOemVehicleHal)->execDoHalEvent(propValue);
    return;
}

void OemVehicleHalCommon::doSetErrorEvent(const int32_t propId, const int32_t areaId,
                                          const StatusCode code) const {
    ((OemVehicleHal*)mOemVehicleHal)->execSetErrorEvent(propId, areaId, code);
}

OemVehicleHalCommon::FrameEventScope::FrameEventScope(const OemVehicleHalCommon& hal)
    : mHal(hal) {
    ((OemVehicleHal*)mHal.mOemVehicleHal)->beginFrameEvents();
}

OemVehicleHalCommon::FrameEventScope::~FrameEventScope() {
    ((OemVehicleHal*)mHal.mOemVehicleHal)->endFrameEvents();
}

bool OemVehicleHalCommon::isOwnedProperty(const int32_t propId)
{
    (void)propId;
    return false;
}

bool OemVehicleHalCommon::isManagedProperty(const int32_t propId)
{
    (void)propId;
    return false;
}

void OemVehicleHalCommon::registerGetPropertyManagingFunctionNameCallback(const GetPropertyManagingFunctionNameCallbackType callback)
{
    mGetPropertyManagingFunctionNameCallback = callback;
}

std::string OemVehicleHalCommon::getPropertyManagingFunctionName(const int32_t propId)
{
    std::string functionName = "";

    if (mGetPropertyManagingFunctionNameCallback == nullptr) {
        ALOGW("%s(%d) Callback is NOT registered.", __func__, __LINE__);
    } else {
        functionName = mGetPropertyManagingFunctionNameCallback(propId);
    }

    return functionName;
}

void OemVehicleHalCommon::setWriteFd(const int fd){
    mvHALDWriteFd = fd;
}

StatusCode OemVehicleHalCommon::write_CanData(const canfd_frame candata)
{
    StatusCode ret = StatusCode::OK;
    ssize_t len = 0;

    if(INVALID_FD == mvHALDWriteFd) {
        ALOGE("OemVehicleHalCommon::write_CanData invalid FD");
        ret = StatusCode::INTERNAL_ERROR;
    } else {
        const MuxGuard g(mWriteLock);
        len = write(mvHALDWriteFd, &candata, sizeof(candata));
        ALOGD("OemVehicleHalCommon::write_CanData write len=%zd", len);
        if (len != static_cast<ssize_t>(sizeof(candata))) {
            ALOGD("OemVehicleHalCommon::write_CanData write ERROR errno=%d", errno);
            if(BROKEN_PIPE == errno){
                //reconnected();
            }
            ret = StatusCode::INTERNAL_ERROR;
        }
    }
    return ret;
}

void OemVehicleHalCommon::canCallback(const int type, const struct canfd_frame candata)
{
    ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHalCommon::canCallback");
    for(auto oemVehicleHalCallback: mOemVehicleHalCallBacks) {
        for(const auto oemVehicleHalCanUser: mOemVehicleHalCanUser) {
            func(oemVehicleHalCallback, oemVehicleHalCanUser, type, candata);
        }
    }
}
void OemVehicleHalCommon::registerCallback(FUNC callback, void* const arg)
{
    mOemVehicleHalCallBacks.push_back(callback);
    mOemVehicleHalCanUser.push_back(arg);
    ((OemVehicleHal*)mOemVehicleHal)->setCanUser(((OemVehicleHalCommon*)arg));
}

void OemVehicleHalCommon::func(FUNC p_func, void* const arg, const int type, const struct canfd_frame candata)
{
    p_func(arg, type, candata);
}

/* DataParser */
StatusCode OemVehicleHalCommon::ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue,
                                                                      struct canfd_frame &candata)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->ConvertVehiclePropValueToCanFrame(propValue, candata);
    return ret;
}

bool OemVehicleHalCommon::isCanFrameID(const int32_t prop)
{
    bool ret = false;
    ret = ((OemVehicleHal*)mOemVehicleHal)->isCanFrameID(prop);
    return ret;
}

StatusCode OemVehicleHalCommon::getCanFrameID(const int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->getCanFrameID(prop, frame_id, frame_dlc);
    return ret;
}
StatusCode OemVehicleHalCommon::getSignalTarget(int32_t signal_id, int32_t &prop, int32_t &index)
{
    return ((OemVehicleHal*)mOemVehicleHal)->getSignalTarget(signal_id, prop, index);
}
StatusCode OemVehicleHalCommon::ConvertCanFrameToVehiclePropValue(const struct OemVehicleCanSignalData CanSignalData,
                                                                        const struct canfd_frame candata,
                                                                        struct OemVehicleDataParser::VehiclePropData &PropData)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->ConvertCanFrameToVehiclePropValue(CanSignalData, candata, PropData);
    return ret;
}

StatusCode OemVehicleHalCommon::setVehiclePropValue(const VehiclePropertyType data_type,
                                             const struct OemVehicleDataParser::VehiclePropData PropData,
                                             VehiclePropValue* const outValue)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->setVehiclePropValue(data_type, PropData, outValue);
    return ret;
}
StatusCode OemVehicleHalCommon::setCanframeData(const uint32_t frame_id, const struct canfd_frame candata)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->setCanframeData(frame_id, candata);
    return ret;
}

int OemVehicleHalCommon::getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata)
{
    int ret = DATA_NG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->getCanframeData(frame_id, data_dlc, candata);
    return ret;
}

StatusCode OemVehicleHalCommon::get_signal_data_config(const uint32_t frame_id, const int32_t prop, OemVehicleCanSignalData* const data_config)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->get_signal_data_config(frame_id, prop, data_config);
    return ret;
}

std::vector< OemVehicleCanSignalData> OemVehicleHalCommon::get_signal_data_map(const uint32_t frame_id, const uint8_t len)
{
    std::vector<OemVehicleCanSignalData> value;
    value = ((OemVehicleHal*)mOemVehicleHal)->get_signal_data_map(frame_id, len);
    return value;
}
bool OemVehicleHalCommon::isKeyCodeSignal(const int32_t prop)
{
    bool ret;
    ret = ((OemVehicleHal*)mOemVehicleHal)->isKeyCodeSignal(prop);
    return ret;
}

StatusCode OemVehicleHalCommon::getKeyMapInfo(const int32_t prop, const int value, struct OemVehicleKeyMapData &KeyMap)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    ret = ((OemVehicleHal*)mOemVehicleHal)->getKeyMapInfo(prop, value, KeyMap);
    return ret;
}
unordered_multimap<uint32_t, OemVehicleCanFrameData> OemVehicleHalCommon::getCanFrameConfig()
{
    return ((OemVehicleHal*)mOemVehicleHal)->getCanFrameConfig();
}

bool OemVehicleHalCommon::CheckAnalizeEnd(const OemVehicleCanSignalData SignalData, const uint8_t frame_dlc)
{
    bool ret;
    ret = ((OemVehicleHal*)mOemVehicleHal)->CheckAnalizeEnd(SignalData, frame_dlc);
    return ret;
}


}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor