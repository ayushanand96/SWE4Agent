/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigSplnavilib_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigSplnavilib_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace splnavilib {

using namespace android::hardware::automotive::vehicle;

const ConfigDeclaration kVehiclePropertiesSplnavilib[] = {
        {.config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_SPL_CURRENTNAVI),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {-1}}
        },
        {.config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_SPL_LASTMAP),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {2}}
        },
};

}  // namespace splnavilib
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigSplnavilib_H_
