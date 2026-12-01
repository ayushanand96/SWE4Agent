/*
 * HondaHvacModule — hvac domain module for the
 * Panasonic Honda VHAL.
 *
 * Source: HAPPIDesignSpecification(VendorVehicleProperty-HVAC)_r4.07_JA_EN.xlsx
 * Generated: 2026-09-14T06:22:27.458508+00:00
 *
 * Data tables below are derived from the HAPPI spec:
 *   kManagedIds  — this module's disjoint vendor propId slice
 *   kBindings    — per-property semantics (value table, initial value,
 *                  power behaviour, error actions). No CAN geometry —
 *                  that is signalconf_hvac_platform.xml (the HVAC
 *                  platform; signalconf_honda.xml for IN_CUSTOM_MODE).
 *   kLog_*       — the sheets' "Expected Log Output" rows. Emitted at
 *                  Info through standard Android logging (liblog) with
 *                  the RAW wire value, only when the value changes
 *                  (HondaModuleBase::logSpecOutputs).
 * Generated, then kept by hand: HondaHvacModule.h lists what was added.
 */
#undef LOG_TAG
#define LOG_TAG "HondaHvacModule"
#include <utils/Log.h>
#include "HondaHvacModule.h"
#include "DefaultConfigHondaHvac.h"

#include "Logger.h"        // for APLOGI / APLOGW / APLOGE
#include <algorithm>
#include <memory>

// Pull Panasonic's APLOG* templates into our namespace scope
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGI;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGW;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGE;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGD;


namespace honda {
namespace oem {
namespace modules {

namespace {
// HONDA_HVAC_SYNC value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_SYNC[] = {
    {0, 0}, // Off
    {1, 1}, // On
    {2, 2}, // Non-indication
    {3, 3}, // DEF display
};
// HONDA_HVAC_AC_ON value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_AC_ON[] = {
    {0, 0}, // Auto
    {1, 1}, // Off(Manual)
    {2, 2}, // On(Manual)
    {3, 3}, // Non-indication
};
// HONDA_HVAC_RECIRC value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_RECIRC[] = {
    {0, 0}, // REC
    {1, 1}, // FRE
    {2, 2}, // AUTO
    {3, 3}, // Non-indication
};
// HONDA_HVAC_MAXCOOL_ON value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_MAXCOOL_ON[] = {
    {0, 0}, // Off
    {1, 1}, // On
    {2, 2}, // Non-indication
};
// HONDA_HVAC_PERSONAL_ON value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_PERSONAL_ON[] = {
    {0, 0}, // Off
    {1, 1}, // On
    {2, 2}, // Non-indication
};
// HONDA_HVAC_ACVARIATION value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_ACVARIATION[] = {
    {0, 0}, // No defined
    {1, 1}, // Single A/C
    {2, 2}, // Dual A/C
    {3, 3}, // Manual A/C
};
// HONDA_HVAC_LHRH_DISP value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_LHRH_DISP[] = {
    {-1, -1}, // Non-indication
    {0, 0},   // LH
    {1, 1},   // RH
};
// HONDA_HVAC_FAN_UPDOWN value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_FAN_UPDOWN[] = {
    {1, 1},   // Air volume 1 step up
    {2, 2},   // Airflow 2-step UP
    {65, 65}, // Air volume 1 step DOWN
    {66, 66}, // Air volume 2 levels DOWN
};
// HONDA_HVAC_HEATEDMIRROR_FEATURE value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_HEATEDMIRROR_FEATURE[] = {
    {0, 0}, // Not equipped
    {1, 1}, // Equipped
};
// HONDA_HVAC_LASTINPUT value table (6 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_LASTINPUT[] = {
    {0, 0}, // FR air conditioner panel
    {1, 1}, // RR air conditioner panel
    {2, 2}, // DA
    {3, 3}, // Touch panel
    {4, 4}, // TCU
    {7, 7}, // Initial value/When no operation is performed/AUTO control
};
// HONDA_HCS_LASTINPUT value table (6 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HCS_LASTINPUT[] = {
    {0, 0}, // FR air conditioner panel
    {1, 1}, // RR air conditioner panel
    {2, 2}, // DA
    {3, 3}, // Touch panel
    {4, 4}, // TCU
    {7, 7}, // Initial value/When no operation is performed/AUTO control
};
// HONDA_HSW_LASTINPUT value table (6 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HSW_LASTINPUT[] = {
    {0, 0}, // Steering switch
    {1, 1}, // Unused
    {2, 2}, // DA (speech recognition)
    {3, 3}, // Touch panel
    {4, 4}, // TCU
    {7, 7}, // Initial value/When no operation is performed/AUTO control
};
// HONDA_HVAC_DEFROSTER value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_DEFROSTER[] = {
    {0, 0}, // Off
    {1, 1}, // On
    {2, 2}, // Non-indication
};
// HONDA_HVAC_STATE_FRFANAUTO value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_STATE_FRFANAUTO[] = {
    {0, 0}, // OFF
    {1, 1}, // ON
};
// HONDA_HVAC_STATE_MODEAUTO value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_STATE_MODEAUTO[] = {
    {0, 0}, // OFF
    {1, 1}, // ON
};
// HONDA_HVAC_STATE_RECFRSAUTO value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_STATE_RECFRSAUTO[] = {
    {0, 0}, // OFF
    {1, 1}, // ON
};
// HONDA_HVAC_STATE_HCSAUTO value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_STATE_HCSAUTO[] = {
    {0, 0}, // OFF
    {1, 1}, // ON
};
// HONDA_HVAC_STATE_HCSCOOPERATION value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HVAC_STATE_HCSCOOPERATION[] = {
    {0, 0}, // OFF
    {1, 1}, // ON
};
// HONDA_HCS_STATE_NOTIMER value table (8 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_HCS_STATE_NOTIMER[] = {
    {0, 0}, // Heat OFF
    {1, 1}, // High Heat
    {2, 2}, // Medium Heat
    {3, 3}, // Low Heat
    {4, 4}, // High Fan Coolong
    {5, 5}, // Medium Fan Coolong
    {6, 6}, // Low Fan Cooling
    {7, 7}, // Fan OFF
};
// HONDA_HVAC_SYSTEM_ON — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_SYSTEM_ON[] = {
    {"C_ACTIVE_AC = %u", 0, true},
};
// HONDA_HVAC_SILENTMODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_SILENTMODE[] = {
    {"C_SILENT = %u", 0, true},
};
// HONDA_HVAC_ION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_ION[] = {
    {"C_ION_AC = %u", 0, true},
};
// HONDA_HVAC_AUTO_ON — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_AUTO_ON[] = {
    {"C_FrFULLAUTO_AC = %u", 0, true},
};
// HONDA_HVAC_REAR_LOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_REAR_LOCK[] = {
    {"C_RRLOCK_AC = %u", 0, true},
};
// HONDA_HVAC_RAPID_HOT_ON — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RAPID_HOT_ON[] = {
    {"C_ACSEATDESIGN = %d", 0, false},        {"C_ACOPECOMMAND = %d", 1, false},
    {"C_ACOPEDATA = %d", 2, false},           {"C_ACTIVE_AC = %d", 3, false},
    {"C_RAPIDHOT_AVAIL_INFO = %d", 4, false},
};
// HONDA_HVAC_RECOMMEND_ON — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RECOMMEND_ON[] = {
    {"C_ACSEATDESIGN = %d", 0, false},
    {"C_ACOPECOMMAND = %d", 1, false},
    {"C_ACOPEDATA = %d", 2, false},
    {"C_ACTIVE_AC = %d", 3, false},
    {"C_RECOMMEND_AVAIL_INFO = %d", 4, false},
};
// HONDA_HVAC_RAPID_COOL_ON — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RAPID_COOL_ON[] = {
    {"C_ACSEATDESIGN = %d", 0, false},
    {"C_ACOPECOMMAND = %d", 1, false},
    {"C_ACOPEDATA = %d", 2, false},
    {"C_ACTIVE_AC = %d", 3, false},
    {"C_RAPIDCOOL_AVAIL_INFO = %d", 4, false},
};
// HONDA_HVAC_SYNC — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_SYNC[] = {
    {"C_SYNC_AC = %u", 0, true},
};
// HONDA_HVAC_AC_ON — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_AC_ON[] = {
    {"C_FRAC_AC = %u", 0, true},
};
// HONDA_HVAC_RECIRC — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RECIRC[] = {
    {"C_RECFRE_AC = %u", 0, true},
};
// HONDA_HVAC_MAXCOOL_ON — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_MAXCOOL_ON[] = {
    {"C_DrMAXCOOL_AC = %u", 0, true},
};
// HONDA_HVAC_PERSONAL_ON — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_PERSONAL_ON[] = {
    {"C_DrPERSONAL_AC = %u", 0, true},
};
// HONDA_HVAC_ACVARIATION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_ACVARIATION[] = {
    {"C_ACVARIATION = %u", 0, true},
};
// HONDA_HVAC_LHRH_DISP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_LHRH_DISP[] = {
    {"C_LHRH_DISP = %u", 0, true},
};
// HONDA_HVAC_FAN_UPDOWN — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_FAN_UPDOWN[] = {
    {"C_ACSEATDESIGN = %d", 0, false},
    {"C_ACOPECOMMAND = %d", 1, false},
    {"C_ACOPEDATA = %d", 2, false},
};
// HONDA_HVAC_SETTING_OPERATION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_SETTING_OPERATION[] = {
    {"C_ACSTATUS = %d", 0, false},
};
// HONDA_HVAC_HEATEDMIRROR_FEATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_HEATEDMIRROR_FEATURE[] = {
    {"HONDA_HVAC_HEATEDMIRROR_FEATURE = %u", 0, true},
};
// HONDA_HCS_HSW_STATE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_HSW_STATE[] = {
    {"C_HSW_STATE = %u", 0, true},
};
// HONDA_HVAC_TEMPVARIATION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_TEMPVARIATION[] = {
    {"C_TEMPVARIATION_AC = %u", 0, true},
};
// HONDA_HCS_VAR_FR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_VAR_FR[] = {
    {"HONDA_HCS_VAR_FR = %u", 0, true},
};
// HONDA_HCS_VAR_RR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_VAR_RR[] = {
    {"HONDA_HCS_VAR_RR = %u", 0, true},
};
// HONDA_SRS_DR_BELT_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SRS_DR_BELT_STATUS[] = {
    {"SRS_DR_BELT_STATUS_FD = %u", 0, true},
};
// HONDA_ELT_FEATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ELT_FEATURE[] = {
    {"HONDA_ELT_FEATURE = %u", 0, true},
};
// HONDA_HCS_ACTIVE_FR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_ACTIVE_FR[] = {
    {"ACTIVE_HCS = %u", 0, true},
};
// HONDA_HCS_ACTIVE_RR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_ACTIVE_RR[] = {
    {"ACTIVE_HCS_REAR = %u", 0, true},
};
// HONDA_HVAC_LIMITDISP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_LIMITDISP[] = {
    {"IMG_EMST12VPLMTSL = %u", 0, true},
};
// HONDA_HVAC_PM_FEATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_PM_FEATURE[] = {
    {"HONDA_HVAC_PM_FEATURE = %u", 0, true},
};
// HONDA_HVAC_PM_INDENSITY — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_PM_INDENSITY[] = {
    {"HVAC_PM_INDENSITY = %u", 0, true},
};
// HONDA_HVAC_CLEANAIR_STATE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_CLEANAIR_STATE[] = {
    {"HVAC_CLEANAIR_STATE = %u", 0, true},
};
// HONDA_HVAC_NAVI_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_NAVI_STATUS[] = {
    {"NAVI_STATUS_11FAB255 = %u", 0, true},
    {"NAVI_STATUS_05FAB255 = %u", 1, true},
};
// HONDA_HVAC_ION_VARIATION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_ION_VARIATION[] = {
    {"C_ION_VARIATION_AC = %u", 0, true},
};
// HONDA_HVAC_LEAVINGAC_STARTUP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_LEAVINGAC_STARTUP[] = {
    {"LEAVINGAC_STARTUP = %u", 0, true},
};
// HONDA_HVAC_LASTINPUT — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_LASTINPUT[] = {
    {"C_LASTINPUT_AC = %d", 0, false},
    {"C_ACTIVE_AC = %d", 1, false},
};
// HONDA_HCS_LASTINPUT — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_LASTINPUT[] = {
    {"C_LASTINPUT_HCS = %d", 0, false},
    {"C_ACTIVE_HCS = %d", 1, false},
};
// HONDA_HSW_LASTINPUT — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HSW_LASTINPUT[] = {
    {"C_LASTINPUT_HSW = %d", 0, false},
    {"C_ACTIVE_HSW = %d", 1, false},
    {"C_ACTIVE_AC = %d", 2, false},
};
// HONDA_HVAC_ACTIVE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_ACTIVE[] = {
    {"C_ACTIVE_AC = %d", 0, false},
};
// HONDA_HCS_ACTIVE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_ACTIVE[] = {
    {"C_ACTIVE_HCS = %d", 0, false},
};
// HONDA_HSW_ACTIVE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HSW_ACTIVE[] = {
    {"C_ACTIVE_HSW = %d", 0, false},
};
// HONDA_HVAC_FAN_SPEED — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_FAN_SPEED[] = {
    {"C_FRFAN_AC = %u", 0, true},
    {"C_RRFAN_AC = %u", 1, true},
};
// HONDA_HVAC_TEMPERATURE_VALUE — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_TEMPERATURE_VALUE[] = {
    {"C_DRTEMP_AC = %u", 0, true},
    {"C_ASTEMP_AC = %u", 1, true},
    {"C_05TEMPSTEP_AC = %u", 2, true},
    {"C_RRTEMP_AC = %u", 3, true},
};
// HONDA_HVAC_MODE — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_MODE[] = {
    {"CENTER_C_DRMODE_AC = %d", 0, false},
    {"CENTER_C_ASMODE_AC = %d", 1, false},
    {"CENTER_C_RRMODE_AC = %d", 2, false},
    {"CENTER_C_DRMODE_AC_ASIA = %d", 3, false},
};
// HONDA_HVAC_SEND_SUN_ANGLE — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_SEND_SUN_ANGLE[] = {
    {"C_SUNANGLERELI = %u", 0, true},
    {"C_SUNELEVANGLE = %u", 1, true},
    {"C_SUNAZIMANGLE = %u", 2, true},
};
// HONDA_HVAC_HCS_FEEDBACK — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_HCS_FEEDBACK[] = {
    {"C_DRHCS = %u", 0, true},
    {"C_ASHCS = %u", 1, true},
    {"C_HCSXX_XX_FB = %u", 2, true},
};
// HONDA_HVAC_TEMPERATURE_UPDOWN — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_TEMPERATURE_UPDOWN[] = {
    {"C_ACSEATDESIGN = %d", 0, false},
    {"C_ACOPECOMMAND = %d", 1, false},
    {"C_ACOPEDATA = %d", 2, false},
};
// HONDA_HVAC_AUTO_SET — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_AUTO_SET[] = {
    {"C_ACSEATDESIGN = %d", 0, false},
    {"C_ACOPECOMMAND = %d", 1, false},
    {"C_ACOPEDATA = %d", 2, false},
};
// HONDA_HVAC_RR_AUTO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RR_AUTO[] = {
    {"C_RRFULLAUTO_AC = %u", 0, true},
    {"C_RRFANAUTO_AC = %u", 1, true},
    {"C_RRMODEAUTO_AC = %u", 2, true},
};
// HONDA_HCS_HIP_STATE — HAPPI "Expected Log Output" (7 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_HIP_STATE[] = {
    {"C_DRHIP_STATE = %u", 0, true}, {"C_ASHIP_STATE = %u", 1, true},
    {"C_DRHIP_FP = %u", 2, true},    {"C_DRHIP_DP = %u", 3, true},
    {"C_DRHIP_AR = %u", 4, true},    {"C_ASHIP_FP = %u", 5, true},
    {"C_ASHIP_DP = %u", 6, true},
};
// HONDA_HCS_ELT_MODE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_ELT_MODE[] = {
    {"C_DRELTMODE_STATE = %u", 0, true},
    {"C_ASELTMODE_STATE = %u", 1, true},
};
// HONDA_HCS_SEAT_AUTO — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_SEAT_AUTO[] = {
    {"C_DRHCSAUTO = %u", 0, true},
    {"C_ASHCSAUTO = %u", 1, true},
};
// HONDA_HCS_RR_SEAT_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_RR_SEAT_STATUS[] = {
    {"C_HCS_RL = %u", 0, true},
    {"C_HCS_RR = %u", 1, true},
};
// HONDA_HVAC_RR_FUNC_FEATURE — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RR_FUNC_FEATURE[] = {
    {"C_RRLOCK_RR_FEATURE = %u", 0, true},
    {"C_POWER_RR_FEATURE = %u", 1, true},
    {"C_AUTO_RR_FEATURE = %u", 2, true},
    {"C_SETTEMP_RR_FEATURE = %u", 3, true},
    {"C_FAN_RR_FEATURE = %u", 4, true},
    {"C_MODE_RR_FEATURE = %u", 5, true},
};
// HONDA_HCS_EQUIP_FEATURE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_EQUIP_FEATURE[] = {
    {"C_FEATURE_HIP = %u", 0, true},
    {"C_FEATURE_HSW = %u", 1, true},
};
// HONDA_HVAC_AC_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_AC_STATUS[] = {
    {"C_DRHIP_STATE = %u", 0, true},
    {"XXX = %u", 1, true},
};
// HONDA_HVAC_CALU_TAO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_CALU_TAO[] = {
    {"C_AC_DISP_CALU_FRDR_TAO = %u", 0, true},
    {"C_AC_DISP_CALU_FRAS_TAO = %u", 1, true},
    {"C_AC_DISP_CALU_RR_TAO = %u", 2, true},
};
// HONDA_HVAC_TARGET_TAO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_TARGET_TAO[] = {
    {"C_AC_DISP_TARGET_FRDR_TAO = %u", 0, true},
    {"C_AC_DISP_TARGET_FRAS_TAO = %u", 1, true},
    {"C_AC_DISP_TARGET_RR_TAO = %u", 2, true},
};
// HONDA_HVAC_PRED_TAO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_PRED_TAO[] = {
    {"C_AC_DISP_PRED_FRDR_TAO = %u", 0, true},
    {"C_AC_DISP_PRED_FRAS_TAO = %u", 1, true},
    {"C_AC_DISP_PRED_RR_TAO = %u", 2, true},
};
// HONDA_HVAC_FR_AUTO — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_FR_AUTO[] = {
    {"C_FRFANAUTO_AC = %u", 0, true},  {"C_DRMODEAUTO_AC = %u", 1, true},
    {"C_ASMODEAUTO_AC = %u", 2, true}, {"C_DRTEMPAUTO_AC = %u", 3, true},
    {"C_RECFRSAUTO_AC = %u", 4, true},
};
// HONDA_ELT_SET_MTRACT_OFFSET — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ELT_SET_MTRACT_OFFSET[] = {
    {"C_LMTRACT_H_OFFSET = %u", 0, true},
    {"C_LMTRACT_B_OFFSET = %u", 1, true},
    {"C_CLMTRACT_H_OFFSET = %u", 2, true},
    {"C_CLMTRACT_B_OFFSET = %u", 3, true},
    {"C_CRMTRACT_H_OFFSET = %u", 4, true},
    {"C_CRMTRACT_B_OFFSET = %u", 5, true},
    {"C_RMTRACT_H_OFFSET = %u", 6, true},
    {"C_RMTRACT_B_OFFSET = %u", 7, true},
};
// HONDA_ELT_STATE — HAPPI "Expected Log Output" (14 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ELT_STATE[] = {
    {"C_LELTFAN_STATE = %u", 0, true},
    {"C_LMTRACT_H_STATE = %u", 1, true},
    {"C_LMTRACT_B_STATE = %u", 2, true},
    {"C_CLELTFAN_STATE = %u", 3, true},
    {"C_CLMTRACT_H_STATE = %u", 4, true},
    {"C_CLMTRACT_B_STATE = %u", 5, true},
    {"C_CRELTFAN_STATE = %u", 6, true},
    {"C_CRMTRACT_H_STATE = %u", 7, true},
    {"C_CRMTRACT_B_STATE = %u", 8, true},
    {"C_RELTFAN_STATE = %u", 9, true},
    {"C_RMTRACT_H_STATE = %u", 10, true},
    {"C_RMTRACT_B_STATE = %u", 11, true},
    {"C_ELT_INITIALIZE_STATE = %u", 12, true},
    {"C_LELT_OPENCLOSE_STATE = %u", 13, true},
};
// HONDA_HVAC_PERSONAL_ACSET — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_PERSONAL_ACSET[] = {
    {"C_TXTYPE_INFO = %d", 0, false}, {"C_MAXCOOL_INFO = %d", 1, false},
    {"C_DRTEMP_SET = %d", 2, false},  {"C_ASTEMP_SET = %d", 3, false},
    {"C_FRFAN_SET = %d", 4, false},   {"C_SYNC_SET = %d", 5, false},
    {"C_DRMODE_SET = %d", 6, false},  {"C_RECFRE_SET = %d", 7, false},
};
// HONDA_HCS_FEATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_FEATURE[] = {
    {"C_VAR_HCS = %d", 0, false},
};
// HONDA_HSW_FEATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HSW_FEATURE[] = {
    {"C_FEATURE_HSW = %d", 0, false},
};
// HONDA_HVAC_MAX_COOL_FEATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_MAX_COOL_FEATURE[] = {
    {"C_MAXAC_AVAIL_INFO = %d", 0, false},
};
// HONDA_HVAC_PERSONAL_ACSET_RR — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_PERSONAL_ACSET_RR[] = {
    {"C_RRTEMP_SET = %d", 0, false}, {"C_RRFAN_SET = %d", 1, false},
    {"C_RRMODE_SET = %d", 2, false}, {"C_RRLOCK_SET = %d", 3, false},
    {"C_ACTIVE_AC = %d", 4, false},
};
// HONDA_HVAC_RR_FEATURE — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RR_FEATURE[] = {
    {"C_RRLOCK_RR_FEATURE = %d", 0, false},
    {"C_POWER_RR_FEATURE = %d", 1, false},
    {"C_AUTO_RR_FEATURE = %d", 2, false},
    {"C_SETTEMP_RR_FEATURE = %d", 3, false},
    {"C_FAN_RR_FEATURE = %d", 4, false},
    {"C_MODE_RR_FEATURE = %d", 5, false},
};
// HONDA_HVAC_PERSONAL_ACSET_WITH_RR — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_PERSONAL_ACSET_WITH_RR[] = {
    {"NAVI_C_MAXCOOL_INFO_05F99C55 = %d", 0, false},
    {"NAVI_C_DRTEMP_SET_05F99C55 = %d", 1, false},
    {"NAVI_C_ASTEMP_SET_05F99C55 = %d", 2, false},
    {"NAVI_C_FRFAN_SET_05F99C55 = %d", 3, false},
    {"NAVI_C_SYNC_SET_05F99C55 = %d", 4, false},
    {"NAVI_C_DRMODE_SET_05F99C55 = %d", 5, false},
    {"NAVI_C_RECFRE_SET_05F99C55 = %d", 6, false},
    {"NAVI_C_DRHCS_SET_05F99C55 = %d", 7, false},
};
// HONDA_HVAC_SET_PARAM_OPERATION — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_SET_PARAM_OPERATION[] = {
    {"Operation = %u", 0, true},
    {"Value = %u", 1, true},
};
// HONDA_HVAC_SET_PARAM_RR_OPERATION — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_SET_PARAM_RR_OPERATION[] = {
    {"Operation = %u", 0, true},
    {"Value = %u", 1, true},
};
// HONDA_ELT_MODE_SET_OPERATION — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ELT_MODE_SET_OPERATION[] = {
    {"Operation = %u", 0, true},
    {"Value = %u", 1, true},
};
// HONDA_ELT_SET_OPENCLOSE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ELT_SET_OPENCLOSE[] = {
    {"Operation = %u", 0, true},
    {"Value = %u", 1, true},
};
// HONDA_HVAC_DEFROSTER — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_DEFROSTER[] = {
    {"C_FRDEF_AC = %u", 0, true},
    {"C_RRDEF_AC = %u", 1, true},
};
// HONDA_HVAC_RRLOCK_ON — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_RRLOCK_ON[] = {
    {"C_ACSEATDESIGN = %d", 0, false},      {"C_ACOPECOMMAND = %d", 1, false},
    {"C_ACOPEDATA = %d", 2, false},         {"C_RRLOCK_AC = %d", 3, false},
    {"C_RRLOCK_AVAIL_INFO = %d", 4, false}, {"C_ACTIVE_AC = %d", 5, false},
};
// HONDA_HVAC_STATE_FRFANAUTO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_STATE_FRFANAUTO[] = {
    {"C_FrFANAUTO_AC = %d", 0, false},
    {"C_ACTIVE_AC = %d", 1, false},
    {"C_RRFANAUTO_AC = %d", 2, false},
};
// HONDA_HVAC_STATE_MODEAUTO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_STATE_MODEAUTO[] = {
    {"C_DrMODEAUTO_AC = %d", 0, false},
    {"C_AsMODEAUTO_AC = %d", 1, false},
    {"C_ACTIVE_AC = %d", 2, false},
};
// HONDA_HVAC_STATE_RECFRSAUTO — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_STATE_RECFRSAUTO[] = {
    {"C_RECFRSAUTO_AC = %d", 0, false},
    {"C_ACTIVE_AC = %d", 1, false},
};
// HONDA_HVAC_STATE_HCSAUTO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_STATE_HCSAUTO[] = {
    {"C_DRHCSAUTO = %d", 0, false},
    {"C_ASHCSAUTO = %d", 1, false},
    {"C_ACTIVE_HCS = %d", 2, false},
};
// HONDA_HVAC_STATE_HCSCOOPERATION — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_STATE_HCSCOOPERATION[] = {
    {"C_DRAUTO_REQ = %d", 0, false},
    {"C_ASAUTO_REQ = %d", 1, false},
    {"C_ACTIVE_AC = %d", 2, false},
};
// HONDA_HCS_STATE_NOTIMER — HAPPI "Expected Log Output" (7 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HCS_STATE_NOTIMER[] = {
    {"C_DRHCS = %d", 0, false},         {"C_ASHCS = %d", 1, false},
    {"C_DRHCS_NOTIMER = %d", 2, false}, {"C_ASHCS_NOTIMER = %d", 3, false},
    {"C_ACTIVE_HCS = %d", 4, false},    {"C_HCS_AVAIL_INFO = %d", 5, false},
    {"C_VAR_HCS = %d", 6, false},
};
// HONDA_HVAC_STATE_DR_AS_AC — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HVAC_STATE_DR_AS_AC[] = {
    {"C_DrMAXCOOL_AC = %d", 0, false},
    {"C_AsMAXCOOL_AC = %d", 1, false},
    {"C_ACTIVE_AC = %d", 2, false},
};

// HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR[] = {
    {"HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS[] = {
    {"HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI[] = {
    {"HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL[] = {
    {"HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL[] = {
    {"HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_AUTO_ACL — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL[] = {
    {"HONDA_CUSTOMIZE_HVAC_AUTO_ACL(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_CLEAN_AIR — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR[] = {
    {"HONDA_CUSTOMIZE_HVAC_CLEAN_AIR(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR[] = {
    {"HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC[] = {
    {"HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE[] = {
    {"HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER[] = {
    {"HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER[] = {
    {"HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER[] = {
    {"HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER[] = {
    {"HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV[] = {
    {"HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET[] = {
    {"HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE — HAPPI "Expected Log Output" (1 row).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE[] = {
    {"HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE(v=%d)", 0, false},
};
// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2110013F), // HONDA_METER_TMRAC_ONOFF
    static_cast<int32_t>(0x21200107), // HONDA_HVAC_SYSTEM_ON
    static_cast<int32_t>(0x21200108), // HONDA_HVAC_SILENTMODE
    static_cast<int32_t>(0x21200118), // HONDA_HVAC_ION
    static_cast<int32_t>(0x2120011C), // HONDA_HVAC_AUTO_ON
    static_cast<int32_t>(0x2120011E), // HONDA_HVAC_REAR_LOCK
    static_cast<int32_t>(0x2120B044), // HONDA_HVAC_RAPID_HOT_ON
    static_cast<int32_t>(0x2120B045), // HONDA_HVAC_RECOMMEND_ON
    static_cast<int32_t>(0x2120B051), // HONDA_HVAC_RAPID_COOL_ON
    static_cast<int32_t>(0x21400102), // HONDA_HVAC_SYNC
    static_cast<int32_t>(0x21400104), // HONDA_HVAC_AC_ON
    static_cast<int32_t>(0x21400105), // HONDA_HVAC_RECIRC
    static_cast<int32_t>(0x2140010C), // HONDA_HVAC_MAXCOOL_ON
    static_cast<int32_t>(0x2140010D), // HONDA_HVAC_PERSONAL_ON
    static_cast<int32_t>(0x2140010F), // HONDA_HVAC_ACVARIATION
    static_cast<int32_t>(0x21400110), // HONDA_HVAC_LHRH_DISP
    static_cast<int32_t>(0x21400112), // HONDA_HVAC_FAN_UPDOWN
    static_cast<int32_t>(0x21400116), // HONDA_HVAC_SETTING_OPERATION
    static_cast<int32_t>(0x2140011A), // HONDA_HVAC_HEATEDMIRROR_FEATURE
    static_cast<int32_t>(0x21400122), // HONDA_HCS_HSW_STATE
    static_cast<int32_t>(0x21400127), // HONDA_HVAC_TEMPVARIATION
    static_cast<int32_t>(0x2140012A), // HONDA_HCS_VAR_FR
    static_cast<int32_t>(0x2140012B), // HONDA_HCS_VAR_RR
    static_cast<int32_t>(0x2140012D), // HONDA_SRS_DR_BELT_STATUS
    static_cast<int32_t>(0x21400132), // HONDA_ELT_FEATURE
    static_cast<int32_t>(0x21400136), // HONDA_HCS_ACTIVE_FR
    static_cast<int32_t>(0x21400137), // HONDA_HCS_ACTIVE_RR
    static_cast<int32_t>(0x21400138), // HONDA_HVAC_LIMITDISP
    static_cast<int32_t>(0x21400139), // HONDA_HVAC_PM_FEATURE
    static_cast<int32_t>(0x2140013A), // HONDA_HVAC_PM_INDENSITY
    static_cast<int32_t>(0x2140013B), // HONDA_HVAC_CLEANAIR_STATE
    static_cast<int32_t>(0x2140013C), // HONDA_HVAC_NAVI_STATUS
    static_cast<int32_t>(0x2140013D), // HONDA_HVAC_ION_VARIATION
    static_cast<int32_t>(0x2140013E), // HONDA_HVAC_LEAVINGAC_STARTUP
    static_cast<int32_t>(0x21400140), // HONDA_HVAC_DEICER_EQUIP_INFO
    static_cast<int32_t>(0x21400141), // HONDA_HVAC_REAR_DEF_EQUIP_INFO
    static_cast<int32_t>(0x21400142), // HONDA_HVAC_GET_DEICER
    static_cast<int32_t>(0x21400143), // HONDA_HVAC_SET_DEICER_SW
    static_cast<int32_t>(0x2140B040), // HONDA_HVAC_LASTINPUT
    static_cast<int32_t>(0x2140B041), // HONDA_HCS_LASTINPUT
    static_cast<int32_t>(0x2140B042), // HONDA_HSW_LASTINPUT
    static_cast<int32_t>(0x2140B04C), // HONDA_HVAC_ACTIVE
    static_cast<int32_t>(0x2140B04D), // HONDA_HCS_ACTIVE
    static_cast<int32_t>(0x2140B04E), // HONDA_HSW_ACTIVE
    static_cast<int32_t>(0x2140B059), // HONDA_HVAC_ASIA_MODE
    static_cast<int32_t>(0x2140B05A), // HONDA_HVAC_ASIA_MODE_FEATURE
    static_cast<int32_t>(0x21410100), // HONDA_HVAC_FAN_SPEED
    static_cast<int32_t>(0x21410101), // HONDA_HVAC_TEMPERATURE_VALUE
    static_cast<int32_t>(0x21410103), // HONDA_HVAC_MODE
    static_cast<int32_t>(0x21410109), // HONDA_HVAC_SEND_SUN_ANGLE
    static_cast<int32_t>(0x2141010A), // HONDA_HVAC_SUN_ANGLE
    static_cast<int32_t>(0x2141010B), // HONDA_HVAC_FEEDBACK
    static_cast<int32_t>(0x2141010E), // HONDA_HVAC_HCS_FEEDBACK
    static_cast<int32_t>(0x21410111), // HONDA_HVAC_TEMPERATURE_UPDOWN
    static_cast<int32_t>(0x21410113), // HONDA_HVAC_AUTO_SET
    static_cast<int32_t>(0x2141011B), // HONDA_SFD_RECOM_TARGET_TEMP
    static_cast<int32_t>(0x2141011D), // HONDA_HVAC_CURRENT_TEMP
    static_cast<int32_t>(0x21410121), // HONDA_HVAC_RR_AUTO
    static_cast<int32_t>(0x21410123), // HONDA_HCS_HIP_STATE
    static_cast<int32_t>(0x21410124), // HONDA_HCS_ELT_MODE
    static_cast<int32_t>(0x21410125), // HONDA_HCS_SEAT_AUTO
    static_cast<int32_t>(0x21410126), // HONDA_HCS_RR_SEAT_STATUS
    static_cast<int32_t>(0x21410128), // HONDA_HVAC_RR_FUNC_FEATURE
    static_cast<int32_t>(0x21410129), // HONDA_HCS_EQUIP_FEATURE
    static_cast<int32_t>(0x2141012C), // HONDA_HVAC_AC_STATUS
    static_cast<int32_t>(0x2141012E), // HONDA_HVAC_CALU_TAO
    static_cast<int32_t>(0x2141012F), // HONDA_HVAC_TARGET_TAO
    static_cast<int32_t>(0x21410130), // HONDA_HVAC_PRED_TAO
    static_cast<int32_t>(0x21410131), // HONDA_HVAC_FR_AUTO
    static_cast<int32_t>(0x21410133), // HONDA_ELT_SET_MTRACT_OFFSET
    static_cast<int32_t>(0x21410135), // HONDA_ELT_STATE
    static_cast<int32_t>(0x2141B043), // HONDA_HVAC_PERSONAL_ACSET
    static_cast<int32_t>(0x2141B04F), // HONDA_HCS_FEATURE
    static_cast<int32_t>(0x2141B050), // HONDA_HSW_FEATURE
    static_cast<int32_t>(0x2141B052), // HONDA_HVAC_MAX_COOL_FEATURE
    static_cast<int32_t>(0x2141B054), // HONDA_HVAC_PERSONAL_ACSET_RR
    static_cast<int32_t>(0x2141B055), // HONDA_HVAC_RR_FEATURE
    static_cast<int32_t>(0x2141B057), // HONDA_HVAC_PERSONAL_ACSET_WITH_RR
    static_cast<int32_t>(0x2141B058), // HONDA_HVAC_STATE_DR_AS_HIP
    static_cast<int32_t>(0x21700114), // HONDA_HVAC_SET_TOGGLE_OPERATION
    static_cast<int32_t>(0x21700115), // HONDA_HVAC_SET_PARAM_OPERATION
    static_cast<int32_t>(0x2170011F), // HONDA_HVAC_SET_PARAM_RR_OPERATION
    static_cast<int32_t>(0x21700120), // HONDA_ELT_MODE_SET_OPERATION
    static_cast<int32_t>(0x21700134), // HONDA_ELT_SET_OPENCLOSE
    static_cast<int32_t>(0x21705400), // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR
    static_cast<int32_t>(0x21705401), // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET
    static_cast<int32_t>(0x21705402), // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS
    static_cast<int32_t>(0x21705403), // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET
    static_cast<int32_t>(0x21705404), // HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI
    static_cast<int32_t>(0x21705405), // HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET
    static_cast<int32_t>(0x21705406), // HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI
    static_cast<int32_t>(0x21705407), // HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET
    static_cast<int32_t>(
        0x21705408), // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL
    static_cast<int32_t>(
        0x21705409), // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET
    static_cast<int32_t>(
        0x2170540A), // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL
    static_cast<int32_t>(
        0x2170540B), // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET
    static_cast<int32_t>(
        0x2170540C), // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST
    static_cast<int32_t>(
        0x2170540D), // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET
    static_cast<int32_t>(
        0x2170540E), // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL
    static_cast<int32_t>(
        0x2170540F), // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET
    static_cast<int32_t>(
        0x21705410), // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL
    static_cast<int32_t>(
        0x21705411), // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET
    static_cast<int32_t>(0x21705412), // HONDA_CUSTOMIZE_HVAC_AUTO_ACL
    static_cast<int32_t>(0x21705413), // HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET
    static_cast<int32_t>(0x21705414), // HONDA_CUSTOMIZE_HVAC_CLEAN_AIR
    static_cast<int32_t>(0x21705415), // HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET
    static_cast<int32_t>(
        0x21705416), // HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR
    static_cast<int32_t>(
        0x21705417), // HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET
    static_cast<int32_t>(0x21705418), // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC
    static_cast<int32_t>(
        0x21705419), // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET
    static_cast<int32_t>(
        0x2170541A), // HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE
    static_cast<int32_t>(
        0x2170541B), // HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET
    static_cast<int32_t>(0x2170541C), // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER
    static_cast<int32_t>(
        0x2170541D), // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET
    static_cast<int32_t>(
        0x2170541E), // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER
    static_cast<int32_t>(
        0x2170541F), // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET
    static_cast<int32_t>(
        0x21705420), // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER
    static_cast<int32_t>(
        0x21705421), // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET
    static_cast<int32_t>(
        0x21705422), // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER
    static_cast<int32_t>(
        0x21705423), // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET
    static_cast<int32_t>(
        0x21705424), // HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV
    static_cast<int32_t>(
        0x21705425), // HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET
    static_cast<int32_t>(0x2170542C), // HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE
    static_cast<int32_t>(0x23400106), // HONDA_HVAC_DEFROSTER
    static_cast<int32_t>(0x2520B056), // HONDA_HVAC_RRLOCK_ON
    static_cast<int32_t>(0x2540B046), // HONDA_HVAC_STATE_FRFANAUTO
    static_cast<int32_t>(0x2540B047), // HONDA_HVAC_STATE_MODEAUTO
    static_cast<int32_t>(0x2540B048), // HONDA_HVAC_STATE_RECFRSAUTO
    static_cast<int32_t>(0x2540B049), // HONDA_HVAC_STATE_HCSAUTO
    static_cast<int32_t>(0x2540B04B), // HONDA_HVAC_STATE_HCSCOOPERATION
    static_cast<int32_t>(0x2540B053), // HONDA_HCS_STATE_NOTIMER
    static_cast<int32_t>(0x2541B04A), // HONDA_HVAC_STATE_DR_AS_AC
};
constexpr std::size_t kManagedIdCount =
    sizeof(kManagedIds) / sizeof(kManagedIds[0]);

const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2110013F);
      b.name = "HONDA_METER_TMRAC_ONOFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200107);
      b.name = "HONDA_HVAC_SYSTEM_ON";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_SYSTEM_ON;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_SYSTEM_ON) /
                         sizeof(kLog_HONDA_HVAC_SYSTEM_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200108);
      b.name = "HONDA_HVAC_SILENTMODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_SILENTMODE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_SILENTMODE) /
                         sizeof(kLog_HONDA_HVAC_SILENTMODE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200118);
      b.name = "HONDA_HVAC_ION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_ION;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_ION) / sizeof(kLog_HONDA_HVAC_ION[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120011C);
      b.name = "HONDA_HVAC_AUTO_ON";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_AUTO_ON;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_AUTO_ON) / sizeof(kLog_HONDA_HVAC_AUTO_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120011E);
      b.name = "HONDA_HVAC_REAR_LOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_REAR_LOCK;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_REAR_LOCK) /
                         sizeof(kLog_HONDA_HVAC_REAR_LOCK[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B044);
      b.name = "HONDA_HVAC_RAPID_HOT_ON";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_RAPID_HOT_ON;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_RAPID_HOT_ON) /
                         sizeof(kLog_HONDA_HVAC_RAPID_HOT_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B045);
      b.name = "HONDA_HVAC_RECOMMEND_ON";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_RECOMMEND_ON;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_RECOMMEND_ON) /
                         sizeof(kLog_HONDA_HVAC_RECOMMEND_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B051);
      b.name = "HONDA_HVAC_RAPID_COOL_ON";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_RAPID_COOL_ON;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_RAPID_COOL_ON) /
                         sizeof(kLog_HONDA_HVAC_RAPID_COOL_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400102);
      b.name = "HONDA_HVAC_SYNC";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_SYNC;
      b.valueTableCount =
          sizeof(kVt_HONDA_HVAC_SYNC) / sizeof(kVt_HONDA_HVAC_SYNC[0]);
      b.logOutputs = kLog_HONDA_HVAC_SYNC;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_SYNC) / sizeof(kLog_HONDA_HVAC_SYNC[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400104);
      b.name = "HONDA_HVAC_AC_ON";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_AC_ON;
      b.valueTableCount =
          sizeof(kVt_HONDA_HVAC_AC_ON) / sizeof(kVt_HONDA_HVAC_AC_ON[0]);
      b.logOutputs = kLog_HONDA_HVAC_AC_ON;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_AC_ON) / sizeof(kLog_HONDA_HVAC_AC_ON[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400105);
      b.name = "HONDA_HVAC_RECIRC";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_RECIRC;
      b.valueTableCount =
          sizeof(kVt_HONDA_HVAC_RECIRC) / sizeof(kVt_HONDA_HVAC_RECIRC[0]);
      b.logOutputs = kLog_HONDA_HVAC_RECIRC;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_RECIRC) / sizeof(kLog_HONDA_HVAC_RECIRC[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140010C);
      b.name = "HONDA_HVAC_MAXCOOL_ON";
      b.transport = Transport::IPC_OTHER;
      b.valueTable = kVt_HONDA_HVAC_MAXCOOL_ON;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_MAXCOOL_ON) /
                          sizeof(kVt_HONDA_HVAC_MAXCOOL_ON[0]);
      b.logOutputs = kLog_HONDA_HVAC_MAXCOOL_ON;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_MAXCOOL_ON) /
                         sizeof(kLog_HONDA_HVAC_MAXCOOL_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140010D);
      b.name = "HONDA_HVAC_PERSONAL_ON";
      b.transport = Transport::IPC_OTHER;
      b.valueTable = kVt_HONDA_HVAC_PERSONAL_ON;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_PERSONAL_ON) /
                          sizeof(kVt_HONDA_HVAC_PERSONAL_ON[0]);
      b.logOutputs = kLog_HONDA_HVAC_PERSONAL_ON;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_PERSONAL_ON) /
                         sizeof(kLog_HONDA_HVAC_PERSONAL_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140010F);
      b.name = "HONDA_HVAC_ACVARIATION";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_ACVARIATION;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_ACVARIATION) /
                          sizeof(kVt_HONDA_HVAC_ACVARIATION[0]);
      b.logOutputs = kLog_HONDA_HVAC_ACVARIATION;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_ACVARIATION) /
                         sizeof(kLog_HONDA_HVAC_ACVARIATION[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400110);
      b.name = "HONDA_HVAC_LHRH_DISP";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_LHRH_DISP;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_LHRH_DISP) /
                          sizeof(kVt_HONDA_HVAC_LHRH_DISP[0]);
      b.logOutputs = kLog_HONDA_HVAC_LHRH_DISP;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_LHRH_DISP) /
                         sizeof(kLog_HONDA_HVAC_LHRH_DISP[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400112);
      b.name = "HONDA_HVAC_FAN_UPDOWN";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_FAN_UPDOWN;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_FAN_UPDOWN) /
                          sizeof(kVt_HONDA_HVAC_FAN_UPDOWN[0]);
      b.logOutputs = kLog_HONDA_HVAC_FAN_UPDOWN;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_FAN_UPDOWN) /
                         sizeof(kLog_HONDA_HVAC_FAN_UPDOWN[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400116);
      b.name = "HONDA_HVAC_SETTING_OPERATION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_SETTING_OPERATION;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_SETTING_OPERATION) /
                         sizeof(kLog_HONDA_HVAC_SETTING_OPERATION[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140011A);
      b.name = "HONDA_HVAC_HEATEDMIRROR_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_HEATEDMIRROR_FEATURE;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_HEATEDMIRROR_FEATURE) /
                          sizeof(kVt_HONDA_HVAC_HEATEDMIRROR_FEATURE[0]);
      b.logOutputs = kLog_HONDA_HVAC_HEATEDMIRROR_FEATURE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_HEATEDMIRROR_FEATURE) /
                         sizeof(kLog_HONDA_HVAC_HEATEDMIRROR_FEATURE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400122);
      b.name = "HONDA_HCS_HSW_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_HSW_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_HSW_STATE) /
                         sizeof(kLog_HONDA_HCS_HSW_STATE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400127);
      b.name = "HONDA_HVAC_TEMPVARIATION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_TEMPVARIATION;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_TEMPVARIATION) /
                         sizeof(kLog_HONDA_HVAC_TEMPVARIATION[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140012A);
      b.name = "HONDA_HCS_VAR_FR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_VAR_FR;
      b.logOutputCount =
          sizeof(kLog_HONDA_HCS_VAR_FR) / sizeof(kLog_HONDA_HCS_VAR_FR[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140012B);
      b.name = "HONDA_HCS_VAR_RR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_VAR_RR;
      b.logOutputCount =
          sizeof(kLog_HONDA_HCS_VAR_RR) / sizeof(kLog_HONDA_HCS_VAR_RR[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140012D);
      b.name = "HONDA_SRS_DR_BELT_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SRS_DR_BELT_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_SRS_DR_BELT_STATUS) /
                         sizeof(kLog_HONDA_SRS_DR_BELT_STATUS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400132);
      b.name = "HONDA_ELT_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ELT_FEATURE;
      b.logOutputCount =
          sizeof(kLog_HONDA_ELT_FEATURE) / sizeof(kLog_HONDA_ELT_FEATURE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400136);
      b.name = "HONDA_HCS_ACTIVE_FR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_ACTIVE_FR;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_ACTIVE_FR) /
                         sizeof(kLog_HONDA_HCS_ACTIVE_FR[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400137);
      b.name = "HONDA_HCS_ACTIVE_RR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_ACTIVE_RR;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_ACTIVE_RR) /
                         sizeof(kLog_HONDA_HCS_ACTIVE_RR[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400138);
      b.name = "HONDA_HVAC_LIMITDISP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_LIMITDISP;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_LIMITDISP) /
                         sizeof(kLog_HONDA_HVAC_LIMITDISP[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400139);
      b.name = "HONDA_HVAC_PM_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_PM_FEATURE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_PM_FEATURE) /
                         sizeof(kLog_HONDA_HVAC_PM_FEATURE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140013A);
      b.name = "HONDA_HVAC_PM_INDENSITY";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_PM_INDENSITY;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_PM_INDENSITY) /
                         sizeof(kLog_HONDA_HVAC_PM_INDENSITY[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140013B);
      b.name = "HONDA_HVAC_CLEANAIR_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_CLEANAIR_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_CLEANAIR_STATE) /
                         sizeof(kLog_HONDA_HVAC_CLEANAIR_STATE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140013C);
      b.name = "HONDA_HVAC_NAVI_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_NAVI_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_NAVI_STATUS) /
                         sizeof(kLog_HONDA_HVAC_NAVI_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140013D);
      b.name = "HONDA_HVAC_ION_VARIATION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_ION_VARIATION;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_ION_VARIATION) /
                         sizeof(kLog_HONDA_HVAC_ION_VARIATION[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140013E);
      b.name = "HONDA_HVAC_LEAVINGAC_STARTUP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_LEAVINGAC_STARTUP;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_LEAVINGAC_STARTUP) /
                         sizeof(kLog_HONDA_HVAC_LEAVINGAC_STARTUP[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400140);
      b.name = "HONDA_HVAC_DEICER_EQUIP_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400141);
      b.name = "HONDA_HVAC_REAR_DEF_EQUIP_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400142);
      b.name = "HONDA_HVAC_GET_DEICER";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400143);
      b.name = "HONDA_HVAC_SET_DEICER_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B040);
      b.name = "HONDA_HVAC_LASTINPUT";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_LASTINPUT;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_LASTINPUT) /
                          sizeof(kVt_HONDA_HVAC_LASTINPUT[0]);
      b.logOutputs = kLog_HONDA_HVAC_LASTINPUT;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_LASTINPUT) /
                         sizeof(kLog_HONDA_HVAC_LASTINPUT[0]);
      b.initialValue = 7;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B041);
      b.name = "HONDA_HCS_LASTINPUT";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HCS_LASTINPUT;
      b.valueTableCount =
          sizeof(kVt_HONDA_HCS_LASTINPUT) / sizeof(kVt_HONDA_HCS_LASTINPUT[0]);
      b.logOutputs = kLog_HONDA_HCS_LASTINPUT;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_LASTINPUT) /
                         sizeof(kLog_HONDA_HCS_LASTINPUT[0]);
      b.initialValue = 7;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B042);
      b.name = "HONDA_HSW_LASTINPUT";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HSW_LASTINPUT;
      b.valueTableCount =
          sizeof(kVt_HONDA_HSW_LASTINPUT) / sizeof(kVt_HONDA_HSW_LASTINPUT[0]);
      b.logOutputs = kLog_HONDA_HSW_LASTINPUT;
      b.logOutputCount = sizeof(kLog_HONDA_HSW_LASTINPUT) /
                         sizeof(kLog_HONDA_HSW_LASTINPUT[0]);
      b.initialValue = 7;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B04C);
      b.name = "HONDA_HVAC_ACTIVE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_ACTIVE;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_ACTIVE) / sizeof(kLog_HONDA_HVAC_ACTIVE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B04D);
      b.name = "HONDA_HCS_ACTIVE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_ACTIVE;
      b.logOutputCount =
          sizeof(kLog_HONDA_HCS_ACTIVE) / sizeof(kLog_HONDA_HCS_ACTIVE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B04E);
      b.name = "HONDA_HSW_ACTIVE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HSW_ACTIVE;
      b.logOutputCount =
          sizeof(kLog_HONDA_HSW_ACTIVE) / sizeof(kLog_HONDA_HSW_ACTIVE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B059);
      b.name = "HONDA_HVAC_ASIA_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B05A);
      b.name = "HONDA_HVAC_ASIA_MODE_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410100);
      b.name = "HONDA_HVAC_FAN_SPEED";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_FAN_SPEED;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_FAN_SPEED) /
                         sizeof(kLog_HONDA_HVAC_FAN_SPEED[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410101);
      b.name = "HONDA_HVAC_TEMPERATURE_VALUE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_TEMPERATURE_VALUE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_TEMPERATURE_VALUE) /
                         sizeof(kLog_HONDA_HVAC_TEMPERATURE_VALUE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410103);
      b.name = "HONDA_HVAC_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_MODE;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_MODE) / sizeof(kLog_HONDA_HVAC_MODE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410109);
      b.name = "HONDA_HVAC_SEND_SUN_ANGLE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_SEND_SUN_ANGLE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_SEND_SUN_ANGLE) /
                         sizeof(kLog_HONDA_HVAC_SEND_SUN_ANGLE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0};
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141010A);
      b.name = "HONDA_HVAC_SUN_ANGLE";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141010B);
      b.name = "HONDA_HVAC_FEEDBACK";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141010E);
      b.name = "HONDA_HVAC_HCS_FEEDBACK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_HCS_FEEDBACK;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_HCS_FEEDBACK) /
                         sizeof(kLog_HONDA_HVAC_HCS_FEEDBACK[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410111);
      b.name = "HONDA_HVAC_TEMPERATURE_UPDOWN";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_TEMPERATURE_UPDOWN;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_TEMPERATURE_UPDOWN) /
                         sizeof(kLog_HONDA_HVAC_TEMPERATURE_UPDOWN[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410113);
      b.name = "HONDA_HVAC_AUTO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_AUTO_SET;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_AUTO_SET) /
                         sizeof(kLog_HONDA_HVAC_AUTO_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141011B);
      b.name = "HONDA_SFD_RECOM_TARGET_TEMP";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141011D);
      b.name = "HONDA_HVAC_CURRENT_TEMP";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 253;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410121);
      b.name = "HONDA_HVAC_RR_AUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_RR_AUTO;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_RR_AUTO) / sizeof(kLog_HONDA_HVAC_RR_AUTO[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410123);
      b.name = "HONDA_HCS_HIP_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_HIP_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_HIP_STATE) /
                         sizeof(kLog_HONDA_HCS_HIP_STATE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410124);
      b.name = "HONDA_HCS_ELT_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_ELT_MODE;
      b.logOutputCount =
          sizeof(kLog_HONDA_HCS_ELT_MODE) / sizeof(kLog_HONDA_HCS_ELT_MODE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410125);
      b.name = "HONDA_HCS_SEAT_AUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_SEAT_AUTO;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_SEAT_AUTO) /
                         sizeof(kLog_HONDA_HCS_SEAT_AUTO[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410126);
      b.name = "HONDA_HCS_RR_SEAT_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_RR_SEAT_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_RR_SEAT_STATUS) /
                         sizeof(kLog_HONDA_HCS_RR_SEAT_STATUS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410128);
      b.name = "HONDA_HVAC_RR_FUNC_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_RR_FUNC_FEATURE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_RR_FUNC_FEATURE) /
                         sizeof(kLog_HONDA_HVAC_RR_FUNC_FEATURE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410129);
      b.name = "HONDA_HCS_EQUIP_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_EQUIP_FEATURE;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_EQUIP_FEATURE) /
                         sizeof(kLog_HONDA_HCS_EQUIP_FEATURE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141012C);
      b.name = "HONDA_HVAC_AC_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_AC_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_AC_STATUS) /
                         sizeof(kLog_HONDA_HVAC_AC_STATUS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141012E);
      b.name = "HONDA_HVAC_CALU_TAO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_CALU_TAO;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_CALU_TAO) /
                         sizeof(kLog_HONDA_HVAC_CALU_TAO[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141012F);
      b.name = "HONDA_HVAC_TARGET_TAO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_TARGET_TAO;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_TARGET_TAO) /
                         sizeof(kLog_HONDA_HVAC_TARGET_TAO[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410130);
      b.name = "HONDA_HVAC_PRED_TAO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_PRED_TAO;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_PRED_TAO) /
                         sizeof(kLog_HONDA_HVAC_PRED_TAO[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410131);
      b.name = "HONDA_HVAC_FR_AUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_FR_AUTO;
      b.logOutputCount =
          sizeof(kLog_HONDA_HVAC_FR_AUTO) / sizeof(kLog_HONDA_HVAC_FR_AUTO[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410133);
      b.name = "HONDA_ELT_SET_MTRACT_OFFSET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ELT_SET_MTRACT_OFFSET;
      b.logOutputCount = sizeof(kLog_HONDA_ELT_SET_MTRACT_OFFSET) /
                         sizeof(kLog_HONDA_ELT_SET_MTRACT_OFFSET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410135);
      b.name = "HONDA_ELT_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ELT_STATE;
      b.logOutputCount =
          sizeof(kLog_HONDA_ELT_STATE) / sizeof(kLog_HONDA_ELT_STATE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B043);
      b.name = "HONDA_HVAC_PERSONAL_ACSET";
      // Stored, nothing sent (H4).
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_HVAC_PERSONAL_ACSET;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_PERSONAL_ACSET) /
                         sizeof(kLog_HONDA_HVAC_PERSONAL_ACSET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B04F);
      b.name = "HONDA_HCS_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HCS_FEATURE;
      b.logOutputCount =
          sizeof(kLog_HONDA_HCS_FEATURE) / sizeof(kLog_HONDA_HCS_FEATURE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B050);
      b.name = "HONDA_HSW_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HSW_FEATURE;
      b.logOutputCount =
          sizeof(kLog_HONDA_HSW_FEATURE) / sizeof(kLog_HONDA_HSW_FEATURE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B052);
      b.name = "HONDA_HVAC_MAX_COOL_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_MAX_COOL_FEATURE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_MAX_COOL_FEATURE) /
                         sizeof(kLog_HONDA_HVAC_MAX_COOL_FEATURE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B054);
      b.name = "HONDA_HVAC_PERSONAL_ACSET_RR";
      // Stored, nothing sent (H4).
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_HVAC_PERSONAL_ACSET_RR;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_PERSONAL_ACSET_RR) /
                         sizeof(kLog_HONDA_HVAC_PERSONAL_ACSET_RR[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B055);
      b.name = "HONDA_HVAC_RR_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_RR_FEATURE;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_RR_FEATURE) /
                         sizeof(kLog_HONDA_HVAC_RR_FEATURE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B057);
      b.name = "HONDA_HVAC_PERSONAL_ACSET_WITH_RR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_PERSONAL_ACSET_WITH_RR;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_PERSONAL_ACSET_WITH_RR) /
                         sizeof(kLog_HONDA_HVAC_PERSONAL_ACSET_WITH_RR[0]);
      b.initialValue = 0;
      // The 26M layout, 30 elements.
      b.initialInt32Values = std::vector<int32_t>(30U, 0);
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B058);
      b.name = "HONDA_HVAC_STATE_DR_AS_HIP";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700114);
      b.name = "HONDA_HVAC_SET_TOGGLE_OPERATION";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 8U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700115);
      b.name = "HONDA_HVAC_SET_PARAM_OPERATION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_SET_PARAM_OPERATION;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_SET_PARAM_OPERATION) /
                         sizeof(kLog_HONDA_HVAC_SET_PARAM_OPERATION[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170011F);
      b.name = "HONDA_HVAC_SET_PARAM_RR_OPERATION";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_HVAC_SET_PARAM_RR_OPERATION;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_SET_PARAM_RR_OPERATION) /
                         sizeof(kLog_HONDA_HVAC_SET_PARAM_RR_OPERATION[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700120);
      b.name = "HONDA_ELT_MODE_SET_OPERATION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ELT_MODE_SET_OPERATION;
      b.logOutputCount = sizeof(kLog_HONDA_ELT_MODE_SET_OPERATION) /
                         sizeof(kLog_HONDA_ELT_MODE_SET_OPERATION[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700134);
      b.name = "HONDA_ELT_SET_OPENCLOSE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ELT_SET_OPENCLOSE;
      b.logOutputCount = sizeof(kLog_HONDA_ELT_SET_OPENCLOSE) /
                         sizeof(kLog_HONDA_ELT_SET_OPENCLOSE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705400);
      b.name = "HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705401);
      b.name = "HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705400); // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705402);
      b.name = "HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705403);
      b.name = "HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705402); // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705404);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705405);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21705404); // HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705406);
      b.name = "HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705407);
      b.name = "HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21705406); // HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705408);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705409);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705408); // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170540A);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170540B);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2170540A); // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170540C);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170540D);
      b.name = "HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2170540C); // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170540E);
      b.name = "HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170540F);
      b.name = "HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2170540E); // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705410);
      b.name = "HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705411);
      b.name = "HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705410); // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705412);
      b.name = "HONDA_CUSTOMIZE_HVAC_AUTO_ACL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705413);
      b.name = "HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21705412); // HONDA_CUSTOMIZE_HVAC_AUTO_ACL
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705414);
      b.name = "HONDA_CUSTOMIZE_HVAC_CLEAN_AIR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705415);
      b.name = "HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21705414); // HONDA_CUSTOMIZE_HVAC_CLEAN_AIR
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705416);
      b.name = "HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705417);
      b.name = "HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705416); // HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705418);
      b.name = "HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705419);
      b.name = "HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705418); // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170541A);
      b.name = "HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170541B);
      b.name = "HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2170541A); // HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170541C);
      b.name = "HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170541D);
      b.name = "HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2170541C); // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170541E);
      b.name = "HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170541F);
      b.name = "HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2170541E); // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705420);
      b.name = "HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705421);
      b.name = "HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705420); // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705422);
      b.name = "HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705423);
      b.name = "HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705422); // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705424);
      b.name = "HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV[0]);
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705425);
      b.name = "HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705424); // HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170542C);
      b.name = "HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.orGroup = 1;  // METER_CUSTOM_STATUS_C2, with IN_CUSTOM_MODE_F
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x23400106);
      b.name = "HONDA_HVAC_DEFROSTER";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_DEFROSTER;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_DEFROSTER) /
                          sizeof(kVt_HONDA_HVAC_DEFROSTER[0]);
      b.logOutputs = kLog_HONDA_HVAC_DEFROSTER;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_DEFROSTER) /
                         sizeof(kLog_HONDA_HVAC_DEFROSTER[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2520B056);
      b.name = "HONDA_HVAC_RRLOCK_ON";
      // Stored, nothing sent (H4).
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_HVAC_RRLOCK_ON;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_RRLOCK_ON) /
                         sizeof(kLog_HONDA_HVAC_RRLOCK_ON[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2540B046);
      b.name = "HONDA_HVAC_STATE_FRFANAUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_STATE_FRFANAUTO;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_STATE_FRFANAUTO) /
                          sizeof(kVt_HONDA_HVAC_STATE_FRFANAUTO[0]);
      b.logOutputs = kLog_HONDA_HVAC_STATE_FRFANAUTO;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_STATE_FRFANAUTO) /
                         sizeof(kLog_HONDA_HVAC_STATE_FRFANAUTO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2540B047);
      b.name = "HONDA_HVAC_STATE_MODEAUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_STATE_MODEAUTO;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_STATE_MODEAUTO) /
                          sizeof(kVt_HONDA_HVAC_STATE_MODEAUTO[0]);
      b.logOutputs = kLog_HONDA_HVAC_STATE_MODEAUTO;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_STATE_MODEAUTO) /
                         sizeof(kLog_HONDA_HVAC_STATE_MODEAUTO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2540B048);
      b.name = "HONDA_HVAC_STATE_RECFRSAUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_STATE_RECFRSAUTO;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_STATE_RECFRSAUTO) /
                          sizeof(kVt_HONDA_HVAC_STATE_RECFRSAUTO[0]);
      b.logOutputs = kLog_HONDA_HVAC_STATE_RECFRSAUTO;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_STATE_RECFRSAUTO) /
                         sizeof(kLog_HONDA_HVAC_STATE_RECFRSAUTO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2540B049);
      b.name = "HONDA_HVAC_STATE_HCSAUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_STATE_HCSAUTO;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_STATE_HCSAUTO) /
                          sizeof(kVt_HONDA_HVAC_STATE_HCSAUTO[0]);
      b.logOutputs = kLog_HONDA_HVAC_STATE_HCSAUTO;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_STATE_HCSAUTO) /
                         sizeof(kLog_HONDA_HVAC_STATE_HCSAUTO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2540B04B);
      b.name = "HONDA_HVAC_STATE_HCSCOOPERATION";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HVAC_STATE_HCSCOOPERATION;
      b.valueTableCount = sizeof(kVt_HONDA_HVAC_STATE_HCSCOOPERATION) /
                          sizeof(kVt_HONDA_HVAC_STATE_HCSCOOPERATION[0]);
      b.logOutputs = kLog_HONDA_HVAC_STATE_HCSCOOPERATION;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_STATE_HCSCOOPERATION) /
                         sizeof(kLog_HONDA_HVAC_STATE_HCSCOOPERATION[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2540B053);
      b.name = "HONDA_HCS_STATE_NOTIMER";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_HCS_STATE_NOTIMER;
      b.valueTableCount = sizeof(kVt_HONDA_HCS_STATE_NOTIMER) /
                          sizeof(kVt_HONDA_HCS_STATE_NOTIMER[0]);
      b.logOutputs = kLog_HONDA_HCS_STATE_NOTIMER;
      b.logOutputCount = sizeof(kLog_HONDA_HCS_STATE_NOTIMER) /
                         sizeof(kLog_HONDA_HCS_STATE_NOTIMER[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2541B04A);
      b.name = "HONDA_HVAC_STATE_DR_AS_AC";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HVAC_STATE_DR_AS_AC;
      b.logOutputCount = sizeof(kLog_HONDA_HVAC_STATE_DR_AS_AC) /
                         sizeof(kLog_HONDA_HVAC_STATE_DR_AS_AC[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaHvacModule::HondaHvacModule(::honda::oem::VehiclePropertyStore *propStore,
                                 ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaHvacModule::~HondaHvacModule() { linkDestroyed(); }

bool HondaHvacModule::isManagedProperty(int32_t propId) {
  // 0x2140F0A0-0x2140F0A5: inputs the HVAC platform delivers for the
  // VendorVehicleProperty-HVAC rules; no property has these ids.
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         (propId >= 0x2140F0A0 && propId <= 0x2140F0A5) ||
         (isAospHvac(propId) && aospRegistered(propId)) || isAospHvacInput(propId);
}

void HondaHvacModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigHvac, kHondaConfigHvacCount);
  seedBindings(kBindings, kBindingCount);
  linkCreated();
  aospCreated();
}

VehiclePropValuePtr HondaHvacModule::get(const VehiclePropValue &request,
                                         StatusCode *outStatus) {
  VehiclePropValue v{};
  StatusCode status = StatusCode::OK;
  if (aospGet(request, &v, &status)) {
    if (outStatus) *outStatus = status;
    if (status != StatusCode::OK) {
      return nullptr;
    }
    return getValuePool()->obtain(v);
  }
  return handleGet(request, outStatus);
}

StatusCode HondaHvacModule::set(const VehiclePropValue &value) {
  if (isAospHvac(value.prop)) {
    return aospSet(value);
  }
  const StatusCode allowed = checkWrite(value);
  if (allowed != StatusCode::OK) {
    return allowed;
  }
  return handleSet(value);
}

bool HondaHvacModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  if (isAospHvac(value.prop)) {
    aospInbound(value);
    return true;
  }
  if (isAospHvacInput(value.prop)) {
    aospInput(value);
    return true;
  }
  VehiclePropValue routed = value;
  swapDriverSide(&routed);
  bool taken = true;
  if (!takeInput(routed)) {
    taken = handleInbound(routed);
    afterInbound(routed);
  }
  // C_ACTIVE_AC / _HCS / _HSW and C_HCS_AVAIL_INFO gate the AOSP ones too.
  if (routed.prop == 0x2140B04C || routed.prop == 0x2140B04D || routed.prop == 0x2140B04E ||
      routed.prop == 0x2140F0A2) {
    aospGatesChanged();
  }
  return taken;
}

} // namespace modules
} // namespace oem
} // namespace honda
