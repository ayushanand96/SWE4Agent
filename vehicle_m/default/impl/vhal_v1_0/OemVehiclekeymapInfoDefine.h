/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehiclekeymapInfoDefine_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehiclekeymapInfoDefine_H_

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {

namespace impl {
using namespace std ;

enum{
    KEY_UNKNOWN = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_DOWN_UP,
};

struct OemVehicleKeyMapData {
    uint32_t property_id;         // propertyID.
    int32_t keycode;              // keycode.
    uint8_t value;                // value.
    uint8_t actionType;           // actionType.
};

}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehiclekeymapInfoDefine_H_
