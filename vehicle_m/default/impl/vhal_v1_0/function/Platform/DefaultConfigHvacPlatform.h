/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * DefaultConfigHvacPlatform.h
 *
 * ── OBSOLETE — SAFE TO DELETE ─────────────────────────────────────────────────
 * All aosp_prop placeholders in signalconf_hvac_platform.xml have been filled:
 *   HVAC_SEAT_TEMPERATURE  = 0x15400701 (VehiclePropertyIds = 356517633)
 *   HVAC_SEAT_VENTILATION  = 0x15400528 (VehiclePropertyIds = 356517160)
 *
 * The fallback block in initDynamicConfig() and the #include of this file from
 * OemVehicleHalHvacPlatform.h have been removed.  This file is no longer
 * referenced by any compilation unit and can be deleted from the tree.
 * ──────────────────────────────────────────────────────────────────────────────
 *
 * Temperature range: TypeA (15–29°C) is the default for Wagoneer (NHVT market).
 * Adjust to TypeB (18–32°C) at runtime if the platform specifies so.
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_DefaultConfig_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_DefaultConfig_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac_platform {

using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

/* ─── Zone IDs (from VehicleExtHvacZoneId) ──────────────────────────────────────── */
/* ALL=117, LEFT=49, RIGHT=68, FRONT_WINDOW=1, REAR_WINDOW=2 */

const ConfigDeclaration kVehiclePropertiesHvacPlatform[]{

    /* HVAC_POWER_ON – global on/off for HVAC system */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_POWER_ON),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {1}}},

    /* HVAC_DEFROSTER – front and rear */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_DEFROSTER),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::FRONT_WINDOW)},
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::REAR_WINDOW)}}},
     .initialValue = {.int32Values = {0}}},

    /* HVAC_RECIRC_ON */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_RECIRC_ON),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {1}}},

    /* HVAC_AC_ON */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_AC_ON),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {0}}},

    /* HVAC_MAX_AC_ON */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_MAX_AC_ON),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {0}}},

    /* HVAC_AUTO_ON */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_AUTO_ON),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {1}}},

    /* HVAC_DUAL_ON */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_DUAL_ON),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {0}}},

    /* HVAC_FAN_SPEED – 1–7 */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_FAN_SPEED),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{
                    .areaId       = static_cast<int32_t>(VehicleExtHvacZoneId::ALL),
                    .minInt32Value = 1,
                    .maxInt32Value = 7}}},
     .initialValue = {.int32Values = {3}}},

    /* HVAC_FAN_DIRECTION */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {toInt(VehicleHvacFanDirection::FACE)}}},

    /* HVAC_FAN_DIRECTION_AVAILABLE (read-only / static) */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_FAN_DIRECTION_AVAILABLE),
                .access     = VehiclePropertyAccess::READ,
                .changeMode = VehiclePropertyChangeMode::STATIC,
                .areaConfigs = {{.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::ALL)}}},
     .initialValue = {.int32Values = {
                          static_cast<int>(VehicleHvacFanDirection::FACE),
                          static_cast<int>(
                              static_cast<uint32_t>(VehicleHvacFanDirection::FACE) |
                              static_cast<uint32_t>(VehicleHvacFanDirection::FLOOR)),
                          static_cast<int>(VehicleHvacFanDirection::FLOOR),
                          static_cast<int>(
                              static_cast<uint32_t>(VehicleHvacFanDirection::FLOOR) |
                              static_cast<uint32_t>(VehicleHvacFanDirection::DEFROST)),
                          static_cast<int>(VehicleHvacFanDirection::DEFROST)}}},

    /* HVAC_SEAT_VENTILATION – LEFT/RIGHT, 0–3 */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_SEAT_VENTILATION),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::LEFT),
                     .minInt32Value = 0, .maxInt32Value = 3},
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT),
                     .minInt32Value = 0, .maxInt32Value = 3}}},
     .initialValue = {.int32Values = {0}}},

    /* HVAC_STEERING_WHEEL_HEAT – 0–1 */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_STEERING_WHEEL_HEAT),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {{.areaId = 0, .minInt32Value = 0, .maxInt32Value = 1}}},
     .initialValue = {.int32Values = {0}}},

    /* HVAC_SEAT_TEMPERATURE – LEFT/RIGHT, 0–3 */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_SEAT_TEMPERATURE),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::LEFT),
                     .minInt32Value = 0, .maxInt32Value = 3},
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT),
                     .minInt32Value = 0, .maxInt32Value = 3}}},
     .initialValue = {.int32Values = {0}}},

    /* HVAC_TEMPERATURE_DISPLAY_UNITS – Fahrenheit or Celsius */
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_DISPLAY_UNITS),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .configArray = {toInt(VehicleUnit::FAHRENHEIT), toInt(VehicleUnit::CELSIUS)}},
     .initialValue = {.int32Values = {toInt(VehicleUnit::CELSIUS)}}},
};

/* ─── Temperature set – TypeA (15–29 deg C, Wagoneer/NHVT default) ──────────────── */
const ConfigDeclaration kVehiclePropertiesHvacPlatformTypeA[]{
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::LEFT),
                     .minFloatValue = 15.0F, .maxFloatValue = 29.0F},
                    {.areaId = static_cast<int32_t>(VehicleExtHvacZoneId::RIGHT),
                     .minFloatValue = 15.0F, .maxFloatValue = 29.0F}}},
     .initialAreaValues = {
         {static_cast<int>(VehicleExtHvacZoneId::LEFT),  {.floatValues = {22.0F}}},
         {static_cast<int>(VehicleExtHvacZoneId::RIGHT), {.floatValues = {22.0F}}}}},
};

/* ─── Temperature set – TypeB (18–32 deg C, alternative market) ──────────────────── */
const ConfigDeclaration kVehiclePropertiesHvacPlatformTypeB[]{
    {.config = {.prop       = toInt(Aosp_VehicleProperty::HVAC_TEMPERATURE_SET),
                .access     = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                .areaConfigs = {
                    {.areaId = static_cast<int>(VehicleExtHvacZoneId::LEFT),
                     .minFloatValue = 18.0F, .maxFloatValue = 32.0F},
                    {.areaId = static_cast<int>(VehicleExtHvacZoneId::RIGHT),
                     .minFloatValue = 18.0F, .maxFloatValue = 32.0F}}},
     .initialAreaValues = {
         {static_cast<int>(VehicleExtHvacZoneId::LEFT),  {.floatValues = {25.0F}}},
         {static_cast<int>(VehicleExtHvacZoneId::RIGHT), {.floatValues = {25.0F}}}}},
};

}  /* namespace hvac_platform */
}  /* namespace impl */
}  /* namespace V1_0 */
}  /* namespace vehicle_m */
}  /* namespace automotive */
}  /* namespace hardware */
}  /* namespace panasonic */
}  /* namespace vendor */

#endif /* vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvacPlatform_DefaultConfig_H_ */
