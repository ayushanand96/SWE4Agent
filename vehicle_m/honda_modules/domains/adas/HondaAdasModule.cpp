/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaAdasModule — adas domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source: HAPPIDesignSpecification(VehicleProperty-HPA_ADAS)_r2.04_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
 *
 * In this tree: only the properties of integration/reports/
 * sheet-audit-20261121.md, sheet-audit-20261121b.md and
 * milestone13-20261125.md that no other module serves; the rest of
 * the generated module is left out.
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
#define LOG_TAG "HondaAdasModule"

#include "HondaAdasModule.h"
#include "DefaultConfigHondaAdas.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {
// HONDA_CUSTOM_ADAS_E_BSI_ONOFF — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOM_ADAS_E_BSI_RANGE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOM_ADAS_E_BSI_2R — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_ACC_LKAS_STRG_SW_STATUS — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ACC_LKAS_STRG_SW_STATUS[] = {
    {"METER_296_COM_ERR = %d", 0, false},
    {"LKAS_SWITCH_PRESS = %d", 1, false},
    {"CRUISE_SWITCH_PRESS = %d", 2, false},
};
// HONDA_LKAS_RDM_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LKAS_RDM_STATUS[] = {
    {"LKAS_33D_COM_ERR = %d", 0, false}, {"LKAS_RDM_EQUIPPED = %d", 1, false},
    {"CAMERA_TMP_HIGH = %d", 2, false},  {"LKAS_STANDBY_STATUS = %d", 3, false},
    {"LKAS_SYSTEM_FAIL = %d", 4, false}, {"LKAS_ON_OFF_STATUS = %d", 5, false},
    {"LKAS_ALARM = %d", 6, false},       {"RDM_ONOFF_SETTINGS = %d", 7, false},
};
// HONDA_BSI_STATUS — HAPPI "Expected Log Output" (7 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_BSI_STATUS[] = {
    {"BSI_STATUS_COM_ERR = %d", 0, false},
    {"BSI_EQUIPPED = %d", 1, false},
    {"BSI_FAIL_LAMP_ON = %d", 2, false},
    {"BSI_UNAVAILABLE_R = %d", 3, false},
    {"BSI_UNAVAILABLE_L = %d", 4, false},
    {"BSI_ONOFF_SETTINGS = %d", 5, false},
    {"BSI_SYSTEM_FAIL = %d", 6, false},
};
// HONDA_LSAEB_STATUS — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LSAEB_STATUS[] = {
    {"PARKSR_1E1_COM_ERR = %d", 0, false},  {"LSAEB_EQUIPPED = %d", 1, false},
    {"LSAEB_FAIL_STATUS = %d", 2, false},   {"LSAEB_TEMP_FAIL = %d", 3, false},
    {"LSAEB_ON_OFF_STATUS = %d", 4, false},
};
// HONDA_PKS_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_PKS_STATUS[] = {
    {"PKS_COM_ERR = %d", 0, false},    {"PKS_EQUIPPED = %d", 1, false},
    {"PKS_DIST_F_R = %d", 2, false},   {"PKS_DIST_F_L = %d", 3, false},
    {"PKS_DIST_F_C_R = %d", 4, false}, {"PKS_DIST_F_C_L = %d", 5, false},
    {"PKS_DIST_R_R = %d", 6, false},   {"PKS_DIST_R_L = %d", 7, false},
};
// HONDA_ACC_CMBS_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ACC_CMBS_STATUS[] = {
    {"ACC_30C_COM_ERR = %d", 0, false},
    {"ACC_310_COM_ERR = %d", 1, false},
    {"METER_309_COM_ERR = %d", 2, false},
    {"METER_326_COM_ERR = %d", 3, false},
    {"ACC_CMBS_EQUIPPED = %d", 4, false},
    {"ACC_SET_SPEED = %d", 5, false},
    {"ACC_ACTIVATION_STATUS = %d", 6, false},
    {"RADER_DIRTY = %d", 7, false},
};
// HONDA_TPMS_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TPMS_STATUS[] = {
    {"IND_FAIL1_COM_ERR = %d", 0, false},
    {"TPMS_IND_ON = %d", 1, false},
};
// HONDA_LCCM_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LCCM_STATUS[] = {
    {"LCCM_STATUS_COM_ERR = %d", 0, false},
    {"RADER_DIRT_COM_ERR = %d", 1, false},
    {"LCCM_EQUIPPED = %d", 2, false},
    {"LCCM_TMP_FAIL = %d", 3, false},
    {"LCCM_ONOFF_SETTINGS = %d", 4, false},
    {"LCCM_SYSTEM_FAIL = %d", 5, false},
    {"LCCM_CUST_RESULT = %d", 6, false},
    {"FL_RADER_DIRT_ = %d", 7, false},
};
// HONDA_ALCA_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ALCA_STATUS[] = {
    {"ADAS_2E8_COM_ERR = %d", 0, false},  {"METER_326_COM_ERR = %d", 1, false},
    {"METER_372_COM_ERR = %d", 2, false}, {"ALCA_EQUIPPED = %d", 3, false},
    {"ALCA_IND_STATUS = %d", 4, false},   {"ALCA_CTRL_STATUS = %d", 5, false},
    {"ALCA_SYSTEM_FAIL = %d", 6, false},  {"ALCA_CUST_ONOFF = %d", 7, false},
};
// HONDA_FCTW_STATUS — HAPPI "Expected Log Output" (8 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_FCTW_STATUS[] = {
    {"FCTW_STATUS_COM_ERR = %d", 0, false},
    {"FCTW_EQUIPPED = %d", 1, false},
    {"FCTW_WARNING_ONOFF_SETTINGS = %d", 2, false},
    {"FCTW_SYSTEM_FAIL = %d", 3, false},
    {"LCCM_FAIL_LAMP_ON = %d", 4, false},
    {"FCTW_MVC_CUST_RESULT = %d", 5, false},
    {"FCTW_HUD_EQUIPPED = %d", 6, false},
    {"FCTW_MVC_EQUIPPED = %d", 7, false},
};
// HONDA_CUSTOMIZE_SIF — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_SIF_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_DISP_ONOFF — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_DISP_ONOFF_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_WARN_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_WARN_STATUS_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_WARN_KPH — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_WARN_KPH_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_WARN_MPH — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_TSR_WARN_MPH_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALC_CUST — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALC_CUST_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_BSI_SCM_CUST — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_BSI_SCM_CUST_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_FCTW_ATT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_FCTW_ATT_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ACC_CSA — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ACC_CSA_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCA_ALC_CUST — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_EW_CUST_RESULT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_EW_CUST_RESULT_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_AHD_CUST_ONOFF — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCR_ABV_CUST_RESULT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_ALCR_ABV_CUST_RESULT_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_AILD_ALARM_CUST — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CUSTOMIZE_AILD_ALARM_CUST_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_ADAS_MAP_AVAILABLE_READ / _VERSION_READ — HAPPI "Expected Log
// Output": the property value, which is the wire value.
constexpr LogOutput kLog_HONDA_ADAS_MAP_AVAILABLE_READ[] = {
    {"HONDA_ADAS_MAP_AVAILABLE_READ: %d", 0, false},
};
constexpr LogOutput kLog_HONDA_ADAS_MAP_VERSION_READ[] = {
    {"HONDA_ADAS_MAP_VERSION_READ: %d", 0, false},
};

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2120C002), // HONDA_ADAS_MAP_AVAILABLE_READ
    static_cast<int32_t>(0x2140C001), // HONDA_ADAS_MAP_VERSION_READ
    static_cast<int32_t>(0x2141B000), // HONDA_ACC_LKAS_STRG_SW_STATUS
    static_cast<int32_t>(0x2141B001), // HONDA_LKAS_RDM_STATUS
    static_cast<int32_t>(0x2141B002), // HONDA_BSI_STATUS
    static_cast<int32_t>(0x2141B003), // HONDA_LSAEB_STATUS
    static_cast<int32_t>(0x2141B004), // HONDA_PKS_STATUS
    static_cast<int32_t>(0x2141B005), // HONDA_ACC_CMBS_STATUS
    static_cast<int32_t>(0x2141B006), // HONDA_TPMS_STATUS
    static_cast<int32_t>(0x2141B007), // HONDA_LCCM_STATUS
    static_cast<int32_t>(0x2141B008), // HONDA_ALCA_STATUS
    static_cast<int32_t>(0x2141B009), // HONDA_FCTW_STATUS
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
      b.propId = static_cast<int32_t>(0x2120C002);
      b.name = "HONDA_ADAS_MAP_AVAILABLE_READ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ADAS_MAP_AVAILABLE_READ;
      b.logOutputCount = sizeof(kLog_HONDA_ADAS_MAP_AVAILABLE_READ) /
                         sizeof(kLog_HONDA_ADAS_MAP_AVAILABLE_READ[0]);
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
      b.propId = static_cast<int32_t>(0x2140C001);
      b.name = "HONDA_ADAS_MAP_VERSION_READ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ADAS_MAP_VERSION_READ;
      b.logOutputCount = sizeof(kLog_HONDA_ADAS_MAP_VERSION_READ) /
                         sizeof(kLog_HONDA_ADAS_MAP_VERSION_READ[0]);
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
      b.propId = static_cast<int32_t>(0x2141B000);
      b.name = "HONDA_ACC_LKAS_STRG_SW_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ACC_LKAS_STRG_SW_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_ACC_LKAS_STRG_SW_STATUS) /
                         sizeof(kLog_HONDA_ACC_LKAS_STRG_SW_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B001);
      b.name = "HONDA_LKAS_RDM_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LKAS_RDM_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LKAS_RDM_STATUS) /
                         sizeof(kLog_HONDA_LKAS_RDM_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B002);
      b.name = "HONDA_BSI_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_BSI_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_BSI_STATUS) / sizeof(kLog_HONDA_BSI_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B003);
      b.name = "HONDA_LSAEB_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LSAEB_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_LSAEB_STATUS) / sizeof(kLog_HONDA_LSAEB_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B004);
      b.name = "HONDA_PKS_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_PKS_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_PKS_STATUS) / sizeof(kLog_HONDA_PKS_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B005);
      b.name = "HONDA_ACC_CMBS_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_ACC_CMBS_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_ACC_CMBS_STATUS) /
                         sizeof(kLog_HONDA_ACC_CMBS_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B006);
      b.name = "HONDA_TPMS_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TPMS_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_TPMS_STATUS) / sizeof(kLog_HONDA_TPMS_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::UNKNOWN;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B007);
      b.name = "HONDA_LCCM_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LCCM_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_LCCM_STATUS) / sizeof(kLog_HONDA_LCCM_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B008);
      b.name = "HONDA_ALCA_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ALCA_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_ALCA_STATUS) / sizeof(kLog_HONDA_ALCA_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B009);
      b.name = "HONDA_FCTW_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_FCTW_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_FCTW_STATUS) / sizeof(kLog_HONDA_FCTW_STATUS[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0, 0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaAdasModule::HondaAdasModule(::honda::oem::VehiclePropertyStore *propStore,
                                 ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaAdasModule::~HondaAdasModule() = default;

bool HondaAdasModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaAdasModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigAdas, kHondaConfigAdasCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaAdasModule::get(const VehiclePropValue &request,
                                         StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaAdasModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaAdasModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda

