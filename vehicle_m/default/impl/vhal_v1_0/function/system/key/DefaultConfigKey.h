/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigKey_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigKey_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Key {

using namespace android::hardware::automotive::vehicle;

const ConfigDeclaration kVehiclePropertiesKey[]{
        {
            .config = 
                {
                    .prop = toInt(Aosp_VehicleProperty::HW_KEY_INPUT),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                },
        }
};

}  // namespace Key
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigKey_H_

