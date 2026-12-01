/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_DefaultConfigIpc_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_DefaultConfigIpc_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

const ConfigDeclaration kVehiclePropertiesIpc[] = {
    /*
     * VENDOR_REQUIRED_POWER_COMPONENT_STATES is NOT declared here any more.
     * Its propId (0x21410100 = VENDOR | INT32_VEC | GLOBAL | 0x100) is the
     * same number as Honda's HONDA_HVAC_FAN_SPEED, and Honda's property takes
     * precedence. Registering it here first would make the fan-speed
     * property a 17-element power-state vector (first-writer-wins). The
     * Fake-CarPowerPolicy path and `dump --pcstates` that used it are
     * disabled in OemVehicleHalIpc.cpp; re-home it to a free propId to
     * bring them back.
     */

    // defined in AOSP VHAL's DefaultConfig.h and loaded at OemVehicleHalBase.cpp
    {.config = {.prop = toInt(Aosp_VehicleProperty::AP_POWER_STATE_REQ),
                .access = VehiclePropertyAccess::READ,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .configArray = {3}}},

    {.config = {.prop = toInt(Aosp_VehicleProperty::AP_POWER_STATE_REPORT),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE},
     .initialValue = {.int32Values = {toInt(VehicleApPowerStateReport::WAIT_FOR_VHAL), 0}}},

     // Translated from AOSP A15 DefaultProperties.json
     // TODO: Use JSON default properties parser instead
    {.config = {.prop = toInt(Aosp_VehicleProperty::AP_POWER_BOOTUP_REASON),
                .access = VehiclePropertyAccess::READ,
                .changeMode = VehiclePropertyChangeMode::STATIC},
        .initialValue = {.int32Values = {0} }}, // USER_POWER_ON = 0

    {.config = {.prop = toInt(Aosp_VehicleProperty::CURRENT_POWER_POLICY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,},
     .initialValue = {.stringValue = "none" }},

    {.config = {.prop = toInt(Pana_VehicleProperty::VENDOR_APPLY_POWER_POLICY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,},
     .initialValue = {.stringValue = "none" }},
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_DefaultConfigIpc_H_
