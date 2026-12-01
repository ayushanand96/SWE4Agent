/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "OemVehicleHalBase"
#include <android/log.h>
#include <android-base/macros.h>
#include <android-base/properties.h>
#include <android-base/strings.h>
#include <log/log.h>
#include "OemVehicleHalBase.h"

#include <dirent.h>
#include <string_view>


namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace base {

// The directory for default property configuration file.
// For config file format, see hardware/interfaces/automotive/vehicle/aidl/impl/default_config/config/README.md.
constexpr char DEFAULT_CONFIG_DIR[] = "/vendor/etc/automotive/vhalconfig";
// The directory for property configuration file that overrides the default configuration file.
// For config file format, see hardware/interfaces/automotive/vehicle/aidl/impl/default_config/config/README.md.
constexpr char OVERRIDE_CONFIG_DIR[] = "/vendor/etc/automotive/vhaloverride";
// If OVERRIDE_PROPERTY is set, we will use the configuration files from OVERRIDE_CONFIG_DIR to
// overwrite the default configs.
constexpr char OVERRIDE_PROPERTY[] = "persist.vendor.vhal_init_value_override";
// If SKIP_DEFAULT_PROPERTY is set, we will skip loading the default configs from the default configuration file.
constexpr char SKIP_DEFAULT_PROPERTY[] = "persist.vendor.vhal_init_value_skip_default";

    const int32_t HVAC_POWER_PROPERTIES[] = {
        toInt(VehicleProperty1::HVAC_FAN_SPEED),
        toInt(VehicleProperty1::HVAC_FAN_DIRECTION),
    };

/**
 * @fn OemVehicleHalBase::OemVehicleHalBase(VehiclePropertyStore* propStore, VehicleHal* VehicleHal)
 * @brief  Constructs for OemVehicleHalBase.
 * @param  propStore[in] : Pointer to the VehiclePropertyStore.
 * @param  VehicleHal[in] : Pointer to the VehicleHal.
 */
OemVehicleHalBase::OemVehicleHalBase(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal),
      mPropStore(propStore),
      mHvacPowerProps(std::begin(HVAC_POWER_PROPERTIES), std::end(HVAC_POWER_PROPERTIES)),
      mDefaultConfigDir(DEFAULT_CONFIG_DIR),
      mOverrideConfigDir(OVERRIDE_CONFIG_DIR),
      mForceOverride(false)
{
    return;
}

/**
 * @fn OemVehicleHalBase::~OemVehicleHalBase()
 * @brief  Destructs for OemVehicleHalBase.
 */
OemVehicleHalBase::~OemVehicleHalBase()
{
    return;
}

static std::unique_ptr<Obd2SensorStore> fillDefaultObd2Frame(const std::shared_ptr<VehiclePropValuePool> valuePool,
                                                             const size_t numVendorIntegerSensors,
                                                             const size_t numVendorFloatSensors)
{
    std::unique_ptr<Obd2SensorStore> sensorStore(
    new Obd2SensorStore(valuePool, numVendorIntegerSensors, numVendorFloatSensors));

    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::FUEL_SYSTEM_STATUS,
                                  toInt(Obd2FuelSystemStatus::CLOSED_LOOP));
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::MALFUNCTION_INDICATOR_LIGHT_ON, 0);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::IGNITION_MONITORS_SUPPORTED,
                                  toInt(Obd2IgnitionMonitorKind::SPARK));
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::IGNITION_SPECIFIC_MONITORS,
                                  static_cast<int32_t>(
                                    static_cast<uint32_t>(toInt(Obd2CommonIgnitionMonitors::COMPONENTS_AVAILABLE)) |
                                    static_cast<uint32_t>(toInt(Obd2CommonIgnitionMonitors::MISFIRE_AVAILABLE)) |
                                    static_cast<uint32_t>(toInt(Obd2SparkIgnitionMonitors::AC_REFRIGERANT_AVAILABLE)) |
                                    static_cast<uint32_t>(toInt(Obd2SparkIgnitionMonitors::EVAPORATIVE_SYSTEM_AVAILABLE))
                                  ));
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::INTAKE_AIR_TEMPERATURE, 35);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::COMMANDED_SECONDARY_AIR_STATUS,
                                  toInt(Obd2SecondaryAirStatus::FROM_OUTSIDE_OR_OFF));
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::NUM_OXYGEN_SENSORS_PRESENT, 1);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::RUNTIME_SINCE_ENGINE_START, 500);
    sensorStore->setIntegerSensor(
        DiagnosticIntegerSensorIndex::DISTANCE_TRAVELED_WITH_MALFUNCTION_INDICATOR_LIGHT_ON, 0);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::WARMUPS_SINCE_CODES_CLEARED, 51);
    sensorStore->setIntegerSensor(
        DiagnosticIntegerSensorIndex::DISTANCE_TRAVELED_SINCE_CODES_CLEARED, 365);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::ABSOLUTE_BAROMETRIC_PRESSURE, 30);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::CONTROL_MODULE_VOLTAGE, 12);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::AMBIENT_AIR_TEMPERATURE, 18);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::MAX_FUEL_AIR_EQUIVALENCE_RATIO, 1);
    sensorStore->setIntegerSensor(DiagnosticIntegerSensorIndex::FUEL_TYPE,
                                  toInt(Obd2FuelType::GASOLINE));
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::CALCULATED_ENGINE_LOAD, 0.153F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::SHORT_TERM_FUEL_TRIM_BANK1, -0.16F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::LONG_TERM_FUEL_TRIM_BANK1, -0.16F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::SHORT_TERM_FUEL_TRIM_BANK2, -0.16F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::LONG_TERM_FUEL_TRIM_BANK2, -0.16F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::INTAKE_MANIFOLD_ABSOLUTE_PRESSURE, 7.5F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::ENGINE_RPM, 1250.F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::VEHICLE_SPEED, 40.F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::TIMING_ADVANCE, 2.5F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::THROTTLE_POSITION, 19.75F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::OXYGEN_SENSOR1_VOLTAGE, 0.265F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::FUEL_TANK_LEVEL_INPUT, 0.824F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::EVAPORATION_SYSTEM_VAPOR_PRESSURE,
                                -0.373F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::CATALYST_TEMPERATURE_BANK1_SENSOR1,
                                190.F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::RELATIVE_THROTTLE_POSITION, 3.F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::ABSOLUTE_THROTTLE_POSITION_B, 0.306F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::ACCELERATOR_PEDAL_POSITION_D, 0.188F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::ACCELERATOR_PEDAL_POSITION_E, 0.094F);
    sensorStore->setFloatSensor(DiagnosticFloatSensorIndex::COMMANDED_THROTTLE_ACTUATOR, 0.024F);

    return sensorStore;
}

bool OemVehicleHalBase::loadPropConfigsFromDir(
    const std::string& dirPath,
    std::unordered_map<int32_t, ConfigDeclaration>* configsByPropId) {
    bool ret = false;
    ALOGI("loading properties from %s", dirPath.c_str());
    auto dir = opendir(dirPath.c_str());
    if (dir == nullptr) {
        ALOGE("Failed to open config directory: %s", dirPath.c_str());
        return ret;
    }

    while (auto f = readdir(dir)) {
        std::string_view name(f->d_name);
        if (name.size() < 5) continue;
        if (!android::base::EndsWithIgnoreCase(name, ".json")) continue;

        std::string filePath = dirPath + "/" + std::string(f->d_name);
        ALOGI("loading properties from %s", filePath.c_str());
        auto result = mLoader.loadPropConfig(filePath);
        if (!result.ok()) {
            ALOGE("failed to load config file: %s, error: %s", filePath.c_str(),
                result.error().message().c_str());
            continue;
        }
        for (auto& [propId, configDeclaration] : result.value()) {
            (*configsByPropId)[propId] = std::move(configDeclaration);
        }
        ret = true;
    }
    closedir(dir);
    return ret;
}

bool OemVehicleHalBase::UseOverrideConfigDir() {
    return mForceOverride ||
        android::base::GetBoolProperty(OVERRIDE_PROPERTY, /*default_value=*/false);
}

bool OemVehicleHalBase::SkipDefaultConfigDir() {
    return android::base::GetBoolProperty(SKIP_DEFAULT_PROPERTY, /*default_value=*/false);
}

std::unordered_map<int32_t, ConfigDeclaration> OemVehicleHalBase::loadConfigDeclarations() {
    std::unordered_map<int32_t, ConfigDeclaration> configsByPropId;

    if (SkipDefaultConfigDir()) {
        ALOGW("Loading default property config from %s skipped", mDefaultConfigDir.c_str());
    }
    else {
        bool defaultConfigLoaded = loadPropConfigsFromDir(mDefaultConfigDir, &configsByPropId);
        if (!defaultConfigLoaded) {
            // This cannot work without a valid default config.
            ALOGE("Failed to load default config, exiting");
            exit(1);
        }
    }
    if (UseOverrideConfigDir()) {
        ALOGI("Loading overriden default property config from %s", mOverrideConfigDir.c_str());
        loadPropConfigsFromDir(mOverrideConfigDir, &configsByPropId);
    }
    return configsByPropId;
}

void OemVehicleHalBase::initObd2LiveFrame(const VehiclePropConfig& propConfig)
{
    const auto sensorStore = fillDefaultObd2Frame(mPropStore->getValuePool(),
                                            static_cast<size_t>(propConfig.configArray[0]),
                                            static_cast<size_t>(propConfig.configArray[1]));
    auto liveObd2Frame = sensorStore->getSensorProperty("");
    liveObd2Frame->prop = static_cast<int32_t>(VehicleProperty1::OBD2_LIVE_FRAME);

    if(!mPropStore->writeValue(std::move(liveObd2Frame), false, VehiclePropertyStore::EventMode::NEVER).ok()){
    	if (debug) {
            ALOGE("[ERR] writeValue");
        }
        return;
    }
}

void OemVehicleHalBase::initObd2FreezeFrame(const VehiclePropConfig& propConfig)
{
    const auto sensorStore = fillDefaultObd2Frame(mPropStore->getValuePool(),
                                            static_cast<size_t>(propConfig.configArray[0]),
                                            static_cast<size_t>(propConfig.configArray[1]));

    static std::vector<std::string> sampleDtcs = { "P0070", "P0102" "P0123" };
    for(auto&& dtc : sampleDtcs){
        auto freezeFrame = sensorStore->getSensorProperty(dtc);
        if(!mPropStore->writeValue(std::move(freezeFrame), false, VehiclePropertyStore::EventMode::NEVER).ok()){
        	if (debug) {
                ALOGE("[ERR] writeValue");
            }
            return;
        }
    }
}

StatusCode OemVehicleHalBase::fillObd2FreezeFrame(
        const VehiclePropValue& requestedPropValue,
        VehiclePropValue* const outValue){
    if(requestedPropValue.value.int64Values.size() != 1U){
        ALOGE("asked for OBD2_FREEZE_FRAME without valid timestamp");
        return StatusCode::INVALID_ARG;
    }
    const auto timestamp = requestedPropValue.value.int64Values[0];
    const auto freezeFrame = mPropStore->readValue(static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME), 0, timestamp);
    if(!freezeFrame.ok()){
        ALOGE("asked for OBD2_FREEZE_FRAME at invalid timestamp");
        return StatusCode::INVALID_ARG;
    }
    outValue->prop = static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME);
    outValue->value.int32Values = freezeFrame.value()->value.int32Values;
    outValue->value.floatValues = freezeFrame.value()->value.floatValues;
    outValue->value.byteValues = freezeFrame.value()->value.byteValues;
    outValue->value.stringValue = freezeFrame.value()->value.stringValue;
    outValue->timestamp = freezeFrame.value()->timestamp;
    return StatusCode::OK;
}

StatusCode OemVehicleHalBase::clearObd2FreezeFrames(const VehiclePropValue& propValue)
{
    if(propValue.value.int64Values.size() == 0U){
        mPropStore->removeValuesForProperty(static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME));
        return StatusCode::OK;
    }
    for(const int64_t timestamp: propValue.value.int64Values){
        const auto freezeFrame = mPropStore->readValue(static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME), 0, timestamp);
        if(!freezeFrame.ok()){
            ALOGE("asked for OBD2_FREEZE_FRAME at invalid timestamp");
            return StatusCode::INVALID_ARG;
        }
        mPropStore->removeValue(*freezeFrame.value());
    }
    return StatusCode::OK;
}

StatusCode OemVehicleHalBase::fillObd2DtcInfo(VehiclePropValue* const outValue)
{
    std::vector<int64_t> timestamps;
    auto temp_property = mPropStore->readValuesForProperty(static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME));
    for(const auto& freezeFrame: temp_property.value()){
        timestamps.push_back(freezeFrame->timestamp);
    }
    outValue->value.int64Values = timestamps;
    return StatusCode::OK;
}

static bool isDiagnosticProperty(const VehiclePropConfig propConfig)
{
    bool ret = false;
    switch (propConfig.prop){
        case static_cast<int32_t>(VehicleProperty1::OBD2_LIVE_FRAME):
        case static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME):
        case static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME_CLEAR):
        case static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME_INFO):
            ret = true;
            break;
        default:
            ret = false;   //do nothing
            break;
    }
    return ret;
}

void OemVehicleHalBase::onCreate()
{
    initStaticConfig();
    for (auto& [_, configDeclaration] : loadConfigDeclarations()) {
        VehiclePropConfig cfg = configDeclaration.config;
        size_t numAreas = cfg.areaConfigs.size();

        if(isDiagnosticProperty(cfg)){
            // do not write an initial empty value for the diagnostic properties
            // as we will initialize those separately.
            continue;
        }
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
            VehiclePropValue prop = {
                .prop = cfg.prop,
                .areaId = curArea,
            };

            if (configDeclaration.initialAreaValues.size() > 0U) {
                const auto valueForAreaIt = configDeclaration.initialAreaValues.find(curArea);
                if (valueForAreaIt != configDeclaration.initialAreaValues.end()) {
                    prop.value = valueForAreaIt->second;
                } else {
                    if (debug) {
                        ALOGW("%s failed to get default value for prop 0x%x area 0x%x",
                                __func__, cfg.prop, curArea);
                    }
                }
            } else {
                if (configDeclaration.initialValue == RawPropValues{}) {
                    // Skip empty initial values.
                    continue;
                }
                prop.value = configDeclaration.initialValue;
            }

            // if the property is managed by other function, skip.
            const std::string functionName = getPropertyManagingFunctionName(cfg.prop);
            if ((!functionName.empty()) && (functionName != this->getName())) {
                if (debug) {
                    ALOGI("%s skip to set initial value managed by %s function. prop 0x%x(%d)",
                            __func__, functionName.c_str(), cfg.prop, cfg.prop);
                }
                continue;
            }

            // if initial value is already set, skip.
            if(mPropStore->readValue(prop).ok()) {
                if (debug) {
                    ALOGW("%s failed to set initial value (already set) for prop 0x%x area 0x%x",
                            __func__, cfg.prop, curArea);
                }
                continue;
            }

            const auto result = mPropStore->writeValue(getValuePool()->obtain(prop), false, VehiclePropertyStore::EventMode::NEVER);
            if (!result.ok()) {
                ALOGE("failed to write default config value, error: %s, status: %d",
                    getErrorMsg(result).c_str(), getIntErrorCode(result));
            }
        }
    }

    auto obd2LiveFrameConfig = mPropStore->getConfig(static_cast<int32_t>(VehicleProperty1::OBD2_LIVE_FRAME));
    auto obd2FreezeFrameConfig = mPropStore->getConfig(static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME));
    if (obd2LiveFrameConfig.ok() && *obd2LiveFrameConfig != nullptr) {
        initObd2LiveFrame(*obd2LiveFrameConfig.value());
    }

    if (obd2FreezeFrameConfig.ok() && *obd2FreezeFrameConfig != nullptr) {
        initObd2FreezeFrame(*obd2FreezeFrameConfig.value());
    }
}

void OemVehicleHalBase::initStaticConfig()
{
    for (auto& [_, configDeclaration] : loadConfigDeclarations()) {
        const VehiclePropConfig cfg = configDeclaration.config;
        VehiclePropertyStore::TokenFunction tokenFunction = nullptr;

        if (cfg.prop == static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME)) {
            tokenFunction = [](const VehiclePropValue& propValue) { return propValue.timestamp; };
        }

        // if the property is managed by other function, skip.
        const std::string functionName = getPropertyManagingFunctionName(cfg.prop);
        if ((!functionName.empty()) && (functionName != this->getName())) {
            if (debug) {
                ALOGI("%s skip register config managed by %s function. prop 0x%x(%d)",
                    __func__, functionName.c_str(), cfg.prop, cfg.prop);
            }
            continue;
        }

        // if config is already registered, skip.
        if(mPropStore->getConfig(cfg.prop).ok()) {
            if (debug) {
                ALOGW("%s skip register config (already registered) for prop 0x%x",
                        __func__, cfg.prop);
            }
            continue;
        }

        mPropStore->registerProperty(cfg, tokenFunction);
    }
}

bool OemVehicleHalBase::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    if(mPropStore->writeValue(getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER).ok()){
        doHalEvent(propValue);
        return true;
    }else{
        return false;
    }
}

VehiclePropValuePtr OemVehicleHalBase::get(
        const VehiclePropValue& requestedPropValue,
        StatusCode* const outStatus)
{

    const auto propId = requestedPropValue.prop;
    VehiclePropValuePtr v = nullptr;

    switch (propId){
        case static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME):
        {
            v = getValuePool()->obtainComplex();
            *outStatus = fillObd2FreezeFrame(requestedPropValue, v.get());
            break;
        }
        case static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME_INFO):
        {
            v = getValuePool()->obtainComplex();
            *outStatus = fillObd2DtcInfo(v.get());
            break;
        }
        default:
        {
            auto internalPropValue = mPropStore->readValue(requestedPropValue);
            if(internalPropValue.ok()){
                v = std::move(internalPropValue.value());
            }

            *outStatus = v != nullptr ? StatusCode::OK : StatusCode::INVALID_ARG;
            break;
        }
    }

    return v;

}

StatusCode OemVehicleHalBase::set(const VehiclePropValue& propValue)
{
    if( mHvacPowerProps.count(propValue.prop) > 0U ){
        const auto hvacPowerOn = mPropStore->readValue(toInt(Aosp_VehicleProperty::HVAC_POWER_ON),
                                                      (static_cast<int32_t>(static_cast<uint32_t>(toInt(VehicleAreaSeat::ROW_1_LEFT)) |
                                                                            static_cast<uint32_t>(toInt(VehicleAreaSeat::ROW_1_RIGHT)) |
                                                                            static_cast<uint32_t>(toInt(VehicleAreaSeat::ROW_2_LEFT)) |
                                                                            static_cast<uint32_t>(toInt(VehicleAreaSeat::ROW_2_CENTER)) |
                                                                            static_cast<uint32_t>(toInt(VehicleAreaSeat::ROW_2_RIGHT)))));

        if((hvacPowerOn.ok() && (hvacPowerOn.value()->value.int32Values.size() == 1U))
                && (hvacPowerOn.value()->value.int32Values[0] == 0)){
            return StatusCode::NOT_AVAILABLE;
        }
    }else if(propValue.prop == static_cast<int32_t>(VehicleProperty1::OBD2_FREEZE_FRAME_CLEAR)){
        return clearObd2FreezeFrames(propValue);
    }else if(propValue.prop == static_cast<int32_t>(VehicleProperty1::VEHICLE_MAP_SERVICE)){
        // Placeholder for future implementation of VMS property in the default hal. For now, just
        // returns OK; otherwise, hal clients crash with property not supported.
        //return StatusCode::OK;
        // A16: not available returned due to the crash
        ALOGE("[%s](%d) VEHICLE_MAP_SERVICE not available for A16!", __func__, __LINE__);
        return StatusCode::NOT_AVAILABLE;
    }else if(propValue.prop == static_cast<int32_t>(VehicleProperty1::ANDROID_EPOCH_TIME)){
        // A16: ANDROID_EPOCH_TIME initial write fails causing CarService to crash during TimeHalService::init()
        // Workaround: Accept and return OK.
        ALOGW("[%s](%d) StatusCode::OK forced for ANDROID_EPOCH_TIME", __func__, __LINE__);
        return StatusCode::OK;
    } else {
        // Added empty else clause to comply with MISRA C++-2008 Rule 6-4-2.
        ALOGV("[%s](%d) Other Vehicle Property cases.", __func__, __LINE__);
    }

    VehiclePropValuePool::RecyclableType propValuePointer = getValuePool()->obtain(propValue);
    if (propValuePointer->timestamp == 0L) {
        propValuePointer->timestamp = android::elapsedRealtimeNano();
    }
    const VehiclePropValue callbackValue = *propValuePointer;

    if(!mPropStore->writeValue(std::move(propValuePointer), false, VehiclePropertyStore::EventMode::NEVER).ok()){
        return StatusCode::INVALID_ARG;
    }

    doHalEvent(callbackValue);
    return StatusCode::OK;
}

bool OemVehicleHalBase::isOwnedProperty(int32_t const propId)
{
// TODO:
// CarServiceからアクセスを要求されたVehiclePropertyをVHALが処理できない場合、CarServiceがCrashしてしまう。
// 他のOemVehicleHalXxxで処理できないVehiclePropertyはOemVehicleHalBaseに流れてくるため、
// 本メソッドで以下のいずれかの対応が必要。
//  (A): switch~caseの判定にて、CarServiceからアクセスされるVehiclePropertyのIDを網羅しておく
//  (B): 決め打ちでtrueを返却 (Balticaはこちらと同等の実装)
#if 0
    bool ret = false;
    // This case value refers to the value registered by kVehicleProperties.
    switch (propId){
        case toInt(Aosp_VehicleProperty::INFO_MAKE):
        case toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED):
        case toInt(Aosp_VehicleProperty::PERF_ODOMETER):
        case toInt(Aosp_VehicleProperty::ENGINE_RPM):
        case toInt(Aosp_VehicleProperty::CURRENT_GEAR):
        case toInt(Aosp_VehicleProperty::PARKING_BRAKE_ON):
        case toInt(Aosp_VehicleProperty::FUEL_LEVEL_LOW):
        case toInt(Aosp_VehicleProperty::HVAC_POWER_ON):
        case toInt(Aosp_VehicleProperty::HVAC_DEFROSTER):
        case toInt(Aosp_VehicleProperty::HVAC_RECIRC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_AC_ON):
        case toInt(Aosp_VehicleProperty::HVAC_AUTO_ON):
        case toInt(Aosp_VehicleProperty::HVAC_FAN_SPEED):
        case toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION):
        case toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET):
        case toInt(Aosp_VehicleProperty::ENV_OUTSIDE_TEMPERATURE):
        // case toInt(Aosp_VehicleProperty::DRIVING_STATUS):
        case toInt(Aosp_VehicleProperty::GEAR_SELECTION):
        case toInt(Aosp_VehicleProperty::INFO_FUEL_CAPACITY):
        case toInt(Aosp_VehicleProperty::DISPLAY_BRIGHTNESS):
        case toInt(Aosp_VehicleProperty::IGNITION_STATE):
        case toInt(Aosp_VehicleProperty::ENGINE_OIL_TEMP):
        case toInt(Aosp_VehicleProperty::DOOR_LOCK):
        case toInt(Aosp_VehicleProperty::WHEEL_TICK):
        case toInt(Aosp_VehicleProperty::ABS_ACTIVE):
        case toInt(Aosp_VehicleProperty::TRACTION_CONTROL_ACTIVE):
        case toInt(Aosp_VehicleProperty::OBD2_LIVE_FRAME):
        case toInt(Aosp_VehicleProperty::OBD2_FREEZE_FRAME):
        case toInt(Aosp_VehicleProperty::OBD2_FREEZE_FRAME_INFO):
        case toInt(Aosp_VehicleProperty::OBD2_FREEZE_FRAME_CLEAR):
        case toInt(Aosp_VehicleProperty::VEHICLE_MAP_SERVICE):
            ret = true;
            break;
        default:
            ret = false;
            break;
    }
    return ret;
#else
    (void)propId;
    return true;
#endif
}

}  // namespace base
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor