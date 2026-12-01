/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_setting_DefaultConfigSetting_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_setting_DefaultConfigSetting_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace setting {

using namespace android::hardware::automotive::vehicle;

const ConfigDeclaration kVehiclePropertiesSetting[] = {
    // DISTANCE_DISPLAY_UNITS, FUEL_VOLUME_DISPLAY_UNITS, VEHICLE_SPEED_DISPLAY_UNITS
    // and FUEL_CONSUMPTION_UNITS_DISTANCE_OVER_VOLUME are honda_aosp_meter's:
    // the units come from the Meter.
    // NIGHT_MODE is not declared here: the Honda Meter module owns it and
    // takes it from the METER unit over the Meter link.
    {
        .config = {
            .prop = toInt(Pana_VehicleProperty::ILUMIMDE_D_ACTL_CBCM_ILLUMSTATUS),
            .access = VehiclePropertyAccess::READ_WRITE,
            .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
            .prop = toInt(Pana_VehicleProperty::DIMMERCANCEL_CBCM_ILLUMSTATUS),
            .access = VehiclePropertyAccess::READ_WRITE,
            .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
            .prop = toInt(VehicleProperty1::SET_DISTNCUNIT_BCM_CUSTOMIZE_STATUS_02),
            .access = VehiclePropertyAccess::READ_WRITE,
            .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
            .prop = toInt(VehicleProperty1::SET_FUELUNIT_BCM_CUSTOMIZE_STATUS_02),
            .access = VehiclePropertyAccess::READ_WRITE,
            .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },

    // TIRE_PRESSURE_DISPLAY_UNITS is honda_aosp_other_ecu's: the unit
    // comes from the Meter.
    {
            .config = {
                    .prop = toInt(VehicleProperty1::SET_TPMSUNIT_BCM_CUSTOMIZE_STATUS_02),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
            },
            .initialValue = {.stringValue = "0" },
    },
    {
            .config = {
                    .prop = toInt(Pana_VehicleProperty::ILLUM_POWERCONTROLSTATUS_CBCM_ILLUMSTATUS),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
            },
            .initialValue = {.stringValue = "0" },
    },
};

}  // namespace setting
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_setting_DefaultConfigSetting_H_