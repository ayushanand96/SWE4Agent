/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */
#define LOG_TAG "OemVehicleHalHvac"
#include <algorithm>
#include <android/log.h>
#include <android-base/macros.h>
#include <log/log.h>
#include <VehiclePropertyStore.h>
#include "OemVehicleHalHvac.h"

//#include <cfg/cfglib.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac {

static constexpr int GCC_SUCCESS = 0;
static constexpr int GCC_FAILED = 1;
static constexpr int TEMP_SETTING_RANGE_TYPE_B = 2;

static bool isValueSameFloat(const float compValue, const float value);
static bool isSupportProp(const int32_t propId);
static StatusCode checkPropValue(const VehiclePropValue& value);
static StatusCode checkValueRange(const VehiclePropValue& value, const VehicleAreaConfig* const areaConfig);
static int getGccData(const unsigned short id, const unsigned short size, unsigned char * const data);

const VehicleAreaConfig* getAreaConfig(const VehiclePropValue& propValue,
                                       const VehiclePropConfig* const config) {
    const VehicleAreaConfig* areaConfig;
    if (isGlobalProp(propValue.prop)) {
        if (0U != config->areaConfigs.size()) {
            areaConfig = &(config->areaConfigs[0]);
        } else {
            areaConfig = nullptr;
        }
    } else {
        size_t i;
        for(i = 0U; i < config->areaConfigs.size(); i++){
            if (config->areaConfigs[i].areaId == propValue.areaId) {
                break;
            }
        }
        if (config->areaConfigs.size() > i) {
            areaConfig = &(config->areaConfigs[i]);
        } else {
            areaConfig = nullptr;
        }
    }
    return areaConfig;
}

static bool isValueSameFloat(const float compValue, const float value) {
    bool isValueSame = false;
    const float errorRange = 0.01F;
    const float compValueMax = compValue + errorRange;
    if (compValueMax > value) {
        const float compValueMin = compValue - errorRange;
        if (compValueMin < value) {
            isValueSame = true;
        }
    }
    return isValueSame;
}

static bool isSupportProp(const int32_t propId) {
    bool ret = false;
    switch (propId) {
        case toInt(Aosp_VehicleProperty::HVAC_POWER_ON):
        case toInt(Aosp_VehicleProperty::HVAC_DEFROSTER):
        case toInt(Aosp_VehicleProperty::HVAC_RECIRC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_AC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_MAX_AC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_AUTO_ON):
        case toInt(Aosp_VehicleProperty::HVAC_DUAL_ON):
        case toInt(Aosp_VehicleProperty::HVAC_FAN_SPEED):
        case toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION):
        case toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION_AVAILABLE):
        case toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION):
        case toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT):
        case toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE):
        case toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET):
        case toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_DISPLAY_UNITS):
            ret = true;
            break;
        default:
            ALOGI("Unsupported prop : %d", propId);
            break;
    }
    return ret;
}

static StatusCode checkPropValue(const VehiclePropValue& value) {
    StatusCode status = StatusCode::OK;
    const int32_t property = value.prop;
    const VehiclePropertyType type = getPropType(property);
    switch (type) {
        case VehiclePropertyType::BOOLEAN:
        case VehiclePropertyType::INT32:
            if (1U != value.value.int32Values.size()) {
                status = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::INT32_VEC:
            if (1U > value.value.int32Values.size()) {
                status = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::FLOAT:
            if (1U != value.value.floatValues.size()) {
                    status = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::FLOAT_VEC:
            if (1U > value.value.floatValues.size()) {
                status = StatusCode::INVALID_ARG;
            }
            break;
        default:
            ALOGW("Unknown property type: %d", type);
            status = StatusCode::INVALID_ARG;
            break;
    }
    return status;
}

static StatusCode checkValueRange(const VehiclePropValue& value,
                                  const VehicleAreaConfig* const areaConfig) {
    StatusCode status = StatusCode::OK;
    if (areaConfig != nullptr) {
        const int32_t property = value.prop;
        const VehiclePropertyType type = getPropType(property);
        switch (type) {
            case VehiclePropertyType::INT32:
                if ((0 == areaConfig->minInt32Value) && (0 == areaConfig->maxInt32Value)) {
                    break;
                }
                // We already checked this in checkPropValue.
                assert(value.value.int32Values.size() > 0);
                if ((value.value.int32Values[0] < areaConfig->minInt32Value) ||
                    (value.value.int32Values[0] > areaConfig->maxInt32Value)) {
                    status = StatusCode::INVALID_ARG;
                }
                break;
            case VehiclePropertyType::FLOAT:
                if ((isValueSameFloat(0.0F, areaConfig->minFloatValue)) &&
                    (isValueSameFloat(0.0F, areaConfig->maxFloatValue))) {
                    break;
                }
                // We already checked this in checkPropValue.
                assert(value.value.floatValues.size() > 0);
                // if ((value.value.floatValues[0] < areaConfig->minFloatValue) ||
                //     (value.value.floatValues[0] > areaConfig->maxFloatValue)) {
                //     status = StatusCode::INVALID_ARG;
                // }
                break;
            default:
                break;
        }
    }
    return status;
}

static int getGccData(const unsigned short id, const unsigned short size, unsigned char * const data) {
    //INFO_EXTERIOR_DIMENSIONS
    ALOGI("getGccData Get_GCC_data");
    int ret = GCC_FAILED;
/************************ iveksler: commented out for PSDK *
    ret = cfglib_read(id, size, data);
    if (ret == GCC_SUCCESS) {
        ALOGI("getGccData Get_GCC_data success");
    } else {
        ALOGE("getGccData Get_GCC_data NG = %d" , id);
    }
***********************************************************/        
    return ret;
}

static void printPropValueLog(const std::string& prefix, const VehiclePropValue& propValue) {
    for (size_t i = 0U; i < propValue.value.int32Values.size(); i++) {
        ALOGI("%s prop %d area %d int32Values[%zu] %d timestamp %lld", prefix.c_str(), propValue.prop,
                propValue.areaId, i, propValue.value.int32Values[i], static_cast<long long>(propValue.timestamp));
    }
    for (size_t i = 0U; i < propValue.value.floatValues.size(); i++) {
        ALOGI("%s prop %d area %d floatValues[%zu] %f timestamp %lld", prefix.c_str(), propValue.prop,
                propValue.areaId, i, propValue.value.floatValues[i], static_cast<long long>(propValue.timestamp));
    }
    if ( (0U == propValue.value.int32Values.size()) && (0U == propValue.value.floatValues.size()) ) {
        ALOGW("%s prop %d area %d timestamp %lld", prefix.c_str(),
                propValue.prop, propValue.areaId, static_cast<long long>(propValue.timestamp));
    }
}

/**
 * @fn OemVehicleHalHvac::OemVehicleHalHvac(VehiclePropertyStore* propStore, VehicleHal* VehicleHal)
 * @brief  Constructs for OemVehicleHalHvac.
 * @param  propStore[in] : Pointer to the VehiclePropertyStore.
 * @param  VehicleHal[in] : Pointer to the VehicleHal.
 */
OemVehicleHalHvac::OemVehicleHalHvac(VehiclePropertyStore* const propStore,
                                     IVehicleHardware* const VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal),
      mPropStore(propStore),
      mClientState(VehicleExtHvacClientState::INACTIVE),
      mGrayOutMap{},
      mIsSteeringEquipped(false),
      mIsHeaterEquipped(false),
      mIsSeatVentEquipped(false),
      mTempSettingRange(1)  /* 1 means TEMP_SETTING_RANGE_TYPE_A */
{
    ALOGI("OemVehicleHalHvac:Start");
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_RECIRC_ON)),
            static_cast<int32_t>(VehicleExtHvacZoneId::ALL))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_DUAL_ON)),
            static_cast<int32_t>(VehicleExtHvacZoneId::ALL))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_AC_ON)),
            static_cast<int32_t>(VehicleExtHvacZoneId::ALL))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_FAN_SPEED)),
            static_cast<int32_t>(VehicleExtHvacZoneId::ALL))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE)),
            static_cast<int32_t>(VehicleExtHvacZoneId::LEFT))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE)),
            static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION)),
            static_cast<int32_t>(VehicleExtHvacZoneId::LEFT))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION)),
            static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT)),
            0)] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET)),
            static_cast<int32_t>(VehicleExtHvacZoneId::LEFT))] = false;
    mGrayOutMap[std::make_pair(static_cast<int32_t>(toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET)),
            static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT))] = false;
    setMemberVarBasedOnGCC();
    ALOGI("OemVehicleHalHvac:End");
}

/**
 * @fn OemVehicleHalHvac::~OemVehicleHalHvac()
 * @brief  Destructs for OemVehicleHalHvac.
 */
OemVehicleHalHvac::~OemVehicleHalHvac()
{
    ALOGI("~OemVehicleHalHvac");
    return;
}

void OemVehicleHalHvac::onCreate()
{
    ALOGI("onCreate:Start");
    initStaticConfig();
    for(auto& it : kVehiclePropertiesHvac){
        if (isUnequipped(it.config.prop) || isRegisteredElsewhere(it.config.prop)) {
            continue;
        }
        setVehiclePropConfig(it);
    }
    if (TEMP_SETTING_RANGE_TYPE_B == mTempSettingRange) {
        for(auto& it : kVehiclePropertiesHvacTypeB){
            if (!isRegisteredElsewhere(it.config.prop)) {
                setVehiclePropConfig(it);
            }
        }
    } else {
        for(auto& it : kVehiclePropertiesHvacTypeA){
            if (!isRegisteredElsewhere(it.config.prop)) {
                setVehiclePropConfig(it);
            }
        }
    }
    ALOGI("onCreate:End");
}

void OemVehicleHalHvac::initStaticConfig()
{
    ALOGI("initStaticConfig:Start");
    for(auto& it : kVehiclePropertiesHvac){
        const auto& cfg = it.config;
        if (isUnequipped(cfg.prop)) {
            continue;
        }
        registerUnlessRegistered(cfg);
    }
    if (TEMP_SETTING_RANGE_TYPE_B == mTempSettingRange) {
        initStaticConfigTypeB();
    } else {
        initStaticConfigTypeA();
    }
    ALOGI("initStaticConfig:End");
}

bool OemVehicleHalHvac::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    bool ret = false;
    if (StatusCode::OK == checkParam(propValue)) {
        const auto result = mPropStore->writeValue(
            getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER);
        if (result.ok()) {
            printPropValueLog("Set from HVAC service", propValue);
            doHalEvent(propValue);
            ret = true;
        } else {
            ALOGE("setPropertyFromVehicle return false .prop %d", propValue.prop);
        }
    } else {
        ALOGE("setPropertyFromVehicle return false check parameter error .prop %d", propValue.prop);
    }
    return ret;
}

VehiclePropValuePtr OemVehicleHalHvac::get(const VehiclePropValue& requestedPropValue, StatusCode* const outStatus)
{
    ALOGI("Get prop %d area %d", requestedPropValue.prop, requestedPropValue.areaId);
    VehiclePropValuePtr v = nullptr;

    if (isSupportProp(requestedPropValue.prop)) {
        auto internalPropValue = mPropStore->readValue(requestedPropValue);
        if (internalPropValue.ok()) {
            v = std::move(internalPropValue.value());
        }
        if (v != nullptr) {
            *outStatus = StatusCode::OK;
            printPropValueLog("Get", *v);
        } else {
            *outStatus = StatusCode::INVALID_ARG;
            ALOGW("Get error INVALID_ARG");
        }
    } else {
        ALOGI("Not supported prop %d", requestedPropValue.prop);
        *outStatus = StatusCode::NOT_AVAILABLE;
    }

    return v;

}

StatusCode OemVehicleHalHvac::set(const VehiclePropValue& propValue)
{
    StatusCode ret = StatusCode::NOT_AVAILABLE;
    if (isSupportProp(propValue.prop)) {
        if (VehicleExtHvacClientState::ACTIVE == mClientState) {
            const std::pair grayOutMapKey = std::make_pair(propValue.prop, propValue.areaId);
            if (mGrayOutMap[grayOutMapKey]) {
                ALOGI("prop %d area %d is gray-out", propValue.prop, propValue.areaId);
            } else {
                if ((toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE) == propValue.prop) &&
                           (!mIsHeaterEquipped)) {
                    ALOGW("seat heater not included");
                } else if ((toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION) == propValue.prop) &&
                           (!mIsSeatVentEquipped)) {
                    ALOGW("seat ventilation not included");
                } else if ((toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT) == propValue.prop) &&
                           (!mIsSteeringEquipped)) {
                    ALOGW("steering wheel heater not included");
                } else {
                    ret = checkParam(propValue);
                    if (StatusCode::OK == ret) {
                        printPropValueLog("Set", propValue);
                        std::vector <VehiclePropValue> propValues;
                        propValues.push_back(propValue);
                        doExtHalEvent(propValues);
                    } else {
                        ALOGE("Set return false check parameter error .prop %d", propValue.prop);
                    }
                }
            }
        } else {
            ALOGI("HVAC service is nonactive state %d", mClientState);
        }
    } else{
        ALOGI("Not supported prop %d", propValue.prop);
    }
    return ret;
}

bool OemVehicleHalHvac::isOwnedProperty(const int32_t propId)
{
    bool ret = false;
    // The HVAC properties with 26M signals belong to HondaHvacModule
    // (HondaHvacAosp.cpp); these are the rest of kVehiclePropertiesHvac.
    switch (propId){
        case toInt(Aosp_VehicleProperty::HVAC_MAX_AC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION_AVAILABLE):
        case toInt(Aosp_VehicleProperty::HVAC_ACTUAL_FAN_SPEED_RPM):
        case toInt(Aosp_VehicleProperty::HVAC_AUTO_RECIRC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_MAX_DEFROST_ON):
        case toInt(Aosp_VehicleProperty::HVAC_SIDE_MIRROR_HEAT):
        case toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_VALUE_SUGGESTION):
            ret = true;
            break;
        default:
            ret = false;
            break;
    }
    return ret;
}

bool OemVehicleHalHvac::isManagedProperty(const int32_t propId) {
    bool ret = false;
    switch (propId){
        case toInt(Aosp_VehicleProperty::HVAC_MAX_AC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION_AVAILABLE):
        case toInt(Aosp_VehicleProperty::HVAC_ACTUAL_FAN_SPEED_RPM):
        case toInt(Aosp_VehicleProperty::HVAC_AUTO_RECIRC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_MAX_DEFROST_ON):
        case toInt(Aosp_VehicleProperty::HVAC_SIDE_MIRROR_HEAT):
        case toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_VALUE_SUGGESTION):
            ret = true;
            break;
        default:
            break;
    }
    return ret;
}

void OemVehicleHalHvac::setValues(const std::vector<VehicleExtHvacPropValue> values)
{
    for(auto itr = values.begin(); itr != values.end(); itr++){
        if(true == isOwnedProperty(itr->propId)){
            VehiclePropValue vehiclePropValue;
            vehiclePropValue.timestamp = elapsedRealtimeNano();
            vehiclePropValue.areaId = itr->areaId;
            vehiclePropValue.prop = itr->propId;
            vehiclePropValue.status = VehiclePropertyStatus::AVAILABLE;
            switch (vehiclePropValue.prop){
                case toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET):
                    vehiclePropValue.value.floatValues.resize(1U);
                    vehiclePropValue.value.floatValues[0] = setGrayOut(itr->propId, itr->areaId, itr->floatValue);
                    if (!isValueSameFloat(VALUE_INVALID_FLOAT, vehiclePropValue.value.floatValues[0])) {
                        (void)setPropertyFromVehicle(vehiclePropValue);
                    }
                    break;
                default:
                    vehiclePropValue.value.int32Values.resize(1U);
                    vehiclePropValue.value.int32Values[0] = setGrayOut(itr->propId, itr->areaId, itr->intValue);
                    if (VALUE_INVALID != vehiclePropValue.value.int32Values[0]) {
                        (void)setPropertyFromVehicle(vehiclePropValue);
                    }
                    break;
            }
        } else {
            ALOGW("Unsupported property: %d", itr->propId);
        }
    }
}

void OemVehicleHalHvac::setClientState(const VehicleExtHvacClientState state)
{
    switch (state){
        case VehicleExtHvacClientState::INACTIVE:
        case VehicleExtHvacClientState::ACTIVE:
            ALOGD("Set client state %d -> %d", mClientState, state);
            mClientState = state;
            break;
        default:
            ALOGW("Unsupported client state: %d", state);
            break;
    }
}

int32_t OemVehicleHalHvac::setGrayOut(const int32_t propId, const int32_t areaId, const int32_t value)
{
    const int32_t valueGrayOut = -1;
    int32_t retValue = value;
    if (valueGrayOut == value) {
        switch (propId) {
            case toInt(Aosp_VehicleProperty::HVAC_DUAL_ON):
            {
                retValue = VALUE_INVALID;
                ALOGI("prop %d area %d gray-out", propId, areaId);
                const std::pair grayOutMapKey = std::make_pair(propId, areaId);
                mGrayOutMap[grayOutMapKey] = true;
                break;
            }
            case toInt(Aosp_VehicleProperty::HVAC_AC_ON):
            case toInt(Aosp_VehicleProperty::HVAC_FAN_SPEED):
            case toInt(Aosp_VehicleProperty::HVAC_RECIRC_ON):
            case toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE):
            case toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION):
            case toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT):
            {
                retValue = 0;
                ALOGI("prop %d area %d gray-out", propId, areaId);
                const std::pair grayOutMapKey = std::make_pair(propId, areaId);
                mGrayOutMap[grayOutMapKey] = true;
                break;
            }
            default:
                ALOGI("Unsupported gray-out prop %d", propId);
                retValue = VALUE_INVALID;
                break;
        }
    } else {
        switch (propId) {
            case toInt(Aosp_VehicleProperty::HVAC_RECIRC_ON):
            case toInt(Aosp_VehicleProperty::HVAC_DUAL_ON):
            case toInt(Aosp_VehicleProperty::HVAC_AC_ON):
            case toInt(Aosp_VehicleProperty::HVAC_FAN_SPEED):
            case toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE):
            case toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION):
            case toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT):
            {
                const std::pair grayOutMapKey = std::make_pair(propId, areaId);
                if (mGrayOutMap[grayOutMapKey]) {
                    ALOGI("prop %d area %d release gray-out", propId, areaId);
                    mGrayOutMap[grayOutMapKey] = false;
                }
                break;
            }
            default:
                break;
        }
    }
    return retValue;
}

float OemVehicleHalHvac::setGrayOut(const int32_t propId, const int32_t areaId, const float value)
{
    const float valueGrayOut = -1.0F;
    float retValue = value;
    if (isValueSameFloat(valueGrayOut, value)) {
        if (toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET) == propId) {
            retValue = VALUE_INVALID_FLOAT;
            ALOGI("prop %d area %d gray-out", propId, areaId);
            const std::pair grayOutMapKey = std::make_pair(propId, areaId);
            mGrayOutMap[grayOutMapKey] = true;
        }
    } else {
        if (toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET) == propId) {
            const std::pair grayOutMapKey = std::make_pair(propId, areaId);
            if (mGrayOutMap[grayOutMapKey]) {
                ALOGI("prop %d area %d release gray-out", propId, areaId);
                mGrayOutMap[grayOutMapKey] = false;
            }
        }
    }
    return retValue;
}

StatusCode OemVehicleHalHvac::checkParam(const VehiclePropValue& propValue) {
    StatusCode status = StatusCode::INVALID_ARG;
    const int32_t property = propValue.prop;
    const auto config = mPropStore->getConfig(property);
    if (config.ok()) {
        const VehicleAreaConfig *const areaConfig = getAreaConfig(propValue, config.value());
        if ((nullptr != areaConfig) || (isGlobalProp(property))) {
            status = checkPropValue(propValue);
            if (StatusCode::OK == status) {
                status = checkValueRange(propValue, areaConfig);
                if (StatusCode::OK != status) {
                    ALOGW("property value out of range: %s", propValue.toString().c_str());
                }
            } else {
                ALOGW("invalid property value: %s", propValue.toString().c_str());
            }
        } else {
            ALOGW("invalid area ID: 0x%x for prop 0x%x, not listed in config", propValue.areaId,
                  property);
        }
    } else {
        ALOGW("no config for prop 0x%x", property);
    }
    return status;
}

/*****************iveksler: could not find this definition anywhere
 *  TODO: need to figure out what it really is
  */
#define CFG_PHY_SIZE_ONE 1 

/***************** iveksler: this is in some Java stub. Probably generated from some config tool that processes VMM
 *  TODO: need to understand where it comes from
 */
#define VP_TEMPERATURE_SETTING_RANGE (4317)
#define VP_STG_WHEEL_WARMER (4315)
#define VP_F_SEAT_WARMER (4313)
#define VP_F_SEAT_VENTILATION (4314)


void OemVehicleHalHvac::setMemberVarBasedOnGCC() {
    int ret = GCC_FAILED;
    unsigned char valueCharUnsigned[(static_cast<size_t>(CFG_PHY_SIZE_ONE) + static_cast<size_t>(1))] = "";
    (void) memset(valueCharUnsigned, 0x00, sizeof(valueCharUnsigned));
    const unsigned short size =
        static_cast<unsigned short>(sizeof(valueCharUnsigned) - static_cast<size_t>(1));
    ret = getGccData(static_cast<unsigned short>(VP_TEMPERATURE_SETTING_RANGE),
            size, reinterpret_cast<unsigned char *>(valueCharUnsigned));
    if (GCC_SUCCESS == ret) {
        char valueChar[sizeof(valueCharUnsigned)];
        (void)std::transform(
            std::begin(valueCharUnsigned),
            std::end(valueCharUnsigned),
            valueChar,
            [](const unsigned char uc){
                return static_cast<char>(uc);
            }
        );
        const std::string strValue(valueChar);
        ALOGI("temperature setting range %s", strValue.c_str());
        if ("TYPE_B" == strValue) {
            mTempSettingRange = TEMP_SETTING_RANGE_TYPE_B;
        }
    }
    (void) memset(valueCharUnsigned, 0x00, sizeof(valueCharUnsigned));
    ret = getGccData(static_cast<unsigned short>(VP_STG_WHEEL_WARMER),
            size, reinterpret_cast<unsigned char *>(valueCharUnsigned));
    if (GCC_SUCCESS == ret) {
        char valueChar[sizeof(valueCharUnsigned)];
        (void)std::transform(
            std::begin(valueCharUnsigned),
            std::end(valueCharUnsigned),
            valueChar,
            [](const unsigned char uc){
                return static_cast<char>(uc);
            }
        );
        const std::string strValue(valueChar);
        ALOGI("steering wheel warmer %s", strValue.c_str());
        if ("Equipped" == strValue) {
            mIsSteeringEquipped = true;
        }
    }
    (void) memset(valueCharUnsigned, 0x00, sizeof(valueCharUnsigned));
    ret = getGccData(static_cast<unsigned short>(VP_F_SEAT_WARMER),
            size, reinterpret_cast<unsigned char *>(valueCharUnsigned));
    if (GCC_SUCCESS == ret) {
        char valueChar[sizeof(valueCharUnsigned)];
        (void)std::transform(
            std::begin(valueCharUnsigned),
            std::end(valueCharUnsigned),
            valueChar,
            [](const unsigned char uc){
                return static_cast<char>(uc);
            }
        );
        const std::string strValue(valueChar);
        ALOGI("front seat warmer %s", strValue.c_str());
        if ("D_P" == strValue) {
            mIsHeaterEquipped = true;
        }
    }
    (void) memset(valueCharUnsigned, 0x00, sizeof(valueCharUnsigned));
    ret = getGccData(static_cast<unsigned short>(VP_F_SEAT_VENTILATION),
            size, reinterpret_cast<unsigned char *>(valueCharUnsigned));
    if (GCC_SUCCESS == ret) {
        char valueChar[sizeof(valueCharUnsigned)];
        (void)std::transform(
            std::begin(valueCharUnsigned),
            std::end(valueCharUnsigned),
            valueChar,
            [](const unsigned char uc){
                return static_cast<char>(uc);
            }
        );
        const std::string strValue(valueChar);
        ALOGI("front seat ventilation %s", strValue.c_str());
        if ("Equipped" == strValue) {
            mIsSeatVentEquipped = true;
        }
    }
}

void OemVehicleHalHvac::setVehiclePropConfig(const ConfigDeclaration& it) {
    VehiclePropConfig cfg = it.config;
    size_t numAreas = cfg.areaConfigs.size();

    // A global property will have supportedAreas = 0
    if(isGlobalProp(cfg.prop)) {
        numAreas = 1U;
    }
    for (size_t i = 0U; i < numAreas; i++) {
        int32_t curArea;
        if (isGlobalProp(cfg.prop)) {
            curArea = 0;
        } else {
            curArea = cfg.areaConfigs[i].areaId;
        }
        // Create a separate instance for each individual zone
        VehiclePropValue prop{};
        prop.prop = cfg.prop;
        prop.areaId = curArea;
        if (0U < it.initialAreaValues.size()) {
            const auto valueForAreaIt = it.initialAreaValues.find(curArea);
            if (valueForAreaIt != it.initialAreaValues.end()) {
                prop.value = valueForAreaIt->second;
            } else {
                ALOGW("setVehiclePropConfig failed to get default value for prop 0x%x area 0x%x",
                cfg.prop, curArea);
            }
        } else {
            if (it.initialValue == RawPropValues{}) {
                // Skip empty initial values.
                continue;
            }
            prop.value = it.initialValue;
        }
        // if initial value is already set, skip.
        if(mPropStore->readValue(prop).ok()){
            ALOGW("setVehiclePropConfig failed to set initial value (already set) for prop 0x%x area 0x%x",
                cfg.prop, curArea);
            continue;
        }
        printPropValueLog("setVehiclePropConfig", prop);
        const auto result = mPropStore->writeValue(
            getValuePool()->obtain(prop), false, VehiclePropertyStore::EventMode::NEVER);
        if (!result.ok()) {
            ALOGE("setVehiclePropConfig:error prop =%d, error: %s, status: %d", prop.prop,
                    getErrorMsg(result).c_str(), getIntErrorCode(result));
        }
    }
}

void OemVehicleHalHvac::initStaticConfigTypeA() {
    for(auto& it : kVehiclePropertiesHvacTypeA){
        registerUnlessRegistered(it.config);
    }
}

void OemVehicleHalHvac::initStaticConfigTypeB() {
    for(auto& it : kVehiclePropertiesHvacTypeB){
        registerUnlessRegistered(it.config);
    }
}

// A property this component does not own, or one the HVAC platform (created
// first) already registered, keeps the other component's config and initial
// value: registering it here would replace both.
void OemVehicleHalHvac::registerUnlessRegistered(const VehiclePropConfig& cfg) {
    if (!isOwnedProperty(cfg.prop) || mPropStore->getConfig(cfg.prop).ok()) {
        ALOGI("initStaticConfig: prop 0x%x registered by another component, skipped", cfg.prop);
        mRegisteredElsewhere.insert(cfg.prop);
        return;
    }
    const VehiclePropertyStore::TokenFunction tokenFunction = nullptr;
    mPropStore->registerProperty(cfg, tokenFunction);
}

bool OemVehicleHalHvac::isRegisteredElsewhere(const int32_t propId) const {
    return mRegisteredElsewhere.count(propId) != 0U;
}

bool OemVehicleHalHvac::isUnequipped(const int32_t propId) const {
    bool isUnequipped = false;
    switch (propId) {
        case toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE):
            if (false == mIsHeaterEquipped) {
                isUnequipped = true;
            }
            break;
        case toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION):
            if (false == mIsSeatVentEquipped) {
                isUnequipped = true;
            }
            break;
        case toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT):
            if (false == mIsSteeringEquipped) {
                isUnequipped = true;
            }
            break;
        default:
            break;
    }
    return isUnequipped;
}
}  // namespace hvac
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor