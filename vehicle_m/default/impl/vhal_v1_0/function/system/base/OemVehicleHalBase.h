/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_base_OemVehicleHalBase_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_base_OemVehicleHalBase_H_

#include <map>
#include <vector>
#include <memory>
#include <unordered_set>
#include <unordered_map>
#include <utils/SystemClock.h>
#include <VehiclePropertyStore.h>
#include "OemVehicleHalCommon.h"
#include "OemDefaultConfig.h"
#include <JsonConfigLoader.h>
#include <VehicleObjectPool.h>
#include <Obd2SensorStore.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace base {

using namespace android::hardware::automotive::vehicle;
using Obd2SensorStore = fake::obd2frame::Obd2SensorStore;

class OemVehicleHalBase  : public OemVehicleHalCommon {
public:
    using VehiclePropValuePtr = android::hardware::automotive::vehicle::recyclable_ptr<VehiclePropValue>;
    OemVehicleHalBase(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);

    virtual ~OemVehicleHalBase();
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                            StatusCode* const outStatus);
    StatusCode set(const VehiclePropValue& propValue);
    void onCreate();
    void initStaticConfig();
    bool setPropertyFromVehicle(const VehiclePropValue& propValue);
    bool isOwnedProperty(int32_t propId) override;
    std::string getName() const override {return "base";};

private:
    void initObd2LiveFrame(const VehiclePropConfig& propConfig);
    void initObd2FreezeFrame(const VehiclePropConfig& propConfig);
    StatusCode fillObd2FreezeFrame(const VehiclePropValue& requestedPropValue,
                                   VehiclePropValue* const outValue);
    StatusCode fillObd2DtcInfo(VehiclePropValue* const outValue);
    StatusCode clearObd2FreezeFrames(const VehiclePropValue& propValue);
    // Load the config files in format '*.json' from the directory and parse the config files
    // into a map from property ID to ConfigDeclarations.
    bool loadPropConfigsFromDir(const std::string& dirPath,
        std::unordered_map<int32_t, ConfigDeclaration>* configs);
    // Override the properties using config files in 'overrideDir'.
    void overrideProperties(const char* overrideDir);
    std::unordered_map<int32_t, ConfigDeclaration> loadConfigDeclarations();
    bool UseOverrideConfigDir();
    bool SkipDefaultConfigDir();

private:
    VehiclePropertyStore* mPropStore;
    std::unordered_set<int32_t> mHvacPowerProps;
    // Only used during initialization.
    JsonConfigLoader mLoader;
    const std::string mDefaultConfigDir;
    const std::string mOverrideConfigDir;
    const bool mForceOverride;

    bool debug = true;

};

}  // namespace base
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_base_OemVehicleHalBase_H_