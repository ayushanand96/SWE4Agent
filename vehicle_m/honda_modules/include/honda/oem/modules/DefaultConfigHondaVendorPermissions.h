/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaVendorPermissions.h — the single
 * SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config for the Honda VHAL.
 *
 * Generated: 2026-09-14T06:22:27.458508+00:00
 *
 * SOURCE OF TRUTH: Honda's curated configArray,
 * vendor/honda_inputs/SUPPORT_CUSTOMIZE_VENDOR_PERMISSION.txt. The
 * permissions here are Honda's, not derived from the HAPPI permission
 * columns. What the sheets imply is emitted separately, to
 * configs/happi_derived_permissions.csv, purely so the two can be
 * diffed — see audit/VENDOR-PERMISSION-RECONCILIATION.md and
 * scripts/audit_vendor_permissions.py. Nothing compiles from the CSV.
 *
 * THIS is how CarService learns a vendor property's permission. There is
 * no permission file anywhere in AOSP:
 * PropertyHalServiceConfigs.getVendorReadPermission() consults
 * mVendorHalPropIdToPermissions, filled at runtime by
 * customizeVendorPermission(int[] configArray) — the configArray of the
 * AOSP property SUPPORT_CUSTOMIZE_VENDOR_PERMISSION (0x11200F05),
 * published by the VHAL. A propId absent from it silently defaults to
 * android.car.permission.CAR_VENDOR_EXTENSION.
 *
 * configArray layout, three ints per property:
 *     [n]   vendor propId
 *     [n+1] read permission  (VehicleVendorPermission)
 *     [n+2] write permission (VehicleVendorPermission)
 *
 * Shape is Panasonic's kVehiclePropertiesCommon[] entry, verbatim:
 * READ / STATIC, one GLOBAL areaConfig, initialValue int32 {1}.
 *
 * 1386 properties (+ 47 of Honda's names dropped — see below),
 * 4158 configArray ints.
 *
 * ── SOLE OWNER OF THIS PROPERTY ──────────────────────────────────────
 * Only ONE SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config may exist:
 * VehiclePropertyStore keys records by propId, and initStaticConfig()
 * skips a property the store already holds, so a second registration
 * loses everything it carried. Panasonic used to declare one in
 * kVehiclePropertiesCommon[] and it won the race, discarding this whole
 * list; that entry has been removed on their side, so this is now the
 * only one. Do not reintroduce another.
 *
 * Panasonic's VENDOR_REQUIRED_POWER_COMPONENT_STATES is not carried
 * here. Its propId (0x21410100) collided with HONDA_HVAC_FAN_SPEED and
 * Honda's property took precedence, so Panasonic dropped theirs — there
 * is no second triple to merge.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h> // host shim ⇄ real vehicle_m base

#include <cstddef>
#include <cstdint>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

// AOSP VehicleProperty::SUPPORT_CUSTOMIZE_VENDOR_PERMISSION.
inline constexpr int32_t kSupportCustomizeVendorPermissionPropId = 0x11200F05;

// Honda's curated list, resolved to the propIds this VHAL publishes.
inline constexpr std::size_t kHondaVendorPermissionCount = 1388;

// The flat {propId, readPerm, writePerm} triples. Defined in
// DefaultConfigHondaVendorPermissions.cpp.
std::vector<int32_t> makeHondaVendorPermissionConfigArray();

// The whole config, in Panasonic's kVehiclePropertiesCommon[] shape.
// Register EXACTLY ONCE, replacing theirs:  initStaticConfig(&cfg, 1);
::honda::oem::ConfigDeclaration makeHondaVendorPermissionConfig();

} // namespace modules
} // namespace oem
} // namespace honda
/*
 * Names in Honda's list that this build publishes no property for, so no
 * propId could be resolved and the triple was dropped. A permission for
 * an unregistered propId does nothing, so dropping is not a behaviour
 * change — but each one is a property Honda expects and the VHAL does
 * not have. Either the HAPPI specs we hold are older than the list, or
 * the property is genuinely gone.
 *
 *   HONDA_BIOENT_FACE_REG_NOTICE
 *   HONDA_BIOENT_NAVI_REG_CTRL
 *   HONDA_CGW_NMFRAME
 *   HONDA_CUSTOMIZE_ACC_MODE_STT_DNY_RSN
 *   HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_DNY
 *   HONDA_CUSTOMIZE_ADAS_BULK_SET
 *   HONDA_CUSTOMIZE_ADAS_MODE
 *   HONDA_CUSTOMIZE_ADAS_MODE_DNY
 *   HONDA_CUSTOMIZE_ADAS_MODE_RSN
 *   HONDA_CUSTOMIZE_ADAS_MODE_SET
 *   HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_OP_DNY
 *   HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT
 *   HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT_SET
 *   HONDA_CUSTOMIZE_ADA_LAT_AUTOJUDGE
 *   HONDA_CUSTOMIZE_ADA_LON_AUTOJUDGE
 *   HONDA_CUSTOMIZE_ADA_ONOFF_STT_FBD
 *   HONDA_CUSTOMIZE_BSI_FAIL_LAMP_ON
 *   HONDA_CUSTOMIZE_BSI_FSYSTEM_FAIL
 *   HONDA_CUSTOMIZE_CDC_ACC_LIM_MODE_STT_SET
 *   HONDA_CUSTOMIZE_CDC_ALCR_ALC_ONOFF_CUST_STT_SET
 *   HONDA_CUSTOMIZE_CDC_INTELLIGENT_LED_CST_STT
 *   HONDA_CUSTOMIZE_DAM_EYECLOSED_OP_DNY
 *   HONDA_CUSTOMIZE_DAM_EYECLOSED_STT
 *   HONDA_CUSTOMIZE_DAM_EYECLOSED_STT_SET
 *   HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_OP_DNY
 *   HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_STT
 *   HONDA_CUSTOMIZE_PCDW_INH_REASON
 *   HONDA_CUSTOMIZE_SIF_OP_DNY
 *   HONDA_CUSTOMIZE_TLI_GREEN_FUN
 *   HONDA_CUSTOMIZE_TLI_GREEN_FUNC_OP_DNY
 *   HONDA_CUSTOMIZE_TLI_GREEN_FUN_SET
 *   HONDA_CUSTOMIZE_TLI_RED_FUN
 *   HONDA_CUSTOMIZE_TLI_RED_FUNC_OP_DNY
 *   HONDA_CUSTOMIZE_TLI_RED_FUN_SET
 *   HONDA_CUSTOM_ADAS_E_BSI_2R_SET
 *   HONDA_CUSTOM_ADAS_E_BSI_ONOFF_SET
 *   HONDA_CUSTOM_ADAS_E_BSI_RANGE_SET
 *   HONDA_DK_INFO
 *   HONDA_DK_MANEGMENT_RES
 *   HONDA_ICB_NOTIFICATION
 *   HONDA_INTERNAL_STATE_REQ
 *   HONDA_OTA_BATT_IGOFF_OPE_REQUEST
 *   HONDA_POWER_STATE_REQ
 *   HONDA_ROFMOD_COLORMODE_FADE
 *   HONDA_ROFMOD_DOOR_LINKAGE
 *   HONDA_ROFMOD_THEME_COLOR_COLORMODE
 *   HONDA_TRIP_DISPLAY_B
 */
