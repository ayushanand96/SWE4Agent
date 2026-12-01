/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaBcmModule — bcm domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-BCM_Vehicle_settings)_r3.06_JA_EN.xlsx
 * Generated: 2026-10-16T21:24:02.395096+00:00
 *
 * Data tables below are derived from the HAPPI spec:
 *   kManagedIds  — this module's disjoint vendor propId slice
 *   kBindings    — per-property semantics (value table, initial value,
 *                  power behaviour, error actions). No CAN geometry —
 *                  that is signalconf_honda.xml, owned by the Panasonic
 *                  DataParser.
 *   kLog_*       — the sheets' "Expected Log Output" rows. Emitted at
 *                  Info through standard Android logging (liblog) with
 *                  the RAW wire value, only when the value changes
 *                  (HondaModuleBase::logSpecOutputs).
 * Regenerate with the code generator after re-parsing specs; do not
 * hand-edit. Domain-specific rule bodies (judge_* specials, R03
 * confirmation) belong in a non-generated subclass (Generation Gap).
 */
// LOG_TAG must be defined BEFORE any include. Panasonic's
// function/system/ipc/utils/Logger.h builds its tag with
// std::string("<" LOG_TAG ">"), and liblog's <log/log.h> defines
// LOG_TAG as NULL (__null) when it is still unset — which turns that
// concatenation into a syntax error ("expected ')'"). Defining it here
// wins because liblog's definition is #ifndef-guarded. The #undef keeps
// a build that pre-defines LOG_TAG on the command line from tripping
// -Werror on the redefinition (Panasonic's vehicle_m build does).
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaBcmModule"

#include "HondaBcmModule.h"
#include "DefaultConfigHondaBcm.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {
// HONDA_IGNITION_STATE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IGNITION_STATE[] = {
    {"IG1 = %u", 0, true},
};
// HONDA_MICU_BCM — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MICU_BCM[] = {
    {"C_ACCESSORY = %u", 0, true}, {"C_BACKLTSW = %u", 1, true},
    {"C_FRDEFSW = %u", 2, true},   {"C_HAZARDSW = %u", 3, true},
    {"C_IG1 = %u", 4, true},       {"C_RRDEFSW = %u", 5, true},
    {"C_SBELT = %u", 6, true},     {"C_STOP = %u", 7, true},
};
// HONDA_WIPSW_BCM — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_WIPSW_BCM[] = {
    {"C_FRINT = %u", 0, true},   {"C_FRWIPLO = %u", 1, true},
    {"C_FRWIPHI = %u", 2, true}, {"C_FRMIST = %u", 3, true},
    {"C_FRWASH = %u", 4, true},
};
// HONDA_HDS_CONNECT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HDS_CONNECT[] = {
    {"HONDA_HDS_CONNECT(s=%d, v=%d)", 0, false, true},
};
// HONDA_FOB_KEY — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_FOB_KEY[] = {
    {"HONDA_FOB_KEY(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET — HAPPI "Expected Log
// Output" (1 row), RAW wire value from int32Values[valueIndex], logged on
// change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET[] = {
    {"HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK[] = {
    {"HONDA_CUSTOMIZE_CUSTOM_DOORLOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET[] = {
    {"HONDA_CUSTOMIZE_CUSTOM_DOORLOCK_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE[] = {
    {"BCM_AUTO_DOOR_UNLOCK_MT_ONE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET[] = {
    {"BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO[] = {
    {"BCM_AUTO_DOOR_UNLOCK_MT_TWO(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET[] = {
    {"BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO[] = {
    {"BCM_AUTO_DOOR_UNLOCK_MTNA_TWO(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET — HAPPI "Expected Log
// Output" (1 row), RAW wire value from int32Values[valueIndex], logged on
// change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET[] = {
    {"HONDA_CUSTOMIZE_CENTER_DOOR_UNLOCK_MTNA_2_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_SECURITY_ANSWER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER[] = {
    {"HONDA_CUSTOMIZE_SECURITY_ANSWER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_SECURITY_ANSWER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER_SET[] = {
    {"HONDA_CUSTOMIZE_SECURITY_ANSWER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_KEYLESS_RELOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK[] = {
    {"HONDA_CUSTOMIZE_KEYLESS_RELOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET[] = {
    {"HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_INTERIOR_LIGHT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT[] = {
    {"HONDA_CUSTOMIZE_INTERIOR_LIGHT(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET[] = {
    {"HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_FRONT_AUTO — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_AUTO[] = {
    {"HONDA_CUSTOMIZE_FRONT_AUTO(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_FRONT_AUTO_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_AUTO_SET[] = {
    {"HONDA_CUSTOMIZE_FRONT_AUTO_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_FRONT_SPEED — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_SPEED[] = {
    {"HONDA_CUSTOMIZE_FRONT_SPEED(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_FRONT_SPEED_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_SPEED_SET[] = {
    {"HONDA_CUSTOMIZE_FRONT_SPEED_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_FRONT_WASHER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_WASHER[] = {
    {"HONDA_CUSTOMIZE_FRONT_WASHER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_FRONT_WASHER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_WASHER_SET[] = {
    {"HONDA_CUSTOMIZE_FRONT_WASHER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_FRONT_START — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_START[] = {
    {"HONDA_CUSTOMIZE_FRONT_START(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_FRONT_START_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_FRONT_START_SET[] = {
    {"HONDA_CUSTOMIZE_FRONT_START_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_REAR_START — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REAR_START[] = {
    {"HONDA_CUSTOMIZE_REAR_START(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_REAR_START_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REAR_START_SET[] = {
    {"HONDA_CUSTOMIZE_REAR_START_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_REAR_WASHER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REAR_WASHER[] = {
    {"HONDA_CUSTOMIZE_REAR_WASHER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_REAR_WASHER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REAR_WASHER_SET[] = {
    {"HONDA_CUSTOMIZE_REAR_WASHER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_REAR_REVERSE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REAR_REVERSE[] = {
    {"HONDA_CUSTOMIZE_REAR_REVERSE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_REAR_REVERSE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REAR_REVERSE_SET[] = {
    {"HONDA_CUSTOMIZE_REAR_REVERSE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_SECURITY — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SECURITY[] = {
    {"HONDA_CUSTOMIZE_SECURITY(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_SECURITY_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SECURITY_SET[] = {
    {"HONDA_CUSTOMIZE_SECURITY_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_WIND_TIMER_GENERAL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL[] = {
    {"HONDA_CUSTOMIZE_WIND_TIMER_GENERAL(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET[] = {
    {"HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA[] = {
    {"HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET[] = {
    {"HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_AUTO_POWER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AUTO_POWER[] = {
    {"HONDA_CUSTOMIZE_AUTO_POWER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_AUTO_POWER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AUTO_POWER_SET[] = {
    {"HONDA_CUSTOMIZE_AUTO_POWER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_RAIN_SENSOR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_RAIN_SENSOR[] = {
    {"HONDA_CUSTOMIZE_RAIN_SENSOR(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_RAIN_SENSOR_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_RAIN_SENSOR_SET[] = {
    {"HONDA_CUSTOMIZE_RAIN_SENSOR_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_WINTER_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WINTER_MODE[] = {
    {"HONDA_CUSTOMIZE_WINTER_MODE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WINTER_MODE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WINTER_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_WINTER_MODE_SET(v=%d)", 0, false},
};
// HONDA_CAMERA_HLSW_BCM — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CAMERA_HLSW_BCM[] = {
    {"C_TURNL = %u", 0, true},
    {"C_TURNR = %u", 1, true},
};
// HONDA_DOOR_OPEN_STATE — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_DOOR_OPEN_STATE[] = {
    {"C_DRSWAS = %u", 0, true},
    {"C_DRSWDR = %u", 1, true},
    {"C_DRSWRA = %u", 2, true},
    {"C_DRSWRD = %u", 3, true},
};
// HONDA_EBB_BRAKE_PEDAL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_EBB_BRAKE_PEDAL[] = {
    {"HONDA_EBB_BRAKE_PEDAL = %u", 0, true},
};
// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2120A006), // HONDA_IGNITION_STATE
    static_cast<int32_t>(0x2141A003), // HONDA_MICU_BCM
    static_cast<int32_t>(0x2141A005), // HONDA_WIPSW_BCM
    static_cast<int32_t>(0x21700309), // HONDA_HDS_CONNECT
    static_cast<int32_t>(0x2170030A), // HONDA_FOB_KEY
    static_cast<int32_t>(0x2170030B), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF
    static_cast<int32_t>(
        0x2170030C), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET
    static_cast<int32_t>(
        0x2170030D), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO
    static_cast<int32_t>(
        0x2170030E), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET
    static_cast<int32_t>(
        0x2170030F), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE
    static_cast<int32_t>(
        0x21700310), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET
    static_cast<int32_t>(
        0x21700311), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO
    static_cast<int32_t>(
        0x21700312), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET
    static_cast<int32_t>(0x21700315), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK
    static_cast<int32_t>(0x21700316), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET
    static_cast<int32_t>(
        0x21700317), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE
    static_cast<int32_t>(
        0x21700318), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET
    static_cast<int32_t>(
        0x21700319), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO
    static_cast<int32_t>(
        0x2170031A), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET
    static_cast<int32_t>(
        0x2170031B), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO
    static_cast<int32_t>(
        0x2170031C), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET
    static_cast<int32_t>(0x2170031F), // HONDA_CUSTOMIZE_SECURITY_ANSWER
    static_cast<int32_t>(0x21700320), // HONDA_CUSTOMIZE_SECURITY_ANSWER_SET
    static_cast<int32_t>(0x21700321), // HONDA_CUSTOMIZE_KEYLESS_RELOCK
    static_cast<int32_t>(0x21700322), // HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET
    static_cast<int32_t>(0x21700323), // HONDA_CUSTOMIZE_INTERIOR_LIGHT
    static_cast<int32_t>(0x21700324), // HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET
    static_cast<int32_t>(0x21700325), // HONDA_CUSTOMIZE_FRONT_AUTO
    static_cast<int32_t>(0x21700326), // HONDA_CUSTOMIZE_FRONT_AUTO_SET
    static_cast<int32_t>(0x21700327), // HONDA_CUSTOMIZE_FRONT_SPEED
    static_cast<int32_t>(0x21700328), // HONDA_CUSTOMIZE_FRONT_SPEED_SET
    static_cast<int32_t>(0x21700329), // HONDA_CUSTOMIZE_FRONT_WASHER
    static_cast<int32_t>(0x2170032A), // HONDA_CUSTOMIZE_FRONT_WASHER_SET
    static_cast<int32_t>(0x2170032B), // HONDA_CUSTOMIZE_FRONT_START
    static_cast<int32_t>(0x2170032C), // HONDA_CUSTOMIZE_FRONT_START_SET
    static_cast<int32_t>(0x2170032D), // HONDA_CUSTOMIZE_REAR_START
    static_cast<int32_t>(0x2170032E), // HONDA_CUSTOMIZE_REAR_START_SET
    static_cast<int32_t>(0x2170032F), // HONDA_CUSTOMIZE_REAR_WASHER
    static_cast<int32_t>(0x21700330), // HONDA_CUSTOMIZE_REAR_WASHER_SET
    static_cast<int32_t>(0x21700331), // HONDA_CUSTOMIZE_REAR_REVERSE
    static_cast<int32_t>(0x21700332), // HONDA_CUSTOMIZE_REAR_REVERSE_SET
    static_cast<int32_t>(0x21700333), // HONDA_CUSTOMIZE_SECURITY
    static_cast<int32_t>(0x21700334), // HONDA_CUSTOMIZE_SECURITY_SET
    static_cast<int32_t>(0x21700335), // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL
    static_cast<int32_t>(0x21700336), // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET
    static_cast<int32_t>(0x21700337), // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA
    static_cast<int32_t>(
        0x21700338), // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET
    static_cast<int32_t>(0x21700339), // HONDA_CUSTOMIZE_AUTO_POWER
    static_cast<int32_t>(0x2170033A), // HONDA_CUSTOMIZE_AUTO_POWER_SET
    static_cast<int32_t>(0x2170033B), // HONDA_CUSTOMIZE_RAIN_SENSOR
    static_cast<int32_t>(0x2170033C), // HONDA_CUSTOMIZE_RAIN_SENSOR_SET
    static_cast<int32_t>(0x2170033D), // HONDA_CUSTOMIZE_WINTER_MODE
    static_cast<int32_t>(0x2170033E), // HONDA_CUSTOMIZE_WINTER_MODE_SET
    static_cast<int32_t>(0x21700C0B), // HONDA_CAMERA_HLSW_BCM
    static_cast<int32_t>(0x21709100), // HONDA_DOOR_OPEN_STATE
    static_cast<int32_t>(0x21709101), // HONDA_EBB_BRAKE_PEDAL
    static_cast<int32_t>(0x2170A100), // HONDA_PARKING_BRAKE
};
constexpr std::size_t kManagedIdCount =
    sizeof(kManagedIds) / sizeof(kManagedIds[0]);

// Constant table, built once at static initialisation — every lambda
// below runs before main(). Excluded from the line gate because the
// std::vector initialisers give gcov an exception-cleanup landing pad
// on each lambda's closing line that no test can execute.
// GCOVR_EXCL_START
const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120A006);
      b.name = "HONDA_IGNITION_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IGNITION_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_IGNITION_STATE) /
                         sizeof(kLog_HONDA_IGNITION_STATE[0]);
      b.initialValue = 1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::UNKNOWN;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.hasLossValue = true;
      b.lossValue = 0;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A003);
      b.name = "HONDA_MICU_BCM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MICU_BCM;
      b.logOutputCount =
          sizeof(kLog_HONDA_MICU_BCM) / sizeof(kLog_HONDA_MICU_BCM[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255, 255, 255, 255, 255,
                              255, 255, 255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A005);
      b.name = "HONDA_WIPSW_BCM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_WIPSW_BCM;
      b.logOutputCount =
          sizeof(kLog_HONDA_WIPSW_BCM) / sizeof(kLog_HONDA_WIPSW_BCM[0]);
      b.initialValue = 255;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700309);
      b.name = "HONDA_HDS_CONNECT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HDS_CONNECT;
      b.logOutputCount =
          sizeof(kLog_HONDA_HDS_CONNECT) / sizeof(kLog_HONDA_HDS_CONNECT[0]);
      b.initialValue = 255;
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
      b.propId = static_cast<int32_t>(0x2170030A);
      b.name = "HONDA_FOB_KEY";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_FOB_KEY;
      b.logOutputCount =
          sizeof(kLog_HONDA_FOB_KEY) / sizeof(kLog_HONDA_FOB_KEY[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170030B);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF) /
                         sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170030C);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET[0]);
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
          0x2170030B); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170030D);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170030E);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET[0]);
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
          0x2170030D); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170030F);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700310);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET[0]);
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
          0x2170030F); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700311);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700312);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET[0]);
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
          0x21700311); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700315);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700316);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET[0]);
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
          0x21700315); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700317);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700318);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET[0]);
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
          0x21700317); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700319);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170031A);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET[0]);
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
          0x21700319); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170031B);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170031C);
      b.name = "HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET[0]);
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
          0x2170031B); // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170031F);
      b.name = "HONDA_CUSTOMIZE_SECURITY_ANSWER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700320);
      b.name = "HONDA_CUSTOMIZE_SECURITY_ANSWER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SECURITY_ANSWER_SET[0]);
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
          static_cast<int32_t>(0x2170031F); // HONDA_CUSTOMIZE_SECURITY_ANSWER
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700321);
      b.name = "HONDA_CUSTOMIZE_KEYLESS_RELOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700322);
      b.name = "HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET[0]);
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
          static_cast<int32_t>(0x21700321); // HONDA_CUSTOMIZE_KEYLESS_RELOCK
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700323);
      b.name = "HONDA_CUSTOMIZE_INTERIOR_LIGHT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT) /
                         sizeof(kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700324);
      b.name = "HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET[0]);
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
          static_cast<int32_t>(0x21700323); // HONDA_CUSTOMIZE_INTERIOR_LIGHT
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700325);
      b.name = "HONDA_CUSTOMIZE_FRONT_AUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_AUTO;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_AUTO) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_AUTO[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700326);
      b.name = "HONDA_CUSTOMIZE_FRONT_AUTO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_AUTO_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_AUTO_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_AUTO_SET[0]);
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
          static_cast<int32_t>(0x21700325); // HONDA_CUSTOMIZE_FRONT_AUTO
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700327);
      b.name = "HONDA_CUSTOMIZE_FRONT_SPEED";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_SPEED;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_SPEED) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_SPEED[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700328);
      b.name = "HONDA_CUSTOMIZE_FRONT_SPEED_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_SPEED_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_SPEED_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_SPEED_SET[0]);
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
          static_cast<int32_t>(0x21700327); // HONDA_CUSTOMIZE_FRONT_SPEED
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700329);
      b.name = "HONDA_CUSTOMIZE_FRONT_WASHER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_WASHER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_WASHER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_WASHER[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170032A);
      b.name = "HONDA_CUSTOMIZE_FRONT_WASHER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_WASHER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_WASHER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_WASHER_SET[0]);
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
          static_cast<int32_t>(0x21700329); // HONDA_CUSTOMIZE_FRONT_WASHER
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170032B);
      b.name = "HONDA_CUSTOMIZE_FRONT_START";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_START;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_START) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_START[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170032C);
      b.name = "HONDA_CUSTOMIZE_FRONT_START_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_FRONT_START_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_FRONT_START_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_FRONT_START_SET[0]);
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
          static_cast<int32_t>(0x2170032B); // HONDA_CUSTOMIZE_FRONT_START
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170032D);
      b.name = "HONDA_CUSTOMIZE_REAR_START";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REAR_START;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REAR_START) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REAR_START[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170032E);
      b.name = "HONDA_CUSTOMIZE_REAR_START_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REAR_START_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REAR_START_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REAR_START_SET[0]);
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
          static_cast<int32_t>(0x2170032D); // HONDA_CUSTOMIZE_REAR_START
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170032F);
      b.name = "HONDA_CUSTOMIZE_REAR_WASHER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REAR_WASHER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REAR_WASHER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REAR_WASHER[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700330);
      b.name = "HONDA_CUSTOMIZE_REAR_WASHER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REAR_WASHER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REAR_WASHER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REAR_WASHER_SET[0]);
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
          static_cast<int32_t>(0x2170032F); // HONDA_CUSTOMIZE_REAR_WASHER
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700331);
      b.name = "HONDA_CUSTOMIZE_REAR_REVERSE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REAR_REVERSE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REAR_REVERSE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REAR_REVERSE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700332);
      b.name = "HONDA_CUSTOMIZE_REAR_REVERSE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REAR_REVERSE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REAR_REVERSE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REAR_REVERSE_SET[0]);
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
          static_cast<int32_t>(0x21700331); // HONDA_CUSTOMIZE_REAR_REVERSE
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700333);
      b.name = "HONDA_CUSTOMIZE_SECURITY";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SECURITY;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SECURITY) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SECURITY[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700334);
      b.name = "HONDA_CUSTOMIZE_SECURITY_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SECURITY_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SECURITY_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SECURITY_SET[0]);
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
          static_cast<int32_t>(0x21700333); // HONDA_CUSTOMIZE_SECURITY
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700335);
      b.name = "HONDA_CUSTOMIZE_WIND_TIMER_GENERAL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700336);
      b.name = "HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET[0]);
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
          0x21700335); // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700337);
      b.name = "HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21700338);
      b.name = "HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET[0]);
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
          0x21700337); // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700339);
      b.name = "HONDA_CUSTOMIZE_AUTO_POWER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AUTO_POWER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_AUTO_POWER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_AUTO_POWER[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170033A);
      b.name = "HONDA_CUSTOMIZE_AUTO_POWER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AUTO_POWER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_AUTO_POWER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_AUTO_POWER_SET[0]);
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
          static_cast<int32_t>(0x21700339); // HONDA_CUSTOMIZE_AUTO_POWER
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170033B);
      b.name = "HONDA_CUSTOMIZE_RAIN_SENSOR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_RAIN_SENSOR;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_RAIN_SENSOR) /
                         sizeof(kLog_HONDA_CUSTOMIZE_RAIN_SENSOR[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170033C);
      b.name = "HONDA_CUSTOMIZE_RAIN_SENSOR_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_RAIN_SENSOR_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_RAIN_SENSOR_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_RAIN_SENSOR_SET[0]);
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
          static_cast<int32_t>(0x2170033B); // HONDA_CUSTOMIZE_RAIN_SENSOR
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170033D);
      b.name = "HONDA_CUSTOMIZE_WINTER_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WINTER_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WINTER_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WINTER_MODE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x2170033E);
      b.name = "HONDA_CUSTOMIZE_WINTER_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WINTER_MODE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WINTER_MODE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WINTER_MODE_SET[0]);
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
          static_cast<int32_t>(0x2170033D); // HONDA_CUSTOMIZE_WINTER_MODE
      b.requestTimeoutMs = 1000;
      b.noAnswerDefault = true;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700C0B);
      b.name = "HONDA_CAMERA_HLSW_BCM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CAMERA_HLSW_BCM;
      b.logOutputCount = sizeof(kLog_HONDA_CAMERA_HLSW_BCM) /
                         sizeof(kLog_HONDA_CAMERA_HLSW_BCM[0]);
      b.initialValue = 255;
      b.initialByteValues = {255, 255};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21709100);
      b.name = "HONDA_DOOR_OPEN_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_DOOR_OPEN_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_DOOR_OPEN_STATE) /
                         sizeof(kLog_HONDA_DOOR_OPEN_STATE[0]);
      b.initialValue = 15;
      b.initialByteValues = {15};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.anyOfSignals = 4;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21709101);
      b.name = "HONDA_EBB_BRAKE_PEDAL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_EBB_BRAKE_PEDAL;
      b.logOutputCount = sizeof(kLog_HONDA_EBB_BRAKE_PEDAL) /
                         sizeof(kLog_HONDA_EBB_BRAKE_PEDAL[0]);
      b.initialValue = 15;
      b.initialByteValues = {15};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170A100);
      b.name = "HONDA_PARKING_BRAKE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 1;
      b.initialByteValues = {1, 0, 0};
      b.expectedByteValueCount = 3U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaBcmModule::HondaBcmModule(::honda::oem::VehiclePropertyStore *propStore,
                               ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaBcmModule::~HondaBcmModule() = default;

bool HondaBcmModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaBcmModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigBcm, kHondaConfigBcmCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaBcmModule::get(const VehiclePropValue &request,
                                        StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaBcmModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaBcmModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda
