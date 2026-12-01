/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaMeterModule — meter domain module for the
 * Panasonic Honda VHAL.
 *
 * Source:
 * HAPPIDesignSpecification(VendorVehicleProperty-METER(HPA))_r3.05_JA_EN.xlsx
 * Generated: 2026-09-14T06:22:27.458508+00:00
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
#undef LOG_TAG
#define LOG_TAG "HondaMeterModule"
#include <utils/Log.h>
#include "HondaMeterModule.h"
#include "DefaultConfigHondaMeter.h"
#include "Logger.h"        // for APLOGI / APLOGW / APLOGE
#include <algorithm>


// Pull Panasonic's APLOG* templates into our namespace scope
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGI;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGW;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGE;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGD;


namespace honda {
namespace oem {
namespace modules {

namespace {
// HONDA_ENG_OPERATION_MODE value table (15 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_OPERATION_MODE[] = {
    {0, 0},   // No flow
    {1, 1},   // EV driving
    {2, 2},   // Deceleration regeneration
    {3, 3},   // Stopping ENG
    {4, 4},   // ECVT running
    {5, 5},   // ECVT assisted driving
    {6, 6},   // Idle running
    {7, 7},   // ECVT charging run
    {8, 8},   // ENG Running/No Charging (With LockUp)
    {9, 9},   // LU assist running
    {10, 10}, // LU charging run
    {11, 11}, // Deceleration regeneration (ECVT)
    {12, 12}, // Deceleration regeneration (ENG operation)
    {15, 15}, // False
    {-1, -1}, // Error
};
// HONDA_ENG_DISP_SOC_SEG value table (1 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_DISP_SOC_SEG[] = {
    {-1, -1}, // Initial value, Error value
};
// HONDA_ENG_DRIVE_MODE value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_DRIVE_MODE[] = {
    {-1, -1}, // Error value
    {0, 0},   // Other than EAWD
    {1, 1},   // EAWD
};
// HONDA_ENG_EAWD_MODE value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_EAWD_MODE[] = {
    {-1, -1}, // Error value
    {0, 0},   // FWD
    {1, 1},   // RWD
    {2, 2},   // AWD
};
// HONDA_ENG_AWDTRC_SEG value table (21 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_AWDTRC_SEG[] = {
    {-10, -10}, // Regeneration 10seg
    {-9, -9},   // Regeneration 9seg
    {-8, -8},   // Regeneration 8seg
    {-7, -7},   // Regeneration 7seg
    {-6, -6},   // Regeneration 6seg
    {-5, -5},   // Regeneration 5seg
    {-4, -4},   // Regeneration 4seg
    {-3, -3},   // Regeneration 3seg
    {-2, -2},   // Regeneration 2seg
    {-1, -1},   // Regeneration 1seg
    {0, 0},     // Not displayed
    {1, 1},     // Drive 1seg
    {2, 2},     // Drive 2seg
    {3, 3},     // Drive 3seg
    {4, 4},     // Drive 4seg
    {5, 5},     // Drive 5seg
    {6, 6},     // Drive 6seg
    {7, 7},     // Drive 7seg
    {8, 8},     // Drive 8seg
    {9, 9},     // Drive 9seg
    {10, 10},   // Drive 10seg
};
// HONDA_ENG_AWDSMU_SEG value table (21 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_AWDSMU_SEG[] = {
    {-10, -10}, // Regeneration 10seg
    {-9, -9},   // Regeneration 9seg
    {-8, -8},   // Regeneration 8seg
    {-7, -7},   // Regeneration 7seg
    {-6, -6},   // Regeneration 6seg
    {-5, -5},   // Regeneration 5seg
    {-4, -4},   // Regeneration 4seg
    {-3, -3},   // Regeneration 3seg
    {-2, -2},   // Regeneration 2seg
    {-1, -1},   // Regeneration 1seg
    {0, 0},     // Not displayed
    {1, 1},     // Drive 1seg
    {2, 2},     // Drive 2seg
    {3, 3},     // Drive 3seg
    {4, 4},     // Drive 4seg
    {5, 5},     // Drive 5seg
    {6, 6},     // Drive 6seg
    {7, 7},     // Drive 7seg
    {8, 8},     // Drive 8seg
    {9, 9},     // Drive 9seg
    {10, 10},   // Drive 10seg
};
// HONDA_ENG_AWDDRIVERVS_STUTS value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_AWDDRIVERVS_STUTS[] = {
    {-1, -1}, // Error value
    {0, 0},   // Non-RVS
    {1, 1},   // RVS Range
};
// HONDA_E4WD_FLOW_STATUS value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_E4WD_FLOW_STATUS[] = {
    {-1, -1}, // Error value
    {0, 0},   // 4WD mode disabled
    {1, 1},   // 4WD mode enabled
};
// HONDA_ENG_MG_ZAN_MID value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_MG_ZAN_MID[] = {
    {-1, -1}, // Error value
    {0, 0},   // Default, No request
    {1, 1},   // Display request
};
// HONDA_ENG_DISP_SOC_SEG_COREE value table (1 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENG_DISP_SOC_SEG_COREE[] = {
    {-1, -1}, // Initial value, Error value
};
// HONDA_ILLUMI_AID_ENABLE value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ILLUMI_AID_ENABLE[] = {
    {-1, -1}, // Error
    {0, 0},   // Disable
    {1, 1},   // Enable
};
// The ILLUMI ranges of Illumination_ILLUMI r3.03 Sequence_ILLUMI: the AID
// master step is limited to 130, a step outside 1 to 22 is not taken.
constexpr HondaReadRange kRr_HONDA_ILLUMI_AID_MASTER[] = {{0, 130, true}};
constexpr HondaReadRange kRr_HONDA_ILLUMI_METER_ILL_STEP[] = {{1, 22, false}, {1, 22, false}};
constexpr HondaReadRange kRr_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY[] = {{1, 22, false}};
// HONDA_ILLUMI_AID_STEP — HAPPI "Expected Log Output" on a send (3 rows).
constexpr LogOutput kLog_HONDA_ILLUMI_AID_STEP[] = {
    {"C_AID_STEP_ALL = %u", 0, true},
    {"C_AID_STEP_MET = %u", 1, true},
    {"C_AID_STEP_CMS = %u", 2, true},
};
// HONDA_ILLUMI_AID_STEP writes (HONDA_ILLUMI_AID_STEP r3.02; [2] T.B.D.).
constexpr HondaWriteCheck kWc_HONDA_ILLUMI_AID_STEP[] = {
    {0, 22, "Illumination Overall Out Of Range"},
    {0, 11, "Illumination Meter Out Of Range"},
    {1, 11, "Illumination Cms Out Of Range"},
};
// HONDA_ENGINE_ATMOSPHERIC_PRESSURE value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ENGINE_ATMOSPHERIC_PRESSURE[] = {
    {0, 0},       // Default(91.4 mmHg)/Error
    {1, 1},       // 94.085mmHg
    {255, 255},   // 776.075 mmHg
    {4095, 4095}, // outlier
};
// HONDA_EXPECTED_CHARGING_COMPLETION_TIME value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_EXPECTED_CHARGING_COMPLETION_TIME[] = {
    {0, 0},       // 0 min
    {1023, 1023}, // 1023 minutes
    {4095, 4095}, // outlier
};
// HONDA_METER_GW_3 value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_METER_GW_3[] = {
    {0, 0},             // 0.0cm3
    {65535, 65535},     // 6553.5cm3
    {1048575, 1048575}, // outlier
};
// HONDA_GET_IDS_MODE value table (16 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_GET_IDS_MODE[] = {
    {0, 0},   // Normal
    {1, 1},   // Comfort
    {2, 2},   // Sport
    {3, 3},   // Sport +
    {4, 4},   // Reserved
    {5, 5},   // ECON
    {6, 6},   // Slippery
    {7, 7},   // Lift
    {8, 8},   // TOW
    {9, 9},   // Reserved
    {10, 10}, // Reserved
    {11, 11}, // Reserved
    {12, 12}, // Reserved
    {13, 13}, // Reserved
    {14, 14}, // Reserved
    {15, 15}, // Individual
};
// HONDA_METER_CUSTOMIZEMODE value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_METER_CUSTOMIZEMODE[] = {
    {0, 0}, // not user customize
    {1, 1}, // under user customize
};
// HONDA_GET_SET_HUD_ILLUMI value table (1 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_GET_SET_HUD_ILLUMI[] = {
    {0, 0}, // HUD luminance adjustment function is not operative.
};
// HONDA_GET_SET_HUD_POSITION value table (1 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_GET_SET_HUD_POSITION[] = {
    {0, 0}, // HUD position adjusting function is not operative.
};
// HONDA_GET_SET_HUD_ROTATION value table (1 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_GET_SET_HUD_ROTATION[] = {
    {0, 0}, // HUD tilt adjustment function disabled
};
// HONDA_LOGR_MAXG_INFO value table (3 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_LOGR_MAXG_INFO[] = {
    {0, 0}, // default
    {1, 1}, // 0.5G
    {2, 2}, // 1.5G
};
// HONDA_LOGR_METERLAP_STATUS value table (4 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_LOGR_METERLAP_STATUS[] = {
    {0, 0}, // Uncoordinated state
    {1, 1}, // Measuring automatically
    {2, 2}, // Manual measurement in progress
    {3, 3}, // IG OFF
};
// HONDA_LOGR_ABS_STATUS value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_LOGR_ABS_STATUS[] = {
    {0, 0}, // none (normal)
    {1, 1}, // ABS, EBD failure
};
// HONDA_LOGR_BRAKE_PRESS_STATUS value table (1 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_LOGR_BRAKE_PRESS_STATUS[] = {
    {102, 102}, // 0kPa
};
// HONDA_LOGR_GPS_TIME value table (1 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_LOGR_GPS_TIME[] = {
    {0, 0}, // Invalid value or corrected own vehicle position unavailable
};
// NIGHT_MODE and the Meter illumination signals it is judged from:
// HONDA_ILLUMI_METER_ILL_STATUS_CANCEL [0] (signal id = its propId) and
// [2] (element signal 0x2141E092).
constexpr int32_t kNightMode = 0x11200407;
constexpr int32_t kIllStatusCancel = 0x21410704;
constexpr int32_t kIllStatusSignal = 0x21410704;
constexpr int32_t kIllCancelSignal = 0x2141E092;
// NIGHT_MODE value table (2 wire enumerants)
constexpr ValueTableEntry kVt_NIGHT_MODE[] = {
    {0, 0}, // Day mode
    {1, 1}, // Night mode
};
// NIGHT_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_NIGHT_MODE[] = {
    {"NIGHT_MODE = %d", 0, false},
};
// HONDA_DOOR_POS value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_DOOR_POS[] = {
    {0, 0}, // fully closed
    {1, 1}, // fully open
};
// HONDA_IDS_RES_ANSBACK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_RES_ANSBACK_SET[] = {
    {"C_DA_ANSBACK = %d", 0, false},
};
// HONDA_IDS_CUSTOMIZE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_CUSTOMIZE_SET[] = {
    {"C_METER_DA_CUSTOMIZE_SELECT = %d", 0, false},
};
// HONDA_CUSTOMIZE_IDS_RESET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_RESET[] = {
    {"C_DA_PERSONAL_MODE_RESET = %d", 0, false},
};
// HONDA_CUSTOMIZE_DISP_VEH_SETTING — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DISP_VEH_SETTING[] = {
    {"C_DA_DISP_VEH_SETTING = %d", 0, false},
};
// HONDA_CUSTOMIZE_DISP_SYS_SETTING — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DISP_SYS_SETTING[] = {
    {"C_DA_DISP_SETTING = %d", 0, false},
};
// HONDA_IDS_HPA_SETTIG_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_HPA_SETTIG_REQ[] = {
    {"HONDA_IDS_HPA_SETTIG_REQ = %d", 0, false},
};
// HONDA_ENG_OPERATION_MODE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_OPERATION_MODE[] = {
    {"C_ENG_OPERATION_MODE = %d", 0, false},
    {"ENG_OPERATION_MODE = %d", 1, false},
};
// HONDA_ENG_DISP_SOC_SEG — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_DISP_SOC_SEG[] = {
    {"ENG_DISP_SOC_SEG_READ = %d", 0, false},
};
// HONDA_ENG_DRIVE_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_DRIVE_MODE[] = {
    {"ICM_DRIVE_SYSTEM_MODE = %d", 0, false},
};
// HONDA_ENG_EAWD_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_EAWD_MODE[] = {
    {"ICM_EAWD_E_FLOW_MODE = %d", 0, false},
};
// HONDA_ENG_AWDTRC_SEG — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_AWDTRC_SEG[] = {
    {"AWD_TRCTRQSEG = %d", 0, false},
};
// HONDA_ENG_AWDSMU_SEG — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_AWDSMU_SEG[] = {
    {"AWD_SMUTRQSEG = %d", 0, false},
};
// HONDA_ENG_AWDDRIVERVS_STUTS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_AWDDRIVERVS_STUTS[] = {
    {"AWD_REVERSESTATUS = %d", 0, false},
};
// HONDA_E4WD_FLOW_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_E4WD_FLOW_STATUS[] = {
    {"C_E4WD_E_FLOW_STATUS = %d", 0, false},
};
// HONDA_ENG_MG_ZAN_MID — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_MG_ZAN_MID[] = {
    {"MG_ZAN_MID = %d", 0, false},
};
// HONDA_ENG_DISP_SOC_SEG_COREE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_DISP_SOC_SEG_COREE[] = {
    {"ENG_DISP_SOC_SEG_COREE_READ = %d", 0, false},
};
// HONDA_ILLUMI_AID_ENABLE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ILLUMI_AID_ENABLE[] = {
    {"C_AID_ENABLE = %u", 0, true},
};
// HONDA_ILLUMI_AID_MASTER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ILLUMI_AID_MASTER[] = {
    {"C_AID_MASTER = %u", 0, true},
};
// HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY[] = {
    {"C_ILSTEP_DAYTIME_MEMORY = %u", 0, true},
};
// HONDA_UI_COLOR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_UI_COLOR[] = {
    {"HONDA_UI_COLOR(v=%d)", 0, false},
};
// HONDA_ENGINE_ATMOSPHERIC_PRESSURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENGINE_ATMOSPHERIC_PRESSURE[] = {
    {"HONDA_ENGINE_ATMOSPHERIC_PRESSURE = %u", 0, true},
};
// HONDA_EXPECTED_CHARGING_COMPLETION_TIME — HAPPI "Expected Log Output" (4
// rows), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_EXPECTED_CHARGING_COMPLETION_TIME[] = {
    {"HONDA_FRONT_LEFT_WHEEL_SPEED = %u", 0, true},
    {"HONDA_FRONT_RIGHT_WHEEL_SPEED = %u", 1, true},
    {"HONDA_RL_WHEEL_SPEED = %u", 2, true},
    {"HONDA_RR_WHEEL_SPEED = %u", 3, true},
};
// HONDA_GET_IDS_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_IDS_MODE[] = {
    {"HONDA_ENEOUT_CONSUMPTION = %u", 0, true},
};
// HONDA_LOGR_MAXG_INFO — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_MAXG_INFO[] = {
    {"C_LOGR_METER_GMT_MAXG = %u", 0, true},
};
// HONDA_LOGR_METERLAP_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_METERLAP_STATUS[] = {
    {"C_LOGR_LOGSTATUS_METER = %u", 0, true},
};
// HONDA_LOGR_ABS_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_ABS_STATUS[] = {
    {"C_VSA_ABS_EBD_MIL = %u", 0, true},
};
// HONDA_LOGR_BRAKE_PRESS_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_BRAKE_PRESS_STATUS[] = {
    {"C_BRAKE_PRESSURE = %u", 0, true},
};
// HONDA_BLINKER_INFO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BLINKER_INFO[] = {
    {"TURN_COM_ERR = %d", 0, false},
    {"TURNL = %d", 1, false},
    {"TURNR = %d", 2, false},
};
// HONDA_ILLUMI_METER_ILL_STATUS_CANCEL — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ILLUMI_METER_ILL_STATUS_CANCEL[] = {
    {"C_METER_ILL_STATUS = %u", 0, true},
    {"C_ACILL = %u", 1, true},
    {"C_METER_ILL_CANCEL = %u", 2, true},
    {"C_ILCANCEL = %u", 3, true},
};
// HONDA_ILLUMI_METER_ILL_STEP — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ILLUMI_METER_ILL_STEP[] = {
    {"C_METER_ILL_STEP = %u", 0, true},
    {"C_ILSTEP = %u", 1, true},
};
// HONDA_TRIP_AVG_FUEL_CURRENT — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRIP_AVG_FUEL_CURRENT[] = {
    {"C_METER_ECO_AVG_FUEL_CURRENT = %u", 0, true},
    {"C_TRICOM4_UNIT = %u", 4, true},
    {"PREV_AVG_FUEL = %u", 6, true},
    {"AVG_FUEL_UNIT = %u", 7, true},
};
// HONDA_TRIP_DISPLAY_A — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRIP_DISPLAY_A[] = {
    {"C_DISPLAY_TRIPA = %u", 0, true},
    {"C_DISPLAY_UNIT = %u", 1, true},
    {"C_TRICOM_AVG_FUELA = %u", 2, true},
    {"C_METER_ECO_TRIPA_OVERFLOW = %u", 3, true},
    {"C_TRICOM2_UNIT = %u", 4, true},
};
// HONDA_TRIP_DISPLAY_B — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRIP_DISPLAY_B[] = {
    {"C_DISPLAY_TRIPB = %u", 0, true},
    {"C_DISPLAY_UNIT = %u", 1, true},
    {"C_TRICOM_AVG_FUELB = %u", 2, true},
    {"C_METER_ECO_TRIPB_OVERFLOW = %u", 3, true},
    {"C_TRICOM2_UNIT = %u", 4, true},
};
// HONDA_ADAS_APP_DATA — HAPPI "Expected Log Output" (7 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ADAS_APP_DATA[] = {
    {"ADAS_APP_DATA_COM_ERR = %d", 0, false},
    {"POS_OBS_X = %d", 1, false},
    {"POS_OBS_Y = %d", 2, false},
    {"POS_LINE_R = %d", 3, false},
    {"POS_LINE_L = %d", 4, false},
    {"QUALITY_LINE_R = %d", 5, false},
    {"QUALITY_LINE_L = %d", 6, false},
};
// HONDA_SRS_G — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SRS_G[] = {
    {"SRS_G_COM_ERR = %d", 0, false}, {"SRS_LAT_G = %d", 1, false},
    {"SRS_LON_G = %d", 2, false},     {"SRS_LAT_ERR = %d", 3, false},
    {"SRS_LON_ERR = %d", 4, false},
};
// HONDA_BRAKE_INFO — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BRAKE_INFO[] = {
    {"BRAKE_INFO_COM_ERR = %d", 0, false}, {"SW_STATUS_BRAKE = %d", 1, false},
    {"MASTER_PRESS = %d", 2, false},       {"REQ_PRESS = %d", 3, false},
    {"MCPRESS_FAIL = %d", 4, false},       {"BPS_FAIL = %d", 5, false},
};
// HONDA_AP_ABS_VSA_INFO — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_AP_ABS_VSA_INFO[] = {
    {"AP_ABS_VSA_COM_ERR = %d", 0, false}, {"ACPEDAL_POSITION = %d", 1, false},
    {"ACPEDAL_ERR = %d", 2, false},        {"ABS_CTRL = %d", 3, false},
    {"VSA_TCS_CTRL = %d", 4, false},       {"VSA_ABS_EBD_MIL = %d", 5, false},
    {"VSA_VSA_TCS_MIL = %d", 6, false},    {"VSA_VSA_CTRL = %d", 7, false},
};
// HONDA_STR_ANGLE — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_STR_ANGLE[] = {
    {"STR_COM_ERR = %d", 0, false},  {"STR_ANGLE = %d", 1, false},
    {"STR_SPEED = %d", 2, false},    {"STR_SENSOR_ERR = %d", 3, false},
    {"STR_COMP_CAL = %d", 4, false},
};
// HONDA_YAW1 — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_YAW1[] = {
    {"YAW_1_COM_ERR = %d", 0, false},
    {"YAW_1 = %d", 1, false},
    {"YAW_1_SRS_T_ERR = %d", 2, false},
    {"YAW_1_SRS_P_ERR = %d", 3, false},
};
// HONDA_SRS_G_WRITE — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SRS_G_WRITE[] = {
    {"SRS_G_COM_ERR_WRITE = %d", 0, false},
    {"SRS_LAT_ERR_WRITE = %d", 1, false},
    {"SRS_LON_ERR_WRITE = %d", 2, false},
    {"SRS_LAT_G_WRITE = %d", 3, false},
    {"SRS_LON_G_WRITE = %d", 4, false},
};
// HONDA_ADAS_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ADAS_STATUS[] = {
    {"ADAS_STATUS_COM_ERR = %d", 0, false}, {"CC_MAIN_STATUS = %d", 1, false},
    {"LKAS_SHOW_LANE = %d", 2, false},      {"LKAS_READY = %d", 3, false},
    {"SWST_CC_STD = %d", 4, false},         {"SWST_LKAS_DIST = %d", 5, false},
    {"ACC_DISP_SPEED = %d", 6, false},      {"ACC_IND_DIST = %d", 7, false},
};
// HONDA_BSI_CTM_STATUS — HAPPI "Expected Log Output" (7 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BSI_CTM_STATUS[] = {
    {"CTM_STATUS_COM_ERR = %d", 0, false},  {"CTM_BUZZER = %d", 1, false},
    {"CTM_SYS_STATUS = %d", 2, false},      {"CTM_SYS_FAIL = %d", 3, false},
    {"CTM_SYS_UNAVAILABLE = %d", 4, false}, {"CTM_ALERT_LEFT = %d", 5, false},
    {"CTM_ALERT_RIGHT = %d", 6, false},
};
// HONDA_IND_FAIL1 — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IND_FAIL1[] = {
    {"C_IND_FAIL1_1BYTE = %u", 0, true}, {"C_IND_FAIL1_2BYTE = %u", 1, true},
    {"C_IND_FAIL1_3BYTE = %u", 2, true}, {"C_IND_FAIL1_4BYTE = %u", 3, true},
    {"C_IND_FAIL1_5BYTE = %u", 4, true}, {"C_IND_FAIL1_6BYTE = %u", 5, true},
    {"C_IND_FAIL1_7BYTE = %u", 6, true}, {"C_IND_FAIL1_8BYTE = %u", 7, true},
};
// HONDA_MET_PHONE2 — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MET_PHONE2[] = {
    {"HONDA_PLUG_CONNECT_STATUS = %u", 0, true},
    {"HONDA_CHARGING_MODE = %u", 1, true},
    {"HONDA_EVSE_STATUS = %u", 2, true},
    {"HONDA_REQUEST_SOC_UPLOAD = %u", 3, true},
};
// HONDA_MET_TCU2 — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MET_TCU2[] = {
    {"HONDA_EV_RANGE = %u", 0, true},
    {"HONDA_EV_RANGE_UNIT = %u", 1, true},
    {"HONDA_ENEOUT_STOP_REASON = %u", 2, true},
    {"HONDA_ENEOUT_CONSUMPTION = %u", 3, true},
    {"HONDA_EV_RANGE_ACC_OFF = %u", 4, true},
};
// HONDA_METER_GW_1 — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_GW_1[] = {
    {"HONDA_LONGITUDE_ACCELERATION = %u", 0, true},
    {"HONDA_LATITUDE_ACCELERATION = %u", 1, true},
    {"HONDA_BRAKE_PRESSURE = %u", 2, true},
    {"HONDA_STEERING_SPEED = %u", 3, true},
};
// HONDA_METER_GW_2 — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_GW_2[] = {
    {"HONDA_ABS_EBS_ACTIVATED = %u", 0, true},
    {"HONDA_FRONT_RIGHT_TIRE_PRESSURED = %u", 1, true},
    {"HONDA_FRONT_LEFT_TIRE_PRESSURED = %u", 2, true},
    {"HONDA_REAR_RIGHT_TIRE_PRESSURED = %u", 3, true},
    {"HONDA_REAR_LEFT_TIRE_PRESSURED = %u", 4, true},
};
// HONDA_ODO_TRIP — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ODO_TRIP[] = {
    {"HONDA_MATER_TOTAL_TRIP = %u", 0, true},
    {"HONDA_DISPLAY_UNIT = %u", 1, true},
};
// HONDA_SRS — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SRS[] = {
    {"HONDA_SRS_CDSFR = %u", 0, true},
    {"HONDA_SRS_CDSSD = %u", 1, true},
    {"HONDA_SRS_CDSRR = %u", 2, true},
    {"HONDA_SRS_CDSRO = %u", 3, true},
    {"HONDA_SRS_AIRBAG_DEPLOY = %u", 4, true},
    {"HONDA_SRS_HI_CDS = %u", 5, true},
};
// HONDA_TRICOM1 — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRICOM1[] = {
    {"HONDA_METER_INSTANTANEOUS_FUEL_CONSUMPTION = %u", 0, true},
    {"HONDA_METER_INSTANTANEOUS_FUEL_TARGET_SEG = %u", 1, true},
    {"HONDA_METER_INSTANTANEOUS_FUEL_MAX_SEG = %u", 2, true},
    {"HONDA_METER_INSTANTANEOUS_FUEL_MAX_VALUE = %u", 3, true},
};
// HONDA_TRICOM6 — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRICOM6[] = {
    {"C_FUEL_VOLUME = %u", 0, true},  {"C_FUEL_MODE = %u", 1, true},
    {"C_FUEL_RATIO = %u", 2, true},   {"C_LOW_FUEL_WARN = %u", 3, true},
    {"C_1DRVCYC_TRIP = %u", 4, true},
};
// HONDA_VSPNE_ECON_EV — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_VSPNE_ECON_EV[] = {
    {"HONDA_ECO_SWITCH = %u", 0, true},
    {"HONDA_READY_TO_DRIVE = %u", 1, true},
};
// HONDA_IGNITION_CYCLE_COUNT — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IGNITION_CYCLE_COUNT[] = {
    {"HONDA_TOTAL_IG_CYCLE = %u", 0, true},
    {"HONDA_BATTERY_CLR_IG_CYCLE = %u", 1, true},
};
// HONDA_GET_EVSE_INFO — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_EVSE_INFO[] = {
    {"HONDA_CHARGING_MODE = %u", 0, true},
    {"HONDA_EVSE_STATUS = %u", 1, true},
};
// HONDA_AT — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_AT[] = {
    {"C_AT1 = %u", 0, true}, {"C_AT2 = %u", 1, true},
    {"C_AT3 = %u", 2, true}, {"C_ATD = %u", 3, true},
    {"C_ATN = %u", 4, true}, {"C_ATP = %u", 5, true},
    {"C_ATR = %u", 6, true}, {"C_ENGMIL = %u", 7, true},
};
// HONDA_ESL_WHEEL — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ESL_WHEEL[] = {
    {"C_ESLFL = %u", 0, true},
    {"C_ESLFR = %u", 1, true},
    {"C_ESLRL = %u", 2, true},
    {"C_ESLRR = %u", 3, true},
};
// HONDA_MAINTENANCE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MAINTENANCE[] = {
    {"C_I_CAR_CONDITION_MAINT = %u", 0, true},
    {"C_MAINT_OIL_LIFE = %u", 1, true},
};
// HONDA_VSPNE — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_VSPNE[] = {
    {"C_NE = %u", 0, true},
    {"C_VSP = %u", 1, true},
    {"C_VSPWHEEL = %u", 2, true},
    {"C_METER_DISPLAY_SPEED = %u", 3, true},
};
// HONDA_YAW1_WRITE — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_YAW1_WRITE[] = {
    {"YAW_1_COM_ERR_WRITE = %d", 0, false},
    {"YAW_1_SRS_T_ERR_WRITE = %d", 1, false},
    {"YAW_1_SRS_P_ERR_WRITE = %d", 2, false},
    {"YAW_1_WRITE = %d", 3, false},
};
// HONDA_POWER_WINDOW_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_POWER_WINDOW_STATUS[] = {
    {"C_DR_WINDOW_CLOSE1 = %u", 0, true}, {"C_AS_WINDOW_CLOSE1 = %u", 1, true},
    {"C_RR_WINDOW_CLOSE1 = %u", 2, true}, {"C_RL_WINDOW_CLOSE1 = %u", 3, true},
    {"C_SR_CLOSE1 = %u", 4, true},        {"C_SR_APPLY = %u", 5, true},
    {"C_2DOOR_TYPE = %u", 6, true},       {"C_WINDOWFAIL = %u", 7, true},
};
// HONDA_ENG_EPS_INFO — HAPPI "Expected Log Output" (7 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_EPS_INFO[] = {
    {"ENG_EPS_COM_ERR = %d", 0, false},
    {"ENG_SW_STATUS_BRAKE_NO = %u", 1, true},
    {"EPS_DAAS_ATTENTION_LEVEL = %u", 2, true},
    {"EPS_DAAS_WORK = %u", 3, true},
    {"EPS_DAAS_SETTING = %u", 4, true},
    {"EPS_DAAS_ATTENTION_ALERT_FLAG_ON = %u", 5, true},
    {"ENG_DMC_COM_ERR = %d", 0, false},
};
// HONDA_ATF_INDICATOR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ATF_INDICATOR[] = {
    {"EAT_ATF_IND = %u", 0, true},
};
// HONDA_BCMSW_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BCMSW_STATUS[] = {
    {"C_FUELLIDSW_MICU = %u", 0, true},
    {"C_CHARGELIDSW = %u", 1, true},
};
// HONDA_BELT_REMINDER — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BELT_REMINDER[] = {
    {"SRS_BCM_COM_ERR = %d", 0, false},
    {"SRS_DR_BELT = %u", 1, true},
    {"SRS_PS1_BELT = %u", 2, true},
    {"SRS_RR_LEFT_BELT = %u", 3, true},
    {"SRS_RR_CENTER_BELT = %u", 4, true},
    {"SRS_RR_RIGHT_BELT = %u", 5, true},
    {"SRS_2ND_ROW_L_BELT_BUCKLE = %u", 6, true},
    {"SRS_2ND_ROW_C_BELT_BUCKLE = %u", 7, true},
};
// HONDA_BIM_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BIM_STATUS[] = {
    {"C_BIM_ALERT_ACTIVE = %u", 0, true},
    {"BSI_ALERT_L = %u", 1, true},
};
// HONDA_BIS_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BIS_STATUS[] = {
    {"C_BIS_ALERT_ACTIVE = %u", 0, true},
    {"BSI_ALERT_R = %u", 1, true},
};
// HONDA_CLUTCH_PEDAL — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CLUTCH_PEDAL[] = {
    {"EPB_CLUTCH_PEDAL_STROKE = %u", 0, true},
    {"EPB_CLUTCH_PEDAL_FAIL = %u", 1, true},
};
// HONDA_DOORLOCK_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_DOORLOCK_STATUS[] = {
    {"C_DOORLOCK = %u", 0, true},
};
// HONDA_ENGINE_HOOD — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENGINE_HOOD[] = {
    {"C_HOOD = %u", 0, true},
};
// HONDA_ENGINE_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENGINE_STATUS[] = {
    {"ENG_COM_ERR = %d", 0, false},
    {"ENG_INTAKE_AIR_TEMP = %u", 1, true},
    {"ENG_OIL_PRESSURE = %u", 2, true},
    {"ENG_TURBO_PRESSURE = %u", 3, true},
    {"ENG_OIL_TEMP = %u", 4, true},
    {"ENG_MT_GEAR_POSITION = %u", 5, true},
    {"ENG_FUEL_USED = %u", 6, true},
    {"ENG_OILPURESSUR_LAMP_METER_INT = %u", 7, true},
};
// HONDA_IND_NORMAL — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IND_NORMAL[] = {
    {"C_IND_NORMAL_1BYTE = %u", 0, true}, {"C_IND_NORMAL_2BYTE = %u", 1, true},
    {"C_IND_NORMAL_3BYTE = %u", 2, true}, {"C_IND_NORMAL_4BYTE = %u", 3, true},
    {"C_IND_NORMAL_5BYTE = %u", 4, true},
};
// HONDA_SRS_SENSOR_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SRS_SENSOR_STATUS[] = {
    {"SRS_SENSOR_STATE_IG = %u", 0, true},
    {"SRS_SENSOR_START_UP = %u", 1, true},
};
// HONDA_TRAFFIC_SIGN — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRAFFIC_SIGN[] = {
    {"FCM_INFO_IND_TSR_SIGN_R_SIDE = %u", 0, true},
    {"FCM_INFO_IND_TSR_SIGN_L_SIDE = %u", 1, true},
    {"FCM_INFO_IND_TSR_ADD_R_SIDE = %u", 2, true},
    {"FCM_INFO_IND_TSR_ADD_L_SIDE = %u", 3, true},
};
// HONDA_HEADLIGHT_SW — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_HEADLIGHT_SW[] = {
    {"C_SMALL = %u", 0, true},
    {"C_HLLO = %u", 1, true},
    {"C_HLHIRLY = %u", 2, true},
    {"C_PASS = %u", 3, true},
};
// HONDA_CRUISE_STATUS — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CRUISE_STATUS[] = {
    {"ENG_COM_ERR = %d", 0, false},
    {"ENG_CRUISE_STATUS_CRUISE_LMP = %u", 1, true},
    {"ENG_CRUISE_MEMORY_SPEED = %u", 2, true},
};
// HONDA_DISTANCE_TRAVELLED — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_DISTANCE_TRAVELLED[] = {
    {"ENG_COM_ERR = %d", 0, false},
    {"EAT_REF_DISTANCE_TRAVELLED = %u", 1, true},
};
// HONDA_OUTTEMP_UNIT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_OUTTEMP_UNIT[] = {
    {"C_TRICOM_OUTTEMP_UNIT = %u", 0, true},
};
// HONDA_VEHICLE_STANDSTILL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_VEHICLE_STANDSTILL[] = {
    {"VSA_VEHICLE_STANDSTILL = %u", 0, true},
};
// HONDA_GEAR_POSITION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GEAR_POSITION[] = {
    {"TM_GEAR_POSITION_ACTUAL = %u", 0, true},
};
// HONDA_SRS_SENSOR_STATUS_WRITE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SRS_SENSOR_STATUS_WRITE[] = {
    {"SRS_SENSOR_STATE_IG_WRITE = %u", 0, true},
    {"SRS_SENSOR_START_UP_WRITE = %u", 1, true},
};
// HONDA_LOGR_NAVILAP_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_NAVILAP_STATUS[] = {
    {"C_LOGR_LOGSTATUS_APP = %u", 0, true},
    {"C_LOGR_LAP_CORRECTION = %u", 1, true},
};
// HONDA_LOGR_CONTENT_LAYOUT — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_CONTENT_LAYOUT[] = {
    {"C_LOGR_METER_LO1_CONTENTS = %u", 0, true},
    {"C_LOGR_METER_LO2_CONTENTS = %u", 1, true},
    {"C_LOGR_METER_LO3_CONTENTS = %u", 2, true},
    {"C_LOGR_METER_LO4_CONTENTS = %u", 3, true},
    {"C_LOGR_METER_LO5_CONTENTS = %u", 4, true},
    {"C_LOGR_METER_LO6_CONTENTS = %u", 5, true},
    {"C_LOGR_METER_WATERTEMP_SET = %u", 6, true},
    {"C_LOGR_METER_OILTEMP_SET = %u", 7, true},
};
// HONDA_LOGR_SIDE_G_INFO — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_SIDE_G_INFO[] = {
    {"C_SRS_LAT_G = %u", 0, true},
    {"C_SRS_P_ERR_LAT_G = %u", 1, true},
    {"C_SRS_LON_G = %u", 2, true},
    {"C_SRS_P_ERR_LON_G = %u", 3, true},
};
// HONDA_LOGR_BRAKE_LAMP_STATUS — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_BRAKE_LAMP_STATUS[] = {
    {"C_ENG_SW_STATUS_BRAKE_NO = %u", 0, true},
    {"C_VSA_ACT_BRAKERELAY = %u", 1, true},
    {"C_VSA_FAIL_MC_PRESSURE_SENSOR = %u", 2, true},
};
// HONDA_LOGR_CI_INFO1 — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_CI_INFO1[] = {
    {"C_METER_LOGR_STEERANGL_DISP = %u", 0, true},
    {"C_METER_LOGR_YAW_DISP = %u", 1, true},
    {"C_METER_LOGR_ACCELPOS_DISP = %u", 2, true},
    {"C_METER_LOGR_BRAKEPRES_DISP = %u", 3, true},
    {"C_METER_LOGR_OILPRES_DISP = %u", 4, true},
    {"C_METER_LOGR_CLUTCHPOS_DISP = %u", 5, true},
};
// HONDA_LOGR_CI_INFO2 — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_CI_INFO2[] = {
    {"C_METER_LOGR_WATERTEMP_DISP = %u", 0, true},
    {"C_METER_LOGR_ATMOS_DISP = %u", 1, true},
    {"C_METER_LOGR_PRES_UNIT = %u", 2, true},
    {"C_METER_LOGR_INTAKETEMP_DISP = %u", 3, true},
    {"C_METER_LOGR_ENGTEMP_DISP = %u", 4, true},
    {"C_METER_LOGR_BOOSTPRES_DISP = %u", 5, true},
};
// HONDA_LOGR_LAP_TIME — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_LAP_TIME[] = {
    {"C_LOGR_LAP_REALTIME_MULTI0 = %u", 0, true},
    {"C_LOGR_LAP_REALTIME_MULTI1 = %u", 1, true},
    {"C_LOGR_LAP_REALTIME_MULTI2 = %u", 2, true},
    {"C_LOGR_LAP_LASTTIME_MULTI0 = %u", 3, true},
    {"C_LOGR_LAP_LASTTIME_MULTI1 = %u", 4, true},
    {"C_LOGR_LAP_LASTTIME_MULTI2 = %u", 5, true},
    {"C_LOGR_LAP_LAPCOUNT = %u", 6, true},
    {"C_LOGR_LAP_LAST_LAPCOUNT = %u", 7, true},
};
// HONDA_LOGR_BESTLAP_TIME — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_BESTLAP_TIME[] = {
    {"C_LOGR_LAP_GAP_MULTI0 = %u", 0, true},
    {"C_LOGR_LAP_GAP_MULTI1 = %u", 1, true},
    {"C_LOGR_LAP_GAP_MULTI2 = %u", 2, true},
    {"C_LOGR_LAP_FASTTEST_MULTI0 = %u", 3, true},
    {"C_LOGR_LAP_FASTTEST_MULTI1 = %u", 4, true},
    {"C_LOGR_LAP_FASTTEST_MULTI2 = %u", 5, true},
    {"C_LOGR_LAP_FASTTEST_LAPCOUNT = %u", 6, true},
    {"C_LOGR_LAP_GAP_HEADER = %u", 7, true},
};
// HONDA_LOGR_G_INFO1 — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_G_INFO1[] = {
    {"C_METER_LOGR_GMT_POSI_X = %u", 0, true},
    {"C_METER_LOGR_GMT_SENSORFAIL = %u", 1, true},
    {"C_METER_LOGR_GMT_POSI_Y = %u", 2, true},
    {"C_ENG_MT_GEAR_POSITION = %u", 3, true},
};
// HONDA_LOGR_LIMITER_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_LIMITER_STATUS[] = {
    {"C_MET_CUSTOM_LIMITER = %u", 0, true},
    {"C_MET_CUSTOM_LIMITER_ENG_STATE = %u", 1, true},
};
// HONDA_LOGR_LIMITER_CUSTOM — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_LIMITER_CUSTOM[] = {
    {"C_CUSTOM_LIMITER = %u", 0, true},
    {"C_CIRCUIT_AREA_DET = %u", 1, true},
};
// HONDA_LOGR_STEERING_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_STEERING_STATUS[] = {
    {"C_STR_COMP_CAL = %u", 0, true},
    {"C_STR_STATE_OK = %u", 1, true},
};
// HONDA_LOGR_SRS_CULHPDL_STATUS — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_SRS_CULHPDL_STATUS[] = {
    {"C_EPB_CLUTCH_PEDAL_FAIL = %u", 0, true},
    {"C_SRS_SENSOR_STATE_IG = %u", 1, true},
    {"C_SRS_SENSOR_START_UP = %u", 2, true},
};
// HONDA_LOGR_GPS_POSITION — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_GPS_POSITION[] = {
    {"C_CIRCUITMODE_ICB_LON = %u", 0, true},
    {"C_CIRCUITMODE_ICB_LAT = %u", 1, true},
};
// HONDA_LOGR_GPS_TIME — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LOGR_GPS_TIME[] = {
    {"C_CIRCUITMODE_ICB_TIME = %u", 0, true},
};
// HONDA_CUSTOMIZE_IACC_SETUP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IACC_SETUP[] = {
    {"C_MET_CUSTOM_IACC_SETUP_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_IACC_SETUP_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IACC_SETUP_SET[] = {
    {"C_CUSTOM_IACC_SETUP_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_REV_MATCH — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REV_MATCH[] = {
    {"C_MET_CUSTOM_REV_MATCTH_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_REV_MATCH_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REV_MATCH_SET[] = {
    {"C_CUSTOM_REV_MATCTH_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_HSS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HSS[] = {
    {"C_MET_CUSTOM_AHB_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_HSS_ADB_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HSS_ADB_SET[] = {
    {"C_CUSTOM_AHBADB_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_ADB — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ADB[] = {
    {"C_MET_CUSTOM_ADB_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_PEAEMG — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PEAEMG[] = {
    {"C_ICM_PEAEMG_SETTING_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_PEAEMG_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PEAEMG_SET[] = {
    {"C_METER_PEAEMG_SETTING_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_PKS_RR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PKS_RR[] = {
    {"C_MET_CUSTOM_PKS_RR_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_PKS_RR_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PKS_RR_SET[] = {
    {"C_CUSTOM_PKS_RR_STATUS = %x", 0, true},
};
// HONDA_CUSTOMIZE_EAS_PH — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EAS_PH[] = {
    {"C_MET_CUSTOM_EAS_PARKED_HEIGHT = %x", 0, true},
};
// HONDA_CUSTOMIZE_EAS_PH_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EAS_PH_SET[] = {
    {"C_CUSTOM_PARKED_HEIGHT_MODE = %x", 0, true},
};
// HONDA_CUSTOMIZE_EAS_LC — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EAS_LC[] = {
    {"C_MET_CUSTOM_EAS_MODE = %x", 0, true},
};
// HONDA_CUSTOMIZE_EAS_LC_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EAS_LC_SET[] = {
    {"C_CUSTOM_EAS_MODE = %x", 0, true},
};
// HONDA_CUSTOMIZE_TSR_SRBUZ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TSR_SRBUZ[] = {
    {"C_MET_CUSTOM_TSR_SRBUZ_ONOFF = %x", 0, true},
};
// HONDA_CUSTOMIZE_TSR_SRBUZ_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TSR_SRBUZ_SET[] = {
    {"C_CUSTOM_TSR_SRBUZ_ONOFF = %x", 0, true},
};
// HONDA_MAINT_RESET_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MAINT_RESET_MODE[] = {
    {"C_MAINT_RESET_MODE = %x", 0, true},
};
// HONDA_MAINT_RESET_REQ — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MAINT_RESET_REQ[] = {
    {"C_MAINT_RESET_ITEM = %x", 0, true},
    {"C_MAINT_RESET_REQ = %x", 1, true},
};
// HONDA_MAINT_RESULT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MAINT_RESULT[] = {
    {"C_MAINT_RESULT = %x", 0, true},
};
// HONDA_IDS_REQ_ANSBACK — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_REQ_ANSBACK[] = {
    {"C_IMG_IDS_REQ_ANSBACK = %x", 0, true},
    {"C_IMG_IDS_GRP_B1_MODE = %x", 1, true},
    {"C_METER_IDS_SW_TURN = %x", 2, true},
};
// HONDA_IDS_REQ_DISP_CUSTOMIZE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_REQ_DISP_CUSTOMIZE[] = {
    {"C_IMG_PERSONAL_MODE_SELECT = %x", 0, true},
};
// HONDA_IDS_DISP_CUSTOMIZE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_DISP_CUSTOMIZE_SET[] = {
    {"C_DA_PERSONAL_MODE_FCBVEHSET = %x", 0, true},
};
// HONDA_IDS_SYSTEM_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_SYSTEM_STATUS[] = {
    {"C_IMG_IDS_NORMAL = %x", 0, true},
    {"C_DA_BUS_NORMAL = %x", 1, true},
};
// HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE[] = {
    {"C_IMG_IND_GAUGE_AVAIL_TRIM = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_ENGINE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ENGINE[] = {
    {"C_IMG_ICON1 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_SUSPENSION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION[] = {
    {"C_IMG_ICON2 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_STEERING — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_STEERING[] = {
    {"C_IMG_ICON3 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_GAUGE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_GAUGE[] = {
    {"C_IMG_ICON6 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_IDLESTOP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP[] = {
    {"C_IMG_IDLE_STOP_SET = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_REVMATCH — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_REVMATCH[] = {
    {"C_IMG_ICON_REVMATCH = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_PTSOUND — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_PTSOUND[] = {
    {"C_IMG_ICON_PTSOUND = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_ACC — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ACC[] = {
    {"C_IMG_ICON_ACC = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_ENGINE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ENGINE_SET[] = {
    {"C_DA_ICON1 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_SUSPENSION_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION_SET[] = {
    {"C_DA_ICON2 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_STEERING_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_STEERING_SET[] = {
    {"C_DA_ICON3 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_GAUGE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_GAUGE_SET[] = {
    {"C_DA_ICON6 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_IDLESTOP_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP_SET[] = {
    {"C_DA_IDLE_STOP_SET = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_REVMATCH_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_REVMATCH_SET[] = {
    {"C_DA_IDS_ICON_REVMATCH = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_PTSOUND_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_PTSOUND_SET[] = {
    {"C_DA_IDS_ICON_PTSOUND = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_ACC_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ACC_SET[] = {
    {"C_DA_IDS_ICON_ACC = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_SETTING_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_SETTING_STATUS[] = {
    {"C_IMG_PERSONAL_SET_ACT = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_RESET_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_RESET_STATUS[] = {
    {"C_IMG_PERSONAL_MODE_RESET_ACT = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_LIGHTING — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_LIGHTING[] = {
    {"C_IMG_ICON4 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_LIGHTING_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_LIGHTING_SET[] = {
    {"C_DA_ICON4 = %x", 0, true},
};
// HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP[] = {
    {"C_IMG_IND_IDLE_STOP_AVAIL_TRIM = %x", 0, true},
};
// HONDA_IDS_REQ_MID — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_REQ_MID[] = {
    {"C_IMG_IDS_MID = %x", 0, true},
};
// HONDA_IDS_HPA_ALL_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDS_HPA_ALL_SET[] = {
    {"HONDA_IDS_HPA_ALL_SET = %d...", 0, false},
};
// HONDA_IND_FAIL2 — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IND_FAIL2[] = {
    {"HONDA_IND_FAIL2 = %u", 0, true},
};
// HONDA_IDLING_STOP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_IDLING_STOP[] = {
    {"C_ISSIG = %u", 0, true},
};
// HONDA_ENGINE_COOLANT_TEMPERATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENGINE_COOLANT_TEMPERATURE[] = {
    {"HONDA_ENGINE_COOLANT_TEMPERATURE = %u", 0, true},
};
// HONDA_EV_REMAINING_BATTERY_CAPACITY — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_EV_REMAINING_BATTERY_CAPACITY[] = {
    {"HONDA_EV_REMAINING_BATTERY_CAPACITY = %u", 0, true},
};
// HONDA_SEATBELT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SEATBELT[] = {
    {"HONDA_OCCUPANT_SITS_IN_PASSENGER_SEAT = %u", 0, true},
};
// HONDA_DOOR_POS — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_DOOR_POS[] = {
    {"C_DRSWDR = %d", 0, false},  {"C_DRSWRD = %d", 1, false},
    {"C_DRSWAS = %d", 2, false},  {"C_DRSWRA = %d", 3, false},
    {"C_TRUNKSW = %d", 4, false},
};

// HONDA_ENG_EPS_INFO — the error bit of the frame feeding each element (bit0
// DMC_0CD9AD20, bit1 ENG_17C).
constexpr int8_t kEf_HONDA_ENG_EPS_INFO[] = {-1, 1, 0, 0, 0, 0};

// HONDA_BELT_REMINDER — the error bit of the frame feeding each element (bit0
// SRS_0CD9AD2B).
constexpr int8_t kEf_HONDA_BELT_REMINDER[] = {-1, 0,  0,  0,  0,  0,  0, 0,
                                              0,  -1, -1, -1, -1, -1, -1};

// HONDA_ENGINE_STATUS — the error bit of the frame feeding each element (bit0
// ENG_324).
constexpr int8_t kEf_HONDA_ENGINE_STATUS[] = {-1, 0, -1, -1, -1, -1, 0, 0};

// HONDA_CRUISE_STATUS — the error bit of the frame feeding each element (bit0
// ENG_17C, bit1 ENG_324).
constexpr int8_t kEf_HONDA_CRUISE_STATUS[] = {-1, 0, 1};

// HONDA_DISTANCE_TRAVELLED — the error bit of the frame feeding each element
// (bit0 TM_158).
constexpr int8_t kEf_HONDA_DISTANCE_TRAVELLED[] = {-1, 0};

// HONDA_DOORLOCK_STATUS — raw values that are not a change of the property.
constexpr int32_t kIgn_HONDA_DOORLOCK_STATUS[] = {255};

// HONDA_DOOR_POS — the area each read signal (by index=) fills, for a
// driver on the right (also when the side is unknown) and on the left.
constexpr HondaAreaRoute kAr_HONDA_DOOR_POS[] = {
    {0, 0x00000004, 0x00000001}, // DOOR_1_RIGHT / DOOR_1_LEFT
    {1, 0x00000040, 0x00000010}, // DOOR_2_RIGHT / DOOR_2_LEFT
    {2, 0x00000001, 0x00000004}, // DOOR_1_LEFT / DOOR_1_RIGHT
    {3, 0x00000010, 0x00000040}, // DOOR_2_LEFT / DOOR_2_RIGHT
    {4, 0x20000000, 0x20000000}, // DOOR_REAR / DOOR_REAR
};

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x11200407), // NIGHT_MODE
    static_cast<int32_t>(0x21100802), // HONDA_METER_TM_DISPLAYTIME
    static_cast<int32_t>(0x21100A03), // HONDA_TRIP_AVG_FUEL_UNIT_DISPLAY
    static_cast<int32_t>(0x21100A04), // HONDA_AVG_FUEL_UNIT_DISPLAY
    static_cast<int32_t>(0x21104300), // HONDA_METER_SUPPORTED_LANGUAGES_READ
    static_cast<int32_t>(0x21104301), // HONDA_METER_LANGUAGE_READ
    static_cast<int32_t>(0x21104302), // HONDA_METER_LANGUAGE_SEND_REQUEST
    static_cast<int32_t>(0x2110B079), // HONDA_GET_ITEM_CODE
    static_cast<int32_t>(0x21200308), // HONDA_HUD_INFO
    static_cast<int32_t>(0x21200401), // HONDA_IDS_RES_ANSBACK_SET
    static_cast<int32_t>(0x21200402), // HONDA_IDS_CUSTOMIZE_SET
    static_cast<int32_t>(0x2120041A), // HONDA_CUSTOMIZE_IDS_RESET
    static_cast<int32_t>(0x2120041C), // HONDA_CUSTOMIZE_DISP_VEH_SETTING
    static_cast<int32_t>(0x2120041D), // HONDA_CUSTOMIZE_DISP_SYS_SETTING
    static_cast<int32_t>(0x2120041F), // HONDA_CUSTOMIZE_IDS_ENABLE_LIGHTING
    static_cast<int32_t>(0x21200426), // HONDA_IDS_HPA_SETTIG_REQ
    static_cast<int32_t>(0x21204303), // HONDA_METER_LANGUAGE_RECEIVE_RESPONSE
    static_cast<int32_t>(0x2120B077), // HONDA_NOTIFY_PERSONAL_SETTING
    static_cast<int32_t>(0x214002F1), // HONDA_ENG_OPERATION_MODE
    static_cast<int32_t>(0x214002F2), // HONDA_ENG_DISP_SOC_SEG
    static_cast<int32_t>(0x214002F4), // HONDA_ENG_DRIVE_MODE
    static_cast<int32_t>(0x214002F5), // HONDA_ENG_EAWD_MODE
    static_cast<int32_t>(0x214002F6), // HONDA_ENG_AWDTRC_SEG
    static_cast<int32_t>(0x214002F7), // HONDA_ENG_AWDSMU_SEG
    static_cast<int32_t>(0x214002F8), // HONDA_ENG_AWDDRIVERVS_STUTS
    static_cast<int32_t>(0x214002F9), // HONDA_ENG_EQUIP_JUDG
    static_cast<int32_t>(0x214002FA), // HONDA_E4WD_FLOW_STATUS
    static_cast<int32_t>(0x214002FB), // HONDA_ENG_MG_ZAN_MID
    static_cast<int32_t>(0x214002FC), // HONDA_ENG_DISP_SOC_SEG_COREE
    static_cast<int32_t>(0x21400430), // HONDA_CUSTOMIZE_IDS_SETTING_STATUS2
    static_cast<int32_t>(0x21400431), // HONDA_CUSTOMIZE_IDS_RESET2
    static_cast<int32_t>(0x21400432), // HONDA_CUSTOMIZE_IDS_RESET_STATUS2
    static_cast<int32_t>(0x21400433), // HONDA_CUSTOMIZE_IDS_ENGINE2_SET
    static_cast<int32_t>(0x21400434), // HONDA_CUSTOMIZE_IDS_STEERING2_SET
    static_cast<int32_t>(0x21400435), // HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET
    static_cast<int32_t>(0x21400436), // HONDA_CUSTOMIZE_IDS_AWD2_SET
    static_cast<int32_t>(0x21400437), // HONDA_CUSTOMIZE_IDS_PTSOUND2_SET
    static_cast<int32_t>(0x21400438), // HONDA_CUSTOMIZE_IDS_ENGINE2
    static_cast<int32_t>(0x21400439), // HONDA_CUSTOMIZE_IDS_SUSPENSION2
    static_cast<int32_t>(0x2140043A), // HONDA_CUSTOMIZE_IDS_STEERING2
    static_cast<int32_t>(0x2140043B), // HONDA_CUSTOMIZE_IDS_PTSOUND2
    static_cast<int32_t>(0x2140043C), // HONDA_CUSTOMIZE_IDS_AWD2
    static_cast<int32_t>(0x2140043D), // HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT
    static_cast<int32_t>(0x2140043E), // HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT
    static_cast<int32_t>(0x2140043F), // HONDA_CUSTOMIZE_IDS_INITMODE
    static_cast<int32_t>(0x21400440), // HONDA_IDS_HARD_SW_STATUS
    static_cast<int32_t>(0x21400444), // HONDA_IDS_PDL_AVAIL_TRIM
    static_cast<int32_t>(0x21400702), // HONDA_ILLUMI_AID_ENABLE
    static_cast<int32_t>(0x21400703), // HONDA_ILLUMI_AID_MASTER
    static_cast<int32_t>(0x21400706), // HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY
    static_cast<int32_t>(0x2140500C), // HONDA_UI_COLOR
    static_cast<int32_t>(0x21409003), // HONDA_ENGINE_ATMOSPHERIC_PRESSURE
    static_cast<int32_t>(0x21409007), // HONDA_EXPECTED_CHARGING_COMPLETION_TIME
    static_cast<int32_t>(0x21409011), // HONDA_METER_GW_3
    static_cast<int32_t>(0x21409019), // HONDA_GET_IDS_MODE
    static_cast<int32_t>(0x2140A007), // HONDA_DISPLAY_UNIT
    static_cast<int32_t>(0x2140A008), // HONDA_VEHICLE_SPEED
    static_cast<int32_t>(0x2140B061), // HONDA_GET_AVERAGE_SPEED
    static_cast<int32_t>(0x2140B062), // HONDA_GET_ELAPSED_TIME
    static_cast<int32_t>(0x2140B064), // HONDA_METER_CUSTOMIZEMODE
    static_cast<int32_t>(0x2140B072), // HONDA_GET_AVG_FUEL_SPEED_UNIT
    static_cast<int32_t>(0x2140B075), // HONDA_GET_AVERAGE_FUEL_HISTORY_UNIT
    static_cast<int32_t>(0x2140B076), // HONDA_GET_ATTENTION_LEVEL
    static_cast<int32_t>(0x2140B078), // HONDA_GET_SMART_MAINT_US
    static_cast<int32_t>(0x2140B07A), // HONDA_SET_MID_ILLUMI_SHIFT
    static_cast<int32_t>(0x2140B141), // HONDA_CUSTOMIZE_GET_HUD_CONTENTS
    static_cast<int32_t>(0x2140B146), // HONDA_GET_SET_HUD_ILLUMI
    static_cast<int32_t>(0x2140B147), // HONDA_GET_SET_HUD_POSITION
    static_cast<int32_t>(0x2140B148), // HONDA_GET_SET_HUD_ROTATION
    static_cast<int32_t>(0x2140C100), // HONDA_METER_RESET_ELEVATION_SEND
    static_cast<int32_t>(0x2140C101), // HONDA_METER_RESET_ELEVATION_RECEIVE
    static_cast<int32_t>(0x2140C202), // HONDA_LOGR_MAXG_INFO
    static_cast<int32_t>(0x2140C205), // HONDA_LOGR_METERLAP_STATUS
    static_cast<int32_t>(0x2140C20E), // HONDA_LOGR_ABS_STATUS
    static_cast<int32_t>(0x2140C20F), // HONDA_LOGR_BRAKE_PRESS_STATUS
    static_cast<int32_t>(0x21410100), // HONDA_BLINKER_INFO
    static_cast<int32_t>(0x21410305), // HONDA_MAINT_TIMING
    static_cast<int32_t>(0x21410700), // HONDA_ILLUMI_AID_STEP
    static_cast<int32_t>(0x21410704), // HONDA_ILLUMI_METER_ILL_STATUS_CANCEL
    static_cast<int32_t>(0x21410705), // HONDA_ILLUMI_METER_ILL_STEP
    static_cast<int32_t>(0x21410800), // HONDA_METER_CLOCK_DISPLAY
    static_cast<int32_t>(0x21410801), // HONDA_MVC_CLOCK_DATA
    static_cast<int32_t>(0x21410A02), // HONDA_TRIP_AVG_FUEL_CURRENT
    static_cast<int32_t>(0x21410A05), // HONDA_TRIP_DISPLAY_A
    static_cast<int32_t>(0x21410A06), // HONDA_TRIP_DISPLAY_B
    static_cast<int32_t>(0x21415000), // HONDA_ADAS_APP_DATA
    static_cast<int32_t>(0x21415001), // HONDA_SRS_G
    static_cast<int32_t>(0x21415002), // HONDA_BRAKE_INFO
    static_cast<int32_t>(0x21415003), // HONDA_AP_ABS_VSA_INFO
    static_cast<int32_t>(0x21415004), // HONDA_STR_ANGLE
    static_cast<int32_t>(0x21415005), // HONDA_YAW1
    static_cast<int32_t>(0x21415007), // HONDA_SRS_G_WRITE
    static_cast<int32_t>(0x21415008), // HONDA_TRIP_NORESET_REQ
    static_cast<int32_t>(0x2141500A), // HONDA_ADAS_STATUS
    static_cast<int32_t>(0x2141500B), // HONDA_BSI_CTM_STATUS
    static_cast<int32_t>(0x21419000), // HONDA_IND_FAIL1
    static_cast<int32_t>(0x21419006), // HONDA_MET_PHONE2
    static_cast<int32_t>(0x21419008), // HONDA_MET_TCU2
    static_cast<int32_t>(0x21419009), // HONDA_METER_GW_1
    static_cast<int32_t>(0x21419010), // HONDA_METER_GW_2
    static_cast<int32_t>(0x21419012), // HONDA_ODO_TRIP
    static_cast<int32_t>(0x21419014), // HONDA_SRS
    static_cast<int32_t>(0x21419015), // HONDA_TRICOM1
    static_cast<int32_t>(0x21419016), // HONDA_TRICOM6
    static_cast<int32_t>(0x21419017), // HONDA_VSPNE_ECON_EV
    static_cast<int32_t>(0x21419018), // HONDA_IGNITION_CYCLE_COUNT
    static_cast<int32_t>(0x2141901A), // HONDA_GET_EVSE_INFO
    static_cast<int32_t>(0x2141A000), // HONDA_AT
    static_cast<int32_t>(0x2141A001), // HONDA_ESL_WHEEL
    static_cast<int32_t>(0x2141A002), // HONDA_MAINTENANCE
    static_cast<int32_t>(0x2141A004), // HONDA_VSPNE
    static_cast<int32_t>(0x2141A009), // HONDA_YAW1_WRITE
    static_cast<int32_t>(0x2141A200), // HONDA_POWER_WINDOW_STATUS
    static_cast<int32_t>(0x2141A201), // HONDA_ENG_EPS_INFO
    static_cast<int32_t>(0x2141A203), // HONDA_ATF_INDICATOR
    static_cast<int32_t>(0x2141A204), // HONDA_BCMSW_STATUS
    static_cast<int32_t>(0x2141A205), // HONDA_BELT_REMINDER
    static_cast<int32_t>(0x2141A206), // HONDA_BIM_STATUS
    static_cast<int32_t>(0x2141A207), // HONDA_BIS_STATUS
    static_cast<int32_t>(0x2141A209), // HONDA_CLUTCH_PEDAL
    static_cast<int32_t>(0x2141A20B), // HONDA_DOORLOCK_STATUS
    static_cast<int32_t>(0x2141A20C), // HONDA_ENGINE_HOOD
    static_cast<int32_t>(0x2141A20D), // HONDA_ENGINE_STATUS
    static_cast<int32_t>(0x2141A20E), // HONDA_IND_NORMAL
    static_cast<int32_t>(0x2141A210), // HONDA_OUTTEMP
    static_cast<int32_t>(0x2141A211), // HONDA_SRS_SENSOR_STATUS
    static_cast<int32_t>(0x2141A213), // HONDA_TRAFFIC_SIGN
    static_cast<int32_t>(0x2141A216), // HONDA_HEADLIGHT_SW
    static_cast<int32_t>(0x2141A217), // HONDA_CRUISE_STATUS
    static_cast<int32_t>(0x2141A218), // HONDA_DISTANCE_TRAVELLED
    static_cast<int32_t>(0x2141A21B), // HONDA_OUTTEMP_UNIT
    static_cast<int32_t>(0x2141A224), // HONDA_VEHICLE_STANDSTILL
    static_cast<int32_t>(0x2141A225), // HONDA_GEAR_POSITION
    static_cast<int32_t>(0x2141A226), // HONDA_SRS_SENSOR_STATUS_WRITE
    static_cast<int32_t>(0x2141B060), // HONDA_MID_DISPLAY_ID
    static_cast<int32_t>(0x2141B063), // HONDA_MID_IND_NORMAL
    static_cast<int32_t>(0x2141B068), // HONDA_CUSTOMIZE_HPA_MET_MID_HIDESHOW
    static_cast<int32_t>(0x2141B06B), // HONDA_CUSTOMIZE_MET_HPA_MID1
    static_cast<int32_t>(0x2141B06D), // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW1
    static_cast<int32_t>(0x2141B06E), // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW2
    static_cast<int32_t>(0x2141B143), // HONDA_CUSTOMIZE_SET_HUD_HIDESHOW
    static_cast<int32_t>(0x2141B144), // HONDA_CUSTOMIZE_GET_HUD_SETTING
    static_cast<int32_t>(0x2141B145), // HONDA_CUSTOMIZE_GET_HUD_HIDESHOW
    static_cast<int32_t>(0x2141C102), // HONDA_METER_VEHICLE_LOCATION_SEND
    static_cast<int32_t>(0x2141C103), // HONDA_METER_VEHICLE_ROTATION_SEND
    static_cast<int32_t>(0x2141C104), // HONDA_METER_ELEVATION_PLOT_RECEIVE
    static_cast<int32_t>(0x2141C200), // HONDA_LOGR_NAVILAP_STATUS
    static_cast<int32_t>(0x2141C201), // HONDA_LOGR_CONTENT_LAYOUT
    static_cast<int32_t>(0x2141C203), // HONDA_LOGR_SIDE_G_INFO
    static_cast<int32_t>(0x2141C204), // HONDA_LOGR_BRAKE_LAMP_STATUS
    static_cast<int32_t>(0x2141C206), // HONDA_LOGR_CI_INFO1
    static_cast<int32_t>(0x2141C207), // HONDA_LOGR_CI_INFO2
    static_cast<int32_t>(0x2141C208), // HONDA_LOGR_LAP_TIME
    static_cast<int32_t>(0x2141C209), // HONDA_LOGR_BESTLAP_TIME
    static_cast<int32_t>(0x2141C20A), // HONDA_LOGR_G_INFO1
    static_cast<int32_t>(0x2141C20B), // HONDA_LOGR_LIMITER_STATUS
    static_cast<int32_t>(0x2141C20C), // HONDA_LOGR_LIMITER_CUSTOM
    static_cast<int32_t>(0x2141C20D), // HONDA_LOGR_STEERING_STATUS
    static_cast<int32_t>(0x2141C210), // HONDA_LOGR_SRS_CULHPDL_STATUS
    static_cast<int32_t>(0x2141C212), // HONDA_LOGR_GPS_POSITION
    static_cast<int32_t>(0x2150C211), // HONDA_LOGR_GPS_TIME
    static_cast<int32_t>(0x2160B071), // HONDA_GET_AVERAGE_FUEL
    static_cast<int32_t>(0x2160B073), // HONDA_GET_AVERAGE_FUEL_HISTORY
    static_cast<int32_t>(0x2160B074), // HONDA_GET_AVERAGE_FUEL_HISTORY_1
    static_cast<int32_t>(0x21700206), // HONDA_CUSTOMIZE_IN_CUSTOM_MODE
    static_cast<int32_t>(0x21700207), // HONDA_CUSTOMIZE_DWS_INIT_REQUEST
    static_cast<int32_t>(
        0x21700208), // HONDA_CUSTOMIZE_DWS_INIT_REQUEST_RECEIVED
    static_cast<int32_t>(0x2170020F), // HONDA_CUSTOMIZE_RDMS_SET
    static_cast<int32_t>(0x21700210), // HONDA_CUSTOMIZE_RDMS
    static_cast<int32_t>(0x21700213), // HONDA_CUSTOMIZE_IACC_SETUP
    static_cast<int32_t>(0x21700214), // HONDA_CUSTOMIZE_IACC_SETUP_SET
    static_cast<int32_t>(0x21700217), // HONDA_CUSTOMIZE_REV_MATCH
    static_cast<int32_t>(0x21700218), // HONDA_CUSTOMIZE_REV_MATCH_SET
    static_cast<int32_t>(0x21700219), // HONDA_CUSTOMIZE_HSS
    static_cast<int32_t>(0x2170021A), // HONDA_CUSTOMIZE_HSS_ADB_SET
    static_cast<int32_t>(0x2170021B), // HONDA_CUSTOMIZE_ADB
    static_cast<int32_t>(0x21700225), // HONDA_CUSTOMIZE_PEAEMG
    static_cast<int32_t>(0x21700226), // HONDA_CUSTOMIZE_PEAEMG_SET
    static_cast<int32_t>(0x2170022F), // HONDA_CUSTOMIZE_PKS_RR
    static_cast<int32_t>(0x21700230), // HONDA_CUSTOMIZE_PKS_RR_SET
    static_cast<int32_t>(0x21700231), // HONDA_CUSTOMIZE_EAS_PH
    static_cast<int32_t>(0x21700232), // HONDA_CUSTOMIZE_EAS_PH_SET
    static_cast<int32_t>(0x21700233), // HONDA_CUSTOMIZE_EAS_LC
    static_cast<int32_t>(0x21700234), // HONDA_CUSTOMIZE_EAS_LC_SET
    static_cast<int32_t>(0x21700235), // HONDA_CUSTOMIZE_TSR_SRBUZ
    static_cast<int32_t>(0x21700236), // HONDA_CUSTOMIZE_TSR_SRBUZ_SET
    static_cast<int32_t>(0x21700249), // HONDA_CUSTOMIZE_IN_CUSTOM_MODE_F
    static_cast<int32_t>(0x2170024A), // HONDA_CUSTOMIZE_DEFAULT_REQ
    static_cast<int32_t>(0x2170024B), // HONDA_CUSTOMIZE_GAUGE_PATTERN
    static_cast<int32_t>(0x2170024C), // HONDA_CUSTOMIZE_GAUGE_PATTERN_SET
    static_cast<int32_t>(0x2170024D), // HONDA_CUSTOMIZE_WARNING_MSG
    static_cast<int32_t>(0x2170024E), // HONDA_CUSTOMIZE_WARNING_MSG_SET
    static_cast<int32_t>(0x2170024F), // HONDA_CUSTOMIZE_EXTEMP_DISP_C
    static_cast<int32_t>(0x21700250), // HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET
    static_cast<int32_t>(0x21700251), // HONDA_CUSTOMIZE_EXTEMP_DISP_F
    static_cast<int32_t>(0x21700252), // HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET
    static_cast<int32_t>(0x21700253), // HONDA_CUSTOMIZE_MTGEAR_DISP
    static_cast<int32_t>(0x21700254), // HONDA_CUSTOMIZE_MTGEAR_DISP_SET
    static_cast<int32_t>(0x21700255), // HONDA_CUSTOMIZE_TRIPA_RESET_GAS
    static_cast<int32_t>(0x21700256), // HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET
    static_cast<int32_t>(0x21700257), // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV
    static_cast<int32_t>(0x21700258), // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET
    static_cast<int32_t>(0x21700259), // HONDA_CUSTOMIZE_TRIPA_RESET_BEV
    static_cast<int32_t>(0x2170025A), // HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET
    static_cast<int32_t>(0x2170025B), // HONDA_CUSTOMIZE_TRIPA_RESET_FCV
    static_cast<int32_t>(0x2170025C), // HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET
    static_cast<int32_t>(0x2170025D), // HONDA_CUSTOMIZE_TRIPB_RESET_GAS
    static_cast<int32_t>(0x2170025E), // HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET
    static_cast<int32_t>(0x2170025F), // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV
    static_cast<int32_t>(0x21700260), // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET
    static_cast<int32_t>(0x21700261), // HONDA_CUSTOMIZE_TRIPB_RESET_BEV
    static_cast<int32_t>(0x21700262), // HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET
    static_cast<int32_t>(0x21700263), // HONDA_CUSTOMIZE_TRIPB_RESET_FCV
    static_cast<int32_t>(0x21700264), // HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET
    static_cast<int32_t>(0x21700265), // HONDA_CUSTOMIZE_ALARM_VOL
    static_cast<int32_t>(0x21700266), // HONDA_CUSTOMIZE_ALARM_VOL_SET
    static_cast<int32_t>(0x21700267), // HONDA_CUSTOMIZE_REVERSE_ALARM
    static_cast<int32_t>(0x21700268), // HONDA_CUSTOMIZE_REVERSE_ALARM_SET
    static_cast<int32_t>(0x21700269), // HONDA_CUSTOMIZE_REV_INDICATOR
    static_cast<int32_t>(0x2170026A), // HONDA_CUSTOMIZE_REV_INDICATOR_SET
    static_cast<int32_t>(0x2170026B), // HONDA_CUSTOMIZE_AMBIENT_METER
    static_cast<int32_t>(0x2170026C), // HONDA_CUSTOMIZE_AMBIENT_METER_SET
    static_cast<int32_t>(0x2170026D), // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE
    static_cast<int32_t>(0x2170026E), // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET
    static_cast<int32_t>(0x2170026F), // HONDA_CUSTOMIZE_TBT_DISPLAY
    static_cast<int32_t>(0x21700270), // HONDA_CUSTOMIZE_TBT_DISPLAY_SET
    static_cast<int32_t>(0x21700271), // HONDA_CUSTOMIZE_REARSEAT_REMINDER
    static_cast<int32_t>(0x21700272), // HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET
    static_cast<int32_t>(0x21700273), // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY
    static_cast<int32_t>(0x21700274), // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET
    static_cast<int32_t>(0x21700275), // HONDA_CUSTOMIZE_TIREANGLE_MONITOR
    static_cast<int32_t>(0x21700276), // HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET
    static_cast<int32_t>(0x21700277), // HONDA_CUSTOMIZE_DRIVE_UNIT
    static_cast<int32_t>(0x21700278), // HONDA_CUSTOMIZE_DRIVE_UNIT_SET
    static_cast<int32_t>(0x21700279), // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM
    static_cast<int32_t>(0x2170027A), // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET
    static_cast<int32_t>(0x2170027B), // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM
    static_cast<int32_t>(
        0x2170027C), // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET
    static_cast<int32_t>(0x2170027D), // HONDA_CUSTOMIZE_LANGUAGE_EU
    static_cast<int32_t>(0x2170027E), // HONDA_CUSTOMIZE_LANGUAGE_EU_SET
    static_cast<int32_t>(0x2170027F), // HONDA_CUSTOMIZE_LANGUAGE_US
    static_cast<int32_t>(0x21700280), // HONDA_CUSTOMIZE_LANGUAGE_US_SET
    static_cast<int32_t>(0x21700281), // HONDA_CUSTOMIZE_LANGUAGE_CN
    static_cast<int32_t>(0x21700282), // HONDA_CUSTOMIZE_LANGUAGE_CN_SET
    static_cast<int32_t>(0x21700283), // HONDA_CUSTOMIZE_LANGUAGE_PT
    static_cast<int32_t>(0x21700284), // HONDA_CUSTOMIZE_LANGUAGE_PT_SET
    static_cast<int32_t>(0x21700285), // HONDA_CUSTOMIZE_LANGUAGE_KR
    static_cast<int32_t>(0x21700286), // HONDA_CUSTOMIZE_LANGUAGE_KR_SET
    static_cast<int32_t>(0x21700287), // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3
    static_cast<int32_t>(0x21700288), // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET
    static_cast<int32_t>(0x21700289), // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD
    static_cast<int32_t>(0x2170028A), // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET
    static_cast<int32_t>(0x2170028B), // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD
    static_cast<int32_t>(0x2170028C), // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET
    static_cast<int32_t>(0x2170028D), // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD
    static_cast<int32_t>(
        0x2170028E), // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD_SET
    static_cast<int32_t>(0x2170028F), // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD
    static_cast<int32_t>(0x21700290), // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET
    static_cast<int32_t>(0x21700291), // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD
    static_cast<int32_t>(0x21700292), // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET
    static_cast<int32_t>(0x21700293), // HONDA_CUSTOMIZE_TRAIL_GAUGE
    static_cast<int32_t>(0x21700294), // HONDA_CUSTOMIZE_TRAIL_GAUGE_SET
    static_cast<int32_t>(0x21700295), // HONDA_CUSTOMIZE_HUD_CONTENTS
    static_cast<int32_t>(0x21700296), // HONDA_CUSTOMIZE_HUD_CONTENTS_SET
    static_cast<int32_t>(0x21700297), // HONDA_CUSTOMIZE_DID_CONTENTS
    static_cast<int32_t>(0x21700298), // HONDA_CUSTOMIZE_DID_CONTENTS_SET
    static_cast<int32_t>(0x21700299), // HONDA_CUSTOMIZE_TBT_DISPLAY_DID
    static_cast<int32_t>(0x2170029A), // HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170029B), // HONDA_CUSTOMIZE_AMN_DISPLAY_DID
    static_cast<int32_t>(0x2170029C), // HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170029D), // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID
    static_cast<int32_t>(0x2170029E), // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170029F), // HONDA_CUSTOMIZE_HFL_DISPLAY_DID
    static_cast<int32_t>(0x21700300), // HONDA_MAINT_RESET_MODE
    static_cast<int32_t>(0x21700301), // HONDA_MAINT_RESET_REQ
    static_cast<int32_t>(0x21700302), // HONDA_MAINT_INFO
    static_cast<int32_t>(0x21700303), // HONDA_MAINT_OIL_LIFE
    static_cast<int32_t>(0x21700304), // HONDA_MAINT_SUBMAINT
    static_cast<int32_t>(0x21700306), // HONDA_MAINT_ITEM_APPLIED
    static_cast<int32_t>(0x21700307), // HONDA_MAINT_RESULT
    static_cast<int32_t>(0x21700400), // HONDA_IDS_REQ_ANSBACK
    static_cast<int32_t>(0x21700403), // HONDA_IDS_REQ_DISP_CUSTOMIZE
    static_cast<int32_t>(0x21700404), // HONDA_IDS_DISP_CUSTOMIZE_SET
    static_cast<int32_t>(0x21700405), // HONDA_IDS_SYSTEM_STATUS
    static_cast<int32_t>(0x21700406), // HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE
    static_cast<int32_t>(0x21700407), // HONDA_CUSTOMIZE_IDS_ENGINE
    static_cast<int32_t>(0x21700408), // HONDA_CUSTOMIZE_IDS_SUSPENSION
    static_cast<int32_t>(0x21700409), // HONDA_CUSTOMIZE_IDS_STEERING
    static_cast<int32_t>(0x2170040A), // HONDA_CUSTOMIZE_IDS_GAUGE
    static_cast<int32_t>(0x2170040B), // HONDA_CUSTOMIZE_IDS_IDLESTOP
    static_cast<int32_t>(0x2170040C), // HONDA_CUSTOMIZE_IDS_REVMATCH
    static_cast<int32_t>(0x2170040D), // HONDA_CUSTOMIZE_IDS_PTSOUND
    static_cast<int32_t>(0x2170040F), // HONDA_CUSTOMIZE_IDS_ACC
    static_cast<int32_t>(0x21700410), // HONDA_CUSTOMIZE_IDS_ENGINE_SET
    static_cast<int32_t>(0x21700411), // HONDA_CUSTOMIZE_IDS_SUSPENSION_SET
    static_cast<int32_t>(0x21700412), // HONDA_CUSTOMIZE_IDS_STEERING_SET
    static_cast<int32_t>(0x21700413), // HONDA_CUSTOMIZE_IDS_GAUGE_SET
    static_cast<int32_t>(0x21700414), // HONDA_CUSTOMIZE_IDS_IDLESTOP_SET
    static_cast<int32_t>(0x21700415), // HONDA_CUSTOMIZE_IDS_REVMATCH_SET
    static_cast<int32_t>(0x21700416), // HONDA_CUSTOMIZE_IDS_PTSOUND_SET
    static_cast<int32_t>(0x21700417), // HONDA_CUSTOMIZE_IDS_ACC_SET
    static_cast<int32_t>(0x21700418), // HONDA_CUSTOMIZE_IDS_SETTING_STATUS
    static_cast<int32_t>(0x21700419), // HONDA_CUSTOMIZE_IDS_ENABLE
    static_cast<int32_t>(0x2170041B), // HONDA_CUSTOMIZE_IDS_RESET_STATUS
    static_cast<int32_t>(0x2170041E), // HONDA_CUSTOMIZE_IDS_ALL_SET
    static_cast<int32_t>(0x21700420), // HONDA_CUSTOMIZE_IDS_LIGHTING
    static_cast<int32_t>(0x21700421), // HONDA_CUSTOMIZE_IDS_LIGHTING_SET
    static_cast<int32_t>(0x21700422), // HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP
    static_cast<int32_t>(0x21700423), // HONDA_IDS_REQ_MID
    static_cast<int32_t>(0x21700424), // HONDA_CUSTOMIZE_IDS_AROMA
    static_cast<int32_t>(0x21700425), // HONDA_CUSTOMIZE_IDS_AROMA_SET
    static_cast<int32_t>(0x21700427), // HONDA_IDS_HPA_MEMMODE
    static_cast<int32_t>(0x21700428), // HONDA_IDS_HPA_SETTING_ANSBACK
    static_cast<int32_t>(0x21700429), // HONDA_IDS_DRVREQ_IDS_MODE
    static_cast<int32_t>(0x2170042A), // HONDA_IDS_PERSONAL_IDSMODE_SET_ACT
    static_cast<int32_t>(0x2170042B), // HONDA_IDS_CHANGE_DISABLE_REQ
    static_cast<int32_t>(0x2170042C), // HONDA_IDS_METER_BEEP
    static_cast<int32_t>(0x2170042E), // HONDA_CUSTOMIZE_IDS_AWD_SET
    static_cast<int32_t>(0x2170042F), // HONDA_CUSTOMIZE_IDS_AWD
    static_cast<int32_t>(0x21700441), // HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP
    static_cast<int32_t>(0x21700442), // HONDA_IDS_HPA_ALL_SET
    static_cast<int32_t>(0x21700443), // HONDA_CUSTOMIZE_SPORTALPHA_MODE_EQUIP
    static_cast<int32_t>(0x21700500), // HONDA_SAFETY_CONFIG_TX_BSI
    static_cast<int32_t>(0x21700501), // HONDA_SAFETY_CONFIG_RX_BSI
    static_cast<int32_t>(0x21700502), // HONDA_SAFETY_CONFIG_TX_CMBS
    static_cast<int32_t>(0x21700503), // HONDA_SAFETY_CONFIG_RX_CMBS
    static_cast<int32_t>(0x21700504), // HONDA_SAFETY_CONFIG_TX_RDM
    static_cast<int32_t>(0x21700505), // HONDA_SAFETY_CONFIG_RX_RDM
    static_cast<int32_t>(0x21700506), // HONDA_SAFETY_CONFIG_TX_PKSWB
    static_cast<int32_t>(0x21700507), // HONDA_SAFETY_CONFIG_RX_PKSWB
    static_cast<int32_t>(0x21700508), // HONDA_SAFETY_CONFIG_TX_PKS
    static_cast<int32_t>(0x21700509), // HONDA_SAFETY_CONFIG_RX_PKS
    static_cast<int32_t>(0x2170050A), // HONDA_SAFETY_CONFIG_TX_VSA
    static_cast<int32_t>(0x2170050B), // HONDA_SAFETY_CONFIG_RX_VSA
    static_cast<int32_t>(0x21700600), // HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700601), // HONDA_CUSTOMIZE_SR_DISPLAY_DID
    static_cast<int32_t>(0x21700602), // HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700603), // HONDA_CUSTOMIZE_SMS_DISPLAY_DID
    static_cast<int32_t>(0x21700604), // HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700605), // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID
    static_cast<int32_t>(
        0x21700606), // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700607), // HONDA_CUSTOMIZE_HUD_TBT_EXST
    static_cast<int32_t>(0x21700608), // HONDA_CUSTOMIZE_HUD_ADAS_EXST
    static_cast<int32_t>(0x21700609), // HONDA_CUSTOMIZE_HUD_SPDTSR_EXST
    static_cast<int32_t>(0x2170060A), // HONDA_CUSTOMIZE_HUD_SPEED_EXST
    static_cast<int32_t>(0x2170060B), // HONDA_CUSTOMIZE_HUD_DETAIL_EXST
    static_cast<int32_t>(0x2170060C), // HONDA_CUSTOMIZE_VOL_DISPLAY_DID
    static_cast<int32_t>(0x2170060D), // HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170060E), // HONDA_CUSTOMIZE_DID_SPEED_ENABLE
    static_cast<int32_t>(0x21705500), // HONDA_CUSTOMIZE_HUD_HUW
    static_cast<int32_t>(0x21705501), // HONDA_CUSTOMIZE_HUD_HUW_SET
    static_cast<int32_t>(0x21705502), // HONDA_CUSTOMIZE_HUD_ALL_SETING
    static_cast<int32_t>(0x21705503), // HONDA_CUSTOMIZE_HUD_ALL_SETING_SET
    static_cast<int32_t>(0x21709001), // HONDA_IND_FAIL2
    static_cast<int32_t>(0x21709002), // HONDA_IDLING_STOP
    static_cast<int32_t>(0x21709004), // HONDA_ENGINE_COOLANT_TEMPERATURE
    static_cast<int32_t>(0x21709005), // HONDA_EV_REMAINING_BATTERY_CAPACITY
    static_cast<int32_t>(0x21709013), // HONDA_SEATBELT
    static_cast<int32_t>(0x2170B066), // HONDA_CUSTOMIZE_HPA_MET_MID1
    static_cast<int32_t>(0x2170B140), // HONDA_CUSTOMIZE_SET_HUD_CONTENTS
    static_cast<int32_t>(0x2170B142), // HONDA_CUSTOMIZE_SET_HUD_SETTING
    static_cast<int32_t>(0x2170B149), // HONDA_CUSTOMIZE_PS_MET_MID
    static_cast<int32_t>(0x2170B14A), // HONDA_CUSTOMIZE_MET_PS_MID
    static_cast<int32_t>(0x2170B14B), // HONDA_CUSTOMIZE_SET_DID_SETTING
    static_cast<int32_t>(0x2170B14C), // HONDA_CUSTOMIZE_GET_DID_SETTING
    static_cast<int32_t>(0x2640A21A), // HONDA_DOOR_POS
};
constexpr std::size_t kManagedIdCount =
    sizeof(kManagedIds) / sizeof(kManagedIds[0]);

// Constant table, built once at static initialisation — every lambda
// below runs before main(). Excluded from the line gate because the
// std::vector initialisers give gcov an exception-cleanup landing pad
// on each lambda's closing line that no test can execute.
// GCOVR_EXCL_START
// METER_Vehicle_settings r4.07 "Expected Log Output" rows, status then value
// (scripts/apply_meter_vehicle_settings.py).
constexpr LogOutput kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN[] = {{"HONDA_CUSTOMIZE_GAUGE_PATTERN(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN_SET[] = {{"HONDA_CUSTOMIZE_GAUGE_PATTERN_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WARNING_MSG[] = {{"HONDA_CUSTOMIZE_WARNING_MSG(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WARNING_MSG_SET[] = {{"HONDA_CUSTOMIZE_WARNING_MSG_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_C[] = {{"HONDA_CUSTOMIZE_EXTEMP_DISP_C(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET[] = {{"HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_F[] = {{"HONDA_CUSTOMIZE_EXTEMP_DISP_F(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET[] = {{"HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_MTGEAR_DISP[] = {{"HONDA_CUSTOMIZE_MTGEAR_DISP(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_MTGEAR_DISP_SET[] = {{"HONDA_CUSTOMIZE_MTGEAR_DISP_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_GAS[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_GAS(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_PHEV[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_PHEV(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_BEV[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_BEV(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_FCV[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_FCV(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET[] = {{"HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_GAS[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_GAS(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_PHEV[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_PHEV(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_BEV[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_BEV(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_FCV[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_FCV(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET[] = {{"HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ALARM_VOL[] = {{"HONDA_CUSTOMIZE_ALARM_VOL(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ALARM_VOL_SET[] = {{"HONDA_CUSTOMIZE_ALARM_VOL_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REVERSE_ALARM[] = {{"HONDA_CUSTOMIZE_REVERSE_ALARM(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REVERSE_ALARM_SET[] = {{"HONDA_CUSTOMIZE_REVERSE_ALARM_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REV_INDICATOR[] = {{"HONDA_CUSTOMIZE_REV_INDICATOR(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REV_INDICATOR_SET[] = {{"HONDA_CUSTOMIZE_REV_INDICATOR_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AMBIENT_METER[] = {{"HONDA_CUSTOMIZE_AMBIENT_METER(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AMBIENT_METER_SET[] = {{"HONDA_CUSTOMIZE_AMBIENT_METER_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE[] = {{"HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET[] = {{"HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TBT_DISPLAY[] = {{"HONDA_CUSTOMIZE_TBT_DISPLAY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_SET[] = {{"HONDA_CUSTOMIZE_TBT_DISPLAY_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REARSEAT_REMINDER[] = {{"HONDA_CUSTOMIZE_REARSEAT_REMINDER(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET[] = {{"HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY[] = {{"HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET[] = {{"HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TIREANGLE_MONITOR[] = {{"HONDA_CUSTOMIZE_TIREANGLE_MONITOR(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET[] = {{"HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DRIVE_UNIT[] = {{"HONDA_CUSTOMIZE_DRIVE_UNIT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DRIVE_UNIT_SET[] = {{"HONDA_CUSTOMIZE_DRIVE_UNIT_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM[] = {{"HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET[] = {{"HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM[] = {{"HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET[] = {{"HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_EU[] = {{"HONDA_CUSTOMIZE_LANGUAGE_EU(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_EU_SET[] = {{"HONDA_CUSTOMIZE_LANGUAGE_EU_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_US[] = {{"HONDA_CUSTOMIZE_LANGUAGE_US(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_US_SET[] = {{"HONDA_CUSTOMIZE_LANGUAGE_US_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_CN[] = {{"HONDA_CUSTOMIZE_LANGUAGE_CN(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_CN_SET[] = {{"HONDA_CUSTOMIZE_LANGUAGE_CN_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_PT[] = {{"HONDA_CUSTOMIZE_LANGUAGE_PT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_PT_SET[] = {{"HONDA_CUSTOMIZE_LANGUAGE_PT_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_KR[] = {{"HONDA_CUSTOMIZE_LANGUAGE_KR(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LANGUAGE_KR_SET[] = {{"HONDA_CUSTOMIZE_LANGUAGE_KR_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3[] = {{"HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET[] = {{"HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_HUD[] = {{"HONDA_CUSTOMIZE_TBT_DISPLAY_HUD(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET[] = {{"HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD[] = {{"HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET[] = {{"HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD[] = {{"HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD_SET[] = {{"HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUDSET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD[] = {{"HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET[] = {{"HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD[] = {{"HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET[] = {{"HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRAIL_GAUGE[] = {{"HONDA_CUSTOMIZE_TRAIL_GAUGE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TRAIL_GAUGE_SET[] = {{"HONDA_CUSTOMIZE_TRAIL_GAUGE_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HUD_CONTENTS[] = {{"HONDA_CUSTOMIZE_HUD_CONTENTS(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HUD_CONTENTS_SET[] = {{"HONDA_CUSTOMIZE_HUD_CONTENTS_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DID_CONTENTS[] = {{"HONDA_CUSTOMIZE_DID_CONTENTS(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DID_CONTENTS_SET[] = {{"HONDA_CUSTOMIZE_DID_CONTENTS_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_TBT_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AMN_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_AMN_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HFL_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_HFL_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SR_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_SR_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SMS_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_SMS_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HUD_TBT_EXST[] = {{"HONDA_CUSTOMIZE_HUD_TBT_EXST(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HUD_ADAS_EXST[] = {{"HONDA_CUSTOMIZE_HUD_ADAS_EXST(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HUD_SPDTSR_EXST[] = {{"HONDA_CUSTOMIZE_HUD_SPDTSR_EXST(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HUD_SPEED_EXST[] = {{"HONDA_CUSTOMIZE_HUD_SPEED_EXST(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HUD_DETAIL_EXST[] = {{"HONDA_CUSTOMIZE_HUD_DETAIL_EXST(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_VOL_DISPLAY_DID[] = {{"HONDA_CUSTOMIZE_VOL_DISPLAY_DID(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET[] = {{"HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DID_SPEED_ENABLE[] = {{"HONDA_CUSTOMIZE_DID_SPEED_ENABLE(s=%d, v=%d)", 0, false, true}};

// METER_IDS r4.16 log rows and write checks (scripts/apply_meter_ids.py).
constexpr LogOutput kLog_HONDA_IDS_HPA_SETTING_ANSBACK[] = {{"HONDA_IDS_HPA_SETTING_ANSBACK(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_IDS_PERSONAL_IDSMODE_SET_ACT[] = {{"HONDA_IDS_PERSONAL_IDSMODE_SET_ACT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_IDS_CHANGE_DISABLE_REQ[] = {{"HONDA_IDS_CHANGE_DISABLE_REQ(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_IDS_METER_BEEP[] = {{"HONDA_IDS_METER_BEEP(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_SETTING_STATUS2[] = {{"HONDA_CUSTOMIZE_IDS_SETTING_STATUS2(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_RESET_STATUS2[] = {{"HONDA_CUSTOMIZE_IDS_RESET_STATUS2(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ENGINE2[] = {{"HONDA_CUSTOMIZE_IDS_ENGINE2(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION2[] = {{"HONDA_CUSTOMIZE_IDS_SUSPENSION2(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_STEERING2[] = {{"HONDA_CUSTOMIZE_IDS_STEERING2(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_PTSOUND2[] = {{"HONDA_CUSTOMIZE_IDS_PTSOUND2(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_AWD2[] = {{"HONDA_CUSTOMIZE_IDS_AWD2(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT[] = {{"HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT[] = {{"HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_INITMODE[] = {{"HONDA_CUSTOMIZE_IDS_INITMODE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_AWD[] = {{"HONDA_CUSTOMIZE_IDS_AWD(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP[] = {{"HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SPORTALPHA_MODE_EQUIP[] = {{"HONDA_CUSTOMIZE_SPORTALPHA_MODE_EQUIP(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_IDS_PDL_AVAIL_TRIM[] = {{"HONDA_IDS_PDL_AVAIL_TRIM(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_IDS_HARD_SW_STATUS[] = {{"HONDA_IDS_HARD_SW_STATUS(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_AWD_SET[] = {{"HONDA_CUSTOMIZE_IDS_AWD_SET(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_ENGINE2_SET[] = {{"HONDA_CUSTOMIZE_IDS_ENGINE2_SET(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_STEERING2_SET[] = {{"HONDA_CUSTOMIZE_IDS_STEERING2_SET(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET[] = {{"HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_AWD2_SET[] = {{"HONDA_CUSTOMIZE_IDS_AWD2_SET(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_PTSOUND2_SET[] = {{"HONDA_CUSTOMIZE_IDS_PTSOUND2_SET(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_CUSTOMIZE_IDS_RESET2[] = {{"HONDA_CUSTOMIZE_IDS_RESET2(v=%d)", 0, false, false}};
constexpr HondaWriteCheck kWc_HONDA_CUSTOMIZE_IDS_ALL_SET[] = {
    {0, 5, "Argument Error Wrong Data[0]"},
    {0, 5, "Argument Error Wrong Data[1]"},
    {0, 5, "Argument Error Wrong Data[2]"},
    {0, 5, "Argument Error Wrong Data[3]"},
    {0, 1, "Argument Error Wrong Data[4]"},
    {0, 5, "Argument Error Wrong Data[5]"},
    {0, 5, "Argument Error Wrong Data[6]"},
    {0, 5, "Argument Error Wrong Data[7]"},
    {0, 5, "Argument Error Wrong Data[8]"},
    {0, 15, "Argument Error Wrong Data[9]"},
};
constexpr HondaWriteCheck kWc_HONDA_IDS_HPA_ALL_SET[] = {
    {0, 255, "Argument Error Wrong Data[0]"},
    {0, 255, "Argument Error Wrong Data[1]"},
    {0, 255, "Argument Error Wrong Data[2]"},
    {0, 255, "Argument Error Wrong Data[3]"},
    {0, 255, "Argument Error Wrong Data[4]"},
    {0, 255, "Argument Error Wrong Data[5]"},
    {0, 255, "Argument Error Wrong Data[6]"},
    {0, 255, "Argument Error Wrong Data[7]"},
    {0, 255, "Argument Error Wrong Data[8]"},
    {0, 255, "Argument Error Wrong Data[9]"},
    {0, 255, "Argument Error Wrong Data[10]"},
    {0, 255, "Argument Error Wrong Data[11]"},
    {0, 255, "Argument Error Wrong Data[12]"},
    {0, 255, "Argument Error Wrong Data[13]"},
    {0, 255, "Argument Error Wrong Data[14]"},
    {0, 255, "Argument Error Wrong Data[15]"},
    {0, 255, "Argument Error Wrong Data[16]"},
    {0, 255, "Argument Error Wrong Data[17]"},
};
constexpr LogOutput kLog_HONDA_IDS_HPA_MEMMODE[] = {{"HONDA_IDS_HPA_MEMMODE(v=%d)", 0, false, false}};
constexpr LogOutput kLog_HONDA_IDS_DRVREQ_IDS_MODE[] = {{"HONDA_IDS_DRVREQ_IDS_MODE(v=%d)", 0, false, false}};

const HondaBinding kBindings[] = {
    [] {
      // Judged in setPropertyFromVehicle() from the Meter's illumination
      // status and cancel; never sent.
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x11200407);
      b.name = "NIGHT_MODE";
      b.transport = Transport::IPC_OTHER;
      b.valueTable = kVt_NIGHT_MODE;
      b.valueTableCount = sizeof(kVt_NIGHT_MODE) / sizeof(kVt_NIGHT_MODE[0]);
      b.logOutputs = kLog_NIGHT_MODE;
      b.logOutputCount = sizeof(kLog_NIGHT_MODE) / sizeof(kLog_NIGHT_MODE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21100802);
      b.name = "HONDA_METER_TM_DISPLAYTIME";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21100A03);
      b.name = "HONDA_TRIP_AVG_FUEL_UNIT_DISPLAY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21100A04);
      b.name = "HONDA_AVG_FUEL_UNIT_DISPLAY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21104300);
      b.name = "HONDA_METER_SUPPORTED_LANGUAGES_READ";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21104301);
      b.name = "HONDA_METER_LANGUAGE_READ";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21104302);
      b.name = "HONDA_METER_LANGUAGE_SEND_REQUEST";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2110B079);
      b.name = "HONDA_GET_ITEM_CODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200308);
      b.name = "HONDA_HUD_INFO";
      b.transport = Transport::IPC_METER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200401);
      b.name = "HONDA_IDS_RES_ANSBACK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_RES_ANSBACK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_RES_ANSBACK_SET) /
                         sizeof(kLog_HONDA_IDS_RES_ANSBACK_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200402);
      b.name = "HONDA_IDS_CUSTOMIZE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_CUSTOMIZE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_CUSTOMIZE_SET) /
                         sizeof(kLog_HONDA_IDS_CUSTOMIZE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120041A);
      b.name = "HONDA_CUSTOMIZE_IDS_RESET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_RESET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_RESET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_RESET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120041C);
      b.name = "HONDA_CUSTOMIZE_DISP_VEH_SETTING";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DISP_VEH_SETTING;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DISP_VEH_SETTING) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DISP_VEH_SETTING[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120041D);
      b.name = "HONDA_CUSTOMIZE_DISP_SYS_SETTING";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DISP_SYS_SETTING;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DISP_SYS_SETTING) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DISP_SYS_SETTING[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120041F);
      b.name = "HONDA_CUSTOMIZE_IDS_ENABLE_LIGHTING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200426);
      b.name = "HONDA_IDS_HPA_SETTIG_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_HPA_SETTIG_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_HPA_SETTIG_REQ) /
                         sizeof(kLog_HONDA_IDS_HPA_SETTIG_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21204303);
      b.name = "HONDA_METER_LANGUAGE_RECEIVE_RESPONSE";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B077);
      b.name = "HONDA_NOTIFY_PERSONAL_SETTING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F1);
      b.name = "HONDA_ENG_OPERATION_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_OPERATION_MODE;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_OPERATION_MODE) /
                          sizeof(kVt_HONDA_ENG_OPERATION_MODE[0]);
      b.logOutputs = kLog_HONDA_ENG_OPERATION_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_OPERATION_MODE) /
                         sizeof(kLog_HONDA_ENG_OPERATION_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F2);
      b.name = "HONDA_ENG_DISP_SOC_SEG";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_DISP_SOC_SEG;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_DISP_SOC_SEG) /
                          sizeof(kVt_HONDA_ENG_DISP_SOC_SEG[0]);
      b.logOutputs = kLog_HONDA_ENG_DISP_SOC_SEG;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_DISP_SOC_SEG) /
                         sizeof(kLog_HONDA_ENG_DISP_SOC_SEG[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F4);
      b.name = "HONDA_ENG_DRIVE_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_DRIVE_MODE;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_DRIVE_MODE) /
                          sizeof(kVt_HONDA_ENG_DRIVE_MODE[0]);
      b.logOutputs = kLog_HONDA_ENG_DRIVE_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_DRIVE_MODE) /
                         sizeof(kLog_HONDA_ENG_DRIVE_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F5);
      b.name = "HONDA_ENG_EAWD_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_EAWD_MODE;
      b.valueTableCount =
          sizeof(kVt_HONDA_ENG_EAWD_MODE) / sizeof(kVt_HONDA_ENG_EAWD_MODE[0]);
      b.logOutputs = kLog_HONDA_ENG_EAWD_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_EAWD_MODE) /
                         sizeof(kLog_HONDA_ENG_EAWD_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F6);
      b.name = "HONDA_ENG_AWDTRC_SEG";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_AWDTRC_SEG;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_AWDTRC_SEG) /
                          sizeof(kVt_HONDA_ENG_AWDTRC_SEG[0]);
      b.logOutputs = kLog_HONDA_ENG_AWDTRC_SEG;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_AWDTRC_SEG) /
                         sizeof(kLog_HONDA_ENG_AWDTRC_SEG[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F7);
      b.name = "HONDA_ENG_AWDSMU_SEG";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_AWDSMU_SEG;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_AWDSMU_SEG) /
                          sizeof(kVt_HONDA_ENG_AWDSMU_SEG[0]);
      b.logOutputs = kLog_HONDA_ENG_AWDSMU_SEG;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_AWDSMU_SEG) /
                         sizeof(kLog_HONDA_ENG_AWDSMU_SEG[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F8);
      b.name = "HONDA_ENG_AWDDRIVERVS_STUTS";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_AWDDRIVERVS_STUTS;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_AWDDRIVERVS_STUTS) /
                          sizeof(kVt_HONDA_ENG_AWDDRIVERVS_STUTS[0]);
      b.logOutputs = kLog_HONDA_ENG_AWDDRIVERVS_STUTS;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_AWDDRIVERVS_STUTS) /
                         sizeof(kLog_HONDA_ENG_AWDDRIVERVS_STUTS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002F9);
      b.name = "HONDA_ENG_EQUIP_JUDG";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002FA);
      b.name = "HONDA_E4WD_FLOW_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_E4WD_FLOW_STATUS;
      b.valueTableCount = sizeof(kVt_HONDA_E4WD_FLOW_STATUS) /
                          sizeof(kVt_HONDA_E4WD_FLOW_STATUS[0]);
      b.logOutputs = kLog_HONDA_E4WD_FLOW_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_E4WD_FLOW_STATUS) /
                         sizeof(kLog_HONDA_E4WD_FLOW_STATUS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002FB);
      b.name = "HONDA_ENG_MG_ZAN_MID";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENG_MG_ZAN_MID;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_MG_ZAN_MID) /
                          sizeof(kVt_HONDA_ENG_MG_ZAN_MID[0]);
      b.logOutputs = kLog_HONDA_ENG_MG_ZAN_MID;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_MG_ZAN_MID) /
                         sizeof(kLog_HONDA_ENG_MG_ZAN_MID[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214002FC);
      b.name = "HONDA_ENG_DISP_SOC_SEG_COREE";
      b.transport = Transport::IPC_OTHER;
      b.valueTable = kVt_HONDA_ENG_DISP_SOC_SEG_COREE;
      b.valueTableCount = sizeof(kVt_HONDA_ENG_DISP_SOC_SEG_COREE) /
                          sizeof(kVt_HONDA_ENG_DISP_SOC_SEG_COREE[0]);
      b.logOutputs = kLog_HONDA_ENG_DISP_SOC_SEG_COREE;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_DISP_SOC_SEG_COREE) /
                         sizeof(kLog_HONDA_ENG_DISP_SOC_SEG_COREE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400430);
      b.name = "HONDA_CUSTOMIZE_IDS_SETTING_STATUS2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_SETTING_STATUS2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400431);
      b.name = "HONDA_CUSTOMIZE_IDS_RESET2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_RESET2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400432);
      b.name = "HONDA_CUSTOMIZE_IDS_RESET_STATUS2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_RESET_STATUS2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400433);
      b.name = "HONDA_CUSTOMIZE_IDS_ENGINE2_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ENGINE2_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21400438);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400434);
      b.name = "HONDA_CUSTOMIZE_IDS_STEERING2_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_STEERING2_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2140043A);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400435);
      b.name = "HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21400439);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400436);
      b.name = "HONDA_CUSTOMIZE_IDS_AWD2_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_AWD2_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2140043C);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400437);
      b.name = "HONDA_CUSTOMIZE_IDS_PTSOUND2_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_PTSOUND2_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2140043B);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400438);
      b.name = "HONDA_CUSTOMIZE_IDS_ENGINE2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ENGINE2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400439);
      b.name = "HONDA_CUSTOMIZE_IDS_SUSPENSION2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140043A);
      b.name = "HONDA_CUSTOMIZE_IDS_STEERING2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_STEERING2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140043B);
      b.name = "HONDA_CUSTOMIZE_IDS_PTSOUND2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_PTSOUND2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140043C);
      b.name = "HONDA_CUSTOMIZE_IDS_AWD2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_AWD2;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140043D);
      b.name = "HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140043E);
      b.name = "HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140043F);
      b.name = "HONDA_CUSTOMIZE_IDS_INITMODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_INITMODE;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400440);
      b.name = "HONDA_IDS_HARD_SW_STATUS";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_IDS_HARD_SW_STATUS;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400444);
      b.name = "HONDA_IDS_PDL_AVAIL_TRIM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_PDL_AVAIL_TRIM;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.confirmCount = 5;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400702);
      b.name = "HONDA_ILLUMI_AID_ENABLE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ILLUMI_AID_ENABLE;
      b.valueTableCount = sizeof(kVt_HONDA_ILLUMI_AID_ENABLE) /
                          sizeof(kVt_HONDA_ILLUMI_AID_ENABLE[0]);
      b.logOutputs = kLog_HONDA_ILLUMI_AID_ENABLE;
      b.logOutputCount = sizeof(kLog_HONDA_ILLUMI_AID_ENABLE) /
                         sizeof(kLog_HONDA_ILLUMI_AID_ENABLE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400703);
      b.name = "HONDA_ILLUMI_AID_MASTER";
      b.transport = Transport::CAN_SIGNAL;
      b.readRanges = kRr_HONDA_ILLUMI_AID_MASTER;
      b.readRangeCount = sizeof(kRr_HONDA_ILLUMI_AID_MASTER) /
                         sizeof(kRr_HONDA_ILLUMI_AID_MASTER[0]);
      b.logOutputs = kLog_HONDA_ILLUMI_AID_MASTER;
      b.logOutputCount = sizeof(kLog_HONDA_ILLUMI_AID_MASTER) /
                         sizeof(kLog_HONDA_ILLUMI_AID_MASTER[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400706);
      b.name = "HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY";
      b.transport = Transport::CAN_SIGNAL;
      b.readRanges = kRr_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY;
      b.readRangeCount = sizeof(kRr_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY) /
                         sizeof(kRr_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY[0]);
      b.logOutputs = kLog_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY;
      b.logOutputCount = sizeof(kLog_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY) /
                         sizeof(kLog_HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140500C);
      b.name = "HONDA_UI_COLOR";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_UI_COLOR;
      b.logOutputCount =
          sizeof(kLog_HONDA_UI_COLOR) / sizeof(kLog_HONDA_UI_COLOR[0]);
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 0xFF;
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21409003);
      b.name = "HONDA_ENGINE_ATMOSPHERIC_PRESSURE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ENGINE_ATMOSPHERIC_PRESSURE;
      b.valueTableCount = sizeof(kVt_HONDA_ENGINE_ATMOSPHERIC_PRESSURE) /
                          sizeof(kVt_HONDA_ENGINE_ATMOSPHERIC_PRESSURE[0]);
      b.logOutputs = kLog_HONDA_ENGINE_ATMOSPHERIC_PRESSURE;
      b.logOutputCount = sizeof(kLog_HONDA_ENGINE_ATMOSPHERIC_PRESSURE) /
                         sizeof(kLog_HONDA_ENGINE_ATMOSPHERIC_PRESSURE[0]);
      b.initialValue = 4095;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21409007);
      b.name = "HONDA_EXPECTED_CHARGING_COMPLETION_TIME";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_EXPECTED_CHARGING_COMPLETION_TIME;
      b.valueTableCount =
          sizeof(kVt_HONDA_EXPECTED_CHARGING_COMPLETION_TIME) /
          sizeof(kVt_HONDA_EXPECTED_CHARGING_COMPLETION_TIME[0]);
      b.logOutputs = kLog_HONDA_EXPECTED_CHARGING_COMPLETION_TIME;
      b.logOutputCount =
          sizeof(kLog_HONDA_EXPECTED_CHARGING_COMPLETION_TIME) /
          sizeof(kLog_HONDA_EXPECTED_CHARGING_COMPLETION_TIME[0]);
      b.initialValue = 4095;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21409011);
      b.name = "HONDA_METER_GW_3";
      b.transport = Transport::IPC_OTHER;
      b.valueTable = kVt_HONDA_METER_GW_3;
      b.valueTableCount =
          sizeof(kVt_HONDA_METER_GW_3) / sizeof(kVt_HONDA_METER_GW_3[0]);
      b.initialValue = 1048575;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21409019);
      b.name = "HONDA_GET_IDS_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_GET_IDS_MODE;
      b.valueTableCount =
          sizeof(kVt_HONDA_GET_IDS_MODE) / sizeof(kVt_HONDA_GET_IDS_MODE[0]);
      b.logOutputs = kLog_HONDA_GET_IDS_MODE;
      b.logOutputCount =
          sizeof(kLog_HONDA_GET_IDS_MODE) / sizeof(kLog_HONDA_GET_IDS_MODE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140A007);
      b.name = "HONDA_DISPLAY_UNIT";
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
      b.propId = static_cast<int32_t>(0x2140A008);
      b.name = "HONDA_VEHICLE_SPEED";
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
      b.propId = static_cast<int32_t>(0x2140B061);
      b.name = "HONDA_GET_AVERAGE_SPEED";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B062);
      b.name = "HONDA_GET_ELAPSED_TIME";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B064);
      b.name = "HONDA_METER_CUSTOMIZEMODE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_METER_CUSTOMIZEMODE;
      b.valueTableCount = sizeof(kVt_HONDA_METER_CUSTOMIZEMODE) /
                          sizeof(kVt_HONDA_METER_CUSTOMIZEMODE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B072);
      b.name = "HONDA_GET_AVG_FUEL_SPEED_UNIT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B075);
      b.name = "HONDA_GET_AVERAGE_FUEL_HISTORY_UNIT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B076);
      b.name = "HONDA_GET_ATTENTION_LEVEL";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B078);
      b.name = "HONDA_GET_SMART_MAINT_US";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B07A);
      b.name = "HONDA_SET_MID_ILLUMI_SHIFT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B141);
      b.name = "HONDA_CUSTOMIZE_GET_HUD_CONTENTS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B146);
      b.name = "HONDA_GET_SET_HUD_ILLUMI";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_GET_SET_HUD_ILLUMI;
      b.valueTableCount = sizeof(kVt_HONDA_GET_SET_HUD_ILLUMI) /
                          sizeof(kVt_HONDA_GET_SET_HUD_ILLUMI[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B147);
      b.name = "HONDA_GET_SET_HUD_POSITION";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_GET_SET_HUD_POSITION;
      b.valueTableCount = sizeof(kVt_HONDA_GET_SET_HUD_POSITION) /
                          sizeof(kVt_HONDA_GET_SET_HUD_POSITION[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B148);
      b.name = "HONDA_GET_SET_HUD_ROTATION";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_GET_SET_HUD_ROTATION;
      b.valueTableCount = sizeof(kVt_HONDA_GET_SET_HUD_ROTATION) /
                          sizeof(kVt_HONDA_GET_SET_HUD_ROTATION[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140C100);
      b.name = "HONDA_METER_RESET_ELEVATION_SEND";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140C101);
      b.name = "HONDA_METER_RESET_ELEVATION_RECEIVE";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140C202);
      b.name = "HONDA_LOGR_MAXG_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_LOGR_MAXG_INFO;
      b.valueTableCount = sizeof(kVt_HONDA_LOGR_MAXG_INFO) /
                          sizeof(kVt_HONDA_LOGR_MAXG_INFO[0]);
      b.logOutputs = kLog_HONDA_LOGR_MAXG_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_MAXG_INFO) /
                         sizeof(kLog_HONDA_LOGR_MAXG_INFO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140C205);
      b.name = "HONDA_LOGR_METERLAP_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_LOGR_METERLAP_STATUS;
      b.valueTableCount = sizeof(kVt_HONDA_LOGR_METERLAP_STATUS) /
                          sizeof(kVt_HONDA_LOGR_METERLAP_STATUS[0]);
      b.logOutputs = kLog_HONDA_LOGR_METERLAP_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_METERLAP_STATUS) /
                         sizeof(kLog_HONDA_LOGR_METERLAP_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140C20E);
      b.name = "HONDA_LOGR_ABS_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_LOGR_ABS_STATUS;
      b.valueTableCount = sizeof(kVt_HONDA_LOGR_ABS_STATUS) /
                          sizeof(kVt_HONDA_LOGR_ABS_STATUS[0]);
      b.logOutputs = kLog_HONDA_LOGR_ABS_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_ABS_STATUS) /
                         sizeof(kLog_HONDA_LOGR_ABS_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140C20F);
      b.name = "HONDA_LOGR_BRAKE_PRESS_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_LOGR_BRAKE_PRESS_STATUS;
      b.valueTableCount = sizeof(kVt_HONDA_LOGR_BRAKE_PRESS_STATUS) /
                          sizeof(kVt_HONDA_LOGR_BRAKE_PRESS_STATUS[0]);
      b.logOutputs = kLog_HONDA_LOGR_BRAKE_PRESS_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_BRAKE_PRESS_STATUS) /
                         sizeof(kLog_HONDA_LOGR_BRAKE_PRESS_STATUS[0]);
      b.initialValue = 102;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410100);
      b.name = "HONDA_BLINKER_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BLINKER_INFO;
      b.logOutputCount =
          sizeof(kLog_HONDA_BLINKER_INFO) / sizeof(kLog_HONDA_BLINKER_INFO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410305);
      b.name = "HONDA_MAINT_TIMING";
      b.transport = Transport::IPC_METER;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      // Sent to the VIP on the pseudo CAN frame NAVI_ILLUMI 0x1FFC0300
      // (kHondaWriteSignals).
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410700);
      b.name = "HONDA_ILLUMI_AID_STEP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ILLUMI_AID_STEP;
      b.logOutputCount = sizeof(kLog_HONDA_ILLUMI_AID_STEP) /
                         sizeof(kLog_HONDA_ILLUMI_AID_STEP[0]);
      b.writeChecks = kWc_HONDA_ILLUMI_AID_STEP;
      b.writeCheckCount = sizeof(kWc_HONDA_ILLUMI_AID_STEP) /
                          sizeof(kWc_HONDA_ILLUMI_AID_STEP[0]);
      b.writeSizeLog = "Argument Error Wrong Data Size";
      b.persisted = true;
      b.sendInitialAtStart = true;
      b.initialValue = 0;
      b.initialInt32Values = {0, 0, 6};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410704);
      b.name = "HONDA_ILLUMI_METER_ILL_STATUS_CANCEL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ILLUMI_METER_ILL_STATUS_CANCEL;
      b.logOutputCount = sizeof(kLog_HONDA_ILLUMI_METER_ILL_STATUS_CANCEL) /
                         sizeof(kLog_HONDA_ILLUMI_METER_ILL_STATUS_CANCEL[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410705);
      b.name = "HONDA_ILLUMI_METER_ILL_STEP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ILLUMI_METER_ILL_STEP;
      b.logOutputCount = sizeof(kLog_HONDA_ILLUMI_METER_ILL_STEP) /
                         sizeof(kLog_HONDA_ILLUMI_METER_ILL_STEP[0]);
      b.readRanges = kRr_HONDA_ILLUMI_METER_ILL_STEP;
      b.readRangeCount = sizeof(kRr_HONDA_ILLUMI_METER_ILL_STEP) /
                         sizeof(kRr_HONDA_ILLUMI_METER_ILL_STEP[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410800);
      b.name = "HONDA_METER_CLOCK_DISPLAY";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410801);
      b.name = "HONDA_MVC_CLOCK_DATA";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410A02);
      b.name = "HONDA_TRIP_AVG_FUEL_CURRENT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TRIP_AVG_FUEL_CURRENT;
      b.logOutputCount = sizeof(kLog_HONDA_TRIP_AVG_FUEL_CURRENT) /
                         sizeof(kLog_HONDA_TRIP_AVG_FUEL_CURRENT[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410A05);
      b.name = "HONDA_TRIP_DISPLAY_A";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TRIP_DISPLAY_A;
      b.logOutputCount = sizeof(kLog_HONDA_TRIP_DISPLAY_A) /
                         sizeof(kLog_HONDA_TRIP_DISPLAY_A[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1048575, 16777215};
      b.powerBehavior = PowerBehavior::REINITIALIZE_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410A06);
      b.name = "HONDA_TRIP_DISPLAY_B";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TRIP_DISPLAY_B;
      b.logOutputCount = sizeof(kLog_HONDA_TRIP_DISPLAY_B) /
                         sizeof(kLog_HONDA_TRIP_DISPLAY_B[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1048575, 16777215};
      b.powerBehavior = PowerBehavior::REINITIALIZE_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415000);
      b.name = "HONDA_ADAS_APP_DATA";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ADAS_APP_DATA;
      b.logOutputCount = sizeof(kLog_HONDA_ADAS_APP_DATA) /
                         sizeof(kLog_HONDA_ADAS_APP_DATA[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415001);
      b.name = "HONDA_SRS_G";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SRS_G;
      b.logOutputCount = sizeof(kLog_HONDA_SRS_G) / sizeof(kLog_HONDA_SRS_G[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415002);
      b.name = "HONDA_BRAKE_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BRAKE_INFO;
      b.logOutputCount =
          sizeof(kLog_HONDA_BRAKE_INFO) / sizeof(kLog_HONDA_BRAKE_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415003);
      b.name = "HONDA_AP_ABS_VSA_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_AP_ABS_VSA_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_AP_ABS_VSA_INFO) /
                         sizeof(kLog_HONDA_AP_ABS_VSA_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415004);
      b.name = "HONDA_STR_ANGLE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_STR_ANGLE;
      b.logOutputCount =
          sizeof(kLog_HONDA_STR_ANGLE) / sizeof(kLog_HONDA_STR_ANGLE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 3276700, 32767, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415005);
      b.name = "HONDA_YAW1";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_YAW1;
      b.logOutputCount = sizeof(kLog_HONDA_YAW1) / sizeof(kLog_HONDA_YAW1[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 1, 1, 4095};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415007);
      b.name = "HONDA_SRS_G_WRITE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SRS_G_WRITE;
      b.logOutputCount =
          sizeof(kLog_HONDA_SRS_G_WRITE) / sizeof(kLog_HONDA_SRS_G_WRITE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415008);
      b.name = "HONDA_TRIP_NORESET_REQ";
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
      b.propId = static_cast<int32_t>(0x2141500A);
      b.name = "HONDA_ADAS_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ADAS_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_ADAS_STATUS) / sizeof(kLog_HONDA_ADAS_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141500B);
      b.name = "HONDA_BSI_CTM_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BSI_CTM_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_BSI_CTM_STATUS) /
                         sizeof(kLog_HONDA_BSI_CTM_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419000);
      b.name = "HONDA_IND_FAIL1";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_IND_FAIL1;
      b.logOutputCount =
          sizeof(kLog_HONDA_IND_FAIL1) / sizeof(kLog_HONDA_IND_FAIL1[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {4095, 4095, 4095, 4095, 4095, 4095, 4095, 4095};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419006);
      b.name = "HONDA_MET_PHONE2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MET_PHONE2;
      b.logOutputCount =
          sizeof(kLog_HONDA_MET_PHONE2) / sizeof(kLog_HONDA_MET_PHONE2[0]);
      b.initialValue = 15;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {15, 15, 15, 15};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419008);
      b.name = "HONDA_MET_TCU2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MET_TCU2;
      b.logOutputCount =
          sizeof(kLog_HONDA_MET_TCU2) / sizeof(kLog_HONDA_MET_TCU2[0]);
      b.initialValue = 2046;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {2046, 2046, 2046, 2046, 2046};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419009);
      b.name = "HONDA_METER_GW_1";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_METER_GW_1;
      b.logOutputCount =
          sizeof(kLog_HONDA_METER_GW_1) / sizeof(kLog_HONDA_METER_GW_1[0]);
      b.initialValue = 4095;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419010);
      b.name = "HONDA_METER_GW_2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_METER_GW_2;
      b.logOutputCount =
          sizeof(kLog_HONDA_METER_GW_2) / sizeof(kLog_HONDA_METER_GW_2[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419012);
      b.name = "HONDA_ODO_TRIP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ODO_TRIP;
      b.logOutputCount =
          sizeof(kLog_HONDA_ODO_TRIP) / sizeof(kLog_HONDA_ODO_TRIP[0]);
      b.initialValue = 16777215;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {16777215, 16777215};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::UNKNOWN;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419014);
      b.name = "HONDA_SRS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SRS;
      b.logOutputCount = sizeof(kLog_HONDA_SRS) / sizeof(kLog_HONDA_SRS[0]);
      b.initialValue = 15;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {15, 15, 15, 15, 15, 15};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419015);
      b.name = "HONDA_TRICOM1";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TRICOM1;
      b.logOutputCount =
          sizeof(kLog_HONDA_TRICOM1) / sizeof(kLog_HONDA_TRICOM1[0]);
      b.initialValue = 15;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {15, 15, 15, 15};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419016);
      b.name = "HONDA_TRICOM6";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TRICOM6;
      b.logOutputCount =
          sizeof(kLog_HONDA_TRICOM6) / sizeof(kLog_HONDA_TRICOM6[0]);
      b.initialValue = 4095;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {4095, 4095, 4095, 4095, 4095};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419017);
      b.name = "HONDA_VSPNE_ECON_EV";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_VSPNE_ECON_EV;
      b.logOutputCount = sizeof(kLog_HONDA_VSPNE_ECON_EV) /
                         sizeof(kLog_HONDA_VSPNE_ECON_EV[0]);
      b.initialValue = 15;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21419018);
      b.name = "HONDA_IGNITION_CYCLE_COUNT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IGNITION_CYCLE_COUNT;
      b.logOutputCount = sizeof(kLog_HONDA_IGNITION_CYCLE_COUNT) /
                         sizeof(kLog_HONDA_IGNITION_CYCLE_COUNT[0]);
      b.initialValue = 2147483647;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {2147483647, 2147483647};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141901A);
      b.name = "HONDA_GET_EVSE_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_EVSE_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_GET_EVSE_INFO) /
                         sizeof(kLog_HONDA_GET_EVSE_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A000);
      b.name = "HONDA_AT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_AT;
      b.logOutputCount = sizeof(kLog_HONDA_AT) / sizeof(kLog_HONDA_AT[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255, 255, 255, 255, 255, 255,
                              255, 255, 255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A001);
      b.name = "HONDA_ESL_WHEEL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ESL_WHEEL;
      b.logOutputCount =
          sizeof(kLog_HONDA_ESL_WHEEL) / sizeof(kLog_HONDA_ESL_WHEEL[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A002);
      b.name = "HONDA_MAINTENANCE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MAINTENANCE;
      b.logOutputCount =
          sizeof(kLog_HONDA_MAINTENANCE) / sizeof(kLog_HONDA_MAINTENANCE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A004);
      b.name = "HONDA_VSPNE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_VSPNE;
      b.logOutputCount = sizeof(kLog_HONDA_VSPNE) / sizeof(kLog_HONDA_VSPNE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {65535, 255, 255, 255, 1048575};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A009);
      b.name = "HONDA_YAW1_WRITE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_YAW1_WRITE;
      b.logOutputCount =
          sizeof(kLog_HONDA_YAW1_WRITE) / sizeof(kLog_HONDA_YAW1_WRITE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 1, 4095};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A200);
      b.name = "HONDA_POWER_WINDOW_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_POWER_WINDOW_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_POWER_WINDOW_STATUS) /
                         sizeof(kLog_HONDA_POWER_WINDOW_STATUS[0]);
      b.initialValue = 255;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255, 255, 255, 255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A201);
      b.name = "HONDA_ENG_EPS_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ENG_EPS_INFO;
      b.logOutputCount =
          sizeof(kLog_HONDA_ENG_EPS_INFO) / sizeof(kLog_HONDA_ENG_EPS_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 255, 255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.unavailableUntilReceived = true;
      b.ig1Gated = true;
      b.refreshMs = 100;
      b.elementFrame = kEf_HONDA_ENG_EPS_INFO;
      b.elementFrameCount =
          sizeof(kEf_HONDA_ENG_EPS_INFO) / sizeof(kEf_HONDA_ENG_EPS_INFO[0]);
      b.errorFrameCount = 2;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A203);
      b.name = "HONDA_ATF_INDICATOR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ATF_INDICATOR;
      b.logOutputCount = sizeof(kLog_HONDA_ATF_INDICATOR) /
                         sizeof(kLog_HONDA_ATF_INDICATOR[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.unavailableUntilReceived = true;
      b.ig1Gated = true;
      b.refreshMs = 100;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A204);
      b.name = "HONDA_BCMSW_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BCMSW_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_BCMSW_STATUS) / sizeof(kLog_HONDA_BCMSW_STATUS[0]);
      b.initialValue = 255;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A205);
      b.name = "HONDA_BELT_REMINDER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BELT_REMINDER;
      b.logOutputCount = sizeof(kLog_HONDA_BELT_REMINDER) /
                         sizeof(kLog_HONDA_BELT_REMINDER[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0,   255, 255, 255, 255, 255, 255, 255,
                              255, 255, 255, 255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.unavailableUntilReceived = true;
      b.ig1Gated = true;
      b.refreshMs = 100;
      b.elementFrame = kEf_HONDA_BELT_REMINDER;
      b.elementFrameCount =
          sizeof(kEf_HONDA_BELT_REMINDER) / sizeof(kEf_HONDA_BELT_REMINDER[0]);
      b.errorFrameCount = 1;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A206);
      b.name = "HONDA_BIM_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BIM_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_BIM_STATUS) / sizeof(kLog_HONDA_BIM_STATUS[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.altSignalId = static_cast<int32_t>(0x2141E087); // E_BSI_ALERT_L
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A207);
      b.name = "HONDA_BIS_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BIS_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_BIS_STATUS) / sizeof(kLog_HONDA_BIS_STATUS[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.altSignalId = static_cast<int32_t>(0x2141E088); // E_BSI_ALERT_R
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A209);
      b.name = "HONDA_CLUTCH_PEDAL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CLUTCH_PEDAL;
      b.logOutputCount =
          sizeof(kLog_HONDA_CLUTCH_PEDAL) / sizeof(kLog_HONDA_CLUTCH_PEDAL[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {4095, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.unavailableUntilReceived = true;
      b.ig1Gated = true;
      b.refreshMs = 100;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A20B);
      b.name = "HONDA_DOORLOCK_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_DOORLOCK_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_DOORLOCK_STATUS) /
                         sizeof(kLog_HONDA_DOORLOCK_STATUS[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.ignoredRaws = kIgn_HONDA_DOORLOCK_STATUS;
      b.ignoredRawCount = sizeof(kIgn_HONDA_DOORLOCK_STATUS) /
                          sizeof(kIgn_HONDA_DOORLOCK_STATUS[0]);
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A20C);
      b.name = "HONDA_ENGINE_HOOD";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ENGINE_HOOD;
      b.logOutputCount =
          sizeof(kLog_HONDA_ENGINE_HOOD) / sizeof(kLog_HONDA_ENGINE_HOOD[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A20D);
      b.name = "HONDA_ENGINE_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ENGINE_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_ENGINE_STATUS) /
                         sizeof(kLog_HONDA_ENGINE_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 4095, 4095, 4095, 4095, 255, 1048575, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.unavailableUntilReceived = true;
      b.ig1Gated = true;
      b.refreshMs = 100;
      b.elementFrame = kEf_HONDA_ENGINE_STATUS;
      b.elementFrameCount =
          sizeof(kEf_HONDA_ENGINE_STATUS) / sizeof(kEf_HONDA_ENGINE_STATUS[0]);
      b.errorFrameCount = 1;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A20E);
      b.name = "HONDA_IND_NORMAL";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_IND_NORMAL;
      b.logOutputCount =
          sizeof(kLog_HONDA_IND_NORMAL) / sizeof(kLog_HONDA_IND_NORMAL[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {4095, 4095, 4095, 4095, 4095};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A210);
      b.name = "HONDA_OUTTEMP";
      b.transport = Transport::IPC_METER;
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.scale = 1.0f;
      b.offset = -40.0f;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A211);
      b.name = "HONDA_SRS_SENSOR_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SRS_SENSOR_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_SRS_SENSOR_STATUS) /
                         sizeof(kLog_HONDA_SRS_SENSOR_STATUS[0]);
      b.initialValue = 255;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.ig1Gated = true;
      b.refreshMs = 100;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A213);
      b.name = "HONDA_TRAFFIC_SIGN";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TRAFFIC_SIGN;
      b.logOutputCount =
          sizeof(kLog_HONDA_TRAFFIC_SIGN) / sizeof(kLog_HONDA_TRAFFIC_SIGN[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {4095, 4095, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.ig1Gated = true;
      b.refreshMs = 100;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A216);
      b.name = "HONDA_HEADLIGHT_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_HEADLIGHT_SW;
      b.logOutputCount =
          sizeof(kLog_HONDA_HEADLIGHT_SW) / sizeof(kLog_HONDA_HEADLIGHT_SW[0]);
      b.initialValue = 255;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {255, 255, 255, 255};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A217);
      b.name = "HONDA_CRUISE_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CRUISE_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CRUISE_STATUS) /
                         sizeof(kLog_HONDA_CRUISE_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 255, 4095};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.unavailableUntilReceived = true;
      b.ig1Gated = true;
      b.refreshMs = 100;
      b.elementFrame = kEf_HONDA_CRUISE_STATUS;
      b.elementFrameCount =
          sizeof(kEf_HONDA_CRUISE_STATUS) / sizeof(kEf_HONDA_CRUISE_STATUS[0]);
      b.errorFrameCount = 2;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A218);
      b.name = "HONDA_DISTANCE_TRAVELLED";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_DISTANCE_TRAVELLED;
      b.logOutputCount = sizeof(kLog_HONDA_DISTANCE_TRAVELLED) /
                         sizeof(kLog_HONDA_DISTANCE_TRAVELLED[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 4095};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.ig1Gated = true;
      b.refreshMs = 100;
      b.elementFrame = kEf_HONDA_DISTANCE_TRAVELLED;
      b.elementFrameCount = sizeof(kEf_HONDA_DISTANCE_TRAVELLED) /
                            sizeof(kEf_HONDA_DISTANCE_TRAVELLED[0]);
      b.errorFrameCount = 1;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21B);
      b.name = "HONDA_OUTTEMP_UNIT";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_OUTTEMP_UNIT;
      b.logOutputCount =
          sizeof(kLog_HONDA_OUTTEMP_UNIT) / sizeof(kLog_HONDA_OUTTEMP_UNIT[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A224);
      b.name = "HONDA_VEHICLE_STANDSTILL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_VEHICLE_STANDSTILL;
      b.logOutputCount = sizeof(kLog_HONDA_VEHICLE_STANDSTILL) /
                         sizeof(kLog_HONDA_VEHICLE_STANDSTILL[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A225);
      b.name = "HONDA_GEAR_POSITION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GEAR_POSITION;
      b.logOutputCount = sizeof(kLog_HONDA_GEAR_POSITION) /
                         sizeof(kLog_HONDA_GEAR_POSITION[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      b.refreshMs = 100;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A226);
      b.name = "HONDA_SRS_SENSOR_STATUS_WRITE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SRS_SENSOR_STATUS_WRITE;
      b.logOutputCount = sizeof(kLog_HONDA_SRS_SENSOR_STATUS_WRITE) /
                         sizeof(kLog_HONDA_SRS_SENSOR_STATUS_WRITE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.ig1Gated = true;
      b.mirrorPropId =
          static_cast<int32_t>(0x2141A211); // HONDA_SRS_SENSOR_STATUS
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B060);
      b.name = "HONDA_MID_DISPLAY_ID";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B063);
      b.name = "HONDA_MID_IND_NORMAL";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {
          -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
          -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
          -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
          -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B068);
      b.name = "HONDA_CUSTOMIZE_HPA_MET_MID_HIDESHOW";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B06B);
      b.name = "HONDA_CUSTOMIZE_MET_HPA_MID1";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B06D);
      b.name = "HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW1";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                              1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B06E);
      b.name = "HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW2";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B143);
      b.name = "HONDA_CUSTOMIZE_SET_HUD_HIDESHOW";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B144);
      b.name = "HONDA_CUSTOMIZE_GET_HUD_SETTING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1, 1, 1, 1, 1, 1, 1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B145);
      b.name = "HONDA_CUSTOMIZE_GET_HUD_HIDESHOW";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                              1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C102);
      b.name = "HONDA_METER_VEHICLE_LOCATION_SEND";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C103);
      b.name = "HONDA_METER_VEHICLE_ROTATION_SEND";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C104);
      b.name = "HONDA_METER_ELEVATION_PLOT_RECEIVE";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C200);
      b.name = "HONDA_LOGR_NAVILAP_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_NAVILAP_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_NAVILAP_STATUS) /
                         sizeof(kLog_HONDA_LOGR_NAVILAP_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C201);
      b.name = "HONDA_LOGR_CONTENT_LAYOUT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_CONTENT_LAYOUT;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_CONTENT_LAYOUT) /
                         sizeof(kLog_HONDA_LOGR_CONTENT_LAYOUT[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C203);
      b.name = "HONDA_LOGR_SIDE_G_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_SIDE_G_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_SIDE_G_INFO) /
                         sizeof(kLog_HONDA_LOGR_SIDE_G_INFO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C204);
      b.name = "HONDA_LOGR_BRAKE_LAMP_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_BRAKE_LAMP_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_BRAKE_LAMP_STATUS) /
                         sizeof(kLog_HONDA_LOGR_BRAKE_LAMP_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C206);
      b.name = "HONDA_LOGR_CI_INFO1";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_CI_INFO1;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_CI_INFO1) /
                         sizeof(kLog_HONDA_LOGR_CI_INFO1[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C207);
      b.name = "HONDA_LOGR_CI_INFO2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_CI_INFO2;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_CI_INFO2) /
                         sizeof(kLog_HONDA_LOGR_CI_INFO2[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C208);
      b.name = "HONDA_LOGR_LAP_TIME";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_LAP_TIME;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_LAP_TIME) /
                         sizeof(kLog_HONDA_LOGR_LAP_TIME[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C209);
      b.name = "HONDA_LOGR_BESTLAP_TIME";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_BESTLAP_TIME;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_BESTLAP_TIME) /
                         sizeof(kLog_HONDA_LOGR_BESTLAP_TIME[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C20A);
      b.name = "HONDA_LOGR_G_INFO1";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_G_INFO1;
      b.logOutputCount =
          sizeof(kLog_HONDA_LOGR_G_INFO1) / sizeof(kLog_HONDA_LOGR_G_INFO1[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C20B);
      b.name = "HONDA_LOGR_LIMITER_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_LIMITER_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_LIMITER_STATUS) /
                         sizeof(kLog_HONDA_LOGR_LIMITER_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C20C);
      b.name = "HONDA_LOGR_LIMITER_CUSTOM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_LIMITER_CUSTOM;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_LIMITER_CUSTOM) /
                         sizeof(kLog_HONDA_LOGR_LIMITER_CUSTOM[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C20D);
      b.name = "HONDA_LOGR_STEERING_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_STEERING_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_STEERING_STATUS) /
                         sizeof(kLog_HONDA_LOGR_STEERING_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C210);
      b.name = "HONDA_LOGR_SRS_CULHPDL_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_SRS_CULHPDL_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_SRS_CULHPDL_STATUS) /
                         sizeof(kLog_HONDA_LOGR_SRS_CULHPDL_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SET_UNAVAILABLE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141C212);
      b.name = "HONDA_LOGR_GPS_POSITION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LOGR_GPS_POSITION;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_GPS_POSITION) /
                         sizeof(kLog_HONDA_LOGR_GPS_POSITION[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2150C211);
      b.name = "HONDA_LOGR_GPS_TIME";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_LOGR_GPS_TIME;
      b.valueTableCount =
          sizeof(kVt_HONDA_LOGR_GPS_TIME) / sizeof(kVt_HONDA_LOGR_GPS_TIME[0]);
      b.logOutputs = kLog_HONDA_LOGR_GPS_TIME;
      b.logOutputCount = sizeof(kLog_HONDA_LOGR_GPS_TIME) /
                         sizeof(kLog_HONDA_LOGR_GPS_TIME[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2160B071);
      b.name = "HONDA_GET_AVERAGE_FUEL";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2160B073);
      b.name = "HONDA_GET_AVERAGE_FUEL_HISTORY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2160B074);
      b.name = "HONDA_GET_AVERAGE_FUEL_HISTORY_1";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::SET_UNAVAILABLE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700206);
      b.name = "HONDA_CUSTOMIZE_IN_CUSTOM_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700207);
      b.name = "HONDA_CUSTOMIZE_DWS_INIT_REQUEST";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700208);
      b.name = "HONDA_CUSTOMIZE_DWS_INIT_REQUEST_RECEIVED";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170020F);
      b.name = "HONDA_CUSTOMIZE_RDMS_SET";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700210);
      b.name = "HONDA_CUSTOMIZE_RDMS";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 255, 255, 255};
      b.expectedByteValueCount = 4U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700213);
      b.name = "HONDA_CUSTOMIZE_IACC_SETUP";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IACC_SETUP;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IACC_SETUP) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IACC_SETUP[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::UNKNOWN;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700214);
      b.name = "HONDA_CUSTOMIZE_IACC_SETUP_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IACC_SETUP_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IACC_SETUP_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IACC_SETUP_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700217);
      b.name = "HONDA_CUSTOMIZE_REV_MATCH";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REV_MATCH;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REV_MATCH) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REV_MATCH[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700218);
      b.name = "HONDA_CUSTOMIZE_REV_MATCH_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REV_MATCH_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REV_MATCH_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REV_MATCH_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700219);
      b.name = "HONDA_CUSTOMIZE_HSS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HSS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HSS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HSS[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170021A);
      b.name = "HONDA_CUSTOMIZE_HSS_ADB_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HSS_ADB_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HSS_ADB_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HSS_ADB_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170021B);
      b.name = "HONDA_CUSTOMIZE_ADB";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ADB;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ADB) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ADB[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700225);
      b.name = "HONDA_CUSTOMIZE_PEAEMG";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PEAEMG;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PEAEMG) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PEAEMG[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700226);
      b.name = "HONDA_CUSTOMIZE_PEAEMG_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PEAEMG_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PEAEMG_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PEAEMG_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170022F);
      b.name = "HONDA_CUSTOMIZE_PKS_RR";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PKS_RR;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PKS_RR) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PKS_RR[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700230);
      b.name = "HONDA_CUSTOMIZE_PKS_RR_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PKS_RR_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PKS_RR_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PKS_RR_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700231);
      b.name = "HONDA_CUSTOMIZE_EAS_PH";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EAS_PH;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EAS_PH) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EAS_PH[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700232);
      b.name = "HONDA_CUSTOMIZE_EAS_PH_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EAS_PH_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EAS_PH_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EAS_PH_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700233);
      b.name = "HONDA_CUSTOMIZE_EAS_LC";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EAS_LC;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EAS_LC) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EAS_LC[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700234);
      b.name = "HONDA_CUSTOMIZE_EAS_LC_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EAS_LC_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EAS_LC_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EAS_LC_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700235);
      b.name = "HONDA_CUSTOMIZE_TSR_SRBUZ";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TSR_SRBUZ;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_TSR_SRBUZ) /
                         sizeof(kLog_HONDA_CUSTOMIZE_TSR_SRBUZ[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700236);
      b.name = "HONDA_CUSTOMIZE_TSR_SRBUZ_SET";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TSR_SRBUZ_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_TSR_SRBUZ_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_TSR_SRBUZ_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700249);
      b.name = "HONDA_CUSTOMIZE_IN_CUSTOM_MODE_F";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.orGroup = 1;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170024A);
      b.name = "HONDA_CUSTOMIZE_DEFAULT_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.alsoToMeter = true;
      b.extraSignalId = 0x2140F35A;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170024B);
      b.name = "HONDA_CUSTOMIZE_GAUGE_PATTERN";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170024C);
      b.name = "HONDA_CUSTOMIZE_GAUGE_PATTERN_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170024D);
      b.name = "HONDA_CUSTOMIZE_WARNING_MSG";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WARNING_MSG;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170024E);
      b.name = "HONDA_CUSTOMIZE_WARNING_MSG_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WARNING_MSG_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170024F);
      b.name = "HONDA_CUSTOMIZE_EXTEMP_DISP_C";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_C;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700250);
      b.name = "HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 7;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700251);
      b.name = "HONDA_CUSTOMIZE_EXTEMP_DISP_F";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_F;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700252);
      b.name = "HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 11;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700253);
      b.name = "HONDA_CUSTOMIZE_MTGEAR_DISP";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_MTGEAR_DISP;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700254);
      b.name = "HONDA_CUSTOMIZE_MTGEAR_DISP_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_MTGEAR_DISP_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700255);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_GAS";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_GAS;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700256);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 3;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700257);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_PHEV";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_PHEV;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700258);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 4;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700259);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_BEV";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_BEV;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170025A);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 3;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170025B);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_FCV";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_FCV;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170025C);
      b.name = "HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 4;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170025D);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_GAS";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_GAS;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170025E);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 3;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170025F);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_PHEV";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_PHEV;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700260);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 4;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700261);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_BEV";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_BEV;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700262);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 3;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700263);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_FCV";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_FCV;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700264);
      b.name = "HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 4;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700265);
      b.name = "HONDA_CUSTOMIZE_ALARM_VOL";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ALARM_VOL;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700266);
      b.name = "HONDA_CUSTOMIZE_ALARM_VOL_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ALARM_VOL_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 3;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700267);
      b.name = "HONDA_CUSTOMIZE_REVERSE_ALARM";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REVERSE_ALARM;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700268);
      b.name = "HONDA_CUSTOMIZE_REVERSE_ALARM_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REVERSE_ALARM_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700269);
      b.name = "HONDA_CUSTOMIZE_REV_INDICATOR";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REV_INDICATOR;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170026A);
      b.name = "HONDA_CUSTOMIZE_REV_INDICATOR_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REV_INDICATOR_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170026B);
      b.name = "HONDA_CUSTOMIZE_AMBIENT_METER";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AMBIENT_METER;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170026C);
      b.name = "HONDA_CUSTOMIZE_AMBIENT_METER_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AMBIENT_METER_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170026D);
      b.name = "HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170026E);
      b.name = "HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170026F);
      b.name = "HONDA_CUSTOMIZE_TBT_DISPLAY";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TBT_DISPLAY;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700270);
      b.name = "HONDA_CUSTOMIZE_TBT_DISPLAY_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700271);
      b.name = "HONDA_CUSTOMIZE_REARSEAT_REMINDER";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REARSEAT_REMINDER;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700272);
      b.name = "HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700273);
      b.name = "HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700274);
      b.name = "HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700275);
      b.name = "HONDA_CUSTOMIZE_TIREANGLE_MONITOR";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TIREANGLE_MONITOR;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700276);
      b.name = "HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700277);
      b.name = "HONDA_CUSTOMIZE_DRIVE_UNIT";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DRIVE_UNIT;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700278);
      b.name = "HONDA_CUSTOMIZE_DRIVE_UNIT_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DRIVE_UNIT_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700279);
      b.name = "HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170027A);
      b.name = "HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170027B);
      b.name = "HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170027C);
      b.name = "HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170027D);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_EU";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_EU;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170027E);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_EU_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_EU_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 15;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170027F);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_US";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_US;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700280);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_US_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_US_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 3;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700281);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_CN";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_CN;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700282);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_CN_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_CN_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700283);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_PT";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_PT;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700284);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_PT_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_PT_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700285);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_KR";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_KR;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700286);
      b.name = "HONDA_CUSTOMIZE_LANGUAGE_KR_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LANGUAGE_KR_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700287);
      b.name = "HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700288);
      b.name = "HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700289);
      b.name = "HONDA_CUSTOMIZE_TBT_DISPLAY_HUD";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_HUD;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170028A);
      b.name = "HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170028B);
      b.name = "HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170028C);
      b.name = "HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170028D);
      b.name = "HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170028E);
      b.name = "HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170028F);
      b.name = "HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700290);
      b.name = "HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700291);
      b.name = "HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700292);
      b.name = "HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700293);
      b.name = "HONDA_CUSTOMIZE_TRAIL_GAUGE";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRAIL_GAUGE;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700294);
      b.name = "HONDA_CUSTOMIZE_TRAIL_GAUGE_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TRAIL_GAUGE_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700295);
      b.name = "HONDA_CUSTOMIZE_HUD_CONTENTS";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HUD_CONTENTS;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700296);
      b.name = "HONDA_CUSTOMIZE_HUD_CONTENTS_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HUD_CONTENTS_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 3;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700297);
      b.name = "HONDA_CUSTOMIZE_DID_CONTENTS";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DID_CONTENTS;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700298);
      b.name = "HONDA_CUSTOMIZE_DID_CONTENTS_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DID_CONTENTS_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700299);
      b.name = "HONDA_CUSTOMIZE_TBT_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170029A);
      b.name = "HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170029B);
      b.name = "HONDA_CUSTOMIZE_AMN_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AMN_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170029C);
      b.name = "HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170029D);
      b.name = "HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170029E);
      b.name = "HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170029F);
      b.name = "HONDA_CUSTOMIZE_HFL_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HFL_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700300);
      b.name = "HONDA_MAINT_RESET_MODE";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_MAINT_RESET_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_MAINT_RESET_MODE) /
                         sizeof(kLog_HONDA_MAINT_RESET_MODE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700301);
      b.name = "HONDA_MAINT_RESET_REQ";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_MAINT_RESET_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_MAINT_RESET_REQ) /
                         sizeof(kLog_HONDA_MAINT_RESET_REQ[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 12;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700302);
      b.name = "HONDA_MAINT_INFO";
      b.transport = Transport::IPC_METER;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700303);
      b.name = "HONDA_MAINT_OIL_LIFE";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700304);
      b.name = "HONDA_MAINT_SUBMAINT";
      b.transport = Transport::IPC_METER;
      b.initialValue = 0;
      b.initialByteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 13U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700306);
      b.name = "HONDA_MAINT_ITEM_APPLIED";
      b.transport = Transport::IPC_METER;
      b.initialValue = 0;
      b.initialByteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 13U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700307);
      b.name = "HONDA_MAINT_RESULT";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_MAINT_RESULT;
      b.logOutputCount =
          sizeof(kLog_HONDA_MAINT_RESULT) / sizeof(kLog_HONDA_MAINT_RESULT[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700400);
      b.name = "HONDA_IDS_REQ_ANSBACK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_REQ_ANSBACK;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_REQ_ANSBACK) /
                         sizeof(kLog_HONDA_IDS_REQ_ANSBACK[0]);
      b.initialValue = 0;
      b.initialByteValues = {255, 255, 255};
      b.expectedByteValueCount = 3U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700403);
      b.name = "HONDA_IDS_REQ_DISP_CUSTOMIZE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_REQ_DISP_CUSTOMIZE;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_REQ_DISP_CUSTOMIZE) /
                         sizeof(kLog_HONDA_IDS_REQ_DISP_CUSTOMIZE[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.resetOnRaw = 1;
      b.resetPropId = 0x21200402;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700404);
      b.name = "HONDA_IDS_DISP_CUSTOMIZE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_DISP_CUSTOMIZE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_DISP_CUSTOMIZE_SET) /
                         sizeof(kLog_HONDA_IDS_DISP_CUSTOMIZE_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700405);
      b.name = "HONDA_IDS_SYSTEM_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_SYSTEM_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_SYSTEM_STATUS) /
                         sizeof(kLog_HONDA_IDS_SYSTEM_STATUS[0]);
      b.initialValue = 0;
      b.initialByteValues = {255, 255};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700406);
      b.name = "HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700407);
      b.name = "HONDA_CUSTOMIZE_IDS_ENGINE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ENGINE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENGINE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENGINE[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700408);
      b.name = "HONDA_CUSTOMIZE_IDS_SUSPENSION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700409);
      b.name = "HONDA_CUSTOMIZE_IDS_STEERING";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_STEERING;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_STEERING) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_STEERING[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170040A);
      b.name = "HONDA_CUSTOMIZE_IDS_GAUGE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_GAUGE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_GAUGE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_GAUGE[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170040B);
      b.name = "HONDA_CUSTOMIZE_IDS_IDLESTOP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170040C);
      b.name = "HONDA_CUSTOMIZE_IDS_REVMATCH";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_REVMATCH;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_REVMATCH) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_REVMATCH[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170040D);
      b.name = "HONDA_CUSTOMIZE_IDS_PTSOUND";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_PTSOUND;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_PTSOUND) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_PTSOUND[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170040F);
      b.name = "HONDA_CUSTOMIZE_IDS_ACC";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ACC;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_ACC) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_ACC[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700410);
      b.name = "HONDA_CUSTOMIZE_IDS_ENGINE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ENGINE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENGINE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENGINE_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700407);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700411);
      b.name = "HONDA_CUSTOMIZE_IDS_SUSPENSION_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_SUSPENSION_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700408);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700412);
      b.name = "HONDA_CUSTOMIZE_IDS_STEERING_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_STEERING_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_STEERING_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_STEERING_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700409);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700413);
      b.name = "HONDA_CUSTOMIZE_IDS_GAUGE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_GAUGE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_GAUGE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_GAUGE_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170040A);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700414);
      b.name = "HONDA_CUSTOMIZE_IDS_IDLESTOP_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_IDLESTOP_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170040B);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700415);
      b.name = "HONDA_CUSTOMIZE_IDS_REVMATCH_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_REVMATCH_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_REVMATCH_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_REVMATCH_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170040C);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700416);
      b.name = "HONDA_CUSTOMIZE_IDS_PTSOUND_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_PTSOUND_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_PTSOUND_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_PTSOUND_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170040D);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700417);
      b.name = "HONDA_CUSTOMIZE_IDS_ACC_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ACC_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_ACC_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_ACC_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170040F);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700418);
      b.name = "HONDA_CUSTOMIZE_IDS_SETTING_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_SETTING_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_SETTING_STATUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_SETTING_STATUS[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700419);
      b.name = "HONDA_CUSTOMIZE_IDS_ENABLE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255, 255, 255, 255, 255, 255, 255,
                             255, 255, 255, 255, 255, 255};
      b.expectedByteValueCount = 13U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170041B);
      b.name = "HONDA_CUSTOMIZE_IDS_RESET_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_RESET_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_RESET_STATUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_RESET_STATUS[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170041E);
      b.name = "HONDA_CUSTOMIZE_IDS_ALL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 10U;
      b.expectedByteValueCount = 9U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.writeChecks = kWc_HONDA_CUSTOMIZE_IDS_ALL_SET;
      b.writeCheckCount = 10U;
      b.writeSizeLog = "Argument Error Wrong Data Size";
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700420);
      b.name = "HONDA_CUSTOMIZE_IDS_LIGHTING";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_LIGHTING;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_LIGHTING) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_LIGHTING[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700421);
      b.name = "HONDA_CUSTOMIZE_IDS_LIGHTING_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_LIGHTING_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_LIGHTING_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_LIGHTING_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 5;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700420);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700422);
      b.name = "HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP) /
                         sizeof(kLog_HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP[0]);
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700423);
      b.name = "HONDA_IDS_REQ_MID";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_REQ_MID;
      b.logOutputCount =
          sizeof(kLog_HONDA_IDS_REQ_MID) / sizeof(kLog_HONDA_IDS_REQ_MID[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700424);
      b.name = "HONDA_CUSTOMIZE_IDS_AROMA";
      b.transport = Transport::CAN_SIGNAL;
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
      b.propId = static_cast<int32_t>(0x21700425);
      b.name = "HONDA_CUSTOMIZE_IDS_AROMA_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700424);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700427);
      b.name = "HONDA_IDS_HPA_MEMMODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_HPA_MEMMODE;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700400);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700428);
      b.name = "HONDA_IDS_HPA_SETTING_ANSBACK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_HPA_SETTING_ANSBACK;
      b.logOutputCount = 1U;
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
      b.propId = static_cast<int32_t>(0x21700429);
      b.name = "HONDA_IDS_DRVREQ_IDS_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_DRVREQ_IDS_MODE;
      b.logOutputCount = 1U;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::TIMED_RETURN;
      b.requestTimeoutMs = 300;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170042A);
      b.name = "HONDA_IDS_PERSONAL_IDSMODE_SET_ACT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_PERSONAL_IDSMODE_SET_ACT;
      b.logOutputCount = 1U;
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
      b.propId = static_cast<int32_t>(0x2170042B);
      b.name = "HONDA_IDS_CHANGE_DISABLE_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_CHANGE_DISABLE_REQ;
      b.logOutputCount = 1U;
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
      b.propId = static_cast<int32_t>(0x2170042C);
      b.name = "HONDA_IDS_METER_BEEP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_METER_BEEP;
      b.logOutputCount = 1U;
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
      b.propId = static_cast<int32_t>(0x2170042E);
      b.name = "HONDA_CUSTOMIZE_IDS_AWD_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_AWD_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170042F);
      b.responseElement = 0;
      b.requestTimeoutMs = 1000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170042F);
      b.name = "HONDA_CUSTOMIZE_IDS_AWD";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_IDS_AWD;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700441);
      b.name = "HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.confirmCount = 5;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700442);
      b.name = "HONDA_IDS_HPA_ALL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDS_HPA_ALL_SET;
      b.logOutputCount = sizeof(kLog_HONDA_IDS_HPA_ALL_SET) /
                         sizeof(kLog_HONDA_IDS_HPA_ALL_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 18U;
      b.expectedByteValueCount = 17U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.writeChecks = kWc_HONDA_IDS_HPA_ALL_SET;
      b.writeCheckCount = 18U;
      b.writeSizeLog = "Argument Error Wrong Data Size";
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700443);
      b.name = "HONDA_CUSTOMIZE_SPORTALPHA_MODE_EQUIP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SPORTALPHA_MODE_EQUIP;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.confirmCount = 5;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700500);
      b.name = "HONDA_SAFETY_CONFIG_TX_BSI";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 2;
      b.initialByteValues = {2};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700501);
      b.name = "HONDA_SAFETY_CONFIG_RX_BSI";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 255};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700502);
      b.name = "HONDA_SAFETY_CONFIG_TX_CMBS";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 2;
      b.initialByteValues = {2};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700503);
      b.name = "HONDA_SAFETY_CONFIG_RX_CMBS";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 255};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700504);
      b.name = "HONDA_SAFETY_CONFIG_TX_RDM";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 2;
      b.initialByteValues = {2};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700505);
      b.name = "HONDA_SAFETY_CONFIG_RX_RDM";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 255};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700506);
      b.name = "HONDA_SAFETY_CONFIG_TX_PKSWB";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 2;
      b.initialByteValues = {2};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700507);
      b.name = "HONDA_SAFETY_CONFIG_RX_PKSWB";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 255};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700508);
      b.name = "HONDA_SAFETY_CONFIG_TX_PKS";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {1, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700509);
      b.name = "HONDA_SAFETY_CONFIG_RX_PKS";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 255};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170050A);
      b.name = "HONDA_SAFETY_CONFIG_TX_VSA";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {1, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170050B);
      b.name = "HONDA_SAFETY_CONFIG_RX_VSA";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 255, 255};
      b.expectedByteValueCount = 3U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700600);
      b.name = "HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700601);
      b.name = "HONDA_CUSTOMIZE_SR_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SR_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700602);
      b.name = "HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700603);
      b.name = "HONDA_CUSTOMIZE_SMS_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SMS_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700604);
      b.name = "HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700605);
      b.name = "HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700606);
      b.name = "HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700607);
      b.name = "HONDA_CUSTOMIZE_HUD_TBT_EXST";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HUD_TBT_EXST;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700608);
      b.name = "HONDA_CUSTOMIZE_HUD_ADAS_EXST";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HUD_ADAS_EXST;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700609);
      b.name = "HONDA_CUSTOMIZE_HUD_SPDTSR_EXST";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HUD_SPDTSR_EXST;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170060A);
      b.name = "HONDA_CUSTOMIZE_HUD_SPEED_EXST";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HUD_SPEED_EXST;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170060B);
      b.name = "HONDA_CUSTOMIZE_HUD_DETAIL_EXST";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HUD_DETAIL_EXST;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170060C);
      b.name = "HONDA_CUSTOMIZE_VOL_DISPLAY_DID";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_VOL_DISPLAY_DID;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170060D);
      b.name = "HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 2;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170060E);
      b.name = "HONDA_CUSTOMIZE_DID_SPEED_ENABLE";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DID_SPEED_ENABLE;
      b.logOutputCount = 1U;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705500);
      b.name = "HONDA_CUSTOMIZE_HUD_HUW";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705501);
      b.name = "HONDA_CUSTOMIZE_HUD_HUW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705502);
      b.name = "HONDA_CUSTOMIZE_HUD_ALL_SETING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705503);
      b.name = "HONDA_CUSTOMIZE_HUD_ALL_SETING_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21709001);
      b.name = "HONDA_IND_FAIL2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IND_FAIL2;
      b.logOutputCount =
          sizeof(kLog_HONDA_IND_FAIL2) / sizeof(kLog_HONDA_IND_FAIL2[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21709002);
      b.name = "HONDA_IDLING_STOP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_IDLING_STOP;
      b.logOutputCount =
          sizeof(kLog_HONDA_IDLING_STOP) / sizeof(kLog_HONDA_IDLING_STOP[0]);
      b.initialValue = 15;
      b.initialByteValues = {15};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21709004);
      b.name = "HONDA_ENGINE_COOLANT_TEMPERATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ENGINE_COOLANT_TEMPERATURE;
      b.logOutputCount = sizeof(kLog_HONDA_ENGINE_COOLANT_TEMPERATURE) /
                         sizeof(kLog_HONDA_ENGINE_COOLANT_TEMPERATURE[0]);
      b.initialValue = 254;
      b.initialByteValues = {254};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21709005);
      b.name = "HONDA_EV_REMAINING_BATTERY_CAPACITY";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_EV_REMAINING_BATTERY_CAPACITY;
      b.logOutputCount = sizeof(kLog_HONDA_EV_REMAINING_BATTERY_CAPACITY) /
                         sizeof(kLog_HONDA_EV_REMAINING_BATTERY_CAPACITY[0]);
      b.initialValue = 254;
      b.initialByteValues = {254};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::UNKNOWN;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21709013);
      b.name = "HONDA_SEATBELT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SEATBELT;
      b.logOutputCount =
          sizeof(kLog_HONDA_SEATBELT) / sizeof(kLog_HONDA_SEATBELT[0]);
      b.initialValue = 15;
      b.initialByteValues = {15};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B066);
      b.name = "HONDA_CUSTOMIZE_HPA_MET_MID1";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 9U; // payload length per KHE
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B140);
      b.name = "HONDA_CUSTOMIZE_SET_HUD_CONTENTS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B142);
      b.name = "HONDA_CUSTOMIZE_SET_HUD_SETTING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0};
      b.expectedByteValueCount = 3U; // payload length per KHE
      b.powerBehavior = PowerBehavior::AVAILABLE_IMMEDIATELY;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B149);
      b.name = "HONDA_CUSTOMIZE_PS_MET_MID";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 255;
      b.initialByteValues = {255, 255, 255, 255, 255, 255, 255};
      b.expectedByteValueCount = 7U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B14A);
      b.name = "HONDA_CUSTOMIZE_MET_PS_MID";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 255;
      b.initialByteValues = {255, 255, 255, 255, 255, 255, 255, 255};
      b.expectedByteValueCount = 8U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B14B);
      b.name = "HONDA_CUSTOMIZE_SET_DID_SETTING";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B14C);
      b.name = "HONDA_CUSTOMIZE_GET_DID_SETTING";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2640A21A);
      b.name = "HONDA_DOOR_POS";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_DOOR_POS;
      b.valueTableCount =
          sizeof(kVt_HONDA_DOOR_POS) / sizeof(kVt_HONDA_DOOR_POS[0]);
      b.logOutputs = kLog_HONDA_DOOR_POS;
      b.logOutputCount =
          sizeof(kLog_HONDA_DOOR_POS) / sizeof(kLog_HONDA_DOOR_POS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      b.commLossMs = 2000;
      b.areaRoutes = kAr_HONDA_DOOR_POS;
      b.areaRouteCount =
          sizeof(kAr_HONDA_DOOR_POS) / sizeof(kAr_HONDA_DOOR_POS[0]);
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaMeterModule::HondaMeterModule(
    ::honda::oem::VehiclePropertyStore *propStore,
    ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaMeterModule::~HondaMeterModule() = default;

bool HondaMeterModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaMeterModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigMeter, kHondaConfigMeterCount);
  seedBindings(kBindings, kBindingCount);
  restorePersisted();
}

VehiclePropValuePtr HondaMeterModule::get(const VehiclePropValue &request,
                                          StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaMeterModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaMeterModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  const bool taken = handleInbound(value);
  // NIGHT_MODE (VehicleLinkage_AOSP r1.05): Night when the illumination
  // status is 1 and the cancel 0, Day otherwise, published when that
  // changes. While either is not received or interrupted (-1) NIGHT_MODE
  // keeps its last value.
  if (value.prop == kIllStatusSignal || value.prop == kIllCancelSignal) {
    std::vector<int32_t> ill;
    std::vector<int32_t> night;
    if (readStoredInt32(kIllStatusCancel, 0, &ill) && ill.size() > 2U && ill[0] >= 0 &&
        ill[2] >= 0) {
      const int32_t judged = (ill[0] == 1 && ill[2] == 0) ? 1 : 0;
      if (!readStoredInt32(kNightMode, 0, &night) || night.empty() || night[0] != judged) {
        VehiclePropValue update{};
        update.prop = kNightMode;
        update.value.int32Values = {judged};
        (void)handleInbound(update);
      }
    }
  }
  return taken;
}

} // namespace modules
} // namespace oem
} // namespace honda
