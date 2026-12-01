/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigCommon_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigCommon_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {

using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

/*const ConfigDeclaration kVehiclePropertiesCommon[] = {
    {.config =
                {
                        .prop = toInt(Aosp_VehicleProperty::SUPPORT_CUSTOMIZE_VENDOR_PERMISSION),
                        .access = VehiclePropertyAccess::READ,
                        .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        .configArray = {
                                static_cast<int>(Pana_VehicleProperty::VENDOR_REQUIRED_POWER_COMPONENT_STATES),    // Vendor VehicleProperty Id
                                static_cast<int>(VehicleVendorPermission::PERMISSION_DEFAULT),                // Required Permission for Read
                                static_cast<int>(VehicleVendorPermission::PERMISSION_DEFAULT),                // Required Permission for Write

                        }
                },
        .initialValue = {.int32Values = {1}}},
};
*/
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigCommon_H_
