/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaOtherecuModule — otherecu domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source: HAPPIDesignSpecification(Dealer_Diag)_r3.00_JA_EN.xlsx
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
#define LOG_TAG "HondaOtherecuModule"

#include "HondaOtherecuModule.h"
#include "DefaultConfigHondaOtherecu.h"

#include <algorithm>
#include <cstdio>
#include <string>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kLossMs = 2000;  // HAPPI Common CANMsgInterruptionDef

// HONDA_CGW_NMFRAME (SystemUpdate r2.02, 26PF): TRUE while either input of
// CORE_NMFRAME (CORE_140038EF) reads 1 — byte 4 bit 0, FOTA-related ECU
// start request, and byte 2 bit 1, information-domain start request.
constexpr int32_t kNmFrame = 0x21203090;
constexpr int32_t kNmInputs[] = {0x2140F395, 0x2140F396};

// HONDA_INFO_VIN (VIN r1.08, 23PF B-CAN <=> 26PF CAN table): ENG_40C and
// ENG_10E1AA34 carry the same multiplexed VIN. Each frame's nine fields
// arrive under consecutive input ids from its base: the counter,
// DATA_BYTE1..6, UN_REGISTERING and EEPROM_FAIL. Counters 1, 2 and 3
// carry VIN characters 1-6, 7-12 and 13-17.
constexpr int32_t kInfoVin = 0x21102200;
constexpr int32_t kVinSources[] = {0x2140F3A0, 0x2140F3B0};
constexpr int32_t kVinFields = 9;
constexpr uint16_t kVinFrameComplete = (1U << kVinFields) - 1U;
constexpr int32_t kVinLength = 17;

// The DAQ writes: each property's BYTES is the whole payload of one NAVI
// frame, of the frame's length.
struct DaqFrame {
  int32_t propId;
  int32_t frameId;
};
constexpr DaqFrame kDaqFrames[] = {
    {0x21703000, 0x11FA1255},  // NAVIINFO1
    {0x21703001, 0x11FA1355},  // NAVIINFO2
    {0x21703002, 0x11FA1455},  // NAVIFCDPOS
    {0x21703003, 0x11FA1555},  // NAVIFCDPOS2
    {0x21703004, 0x11FA1655},  // NAVI_FCD_GPSTIME
    {0x21703005, 0x11FA1755},  // NAVIGPSPOS
    {0x21703006, 0x11FA1855},  // NAVIGPSPOS2
    {0x21703007, 0x11FA1955},  // NAVI_GPSTIME
};

const DaqFrame *daqFrameOf(int32_t propId) {
  for (const DaqFrame &f : kDaqFrames) {
    if (f.propId == propId) {
      return &f;
    }
  }
  return nullptr;
}

int nmInputIndex(int32_t signalId) {
  for (std::size_t i = 0; i < sizeof(kNmInputs) / sizeof(kNmInputs[0]); ++i) {
    if (kNmInputs[i] == signalId) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

// The VIN source and field a signal id is, false for any other id.
bool vinField(int32_t signalId, int *source, int *field) {
  for (std::size_t i = 0; i < sizeof(kVinSources) / sizeof(kVinSources[0]); ++i) {
    const int32_t offset = signalId - kVinSources[i];
    if (offset >= 0 && offset < kVinFields) {
      *source = static_cast<int>(i);
      *field = offset;
      return true;
    }
  }
  return false;
}
// HONDA_TRIP_METER_EV_RANGE value table (2 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_TRIP_METER_EV_RANGE[] = {
    {2046, 2046}, // no display
    {2047, 2047}, // Non-indication
};
// HONDA_DIAG_USBBOX_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_USBBOX_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_RADIO_MAIN_ANT_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_RADIO_MAIN_ANT_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_RADIO_DAB_ANT_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_RADIO_DAB_ANT_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_RN_ANC_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_RN_ANC_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_RWC_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_RWC_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_LWC_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_LWC_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_MVC_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_MVC_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_EXTAMP_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_EXTAMP_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_MIC_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_MIC_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_ETC_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_ETC_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_GPS_ANT_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_GPS_ANT_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_CENTER_DISPLAY_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_CENTER_DISPLAY_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_XM_ANT_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_XM_ANT_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_CANFD_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_CANFD_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_PID_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_PID_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_AD_CAMERA_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_AD_CAMERA_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_IC_CAMERA_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_IC_CAMERA_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_DIAG_DVR_STATUS value table (1 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_DIAG_DVR_STATUS[] = {
    {0, 0}, // Undetermined
};
// HONDA_EAT_TRANS_SPEED value table (4 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_EAT_TRANS_SPEED[] = {
    {0, 0},         // 0km/h
    {1000, 1000},   // 10km/h
    {10000, 10000}, // 100km/h
    {65535, 65535}, // 655.35km/h
};
// HONDA_SEND_CANNM_OTA value table (3 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_SEND_CANNM_OTA[] = {
    {0, 0}, // No OTA related ECU activation request/No activation continua
    {1, 1}, // No OTA related ECU activation request/Activation continuatio
    {2, 2}, // OTA related ECU activation request/activation continuation r
};
// HONDA_OUTSIDE_TEMPERATURE_10BIT value table (2 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_OUTSIDE_TEMPERATURE_10BIT[] = {
    {41, 41},   // Outside air temperature (AD value)
    {998, 998}, // Outside air temperature (AD value)
};
// HONDA_CAMERA_CTM_SW_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CAMERA_CTM_SW_STATUS[] = {
    {"C_CTM_SW_STATUS = %u", 0, true},
};
// HONDA_CAMERA_FCTW_SW_PUSH — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CAMERA_FCTW_SW_PUSH[] = {
    {"C_FCTW_SW_PUSH = %u", 0, true},
};
// HONDA_DIAG_HARD_WIRE_BACKLT_SIGNAL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CGW_NMFRAME — HAPPI "Expected Log Output" (1 row), the property
// value, logged on change only.
constexpr LogOutput kLog_HONDA_CGW_NMFRAME[] = {
    {"CGW_NMFRAME= %d", 0, false},
};
// HONDA_PWRINH_OTA_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_PWRINH_OTA_REQ[] = {
    {"PWRINH_OTA_REQ = %d", 0, false},
};
// HONDA_SHFT_IN_PARKING — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SHFT_IN_PARKING[] = {
    {"TM_SHFT_IN_PARKING = %d", 0, false},
};
// HONDA_ENG_PCDNESS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_PCDNESS[] = {
    {"ENG_PCDNESS = %d", 0, false},
};
// HONDA_PWRINH_OTA_SSS_OPERATE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_PWRINH_OTA_SSS_OPERATE[] = {
    {"C_PWRINH_OTA_SSS_OPERATE = %d", 0, false},
};
// HONDA_LET_CONNECT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LET_CONNECT[] = {
    {"LET_CONNECT = %d", 0, false},
};
// HONDA_OTA_12VBAT_CHG_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_OTA_12VBAT_CHG_REQ[] = {
    {"OTA_12VBAT_CHG_REQ = %d", 0, false},
};
// HONDA_METER_OTA_MID_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_OTA_MID_STATUS[] = {
    {"METER_OTA_MID_STATUS = %d", 0, false},
};
// HONDA_TSU_DTC_CLEAR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TSU_DTC_CLEAR[] = {
    {"HONDA_TSU_DTC_CLEAR = %d", 0, false},
};
// HONDA_ICB_HIGH_TEMPERATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_TRIP_METER_EV_RANGE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRIP_METER_EV_RANGE[] = {
    {"HONDA_TRIP_METER_EV_RANGE = %u", 0, true},
};
// HONDA_SSSW_GUIDE_MANUAL_PWROFF — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_ENTRY_RP_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_CENTER_C_RESSTA — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DOG_STARTUP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_REGISTERD_KEY_INFO — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_KEYID_SEARCH_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_USER_LINK_RES — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_USER_UNLINK_RES — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_MANAGEMENT_DISP_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_INFO_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_LOGIN_USERID — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_EAT_TRANS_SPEED — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_EAT_TRANS_SPEED[] = {
    {"EAT_TRANS_SPEED = %d", 0, false},
};
// HONDA_OUTSIDE_TEMPERATURE_10BIT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_ILLUMI_AID_STEP — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_ILLUMI_AID_STEP writes (HONDA_ILLUMI_AID_STEP r3.02; [2] T.B.D.).
constexpr HondaWriteCheck kWc_HONDA_ILLUMI_AID_STEP[] = {
    {0, 22, "Illumination Overall Out Of Range"},
    {0, 11, "Illumination Meter Out Of Range"},
    {1, 11, "Illumination Cms Out Of Range"},
};
// HONDA_TRIP_RANGE_VALUE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TRIP_RANGE_VALUE[] = {
    {"C_TRICOM_RANGE = %u", 0, true},
    {"C_TRICOM_RANGE_UNIT = %u", 1, true},
};
// HONDA_METER_RANGE_TOTAL — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_RANGE_TOTAL[] = {
    {"METER_RANGE_TOTAL = %u", 0, true},
    {"METER_RANGE_TOTAL_UNIT = %u", 1, true},
};
// HONDA_WLC_CHARGE_INFO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_WLC_CHARGE_INFO[] = {
    {"WLCHG_C_WLCID = %u", 0, true},
    {"WLCHG_C_CHARGE_STATUS = %u", 1, true},
    {"WLCHG_C_WLC_DISP_LIGHT = %u", 2, true},
};
// HONDA_WLC_CHARGE_INFO_SECOND — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_WLC_CHARGE_INFO_SECOND[] = {
    {"WLCHG2_C_WLCID = %u", 0, true},
    {"WLCHG2_C_CHARGE_STATUS = %u", 1, true},
    {"WLCHG2_C_WLC_DISP_NOTIFICATION = %u", 2, true},
};
// HONDA_VK_INFO — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_VK_DISP — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_SEARCH_RES — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_MANAGEMENT_RES — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_MANAGEMENT_REQ — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DK_USER_UNLINK_REQ — HAPPI "Expected Log Output" (3 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_BSI_CTM_STATUS — HAPPI "Expected Log Output" (7 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_GET_BATTERY_INFO — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_BATTERY_INFO[] = {
    {"BATT_BAT_POWER = %d", 0, false},
    {"BATT_BATTERY_ENERGY_CAPACITY_RE = %d", 1, false},
};
// HONDA_GET_ENGINE_ACTUAL_RPM — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_ENGINE_ACTUAL_RPM[] = {
    {"ENG_ENG_SPEED = %d", 0, false},
};
// HONDA_GET_ENGINE_RPM_TORQUE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_ENGINE_RPM_TORQUE[] = {
    {"ENG_ESTIMATION_TRQ_CRK_ENG_SUB = %d", 0, false},
};
// HONDA_GET_ENGINE_TARGET_TORQUE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_ENGINE_TARGET_TORQUE[] = {
    {"ICM_ENG_TRQCMD_MG_SUB = %d", 0, false},
};
// HONDA_GET_MOTOR_POWER_INFO — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_GET_MOTOR_TORQUE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_GET_SMATIC_INFO — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_SMATIC_INFO[] = {
    {"ICM_GEAR_POSITION_IND_SMATIC = %d", 0, false},
    {"ICM_SMATIC_MODE_STATUS = %d", 1, false},
    {"ICM_PDL_STATUS_SMATIC = %d", 2, false},
    {"ICM_SMATIC_ENG_SPEED = %d", 3, false},
};
// HONDA_GET_SINGLE_PEDAL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_GET_SINGLE_PEDAL[] = {
    {"ENG_DECPDL_SET_IND_REQ = %d", 0, false},
};
// HONDA_GET_MOTOR_POWER_INFO_WRITE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_GET_MOTOR_TORQUE_WRITE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_GET_REAR_MOTOR_POWER_INFO — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_DIGITAL_MARKING — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_DIGITAL_MARKING[] = {
    {"DIGITAL_MARKING = %d", 0, false},
};
// HONDA_CAMERA_BSI_CTM_STATUS — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CAMERA_BSI_CTM_STATUS[] = {
    {"C_BSI_CTM_ALERT_RIGHT = %u", 0, true},
    {"C_BSI_CTM_ALERT_LEFT = %u", 1, true},
    {"C_BSI_CTM_SYSTEM_UNAVAILABLE = %u", 2, true},
    {"C_BSI_CTM_SYSTEM_FAIL = %u", 3, true},
    {"C_BSI_CTM_SYSTEM_STATUS = %u", 4, true},
    {"C_BSI_AUTOJUDGE = %u", 6, true},
};
// HONDA_CAMERA_FCTW_MONI — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CAMERA_FCTW_MONI[] = {
    {"C_FCTW_MONI_AUTOJUDGE = %u", 0, true},
    {"C_FCTW_MONI_STATUS = %u", 1, true},
};
// HONDA_VK_TIME — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_VK_RETURN_RES — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_VK_RETURN_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
// HONDA_ENG_BATT_IGOFF_OTA_ENABLE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ENG_BATT_IGOFF_OTA_ENABLE[] = {
    {"ENG_BATT_IGOFF_OTA_ENABLE = %d", 0, false},
};
// HONDA_DSAC_STATE_GET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_DSAC_STATE_GET[] = {
    {"HONDA_DSAC_STATE_GET = %d", 0, false},
};

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21100A1A), // HONDA_CRUISING_DISTANCE_DISPLAY
    static_cast<int32_t>(0x21100A1B), // HONDA_CRSNGDIST_UNIT_DISPLAY
    static_cast<int32_t>(0x21102200), // HONDA_INFO_VIN
    static_cast<int32_t>(0x21200C23), // HONDA_CAMERA_CTM_SW_STATUS
    static_cast<int32_t>(0x21200C25), // HONDA_CAMERA_FCTW_SW_PUSH
    static_cast<int32_t>(0x21203090), // HONDA_CGW_NMFRAME
    static_cast<int32_t>(0x21203091), // HONDA_PWRINH_OTA_REQ
    static_cast<int32_t>(0x21203094), // HONDA_SHFT_IN_PARKING
    static_cast<int32_t>(0x21203095), // HONDA_ENG_PCDNESS
    static_cast<int32_t>(0x21203096), // HONDA_PWRINH_OTA_SSS_OPERATE
    static_cast<int32_t>(0x21203098), // HONDA_LET_CONNECT
    static_cast<int32_t>(0x21203099), // HONDA_OTA_12VBAT_CHG_REQ
    static_cast<int32_t>(0x2120309D), // HONDA_METER_OTA_MID_STATUS
    static_cast<int32_t>(0x2120309E), // HONDA_TSU_DTC_CLEAR
    static_cast<int32_t>(0x21400A07), // HONDA_TRIP_RANGE_ACON
    static_cast<int32_t>(0x21400A08), // HONDA_TRIP_CLIMATEOFF_RANGE
    static_cast<int32_t>(0x21400A09), // HONDA_TRIP_ACON_JUDGE
    static_cast<int32_t>(0x21400A0A), // HONDA_TRIP_METER_EV_RANGE
    static_cast<int32_t>(0x21400D03), // HONDA_WLC_EQUIP
    static_cast<int32_t>(0x21403093), // HONDA_EAT_TRANS_SPEED
    static_cast<int32_t>(0x21403094), // HONDA_SEND_CANNM_OTA
    static_cast<int32_t>(0x21405301), // HONDA_EVS_ONOFF_STATUS
    static_cast<int32_t>(0x21405302), // HONDA_EVS_ONOFF_REQ
    static_cast<int32_t>(0x21405303), // HONDA_EVS_IDS_COLLABO_STATUS
    static_cast<int32_t>(0x21405304), // HONDA_EVS_IDS_COLLABO_REQ
    static_cast<int32_t>(0x21405305), // HONDA_EVS_SOUND_TYPE_STATUS
    static_cast<int32_t>(0x21405307), // HONDA_EVS_VOLUME_STATUS
    static_cast<int32_t>(0x21405308), // HONDA_EVS_VOLUME_REQ
    static_cast<int32_t>(0x21405309), // HONDA_EVS_BALANCE_TYPE_ALL_STATUS
    static_cast<int32_t>(0x2140530A), // HONDA_EVS_BALANCE_TYPE_ALL_REQ
    static_cast<int32_t>(0x2140530B), // HONDA_EVS_BALANCE_TYPE_DR_STATUS
    static_cast<int32_t>(0x2140530C), // HONDA_EVS_BALANCE_TYPE_DR_REQ
    static_cast<int32_t>(0x2140530D), // HONDA_EVS_BALANCE_TYPE_FR_STATUS
    static_cast<int32_t>(0x2140530E), // HONDA_EVS_BALANCE_TYPE_FR_REQ
    static_cast<int32_t>(0x2140530F), // HONDA_EVS_BALANCE_TYPE_RR_STATUS
    static_cast<int32_t>(0x21405310), // HONDA_EVS_BALANCE_TYPE_RR_REQ
    static_cast<int32_t>(0x21405311), // HONDA_EVS_RESET_REQ
    static_cast<int32_t>(0x21405314), // HONDA_EVS_SOUND_TYPE_DISPLAY
    static_cast<int32_t>(0x21405315), // HONDA_EVS_WARN_REQ_METER
    static_cast<int32_t>(0x21405316), // HONDA_EVS_DIAG_START
    static_cast<int32_t>(0x21405317), // HONDA_EVS_DIAG_COMPLETE
    static_cast<int32_t>(0x21405318), // HONDA_EVS_DIAG_RNANC_OFF
    static_cast<int32_t>(0x21405319), // HONDA_EVS_SOUND_TYPE_CHANGE_FLG
    static_cast<int32_t>(0x2140531A), // HONDA_EVS_PS_INH
    static_cast<int32_t>(0x21405E07), // HONDA_CUSTOMIZE_EAS_WELCOME_MODE
    static_cast<int32_t>(0x21405E08), // HONDA_CUSTOMIZE_EAS_WELCOME_MODE_SET
    static_cast<int32_t>(0x21405E09), // HONDA_CUSTOMIZE_EAS_PARK_MODE
    static_cast<int32_t>(0x21405E0A), // HONDA_CUSTOMIZE_EAS_PARK_MODE_SET
    static_cast<int32_t>(0x21406206), // HONDA_TPMS_MESSAGE_DISPLAY
    static_cast<int32_t>(0x21406207), // HONDA_TPMS_FUNC_JUDG
    static_cast<int32_t>(0x21406302), // HONDA_ENTRY_CPD_VEHICLE_EQUIPMENT
    static_cast<int32_t>(0x21406303), // HONDA_ENTRY_CPD_TEMP_DISPLAY_DISABLE
    static_cast<int32_t>(0x21406304), // HONDA_ENTRY_CPD_OFF_CONTINUE
    static_cast<int32_t>(0x21406305), // HONDA_ENTRY_CPD_DISABLE_SETTING
    static_cast<int32_t>(0x21410A00), // HONDA_TRIP_RANGE_VALUE
    static_cast<int32_t>(0x21410A01), // HONDA_TRIP_EV_RANGE_VALUE
    static_cast<int32_t>(0x21410A1C), // HONDA_METER_RANGE_TOTAL
    static_cast<int32_t>(0x21410D01), // HONDA_WLC_CHARGE_INFO
    static_cast<int32_t>(0x21410D02), // HONDA_WLC_CHARGE_INFO_SECOND
    static_cast<int32_t>(0x21413092), // HONDA_OTA_PWRINH
    static_cast<int32_t>(0x21413096), // HONDA_DAQ_INHIBIT
    static_cast<int32_t>(0x21413098), // HONDA_OTA_MID
    static_cast<int32_t>(0x2141309A), // HONDA_CGW_WUREQ_STATE
    static_cast<int32_t>(0x2141309C), // HONDA_ICM_CGW_WUACPT_STATE
    static_cast<int32_t>(0x21415312), // HONDA_EVS_SOUND_TYPE_PRESET_STATUS
    static_cast<int32_t>(0x21415313), // HONDA_EVS_SOUND_TYPE_PRESET_REQ
    static_cast<int32_t>(0x21416205), // HONDA_TPMS_TIREPRESS
    static_cast<int32_t>(0x21416300), // HONDA_ENTRY_CPD_VEHICLE_CONFIG
    static_cast<int32_t>(0x2141A21C), // HONDA_GET_BATTERY_INFO
    static_cast<int32_t>(0x2141A21D), // HONDA_GET_ENGINE_ACTUAL_RPM
    static_cast<int32_t>(0x2141A21E), // HONDA_GET_ENGINE_RPM_TORQUE
    static_cast<int32_t>(0x2141A21F), // HONDA_GET_ENGINE_TARGET_TORQUE
    static_cast<int32_t>(0x2141A222), // HONDA_GET_SMATIC_INFO
    static_cast<int32_t>(0x2141A223), // HONDA_GET_SINGLE_PEDAL
    static_cast<int32_t>(0x21503097), // HONDA_DIGITAL_MARKING
    static_cast<int32_t>(0x21700200), // HONDA_CUSTOMIZE_REQUEST
    static_cast<int32_t>(0x21700201), // HONDA_CUSTOMIZE_CUSTOMCHECK
    static_cast<int32_t>(0x21700202), // HONDA_CUSTOMIZE_CUSTOM_GET_REQUEST
    static_cast<int32_t>(0x21700203), // HONDA_CUSTOMIZE_CUSTOM_SET_REQUEST
    static_cast<int32_t>(0x21700204), // HONDA_CUSTOMIZE_CUSTOM_GET_RESPONSE
    static_cast<int32_t>(0x21700205), // HONDA_CUSTOMIZE_CUSTOM_SET_RESPONSE
    static_cast<int32_t>(0x21700C05), // HONDA_CAMERA_PARKSENS
    static_cast<int32_t>(0x21700C06), // HONDA_CAMERA_BSI_CTM_STATUS
    static_cast<int32_t>(0x21700C24), // HONDA_CAMERA_FCTW_MONI
    static_cast<int32_t>(0x21703000), // HONDA_DAQ_NAVIINFO1
    static_cast<int32_t>(0x21703001), // HONDA_DAQ_NAVIINFO2
    static_cast<int32_t>(0x21703002), // HONDA_DAQ_NAVIFCDPOS
    static_cast<int32_t>(0x21703003), // HONDA_DAQ_NAVIFCDPOS2
    static_cast<int32_t>(0x21703004), // HONDA_DAQ_NAVI_FCD_GPSTIME
    static_cast<int32_t>(0x21703005), // HONDA_DAQ_NAVIGPSPOS
    static_cast<int32_t>(0x21703006), // HONDA_DAQ_NAVIGPSPOS2
    static_cast<int32_t>(0x21703007), // HONDA_DAQ_NAVI_GPSTIME
    static_cast<int32_t>(0x21703092), // HONDA_ENG_BATT_IGOFF_OTA_ENABLE
    static_cast<int32_t>(0x21705300), // HONDA_EVS_IN_CUSTOM_MODE
    static_cast<int32_t>(0x2170531B), // HONDA_EVS_BALANCE_STAT
    static_cast<int32_t>(0x2170531C), // HONDA_EVS_BALANCE_STAT_SET
    static_cast<int32_t>(0x21705D06), // HONDA_CUSTOMIZE_IDS_PDL_MODE
    static_cast<int32_t>(0x21705D07), // HONDA_CUSTOMIZE_IDS_PDL_MODE_SET
    static_cast<int32_t>(0x21705E01), // HONDA_CUSTOMIZE_EAS_AUTOJUDGE
    static_cast<int32_t>(0x21705E02), // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO
    static_cast<int32_t>(
        0x21705E04), // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO_SET
    static_cast<int32_t>(0x21705E05), // HONDA_CUSTOMIZE_LEVEL_CONTROL
    static_cast<int32_t>(0x21705E06), // HONDA_CUSTOMIZE_LEVEL_CONTROL_SET
    static_cast<int32_t>(0x21706301), // HONDA_ENTRY_NAVI_CHILDCHECK_REQ
    static_cast<int32_t>(0x21709300), // HONDA_DSAC_STATE_GET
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
      b.propId = static_cast<int32_t>(0x21100A1A);
      b.name = "HONDA_CRUISING_DISTANCE_DISPLAY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21100A1B);
      b.name = "HONDA_CRSNGDIST_UNIT_DISPLAY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21102200);
      b.name = "HONDA_INFO_VIN";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200C23);
      b.name = "HONDA_CAMERA_CTM_SW_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CAMERA_CTM_SW_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CAMERA_CTM_SW_STATUS) /
                         sizeof(kLog_HONDA_CAMERA_CTM_SW_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21200C25);
      b.name = "HONDA_CAMERA_FCTW_SW_PUSH";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CAMERA_FCTW_SW_PUSH;
      b.logOutputCount = sizeof(kLog_HONDA_CAMERA_FCTW_SW_PUSH) /
                         sizeof(kLog_HONDA_CAMERA_FCTW_SW_PUSH[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203090);
      b.name = "HONDA_CGW_NMFRAME";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CGW_NMFRAME;
      b.logOutputCount =
          sizeof(kLog_HONDA_CGW_NMFRAME) / sizeof(kLog_HONDA_CGW_NMFRAME[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = kLossMs;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203091);
      b.name = "HONDA_PWRINH_OTA_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_PWRINH_OTA_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_PWRINH_OTA_REQ) /
                         sizeof(kLog_HONDA_PWRINH_OTA_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203094);
      b.name = "HONDA_SHFT_IN_PARKING";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SHFT_IN_PARKING;
      b.logOutputCount = sizeof(kLog_HONDA_SHFT_IN_PARKING) /
                         sizeof(kLog_HONDA_SHFT_IN_PARKING[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203095);
      b.name = "HONDA_ENG_PCDNESS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ENG_PCDNESS;
      b.logOutputCount =
          sizeof(kLog_HONDA_ENG_PCDNESS) / sizeof(kLog_HONDA_ENG_PCDNESS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203096);
      b.name = "HONDA_PWRINH_OTA_SSS_OPERATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_PWRINH_OTA_SSS_OPERATE;
      b.logOutputCount = sizeof(kLog_HONDA_PWRINH_OTA_SSS_OPERATE) /
                         sizeof(kLog_HONDA_PWRINH_OTA_SSS_OPERATE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203098);
      b.name = "HONDA_LET_CONNECT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LET_CONNECT;
      b.logOutputCount =
          sizeof(kLog_HONDA_LET_CONNECT) / sizeof(kLog_HONDA_LET_CONNECT[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203099);
      b.name = "HONDA_OTA_12VBAT_CHG_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_OTA_12VBAT_CHG_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_OTA_12VBAT_CHG_REQ) /
                         sizeof(kLog_HONDA_OTA_12VBAT_CHG_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120309D);
      b.name = "HONDA_METER_OTA_MID_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_METER_OTA_MID_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_METER_OTA_MID_STATUS) /
                         sizeof(kLog_HONDA_METER_OTA_MID_STATUS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120309E);
      b.name = "HONDA_TSU_DTC_CLEAR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TSU_DTC_CLEAR;
      b.logOutputCount = sizeof(kLog_HONDA_TSU_DTC_CLEAR) /
                         sizeof(kLog_HONDA_TSU_DTC_CLEAR[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400A07);
      b.name = "HONDA_TRIP_RANGE_ACON";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400A08);
      b.name = "HONDA_TRIP_CLIMATEOFF_RANGE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400A09);
      b.name = "HONDA_TRIP_ACON_JUDGE";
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
      b.propId = static_cast<int32_t>(0x21405301);
      b.name = "HONDA_EVS_ONOFF_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405302);
      b.name = "HONDA_EVS_ONOFF_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405303);
      b.name = "HONDA_EVS_IDS_COLLABO_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405304);
      b.name = "HONDA_EVS_IDS_COLLABO_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405305);
      b.name = "HONDA_EVS_SOUND_TYPE_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405307);
      b.name = "HONDA_EVS_VOLUME_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405308);
      b.name = "HONDA_EVS_VOLUME_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405309);
      b.name = "HONDA_EVS_BALANCE_TYPE_ALL_STATUS";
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
      b.propId = static_cast<int32_t>(0x2140530A);
      b.name = "HONDA_EVS_BALANCE_TYPE_ALL_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140530B);
      b.name = "HONDA_EVS_BALANCE_TYPE_DR_STATUS";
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
      b.propId = static_cast<int32_t>(0x2140530C);
      b.name = "HONDA_EVS_BALANCE_TYPE_DR_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140530D);
      b.name = "HONDA_EVS_BALANCE_TYPE_FR_STATUS";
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
      b.propId = static_cast<int32_t>(0x2140530E);
      b.name = "HONDA_EVS_BALANCE_TYPE_FR_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140530F);
      b.name = "HONDA_EVS_BALANCE_TYPE_RR_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405310);
      b.name = "HONDA_EVS_BALANCE_TYPE_RR_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405311);
      b.name = "HONDA_EVS_RESET_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405314);
      b.name = "HONDA_EVS_SOUND_TYPE_DISPLAY";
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
      b.propId = static_cast<int32_t>(0x21405315);
      b.name = "HONDA_EVS_WARN_REQ_METER";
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
      b.propId = static_cast<int32_t>(0x21405316);
      b.name = "HONDA_EVS_DIAG_START";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405317);
      b.name = "HONDA_EVS_DIAG_COMPLETE";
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
      b.propId = static_cast<int32_t>(0x21405318);
      b.name = "HONDA_EVS_DIAG_RNANC_OFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405319);
      b.name = "HONDA_EVS_SOUND_TYPE_CHANGE_FLG";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140531A);
      b.name = "HONDA_EVS_PS_INH";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400A0A);
      b.name = "HONDA_TRIP_METER_EV_RANGE";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_TRIP_METER_EV_RANGE;
      b.valueTableCount = sizeof(kVt_HONDA_TRIP_METER_EV_RANGE) /
                          sizeof(kVt_HONDA_TRIP_METER_EV_RANGE[0]);
      b.logOutputs = kLog_HONDA_TRIP_METER_EV_RANGE;
      b.logOutputCount = sizeof(kLog_HONDA_TRIP_METER_EV_RANGE) /
                         sizeof(kLog_HONDA_TRIP_METER_EV_RANGE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21400D03);
      b.name = "HONDA_WLC_EQUIP";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21403093);
      b.name = "HONDA_EAT_TRANS_SPEED";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_EAT_TRANS_SPEED;
      b.valueTableCount = sizeof(kVt_HONDA_EAT_TRANS_SPEED) /
                          sizeof(kVt_HONDA_EAT_TRANS_SPEED[0]);
      b.logOutputs = kLog_HONDA_EAT_TRANS_SPEED;
      b.logOutputCount = sizeof(kLog_HONDA_EAT_TRANS_SPEED) /
                         sizeof(kLog_HONDA_EAT_TRANS_SPEED[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21403094);
      b.name = "HONDA_SEND_CANNM_OTA";
      b.transport = Transport::IPC_OTHER;
      b.valueTable = kVt_HONDA_SEND_CANNM_OTA;
      b.valueTableCount = sizeof(kVt_HONDA_SEND_CANNM_OTA) /
                          sizeof(kVt_HONDA_SEND_CANNM_OTA[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::UNKNOWN;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405301);
      b.name = "HONDA_EVS_ONOFF_STATUS";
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
      b.propId = static_cast<int32_t>(0x21406302);
      b.name = "HONDA_ENTRY_CPD_VEHICLE_EQUIPMENT";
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
      b.propId = static_cast<int32_t>(0x21406303);
      b.name = "HONDA_ENTRY_CPD_TEMP_DISPLAY_DISABLE";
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
      b.propId = static_cast<int32_t>(0x21406304);
      b.name = "HONDA_ENTRY_CPD_OFF_CONTINUE";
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
      b.propId = static_cast<int32_t>(0x21406305);
      b.name = "HONDA_ENTRY_CPD_DISABLE_SETTING";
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
      b.propId = static_cast<int32_t>(0x21405302);
      b.name = "HONDA_EVS_ONOFF_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405303);
      b.name = "HONDA_EVS_IDS_COLLABO_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405304);
      b.name = "HONDA_EVS_IDS_COLLABO_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405305);
      b.name = "HONDA_EVS_SOUND_TYPE_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405307);
      b.name = "HONDA_EVS_VOLUME_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405308);
      b.name = "HONDA_EVS_VOLUME_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405309);
      b.name = "HONDA_EVS_BALANCE_TYPE_ALL_STATUS";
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
      b.propId = static_cast<int32_t>(0x2140530A);
      b.name = "HONDA_EVS_BALANCE_TYPE_ALL_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140530B);
      b.name = "HONDA_EVS_BALANCE_TYPE_DR_STATUS";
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
      b.propId = static_cast<int32_t>(0x2140530C);
      b.name = "HONDA_EVS_BALANCE_TYPE_DR_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140530D);
      b.name = "HONDA_EVS_BALANCE_TYPE_FR_STATUS";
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
      b.propId = static_cast<int32_t>(0x2140530E);
      b.name = "HONDA_EVS_BALANCE_TYPE_FR_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415312);
      b.name = "HONDA_EVS_SOUND_TYPE_PRESET_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415313);
      b.name = "HONDA_EVS_SOUND_TYPE_PRESET_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140530F);
      b.name = "HONDA_EVS_BALANCE_TYPE_RR_STATUS";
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
      b.propId = static_cast<int32_t>(0x21405310);
      b.name = "HONDA_EVS_BALANCE_TYPE_RR_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405311);
      b.name = "HONDA_EVS_RESET_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405314);
      b.name = "HONDA_EVS_SOUND_TYPE_DISPLAY";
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
      b.propId = static_cast<int32_t>(0x21405315);
      b.name = "HONDA_EVS_WARN_REQ_METER";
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
      b.propId = static_cast<int32_t>(0x21405316);
      b.name = "HONDA_EVS_DIAG_START";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405317);
      b.name = "HONDA_EVS_DIAG_COMPLETE";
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
      b.propId = static_cast<int32_t>(0x21405318);
      b.name = "HONDA_EVS_DIAG_RNANC_OFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405319);
      b.name = "HONDA_EVS_SOUND_TYPE_CHANGE_FLG";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140531A);
      b.name = "HONDA_EVS_PS_INH";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405E07);
      b.name = "HONDA_CUSTOMIZE_EAS_WELCOME_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405E08);
      b.name = "HONDA_CUSTOMIZE_EAS_WELCOME_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405E09);
      b.name = "HONDA_CUSTOMIZE_EAS_PARK_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405E0A);
      b.name = "HONDA_CUSTOMIZE_EAS_PARK_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21406206);
      b.name = "HONDA_TPMS_MESSAGE_DISPLAY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21406207);
      b.name = "HONDA_TPMS_FUNC_JUDG";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21406302);
      b.name = "HONDA_ENTRY_CPD_VEHICLE_EQUIPMENT";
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
      b.propId = static_cast<int32_t>(0x21406303);
      b.name = "HONDA_ENTRY_CPD_TEMP_DISPLAY_DISABLE";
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
      b.propId = static_cast<int32_t>(0x21406304);
      b.name = "HONDA_ENTRY_CPD_OFF_CONTINUE";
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
      b.propId = static_cast<int32_t>(0x21406305);
      b.name = "HONDA_ENTRY_CPD_DISABLE_SETTING";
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
      b.propId = static_cast<int32_t>(0x21410A00);
      b.name = "HONDA_TRIP_RANGE_VALUE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TRIP_RANGE_VALUE;
      b.logOutputCount = sizeof(kLog_HONDA_TRIP_RANGE_VALUE) /
                         sizeof(kLog_HONDA_TRIP_RANGE_VALUE[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {2047, 2};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410A01);
      b.name = "HONDA_TRIP_EV_RANGE_VALUE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {2047, 2};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410A1C);
      b.name = "HONDA_METER_RANGE_TOTAL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_METER_RANGE_TOTAL;
      b.logOutputCount = sizeof(kLog_HONDA_METER_RANGE_TOTAL) /
                         sizeof(kLog_HONDA_METER_RANGE_TOTAL[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {2047, 2};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410D01);
      b.name = "HONDA_WLC_CHARGE_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_WLC_CHARGE_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_WLC_CHARGE_INFO) /
                         sizeof(kLog_HONDA_WLC_CHARGE_INFO[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21410D02);
      b.name = "HONDA_WLC_CHARGE_INFO_SECOND";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_WLC_CHARGE_INFO_SECOND;
      b.logOutputCount = sizeof(kLog_HONDA_WLC_CHARGE_INFO_SECOND) /
                         sizeof(kLog_HONDA_WLC_CHARGE_INFO_SECOND[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21413092);
      b.name = "HONDA_OTA_PWRINH";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21413096);
      b.name = "HONDA_DAQ_INHIBIT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21413098);
      b.name = "HONDA_OTA_MID";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141309A);
      b.name = "HONDA_CGW_WUREQ_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141309C);
      b.name = "HONDA_ICM_CGW_WUACPT_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415312);
      b.name = "HONDA_EVS_SOUND_TYPE_PRESET_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415313);
      b.name = "HONDA_EVS_SOUND_TYPE_PRESET_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21416205);
      b.name = "HONDA_TPMS_TIREPRESS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21416300);
      b.name = "HONDA_ENTRY_CPD_VEHICLE_CONFIG";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21C);
      b.name = "HONDA_GET_BATTERY_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_BATTERY_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_GET_BATTERY_INFO) /
                         sizeof(kLog_HONDA_GET_BATTERY_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21D);
      b.name = "HONDA_GET_ENGINE_ACTUAL_RPM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_ENGINE_ACTUAL_RPM;
      b.logOutputCount = sizeof(kLog_HONDA_GET_ENGINE_ACTUAL_RPM) /
                         sizeof(kLog_HONDA_GET_ENGINE_ACTUAL_RPM[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21E);
      b.name = "HONDA_GET_ENGINE_RPM_TORQUE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_ENGINE_RPM_TORQUE;
      b.logOutputCount = sizeof(kLog_HONDA_GET_ENGINE_RPM_TORQUE) /
                         sizeof(kLog_HONDA_GET_ENGINE_RPM_TORQUE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21F);
      b.name = "HONDA_GET_ENGINE_TARGET_TORQUE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_ENGINE_TARGET_TORQUE;
      b.logOutputCount = sizeof(kLog_HONDA_GET_ENGINE_TARGET_TORQUE) /
                         sizeof(kLog_HONDA_GET_ENGINE_TARGET_TORQUE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A222);
      b.name = "HONDA_GET_SMATIC_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_SMATIC_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_GET_SMATIC_INFO) /
                         sizeof(kLog_HONDA_GET_SMATIC_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A223);
      b.name = "HONDA_GET_SINGLE_PEDAL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_SINGLE_PEDAL;
      b.logOutputCount = sizeof(kLog_HONDA_GET_SINGLE_PEDAL) /
                         sizeof(kLog_HONDA_GET_SINGLE_PEDAL[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21416300);
      b.name = "HONDA_ENTRY_CPD_VEHICLE_CONFIG";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21C);
      b.name = "HONDA_GET_BATTERY_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_BATTERY_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_GET_BATTERY_INFO) /
                         sizeof(kLog_HONDA_GET_BATTERY_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21D);
      b.name = "HONDA_GET_ENGINE_ACTUAL_RPM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_ENGINE_ACTUAL_RPM;
      b.logOutputCount = sizeof(kLog_HONDA_GET_ENGINE_ACTUAL_RPM) /
                         sizeof(kLog_HONDA_GET_ENGINE_ACTUAL_RPM[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21E);
      b.name = "HONDA_GET_ENGINE_RPM_TORQUE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_ENGINE_RPM_TORQUE;
      b.logOutputCount = sizeof(kLog_HONDA_GET_ENGINE_RPM_TORQUE) /
                         sizeof(kLog_HONDA_GET_ENGINE_RPM_TORQUE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A21F);
      b.name = "HONDA_GET_ENGINE_TARGET_TORQUE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_ENGINE_TARGET_TORQUE;
      b.logOutputCount = sizeof(kLog_HONDA_GET_ENGINE_TARGET_TORQUE) /
                         sizeof(kLog_HONDA_GET_ENGINE_TARGET_TORQUE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A222);
      b.name = "HONDA_GET_SMATIC_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_SMATIC_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_GET_SMATIC_INFO) /
                         sizeof(kLog_HONDA_GET_SMATIC_INFO[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141A223);
      b.name = "HONDA_GET_SINGLE_PEDAL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_GET_SINGLE_PEDAL;
      b.logOutputCount = sizeof(kLog_HONDA_GET_SINGLE_PEDAL) /
                         sizeof(kLog_HONDA_GET_SINGLE_PEDAL[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21503097);
      b.name = "HONDA_DIGITAL_MARKING";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_DIGITAL_MARKING;
      b.logOutputCount = sizeof(kLog_HONDA_DIGITAL_MARKING) /
                         sizeof(kLog_HONDA_DIGITAL_MARKING[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700200);
      b.name = "HONDA_CUSTOMIZE_REQUEST";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700201);
      b.name = "HONDA_CUSTOMIZE_CUSTOMCHECK";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::UNKNOWN;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700202);
      b.name = "HONDA_CUSTOMIZE_CUSTOM_GET_REQUEST";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700203);
      b.name = "HONDA_CUSTOMIZE_CUSTOM_SET_REQUEST";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 8U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700204);
      b.name = "HONDA_CUSTOMIZE_CUSTOM_GET_RESPONSE";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 9U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700205);
      b.name = "HONDA_CUSTOMIZE_CUSTOM_SET_RESPONSE";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 9U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700C05);
      b.name = "HONDA_CAMERA_PARKSENS";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 10U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700C06);
      b.name = "HONDA_CAMERA_BSI_CTM_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CAMERA_BSI_CTM_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CAMERA_BSI_CTM_STATUS) /
                         sizeof(kLog_HONDA_CAMERA_BSI_CTM_STATUS[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0, 0, 0, 0};
      b.expectedByteValueCount = 8U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700C24);
      b.name = "HONDA_CAMERA_FCTW_MONI";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CAMERA_FCTW_MONI;
      b.logOutputCount = sizeof(kLog_HONDA_CAMERA_FCTW_MONI) /
                         sizeof(kLog_HONDA_CAMERA_FCTW_MONI[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0};
      b.expectedByteValueCount = 5U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703000);
      b.name = "HONDA_DAQ_NAVIINFO1";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0x00, 0x00, 0x00, 0x00};
      b.expectedByteValueCount = 4U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703001);
      b.name = "HONDA_DAQ_NAVIINFO2";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x09, 0x01, 0x81};
      b.expectedByteValueCount = 8U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703002);
      b.name = "HONDA_DAQ_NAVIFCDPOS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 245;
      b.initialByteValues = {0xF5, 0x45, 0x6A, 0xFF, 0xFA, 0xA2, 0xB5, 0x7F};
      b.expectedByteValueCount = 8U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703003);
      b.name = "HONDA_DAQ_NAVIFCDPOS2";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 128;
      b.initialByteValues = {0x80, 0xFF, 0xFF, 0x80, 0x00, 0xFF};
      b.expectedByteValueCount = 6U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703004);
      b.name = "HONDA_DAQ_NAVI_FCD_GPSTIME";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
      b.expectedByteValueCount = 8U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703005);
      b.name = "HONDA_DAQ_NAVIGPSPOS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 245;
      b.initialByteValues = {0xF5, 0x45, 0x6A, 0xFF, 0xFA, 0xA2, 0xB5, 0x7F};
      b.expectedByteValueCount = 8U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703006);
      b.name = "HONDA_DAQ_NAVIGPSPOS2";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 128;
      b.initialByteValues = {0x80, 0xFF, 0xFF, 0x80, 0x00, 0xFF, 0xFF};
      b.expectedByteValueCount = 7U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703007);
      b.name = "HONDA_DAQ_NAVI_GPSTIME";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
      b.expectedByteValueCount = 8U;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::REJECT_WITH_ERROR;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.sendInitialAtStart = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703092);
      b.name = "HONDA_ENG_BATT_IGOFF_OTA_ENABLE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_ENG_BATT_IGOFF_OTA_ENABLE;
      b.logOutputCount = sizeof(kLog_HONDA_ENG_BATT_IGOFF_OTA_ENABLE) /
                         sizeof(kLog_HONDA_ENG_BATT_IGOFF_OTA_ENABLE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705300);
      b.name = "HONDA_EVS_IN_CUSTOM_MODE";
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
      b.propId = static_cast<int32_t>(0x2170531B);
      b.name = "HONDA_EVS_BALANCE_STAT";
      b.transport = Transport::CAN_SIGNAL;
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
      b.propId = static_cast<int32_t>(0x2170531C);
      b.name = "HONDA_EVS_BALANCE_STAT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 1;
      b.initialByteValues = {1};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705300);
      b.name = "HONDA_EVS_IN_CUSTOM_MODE";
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
      b.propId = static_cast<int32_t>(0x2170531B);
      b.name = "HONDA_EVS_BALANCE_STAT";
      b.transport = Transport::CAN_SIGNAL;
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
      b.propId = static_cast<int32_t>(0x2170531C);
      b.name = "HONDA_EVS_BALANCE_STAT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 1;
      b.initialByteValues = {1};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D06);
      b.name = "HONDA_CUSTOMIZE_IDS_PDL_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D07);
      b.name = "HONDA_CUSTOMIZE_IDS_PDL_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705E01);
      b.name = "HONDA_CUSTOMIZE_EAS_AUTOJUDGE";
      b.transport = Transport::CAN_SIGNAL;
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
      b.propId = static_cast<int32_t>(0x21705E02);
      b.name = "HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO";
      b.transport = Transport::CAN_SIGNAL;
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
      b.propId = static_cast<int32_t>(0x21705E04);
      b.name = "HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO_SET";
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
      b.propId = static_cast<int32_t>(0x21705E05);
      b.name = "HONDA_CUSTOMIZE_LEVEL_CONTROL";
      b.transport = Transport::CAN_SIGNAL;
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
      b.propId = static_cast<int32_t>(0x21705E06);
      b.name = "HONDA_CUSTOMIZE_LEVEL_CONTROL_SET";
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
      b.propId = static_cast<int32_t>(0x21706301);
      b.name = "HONDA_ENTRY_NAVI_CHILDCHECK_REQ";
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
      b.propId = static_cast<int32_t>(0x21706301);
      b.name = "HONDA_ENTRY_NAVI_CHILDCHECK_REQ";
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
      b.propId = static_cast<int32_t>(0x21709300);
      b.name = "HONDA_DSAC_STATE_GET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_DSAC_STATE_GET;
      b.logOutputCount = sizeof(kLog_HONDA_DSAC_STATE_GET) /
                         sizeof(kLog_HONDA_DSAC_STATE_GET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = kLossMs;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaOtherecuModule::HondaOtherecuModule(
    ::honda::oem::VehiclePropertyStore *propStore,
    ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaOtherecuModule::~HondaOtherecuModule() = default;

bool HondaOtherecuModule::isManagedProperty(int32_t propId) {
  int source = 0;
  int field = 0;
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         nmInputIndex(propId) >= 0 || vinField(propId, &source, &field);
}

void HondaOtherecuModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigOtherecu, kHondaConfigOtherecuCount);
  seedBindings(kBindings, kBindingCount);
  restorePersisted();
}

VehiclePropValuePtr HondaOtherecuModule::get(const VehiclePropValue &request,
                                             StatusCode *outStatus) {
  if (request.prop == kInfoVin) {
    // VIN r1.08 Log Output: on getter call.
    std::string line;
    {
      std::lock_guard<std::mutex> lock(mVinMutex);
      line = "VIN=\"" + mVinShown + "\"";
    }
    emitSpecLog(line.c_str());
  }
  return handleGet(request, outStatus);
}

StatusCode HondaOtherecuModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaOtherecuModule::setPropertyFromVehicle(
    const VehiclePropValue &value) {
  const int nm = nmInputIndex(value.prop);
  int source = 0;
  int field = 0;
  if (nm >= 0) {
    return onNmInput(nm, value);
  }
  if (vinField(value.prop, &source, &field)) {
    return onVinField(source, field, value);
  }
  return handleInbound(value);
}

bool HondaOtherecuModule::onNmInput(int index, const VehiclePropValue &value) {
  if (value.value.int32Values.empty()) {
    return false;
  }
  VehiclePropValue own{};
  own.prop = kNmFrame;
  own.timestamp = value.timestamp;
  {
    std::lock_guard<std::mutex> lock(mNmMutex);
    mNmInputs[index] = value.value.int32Values[0] != 0;
    own.value.int32Values = {mNmInputs[0] || mNmInputs[1] ? 1 : 0};
  }
  return handleInbound(own);
}

bool HondaOtherecuModule::onVinField(int source, int field, const VehiclePropValue &value) {
  if (value.value.int32Values.empty()) {
    return false;
  }
  std::string shown;
  {
    std::lock_guard<std::mutex> lock(mVinMutex);
    VinFrame &f = mVinFrames[source];
    if ((f.received & (1U << field)) != 0U) {
      f.received = 0U;  // the last frame was not complete; this one starts
    }
    f.fields[field] = value.value.int32Values[0];
    f.received = static_cast<uint16_t>(f.received | (1U << field));
    if (f.received != kVinFrameComplete) {
      return true;
    }
    f.received = 0U;
    const uint32_t gen = ++mVinGen[source];
    scheduleKeyed(kVinSources[source], kLossMs, [this, source, gen] { vinLost(source, gen); });
    if (!vinFrameTaken(f, &shown)) {
      return true;
    }
  }
  VehiclePropValue update{};
  update.prop = kInfoVin;
  update.timestamp = value.timestamp;
  update.value.stringValue = shown;
  setStatus(kInfoVin, 0, PropStatus::AVAILABLE);
  return publishInbound(update) == StatusCode::OK;
}

bool HondaOtherecuModule::vinFrameTaken(const VinFrame &f, std::string *shown) {
  const bool unregistered = f.fields[7] != 0;
  const bool eepromFail = f.fields[8] != 0;
  std::string next = mVinShown;
  if (unregistered || eepromFail) {
    next = unregistered && eepromFail ? "UNREGERR, EEPERR" : unregistered ? "UNREGERR" : "EEPERR";
  } else {
    const int32_t counter = f.fields[0];
    if (counter < 1 || counter > 3) {
      return false;  // a counter that carries no VIN characters
    }
    const std::size_t at = static_cast<std::size_t>(counter - 1) * 6U;
    for (std::size_t i = 0; i < 6U && at + i < static_cast<std::size_t>(kVinLength); ++i) {
      mVin[at + i] = static_cast<char>(f.fields[1 + i]);
    }
    mVinParts = static_cast<uint8_t>(mVinParts | (1U << (counter - 1)));
    if (mVinParts != 0x7U) {
      return false;  // partly acquired: the property keeps what it shows
    }
    next = std::string(mVin, static_cast<std::size_t>(kVinLength));
  }
  if (next == mVinShown && !mVinLost) {
    return false;
  }
  mVinShown = next;
  mVinLost = false;
  *shown = next;
  return true;
}

void HondaOtherecuModule::vinLost(int source, uint32_t gen) {
  VehiclePropValue lost{};
  lost.prop = kInfoVin;
  {
    std::lock_guard<std::mutex> lock(mVinMutex);
    if (gen != mVinGen[source]) {
      return;  // received since
    }
    mVinParts = 0U;
    mVinShown = "COMERR";
    mVinLost = true;
    lost.value.stringValue = mVinShown;
  }
  emitSpecLog("HONDA_INFO_VIN: VIN frame not received: communication interrupted");
  lost.status = ::honda::oem::VehiclePropertyStatus::ERROR;
  setStatus(kInfoVin, 0, PropStatus::ERROR_COMM);
  (void)writeAndNotify(lost);
  notifyPropertyError(kInfoVin, 0, StatusCode::NOT_AVAILABLE);
}

StatusCode HondaOtherecuModule::sendValue(const HondaBinding &b, const VehiclePropValue &value) {
  const DaqFrame *daq = daqFrameOf(b.propId);
  if (daq == nullptr) {
    return HondaModuleBase::sendValue(b, value);
  }
  const std::vector<uint8_t> &data = value.value.byteValues;
  char line[96];
  if (data.size() != b.expectedByteValueCount) {
    (void)std::snprintf(line, sizeof(line), "%s: %zu bytes, %zu expected; not sent", b.name,
                        data.size(), static_cast<std::size_t>(b.expectedByteValueCount));
    emitSpecLog(line);
    return StatusCode::INVALID_ARG;
  }
  StatusCode sent = StatusCode::OK;
  {
    std::lock_guard<std::mutex> tx(mTxMutex);
    sent = transmitFrameBytes(daq->frameId, data);
  }
  if (sent != StatusCode::OK) {
    return sent;
  }
  // DAQ r2.03 Log Output: the property id and the bytes sent.
  (void)std::snprintf(line, sizeof(line), "0x%X", static_cast<unsigned>(b.propId));
  std::string text = line;
  for (uint8_t byte : data) {
    (void)std::snprintf(line, sizeof(line), " %02X", static_cast<unsigned>(byte));
    text += line;
  }
  emitSpecLog(text.c_str());
  return StatusCode::OK;
}

} // namespace modules
} // namespace oem
} // namespace honda

