/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigHvac_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigHvac_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac {

using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

const ConfigDeclaration kVehiclePropertiesHvac[]{
        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_POWER_ON),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
         .initialValue = {.int32Values = {1}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_DEFROSTER),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::FRONT_WINDOW)},
                                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::REAR_WINDOW)}}},
         .initialValue = {.int32Values = {0}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_RECIRC_ON),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
         .initialValue = {.int32Values = {1}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_AC_ON),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
         .initialValue = {.int32Values = {0}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_MAX_AC_ON),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
         .initialValue = {.int32Values = {0}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_AUTO_ON),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
         .initialValue = {.int32Values = {1}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_DUAL_ON),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
         .initialValue = {.int32Values = {0}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_FAN_SPEED),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{
                            .areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL),
                            .minInt32Value = 1,
                            .maxInt32Value = 7,
                    }}},
         .initialValue = {.int32Values = {3}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
         .initialValue = {.int32Values = {toInt(VehicleHvacFanDirection::FACE)}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION_AVAILABLE),
                    .access = VehiclePropertyAccess::READ,
                    .changeMode = VehiclePropertyChangeMode::STATIC,
                    .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
            .initialValue = {.int32Values = {static_cast<int>(VehicleHvacFanDirection::FACE),
                                             static_cast<int>((static_cast<uint32_t>(VehicleHvacFanDirection::FACE)) |
                                                     (static_cast<uint32_t>(VehicleHvacFanDirection::FLOOR))),
                                             static_cast<int>(VehicleHvacFanDirection::FLOOR),
                                             static_cast<int>((static_cast<uint32_t>(VehicleHvacFanDirection::FLOOR)) |
                                                     (static_cast<uint32_t>(VehicleHvacFanDirection::DEFROST))),
                                             static_cast<int>(VehicleHvacFanDirection::DEFROST)}}},

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{
                            .areaId = static_cast<int32_t>(VehicleExtHvacZoneId::LEFT),
                            .minInt32Value = 0,
                            .maxInt32Value = 3,
                    },
                    {
                            .areaId = static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT),
                            .minInt32Value = 0,
                            .maxInt32Value = 3,
                    }}},
         .initialValue =
                 {.int32Values = {0}}},  // 0 is off and +ve values indicate ventilation level.

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{
                            .areaId = (0), .minInt32Value = 0, .maxInt32Value = 1}}},
         .initialValue = {.int32Values = {0}}},  // +ve values for heating and -ve for cooling

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{
                            .areaId = static_cast<int32_t>(VehicleExtHvacZoneId::LEFT),
                            .minInt32Value = 0,
                            .maxInt32Value = 3,
                    },
                    {
                           .areaId = static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT),
                           .minInt32Value = 0,
                           .maxInt32Value = 3,
                    }}},
         .initialValue = {.int32Values = {0}}},  // +ve values for heating and -ve for cooling

        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_DISPLAY_UNITS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .configArray = {toInt(VehicleUnit::FAHRENHEIT), toInt(VehicleUnit::CELSIUS)}},
                .initialValue = {.int32Values = {toInt(VehicleUnit::CELSIUS)}}},
};

const ConfigDeclaration kVehiclePropertiesHvacTypeA[]{
        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{
                            .areaId = static_cast<int32_t>(VehicleExtHvacZoneId::LEFT),
                            .minFloatValue = 15.0F,
                            .maxFloatValue = 29.0F,
                    },
                    {
                            .areaId = static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT),
                            .minFloatValue = 15.0F,
                            .maxFloatValue = 29.0F,
                    }}},
         .initialAreaValues = {{static_cast<int>(VehicleExtHvacZoneId::LEFT), {.floatValues = {22.0F}}},
                               {static_cast<int>(VehicleExtHvacZoneId::RIGHT), {.floatValues = {22.0F}}}}},
};

const ConfigDeclaration kVehiclePropertiesHvacTypeB[]{
        {.config = {.prop = toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs = {{
                            .areaId = static_cast<int>(VehicleExtHvacZoneId::LEFT),
                            .minFloatValue = 18.0F,
                            .maxFloatValue = 32.0F,
                    },
                    {
                            .areaId = static_cast<int>(VehicleExtHvacZoneId::RIGHT),
                            .minFloatValue = 18.0F,
                            .maxFloatValue = 32.0F,
                    }}},
         .initialAreaValues = {{static_cast<int>(VehicleExtHvacZoneId::LEFT), {.floatValues = {25.0F}}},
                               {static_cast<int>(VehicleExtHvacZoneId::RIGHT), {.floatValues = {25.0F}}}}},
};

}  // namespace hvac
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigHvac_H_
