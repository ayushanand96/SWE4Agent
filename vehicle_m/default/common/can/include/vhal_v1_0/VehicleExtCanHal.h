/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtCanHal_H
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtCanHal_H

#include <OemVehicleHalTypes.h>
#include <VehicleObjectPool.h>

#define HAL_FUNC_ID_CAN "can"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace can {
using namespace aidl::android::hardware::automotive::vehicle;

/**
 * This is a low-level vehicle hal interface that should be implemented by
 * Vendor.
 */
class VehicleExtCanHal {
public:
    using VehiclePropValuePtr = android::hardware::automotive::vehicle::recyclable_ptr<VehiclePropValue>;
    virtual ~VehicleExtCanHal() {}
    virtual std::vector<VehiclePropConfig> listProperties() const = 0;
    virtual VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                                    StatusCode* outStatus) = 0;
    virtual StatusCode set(const VehiclePropValue& propValue) = 0;

    virtual void onCreate() {}

    virtual std::vector<VehiclePropValue> getValues(const std::vector<VehiclePropValue> requestedPropValue,
                                                                            StatusCode* outStatus) = 0;
    virtual StatusCode setValues(const std::vector<VehiclePropValue> propValue) = 0;

};
}  // namespace can
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor


#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtCanHal_H
