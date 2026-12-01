/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigUser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigUser_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

using namespace android::hardware::automotive::vehicle;

const ConfigDeclaration kVehiclePropertiesUser[] = {
        {
                .config =
                        {
                                .prop = toInt(Aosp_VehicleProperty::INITIAL_USER_INFO),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
        },
        {
                .config =
                        {
                                .prop = toInt(Aosp_VehicleProperty::SWITCH_USER),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
        },
        {
                .config =
                        {
                                .prop = toInt(Aosp_VehicleProperty::CREATE_USER),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
        },
        {
                .config =
                        {
                                .prop = toInt(Aosp_VehicleProperty::REMOVE_USER),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
        },
        {
                .config =
                        {
                                .prop = toInt(Aosp_VehicleProperty::USER_IDENTIFICATION_ASSOCIATION),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
        },

        // Add VendorProperty
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_FIXED),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {0}},
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_ID),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_CURRENT_ID),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {0}},
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_STATUS_COMM),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_CMU_COMM),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {-1, -1, -1, -1, -1}},
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_RES_01),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {-1, -1}},
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_STATUS_01),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {-1}},
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_ADU_CUSTOMIZE_RES_01),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {-1}},
        },
        {
                .config =
                        {
                                .prop = toInt(Pana_VehicleProperty::VENDOR_PUSH_START_STATUS),
                                .access = VehiclePropertyAccess::READ_WRITE,
                                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                        },
                .initialValue = {.int32Values = {-1}},
        }
};

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigUser_H_