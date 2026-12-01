/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaQuickcontrolModule — quickcontrol domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source: HAPPIDesignSpecification(QuickControl)_r1.13_JA_EN.xlsx
 * Generated: 2026-10-12T20:58:35.779118+00:00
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
#define LOG_TAG "HondaQuickcontrolModule"

#include "HondaQuickcontrolModule.h"
#include "DefaultConfigHondaQuickcontrol.h"

#include <algorithm>
#include <memory>

namespace honda {
namespace oem {
namespace modules {

namespace {

// HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE[] = {
    {"HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE[] = {
    {"HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE[] = {
    {"HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE[] = {
    {"HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE[] = {
    {"HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_ST_ID_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ST_ID_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_STID_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS[] = {
    {"HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS[] = {
    {"HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC[] = {
    {"HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_ELM_MODE_ORDER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_MODE_ORDER[] = {
    {"HONDA_CUSTOMIZE_ELM_MODE_ORDER(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_WIPER_FRMIST — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_FRMIST[] = {
    {"HONDA_CUSTOMIZE_WIPER_FRMIST(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET[] = {
    {"HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE[] = {
    {"HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_DPMS_MIRCOUNT1 — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1[] = {
    {"HONDA_CUSTOMIZE_DPMS_MIRCOUNT1(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_DPMS_MIR_SELECT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT[] = {
    {"HONDA_CUSTOMIZE_DPMS_MIR_SELECT(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_MIR_REVERSE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE[] = {
    {"HONDA_CUSTOMIZE_DPMS_MIR_REVERSE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_MIR_MEM_FEATURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_MIR_MEM_FEATURE[] = {
    {"HONDA_CUSTOMIZE_MIR_MEM_FEATURE(s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS[] = {
    {"MSCAS_C_MSCAS_MANUAL_STATE (s=%d, v=%x)", 0, true, true},
};
// HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET[] = {
    {"HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET(v=%x)", 0, true},
};
// HONDA_LID_DR_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_DR_OPCL_SW_SET[] = {
    {"HONDA_LID_DR_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_DR_OPCL_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_DR_OPCL_SW[] = {
    {"HONDA_LID_DR_OPCL_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_AS_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_AS_OPCL_SW_SET[] = {
    {"HONDA_LID_AS_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_AS_OPCL_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_AS_OPCL_SW[] = {
    {"HONDA_LID_AS_OPCL_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_RD_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RD_OPCL_SW_SET[] = {
    {"HONDA_LID_RD_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_RD_OPCL_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RD_OPCL_SW[] = {
    {"HONDA_LID_RD_OPCL_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_RA_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RA_OPCL_SW_SET[] = {
    {"HONDA_LID_RA_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_RA_OPCL_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RA_OPCL_SW[] = {
    {"HONDA_LID_RA_OPCL_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_DOORLOCK_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_DOORLOCK_SW_SET[] = {
    {"HONDA_LID_DOORLOCK_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_DOORLOCK_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_DOORLOCK_SW[] = {
    {"HONDA_LID_DOORLOCK_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_ACCLID_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_ACCLID_OPCL_SW_SET[] = {
    {"HONDA_LID_ACCLID_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_ACCLID_OPCL_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_ACCLID_OPCL_SW[] = {
    {"HONDA_LID_ACCLID_OPCL_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_DCCLID_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_DCCLID_OPCL_SW_SET[] = {
    {"HONDA_LID_DCCLID_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_DCCLID_OPCL_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_DCCLID_OPCL_SW[] = {
    {"HONDA_LID_DCCLID_OPCL_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_CMBCLID_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_CMBCLID_OPCL_SW_SET[] = {
    {"HONDA_LID_CMBCLID_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_LID_CMBCLID_OPCL_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_CMBCLID_OPCL_SW[] = {
    {"HONDA_LID_CMBCLID_OPCL_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_RD_RLS_TEMP_PERMISSION_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION_SET[] = {
    {"HONDA_LID_RD_RLS_TEMP_PERMISSION_SET(v=%x)", 0, true},
};
// HONDA_LID_RD_RLS_TEMP_PERMISSION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION[] = {
    {"HONDA_LID_RD_RLS_TEMP_PERMISSION(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_RA_RLS_TEMP_PERMISSION_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION_SET[] = {
    {"HONDA_LID_RA_RLS_TEMP_PERMISSION_SET(v=%x)", 0, true},
};
// HONDA_LID_RA_RLS_TEMP_PERMISSION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION[] = {
    {"HONDA_LID_RA_RLS_TEMP_PERMISSION(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_PTG_OPCL_SW_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_PTG_OPCL_SW_SW_SET[] = {
    {"HONDA_LID_PTG_OPCL_SW_SW(v=%x)", 0, true},
};
// HONDA_LID_PTG_OPCL_SW_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_PTG_OPCL_SW_SW[] = {
    {"HONDA_LID_PTG_OPCL_SW_SW(s=%d, v=%x)", 0, true, true},
};
// HONDA_LID_PTG_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_PTG_STATUS[] = {
    {"HONDA_LID_PTG_STATUS(s=%d, v=%x)", 0, true, true},
};
// HONDA_METER_HUD_DSPINFO — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_HUD_DSPINFO[] = {
    {"METER_HUD_DSPINFO(v=%d)", 0, false},
};
// HONDA_METER_SELECTSW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_SELECTSW[] = {
    {"METER_SELECTSW(v=%d)", 0, false},
};
// HONDA_NAVI_DIMMING_GLASS_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_NAVI_DIMMING_GLASS_REQ[] = {
    {"NAVI_DIMMING_GLASS_REQ(v=%d)", 0, false},
};
// HONDA_DIMMING_GLASS_STATE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_DIMMING_GLASS_STATE[] = {
    {"DIMMING_GLASS_STATE(s=%d, v=%d)", 0, false, true},
};
// HONDA_METER_DID_EQUIP_INFO — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_DID_EQUIP_INFO[] = {
    {"METER_DID_EQUIP_INFO(v=%d)", 0, false},
};
// HONDA_NAVI_DIMMING_GLASS_REQ_PS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_NAVI_DIMMING_GLASS_REQ_PS[] = {
    {"Send HONDA_NAVI_DIMMING_GLASS_REQ_PS(v=%d)", 0, false},
};
// HONDA_NAVI_PS_DIMMING_GLASS_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_NAVI_PS_DIMMING_GLASS_REQ[] = {
    {"Send HONDA_NAVI_PS_DIMMING_GLASS_REQ(v=%d)", 0, false},
};
// HONDA_PS_DIMMING_GLASS_STATE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_PS_DIMMING_GLASS_STATE[] = {
    {"HONDA_PS_DIMMING_GLASS_STATE(s=%d, v=%d)", 0, false, true},
};
// HONDA_SCMS_SELECT_SW_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SCMS_SELECT_SW_REQ[] = {
    {"HONDA_SCMS_SELECT_SW_REQ(v=%d)", 0, false},
};
// HONDA_SCMS_ADJUST_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SCMS_ADJUST_REQ[] = {
    {"HONDA_SCMS_ADJUST_REQ(v=%d)", 0, false},
};
// HONDA_SCMS_ADJUST_RESET_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SCMS_ADJUST_RESET_REQ[] = {
    {"HONDA_SCMS_ADJUST_RESET_REQ(v=%d)", 0, false},
};
// HONDA_SCMS_EQUIP_INFO — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SCMS_EQUIP_INFO[] = {
    {"HONDA_SCMS_EQUIP_INFO(s=%d, v=%d)", 0, false, true},
};
// HONDA_SCMS_FAILURE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SCMS_FAILURE[] = {
    {"HONDA_SCMS_FAILURE(s=%d, v=%d)", 0, false, true},
};
// HONDA_METER_SCMS_SELECT_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_SCMS_SELECT_SW[] = {
    {"METER_SCMS_SELECT_SW(v=%d)", 0, false},
};
// HONDA_MSC_DRLGTE_AREA — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MSC_DRLGTE_AREA[] = {
    {"HONDA_MSC_DRLGTE_AREA(s=%d, v=%d)", 0, false, true},
};
// HONDA_MSC_TEZS_ERROR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MSC_TEZS_ERROR[] = {
    {"HONDA_MSC_TEZS_ERROR(s=%d, v=%d)", 0, false, true},
};
// HONDA_MSC_DR_PNEUMATIC_TYPE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MSC_DR_PNEUMATIC_TYPE[] = {
    {"HONDA_MSC_DR_PNEUMATIC_TYPE(s=%d, v=%d)", 0, false, true},
};
// HONDA_MSCAS_AS_PNEUMATIC_TYPE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_MSCAS_AS_PNEUMATIC_TYPE[] = {
    {"HONDA_MSCAS_AS_PNEUMATIC_TYPE(s=%d, v=%d)", 0, false, true},
};
// HONDA_METER_HUD_ILLUMI_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_HUD_ILLUMI_SET[] = {
    {"METER_HUD_ILLUMI_SET(v=%d)", 0, false},
};
// HONDA_METER_HUD_ILLUMI — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_HUD_ILLUMI[] = {
    {"METER_HUD_ILLUMI(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE[] = {
    {"ELM_LIGHT_CHANGE_MODE(s=%d, v=%x)", 0, true, true},
    {"ELM_HLSW_ENABLE_MODE_OFF(v=%x)", 1, true},
    {"ELM_HLSW_ENABLE_MODE_SMALL(v=%x)", 2, true},
    {"ELM_HLSW_ENABLE_MODE_HEAD(v=%x)", 3, true},
    {"ELM_HLSW_ENABLE_MODE_AUTO(v=%x)", 4, true},
};
// HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC[] = {
    {"CENTER_FRWIP_EQUIPMENT_CDC(s=%d, v=%x)", 0, true, true},
    {"CENTER_RRWIP_EQUIPMENT_CDC(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_ST_POS_SET — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_SET[] = {
    {"NAVI_C_POS1_DA(v=%x)", 0, true},
    {"NAVI_C_POS2_DA(v=%x)", 1, true},
};
// HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET — HAPPI "Expected Log Output" (2
// rows), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET[] = {
    {"NAVI_C_POS_DA_STRE(v=%x)", 0, true},
    {"NAVI_C_POS_DA_STME(v=%x)", 1, true},
};
// HONDA_CUSTOMIZE_DPMS_ST_POS — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ST_POS[] = {
    {"MSC_C_POS1_DA_ST(s=%d, v=%x)", 0, true, true},
    {"MSC_C_POS2_DA_ST(s=%d, v=%x)", 1, true, true},
    {"MSC_C_POS1_DA_RE(s=%d, v=%x)", 2, true, true},
    {"MSC_C_POS2_DA_RE(s=%d, v=%x)", 3, true, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU[] = {
    {"MSC_C_DR_PNEU_MENU(s=%d, v=%x)", 0, true, true},
    {"MSC_C_DR_DISP_REQ(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT[] = {
    {"MSC_C_DR_PNEU_SUPPORT(s=%d, v=%x)", 0, true, true},
    {"MSC_C_DR_DISP_REQ(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET[] = {
    {"NAVI_C_DR_MASG_MODE_REQ(v=%x)", 0, true},
    {"NAVI_C_DR_MASG_SPEED_REQ(v=%x)", 1, true},
    {"NAVI_C_DR_MASG_TIME_REQ(v=%x)", 2, true},
    {"NAVI_C_DR_MASG_INT_REQ(v=%x)", 3, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE[] = {
    {"MSC_C_DR_MASG_MODE(s=%d, v=%x)", 0, true, true},
    {"MSC_C_DR_MASG_SPEED(s=%d, v=%x)", 1, true, true},
    {"MSC_C_DR_MASG_TIME(s=%d, v=%x)", 2, true, true},
    {"MSC_C_DR_MASG_INT(s=%d, v=%x)", 3, true, true},
};
// HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW[] = {
    {"MSC_C_DR_SEATSW(s=%d, v=%x)", 0, true, true},
    {"MSC_C_DR_DISP_REQ(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU[] = {
    {"MSCAS_C_AS_PNEU_MENU(s=%d, v=%x)", 0, true, true},
    {"MSCAS_C_AS_DISP_REQ(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT[] = {
    {"MSCAS_C_AS_PNEU_SUPPORT(s=%d, v=%x)", 0, true, true},
    {"MSCAS_C_AS_DISP_REQ(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET[] = {
    {"NAVI_C_AS_MASG_MODE_REQ(v=%x)", 0, true},
    {"NAVI_C_AS_MASG_SPEED_REQ(v=%x)", 1, true},
    {"NAVI_C_AS_MASG_TIME_REQ(v=%x)", 2, true},
    {"NAVI_C_AS_MASG_INT_REQ(v=%x)", 3, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE[] = {
    {"MSCAS_C_AS_MASG_MODE(s=%d, v=%x)", 0, true, true},
    {"MSCAS_C_AS_MASG_SPEED(s=%d, v=%x)", 1, true, true},
    {"MSCAS_C_AS_MASG_TIME(s=%d, v=%x)", 2, true, true},
    {"MSCAS_C_AS_MASG_INT(s=%d, v=%x)", 3, true, true},
};
// HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW[] = {
    {"MSCAS_C_AS_SEATSW(s=%d, v=%x)", 0, true, true},
    {"MSCAS_C_AS_DISP_REQ(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE[] = {
    {"MSC_C_DPMS_MANUAL_STATE(s=%d, v=%x)", 0, true, true},
    {"MSC_C_DRSEAT_ADJUST_STRG(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_DPMS_MANUAL_STATE — HAPPI "Expected Log Output" (6 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE[] = {
    {"MSC_C_DPMS_MANUAL_STATE(s=%d, v=%x)", 0, true, true},
    {"MSC_C_DRSEAT_ADJUST_SLIDE(s=%d, v=%x)", 1, true, true},
    {"MSC_C_DRSEAT_ADJUST_TILT(s=%d, v=%x)", 2, true, true},
    {"MSC_C_DRSEAT_ADJUST_REC(s=%d, v=%x)", 3, true, true},
    {"MSC_C_DRSEAT_ADJUST_HEIGHT(s=%d, v=%x)", 4, true, true},
    {"MSC_C_DRSEAT_ADJUST_STRG(s=%d, v=%x)", 5, true, true},
};
// HONDA_CUSTOMIZE_DPMS_ST_POS_AS — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS[] = {
    {"MSCAS_C_POS1_DA_ST_AS(s=%d, v=%x)", 0, true, true},
    {"MSCAS_C_POS2_DA_ST_AS(s=%d, v=%x)", 1, true, true},
    {"MSCAS_C_POS1_DA_RE_AS(s=%d, v=%x)", 2, true, true},
    {"MSCAS_C_POS2_DA_RE_AS(s=%d, v=%x)", 3, true, true},
};
// HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET[] = {
    {"NAVI_C_POS_DA_STRE_AS(v=%x)", 0, true},
};
// HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET[] = {
    {"NAVI_C_POS1_DA_AS(v=%x)", 0, true},
    {"NAVI_C_POS2_DA_AS(v=%x)", 1, true},
};
// HONDA_LID_PDDR_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_PDDR_STATUS[] = {
    {"PDDR_POSITION(s=%d, v=%x)", 0, true, true},
    {"PDDR_OBJ_DETECTION_STATUS(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_LID_PDAS_STATUS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LID_PDAS_STATUS[] = {
    {"PDAS_POSITION(s=%d, v=%x)", 0, true, true},
    {"PDAS_OBJ_DETECTION_STATUS(s=%d, v=%x)", 1, true, true},
};
// HONDA_CUSTOMIZE_LID_PDRD_STATUS — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LID_PDRD_STATUS[] = {
    {"PDRD_POSITION(s=%d, v=%x)", 0, true, true},
    {"PDRD_OBJ_DETECTION_STATUS(s=%d, v=%x)", 1, true, true},
    {"PDRD_CHILD_DISP(s=%d, v=%x)", 2, true, true},
    {"PDRD_RLS_TEMP_PERMISSION_MODE(s=%d, v=%x)", 3, true, true},
};
// HONDA_CUSTOMIZE_LID_PDRA_STATUS — HAPPI "Expected Log Output" (4 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LID_PDRA_STATUS[] = {
    {"PDRA_POSITION(s=%d, v=%x)", 0, true, true},
    {"PDRA_OBJ_DETECTION_STATUS(s=%d, v=%x)", 1, true, true},
    {"PDRA_CHILD_DISP(s=%d, v=%x)", 2, true, true},
    {"PDRA_RLS_TEMP_PERMISSION_MODE(s=%d, v=%x)", 3, true, true},
};
// HONDA_LID_PW_DOORLOCK_DR — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_PW_DOORLOCK_DR[] = {
    {"PW_C_DRSWDR(s=%d, v=%x)", 0, true, true},
    {"PW_C_DRSWRD(s=%d, v=%x)", 1, true, true},
};
// HONDA_LID_PW_DOORLOCK_AS — HAPPI "Expected Log Output" (2 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_PW_DOORLOCK_AS[] = {
    {"PW_C_DRSWAS(s=%d, v=%x)", 0, true, true},
    {"PW_C_DRSWRA(s=%d, v=%x)", 1, true, true},
};
// HONDA_METER_HUD_ROTATION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_HUD_ROTATION[] = {
    {"METER_HUD_ROTATION(v=%d)", 0, false},
};
// HONDA_METER_HUD_HEIGHT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_HUD_HEIGHT[] = {
    {"METER_HUD_HEIGHT(v=%d)", 0, false},
};
// HONDA_LID_OPCL_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_LID_OPCL_SW_SET[] = {
    {"HONDA_LID_OPCL_SW_SET(v=%x)", 0, true},
};
// HONDA_SEAT_ADJUST_STATE_AS_GET — HAPPI "Expected Log Output" (5 rows),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_SEAT_ADJUST_STATE_AS_GET[] = {
    {"MSCAS_C_MSCAS_MANUAL_STATE(s=%d, v=%x)", 0, true, true},
    {"MSCAS_C_ASSEAT_ADJUST_SLIDE(s=%d, v=%x)", 1, true, true},
    {"MSCAS_C_ASSEAT_ADJUST_TILT(s=%d, v=%x)", 2, true, true},
    {"MSCAS_C_ASSEAT_ADJUST_REC(s=%d, v=%x)", 3, true, true},
    {"MSCAS_C_ASSEAT_ADJUST_HEIGHT(s=%d, v=%x)", 4, true, true},
};
// HONDA_METER_HUD_ONOFF_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_HUD_ONOFF_SET[] = {
    {"METER_HUD_ONOFF(v=%d)", 0, false},
};
// HONDA_METER_HUD_ONOFF — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_METER_HUD_ONOFF[] = {
    {"METER_HUD_ONOFF(s=%d, v=%d)", 0, false, true},
};

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(
        0x21405700), // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET
    static_cast<int32_t>(
        0x21405702), // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET
    static_cast<int32_t>(0x21405703), // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE
    static_cast<int32_t>(
        0x21405704), // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET
    static_cast<int32_t>(0x21405705), // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE
    static_cast<int32_t>(
        0x21405706), // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET
    static_cast<int32_t>(0x21405707), // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE
    static_cast<int32_t>(
        0x21405708), // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET
    static_cast<int32_t>(0x21405709), // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE
    static_cast<int32_t>(
        0x2140570A), // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET
    static_cast<int32_t>(
        0x2140570B), // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE
    static_cast<int32_t>(
        0x2140570C), // HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET
    static_cast<int32_t>(0x2140570E), // HONDA_CUSTOMIZE_DPMS_ST_ID_SET
    static_cast<int32_t>(0x21405712), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET
    static_cast<int32_t>(
        0x21405714), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET
    static_cast<int32_t>(0x21405718), // HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS
    static_cast<int32_t>(0x2140571A), // HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET
    static_cast<int32_t>(
        0x2140571C), // HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET
    static_cast<int32_t>(0x21405720), // HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS
    static_cast<int32_t>(0x21405722), // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET
    static_cast<int32_t>(0x21405723), // HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET
    static_cast<int32_t>(0x21405726), // HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET
    static_cast<int32_t>(0x21405727), // HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET
    static_cast<int32_t>(0x21405728), // HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC
    static_cast<int32_t>(0x21405729), // HONDA_CUSTOMIZE_ELM_MODE_ORDER
    static_cast<int32_t>(0x2140572A), // HONDA_CUSTOMIZE_WIPER_FRMIST
    static_cast<int32_t>(
        0x2140572B), // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET
    static_cast<int32_t>(0x2140572C), // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE
    static_cast<int32_t>(0x2140572D), // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1
    static_cast<int32_t>(0x2140572E), // HONDA_CUSTOMIZE_DPMS_MIR_SELECT
    static_cast<int32_t>(0x2140572F), // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET
    static_cast<int32_t>(0x21405730), // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE
    static_cast<int32_t>(0x21405731), // HONDA_CUSTOMIZE_MIR_MEM_FEATURE
    static_cast<int32_t>(0x21405733), // HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS
    static_cast<int32_t>(0x21405736), // HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET
    static_cast<int32_t>(0x21405737), // HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET
    static_cast<int32_t>(0x21405738), // HONDA_LID_DR_OPCL_SW_SET
    static_cast<int32_t>(0x21405739), // HONDA_LID_DR_OPCL_SW
    static_cast<int32_t>(0x2140573B), // HONDA_LID_AS_OPCL_SW_SET
    static_cast<int32_t>(0x2140573C), // HONDA_LID_AS_OPCL_SW
    static_cast<int32_t>(0x2140573E), // HONDA_LID_RD_OPCL_SW_SET
    static_cast<int32_t>(0x2140573F), // HONDA_LID_RD_OPCL_SW
    static_cast<int32_t>(0x21405741), // HONDA_LID_RA_OPCL_SW_SET
    static_cast<int32_t>(0x21405742), // HONDA_LID_RA_OPCL_SW
    static_cast<int32_t>(0x21405744), // HONDA_LID_DOORLOCK_SW_SET
    static_cast<int32_t>(0x21405745), // HONDA_LID_DOORLOCK_SW
    static_cast<int32_t>(0x21405748), // HONDA_LID_ACCLID_OPCL_SW_SET
    static_cast<int32_t>(0x21405749), // HONDA_LID_ACCLID_OPCL_SW
    static_cast<int32_t>(0x2140574A), // HONDA_LID_DCCLID_OPCL_SW_SET
    static_cast<int32_t>(0x2140574B), // HONDA_LID_DCCLID_OPCL_SW
    static_cast<int32_t>(0x2140574C), // HONDA_LID_CMBCLID_OPCL_SW_SET
    static_cast<int32_t>(0x2140574D), // HONDA_LID_CMBCLID_OPCL_SW
    static_cast<int32_t>(0x2140574E), // HONDA_LID_RD_RLS_TEMP_PERMISSION_SET
    static_cast<int32_t>(0x2140574F), // HONDA_LID_RD_RLS_TEMP_PERMISSION
    static_cast<int32_t>(0x21405750), // HONDA_LID_RA_RLS_TEMP_PERMISSION_SET
    static_cast<int32_t>(0x21405751), // HONDA_LID_RA_RLS_TEMP_PERMISSION
    static_cast<int32_t>(0x21405752), // HONDA_LID_PTG_OPCL_SW_SW_SET
    static_cast<int32_t>(0x21405753), // HONDA_LID_PTG_OPCL_SW_SW
    static_cast<int32_t>(0x21405754), // HONDA_LID_PTG_STATUS
    static_cast<int32_t>(0x21405755), // HONDA_METER_HUD_DSPINFO
    static_cast<int32_t>(0x21405759), // HONDA_METER_SELECTSW
    static_cast<int32_t>(0x2140575A), // HONDA_NAVI_DIMMING_GLASS_REQ
    static_cast<int32_t>(0x2140575B), // HONDA_DIMMING_GLASS_STATE
    static_cast<int32_t>(0x2140575C), // HONDA_METER_DID_EQUIP_INFO
    static_cast<int32_t>(0x2140575D), // HONDA_NAVI_DIMMING_GLASS_REQ_PS
    static_cast<int32_t>(0x2140575E), // HONDA_NAVI_PS_DIMMING_GLASS_REQ
    static_cast<int32_t>(0x2140575F), // HONDA_PS_DIMMING_GLASS_STATE
    static_cast<int32_t>(0x21405762), // HONDA_SCMS_SELECT_SW_REQ
    static_cast<int32_t>(0x21405763), // HONDA_SCMS_ADJUST_REQ
    static_cast<int32_t>(0x21405764), // HONDA_SCMS_ADJUST_RESET_REQ
    static_cast<int32_t>(0x21405765), // HONDA_SCMS_EQUIP_INFO
    static_cast<int32_t>(0x21405766), // HONDA_SCMS_FAILURE
    static_cast<int32_t>(0x21405767), // HONDA_METER_SCMS_SELECT_SW
    static_cast<int32_t>(0x21405768), // HONDA_MSC_DRLGTE_AREA
    static_cast<int32_t>(0x21405769), // HONDA_MSC_TEZS_ERROR
    static_cast<int32_t>(0x2140576A), // HONDA_MSC_DR_PNEUMATIC_TYPE
    static_cast<int32_t>(0x2140576B), // HONDA_MSCAS_AS_PNEUMATIC_TYPE
    static_cast<int32_t>(0x2140576D), // HONDA_METER_HUD_ILLUMI_SET
    static_cast<int32_t>(0x2140576E), // HONDA_METER_HUD_ILLUMI
    static_cast<int32_t>(0x21415701), // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE
    static_cast<int32_t>(0x2141570D), // HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC
    static_cast<int32_t>(0x2141570F), // HONDA_CUSTOMIZE_DPMS_ST_POS_SET
    static_cast<int32_t>(0x21415710), // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET
    static_cast<int32_t>(0x21415711), // HONDA_CUSTOMIZE_DPMS_ST_POS
    static_cast<int32_t>(0x21415713), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU
    static_cast<int32_t>(0x21415715), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT
    static_cast<int32_t>(0x21415716), // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET
    static_cast<int32_t>(0x21415717), // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE
    static_cast<int32_t>(0x21415719), // HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW
    static_cast<int32_t>(0x2141571B), // HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU
    static_cast<int32_t>(0x2141571D), // HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT
    static_cast<int32_t>(0x2141571E), // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET
    static_cast<int32_t>(0x2141571F), // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE
    static_cast<int32_t>(0x21415721), // HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW
    static_cast<int32_t>(0x21415724), // HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE
    static_cast<int32_t>(0x21415725), // HONDA_CUSTOMIZE_DPMS_MANUAL_STATE
    static_cast<int32_t>(0x21415732), // HONDA_CUSTOMIZE_DPMS_ST_POS_AS
    static_cast<int32_t>(
        0x21415734), // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET
    static_cast<int32_t>(0x21415735), // HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET
    static_cast<int32_t>(0x2141573A), // HONDA_LID_PDDR_STATUS
    static_cast<int32_t>(0x2141573D), // HONDA_CUSTOMIZE_LID_PDAS_STATUS
    static_cast<int32_t>(0x21415740), // HONDA_CUSTOMIZE_LID_PDRD_STATUS
    static_cast<int32_t>(0x21415743), // HONDA_CUSTOMIZE_LID_PDRA_STATUS
    static_cast<int32_t>(0x21415746), // HONDA_LID_PW_DOORLOCK_DR
    static_cast<int32_t>(0x21415747), // HONDA_LID_PW_DOORLOCK_AS
    static_cast<int32_t>(0x21415757), // HONDA_METER_HUD_ROTATION
    static_cast<int32_t>(0x21415758), // HONDA_METER_HUD_HEIGHT
    static_cast<int32_t>(0x2141576C), // HONDA_LID_OPCL_SW_SET
    static_cast<int32_t>(0x2141576F), // HONDA_SEAT_ADJUST_STATE_AS_GET
    static_cast<int32_t>(0x21705760), // HONDA_METER_HUD_ONOFF_SET
    static_cast<int32_t>(0x21705761), // HONDA_METER_HUD_ONOFF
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
      b.propId = static_cast<int32_t>(0x21405700);
      b.name = "HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21415701); // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705907); // NAVI_SW_OPR_STATUS
      b.operableSignalId2 =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405702);
      b.name = "HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21405703); // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705907); // NAVI_SW_OPR_STATUS
      b.operableSignalId2 =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405703);
      b.name = "HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405704);
      b.name = "HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21405705); // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705907); // NAVI_SW_OPR_STATUS
      b.operableSignalId2 =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405705);
      b.name = "HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405706);
      b.name = "HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21405707); // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705900); // NAVI_SW_OPR_STATUS_0CD9ADCA
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405707);
      b.name = "HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405708);
      b.name = "HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21405709); // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705900); // NAVI_SW_OPR_STATUS_0CD9ADCA
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405709);
      b.name = "HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140570A);
      b.name = "HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2140570B); // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705900); // NAVI_SW_OPR_STATUS_0CD9ADCA
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140570B);
      b.name = "HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140570C);
      b.name = "HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::CONTINUOUS;
      b.operableSignalId =
          static_cast<int32_t>(0x21705900); // NAVI_SW_OPR_STATUS_0CD9ADCA
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140570E);
      b.name = "HONDA_CUSTOMIZE_DPMS_ST_ID_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ST_ID_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_ID_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_ID_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405712);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::TIMED_RETURN;
      b.requestTimeoutMs = 900;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405714);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::CONTINUOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405718);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140571A);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::TIMED_RETURN;
      b.requestTimeoutMs = 900;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140571C);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::CONTINUOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405720);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405722);
      b.name = "HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140572D); // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E001); // NAVI_SW_OPR_STATUS_07CD6A24
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405723);
      b.name = "HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::CONTINUOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405726);
      b.name = "HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140572E); // HONDA_CUSTOMIZE_DPMS_MIR_SELECT
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E002); // NAVI_SW_OPR_STATUS_07CD6A25
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405727);
      b.name = "HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::CONTINUOUS;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E002); // NAVI_SW_OPR_STATUS_07CD6A25
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405728);
      b.name = "HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC) /
                         sizeof(kLog_HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405729);
      b.name = "HONDA_CUSTOMIZE_ELM_MODE_ORDER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_MODE_ORDER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_MODE_ORDER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_MODE_ORDER[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140572A);
      b.name = "HONDA_CUSTOMIZE_WIPER_FRMIST";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_FRMIST;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRMIST) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRMIST[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140572B);
      b.name = "HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x2140572C); // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705900); // NAVI_SW_OPR_STATUS_0CD9ADCA
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140572C);
      b.name = "HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE) /
          sizeof(kLog_HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140572D);
      b.name = "HONDA_CUSTOMIZE_DPMS_MIRCOUNT1";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIRCOUNT1[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140572E);
      b.name = "HONDA_CUSTOMIZE_DPMS_MIR_SELECT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_SELECT[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140572F);
      b.name = "HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405730); // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E002); // NAVI_SW_OPR_STATUS_07CD6A25
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405730);
      b.name = "HONDA_CUSTOMIZE_DPMS_MIR_REVERSE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MIR_REVERSE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405731);
      b.name = "HONDA_CUSTOMIZE_MIR_MEM_FEATURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_MIR_MEM_FEATURE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_MIR_MEM_FEATURE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_MIR_MEM_FEATURE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405733);
      b.name = "HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405736);
      b.name = "HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405737);
      b.name = "HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405738);
      b.name = "HONDA_LID_DR_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_DR_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_DR_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_DR_OPCL_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405739); // HONDA_LID_DR_OPCL_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405739);
      b.name = "HONDA_LID_DR_OPCL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_DR_OPCL_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_DR_OPCL_SW) /
                         sizeof(kLog_HONDA_LID_DR_OPCL_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140573B);
      b.name = "HONDA_LID_AS_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_AS_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_AS_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_AS_OPCL_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140573C); // HONDA_LID_AS_OPCL_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140573C);
      b.name = "HONDA_LID_AS_OPCL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_AS_OPCL_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_AS_OPCL_SW) /
                         sizeof(kLog_HONDA_LID_AS_OPCL_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140573E);
      b.name = "HONDA_LID_RD_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RD_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RD_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_RD_OPCL_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140573F); // HONDA_LID_RD_OPCL_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140573F);
      b.name = "HONDA_LID_RD_OPCL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RD_OPCL_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RD_OPCL_SW) /
                         sizeof(kLog_HONDA_LID_RD_OPCL_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405741);
      b.name = "HONDA_LID_RA_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RA_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RA_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_RA_OPCL_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405742); // HONDA_LID_RA_OPCL_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405742);
      b.name = "HONDA_LID_RA_OPCL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RA_OPCL_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RA_OPCL_SW) /
                         sizeof(kLog_HONDA_LID_RA_OPCL_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405744);
      b.name = "HONDA_LID_DOORLOCK_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_DOORLOCK_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_DOORLOCK_SW_SET) /
                         sizeof(kLog_HONDA_LID_DOORLOCK_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405745); // HONDA_LID_DOORLOCK_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405745);
      b.name = "HONDA_LID_DOORLOCK_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_DOORLOCK_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_DOORLOCK_SW) /
                         sizeof(kLog_HONDA_LID_DOORLOCK_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405748);
      b.name = "HONDA_LID_ACCLID_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_ACCLID_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_ACCLID_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_ACCLID_OPCL_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405749); // HONDA_LID_ACCLID_OPCL_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405749);
      b.name = "HONDA_LID_ACCLID_OPCL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_ACCLID_OPCL_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_ACCLID_OPCL_SW) /
                         sizeof(kLog_HONDA_LID_ACCLID_OPCL_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140574A);
      b.name = "HONDA_LID_DCCLID_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_DCCLID_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_DCCLID_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_DCCLID_OPCL_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140574B); // HONDA_LID_DCCLID_OPCL_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140574B);
      b.name = "HONDA_LID_DCCLID_OPCL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_DCCLID_OPCL_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_DCCLID_OPCL_SW) /
                         sizeof(kLog_HONDA_LID_DCCLID_OPCL_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140574C);
      b.name = "HONDA_LID_CMBCLID_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_CMBCLID_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_CMBCLID_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_CMBCLID_OPCL_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140574D); // HONDA_LID_CMBCLID_OPCL_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140574D);
      b.name = "HONDA_LID_CMBCLID_OPCL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_CMBCLID_OPCL_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_CMBCLID_OPCL_SW) /
                         sizeof(kLog_HONDA_LID_CMBCLID_OPCL_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140574E);
      b.name = "HONDA_LID_RD_RLS_TEMP_PERMISSION_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION_SET) /
                         sizeof(kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140574F); // HONDA_LID_RD_RLS_TEMP_PERMISSION
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140574F);
      b.name = "HONDA_LID_RD_RLS_TEMP_PERMISSION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION) /
                         sizeof(kLog_HONDA_LID_RD_RLS_TEMP_PERMISSION[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405750);
      b.name = "HONDA_LID_RA_RLS_TEMP_PERMISSION_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION_SET) /
                         sizeof(kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405751); // HONDA_LID_RA_RLS_TEMP_PERMISSION
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405751);
      b.name = "HONDA_LID_RA_RLS_TEMP_PERMISSION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION;
      b.logOutputCount = sizeof(kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION) /
                         sizeof(kLog_HONDA_LID_RA_RLS_TEMP_PERMISSION[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405752);
      b.name = "HONDA_LID_PTG_OPCL_SW_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_PTG_OPCL_SW_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_PTG_OPCL_SW_SW_SET) /
                         sizeof(kLog_HONDA_LID_PTG_OPCL_SW_SW_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405753); // HONDA_LID_PTG_OPCL_SW_SW
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705907); // NAVI_SW_OPR_STATUS
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405753);
      b.name = "HONDA_LID_PTG_OPCL_SW_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_PTG_OPCL_SW_SW;
      b.logOutputCount = sizeof(kLog_HONDA_LID_PTG_OPCL_SW_SW) /
                         sizeof(kLog_HONDA_LID_PTG_OPCL_SW_SW[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405754);
      b.name = "HONDA_LID_PTG_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_PTG_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LID_PTG_STATUS) /
                         sizeof(kLog_HONDA_LID_PTG_STATUS[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405755);
      b.name = "HONDA_METER_HUD_DSPINFO";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_HUD_DSPINFO;
      b.logOutputCount = sizeof(kLog_HONDA_METER_HUD_DSPINFO) /
                         sizeof(kLog_HONDA_METER_HUD_DSPINFO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405759);
      b.name = "HONDA_METER_SELECTSW";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_SELECTSW;
      b.logOutputCount = sizeof(kLog_HONDA_METER_SELECTSW) /
                         sizeof(kLog_HONDA_METER_SELECTSW[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140575A);
      b.name = "HONDA_NAVI_DIMMING_GLASS_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_NAVI_DIMMING_GLASS_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_NAVI_DIMMING_GLASS_REQ) /
                         sizeof(kLog_HONDA_NAVI_DIMMING_GLASS_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140575B); // HONDA_DIMMING_GLASS_STATE
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x21705907); // NAVI_SW_OPR_STATUS
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140575B);
      b.name = "HONDA_DIMMING_GLASS_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_DIMMING_GLASS_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_DIMMING_GLASS_STATE) /
                         sizeof(kLog_HONDA_DIMMING_GLASS_STATE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140575C);
      b.name = "HONDA_METER_DID_EQUIP_INFO";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_DID_EQUIP_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_METER_DID_EQUIP_INFO) /
                         sizeof(kLog_HONDA_METER_DID_EQUIP_INFO[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140575D);
      b.name = "HONDA_NAVI_DIMMING_GLASS_REQ_PS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_NAVI_DIMMING_GLASS_REQ_PS;
      b.logOutputCount = sizeof(kLog_HONDA_NAVI_DIMMING_GLASS_REQ_PS) /
                         sizeof(kLog_HONDA_NAVI_DIMMING_GLASS_REQ_PS[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x2140575B); // HONDA_DIMMING_GLASS_STATE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140575E);
      b.name = "HONDA_NAVI_PS_DIMMING_GLASS_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_NAVI_PS_DIMMING_GLASS_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_NAVI_PS_DIMMING_GLASS_REQ) /
                         sizeof(kLog_HONDA_NAVI_PS_DIMMING_GLASS_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::SEND_INITIAL_ON_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140575F);
      b.name = "HONDA_PS_DIMMING_GLASS_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_PS_DIMMING_GLASS_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_PS_DIMMING_GLASS_STATE) /
                         sizeof(kLog_HONDA_PS_DIMMING_GLASS_STATE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405762);
      b.name = "HONDA_SCMS_SELECT_SW_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SCMS_SELECT_SW_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_SCMS_SELECT_SW_REQ) /
                         sizeof(kLog_HONDA_SCMS_SELECT_SW_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::LR_SELECT;
      b.requestTimeoutMs = 100;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E003); // NAVI_SW_OPR_STATUS_07CD6A28
      b.monitorPropId =
          static_cast<int32_t>(0x21405765); // HONDA_SCMS_EQUIP_INFO
      b.monitorTimeoutMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405763);
      b.name = "HONDA_SCMS_ADJUST_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SCMS_ADJUST_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_SCMS_ADJUST_REQ) /
                         sizeof(kLog_HONDA_SCMS_ADJUST_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::CONTINUOUS;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E003); // NAVI_SW_OPR_STATUS_07CD6A28
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405764);
      b.name = "HONDA_SCMS_ADJUST_RESET_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SCMS_ADJUST_RESET_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_SCMS_ADJUST_RESET_REQ) /
                         sizeof(kLog_HONDA_SCMS_ADJUST_RESET_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PULSE;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E003); // NAVI_SW_OPR_STATUS_07CD6A28
      b.monitorPropId =
          static_cast<int32_t>(0x21405765); // HONDA_SCMS_EQUIP_INFO
      b.monitorTimeoutMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405765);
      b.name = "HONDA_SCMS_EQUIP_INFO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SCMS_EQUIP_INFO;
      b.logOutputCount = sizeof(kLog_HONDA_SCMS_EQUIP_INFO) /
                         sizeof(kLog_HONDA_SCMS_EQUIP_INFO[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405766);
      b.name = "HONDA_SCMS_FAILURE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SCMS_FAILURE;
      b.logOutputCount =
          sizeof(kLog_HONDA_SCMS_FAILURE) / sizeof(kLog_HONDA_SCMS_FAILURE[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405767);
      b.name = "HONDA_METER_SCMS_SELECT_SW";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_SCMS_SELECT_SW;
      b.logOutputCount = sizeof(kLog_HONDA_METER_SCMS_SELECT_SW) /
                         sizeof(kLog_HONDA_METER_SCMS_SELECT_SW[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405768);
      b.name = "HONDA_MSC_DRLGTE_AREA";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MSC_DRLGTE_AREA;
      b.logOutputCount = sizeof(kLog_HONDA_MSC_DRLGTE_AREA) /
                         sizeof(kLog_HONDA_MSC_DRLGTE_AREA[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405769);
      b.name = "HONDA_MSC_TEZS_ERROR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MSC_TEZS_ERROR;
      b.logOutputCount = sizeof(kLog_HONDA_MSC_TEZS_ERROR) /
                         sizeof(kLog_HONDA_MSC_TEZS_ERROR[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140576A);
      b.name = "HONDA_MSC_DR_PNEUMATIC_TYPE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MSC_DR_PNEUMATIC_TYPE;
      b.logOutputCount = sizeof(kLog_HONDA_MSC_DR_PNEUMATIC_TYPE) /
                         sizeof(kLog_HONDA_MSC_DR_PNEUMATIC_TYPE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140576B);
      b.name = "HONDA_MSCAS_AS_PNEUMATIC_TYPE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_MSCAS_AS_PNEUMATIC_TYPE;
      b.logOutputCount = sizeof(kLog_HONDA_MSCAS_AS_PNEUMATIC_TYPE) /
                         sizeof(kLog_HONDA_MSCAS_AS_PNEUMATIC_TYPE[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140576D);
      b.name = "HONDA_METER_HUD_ILLUMI_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_HUD_ILLUMI_SET;
      b.logOutputCount = sizeof(kLog_HONDA_METER_HUD_ILLUMI_SET) /
                         sizeof(kLog_HONDA_METER_HUD_ILLUMI_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140576E);
      b.name = "HONDA_METER_HUD_ILLUMI";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_HUD_ILLUMI;
      b.logOutputCount = sizeof(kLog_HONDA_METER_HUD_ILLUMI) /
                         sizeof(kLog_HONDA_METER_HUD_ILLUMI[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415701);
      b.name = "HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141570D);
      b.name = "HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141570F);
      b.name = "HONDA_CUSTOMIZE_DPMS_ST_POS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_SET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415710);
      b.name = "HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415711);
      b.name = "HONDA_CUSTOMIZE_DPMS_ST_POS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ST_POS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415713);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415715);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415716);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::TIMED_RETURN;
      b.requestTimeoutMs = 900;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415717);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415719);
      b.name = "HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141571B);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141571D);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141571E);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::TIMED_RETURN;
      b.requestTimeoutMs = 900;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141571F);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415721);
      b.name = "HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415724);
      b.name = "HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415725);
      b.name = "HONDA_CUSTOMIZE_DPMS_MANUAL_STATE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_MANUAL_STATE[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415732);
      b.name = "HONDA_CUSTOMIZE_DPMS_ST_POS_AS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415734);
      b.name = "HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415735);
      b.name = "HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141573A);
      b.name = "HONDA_LID_PDDR_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_PDDR_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_LID_PDDR_STATUS) /
                         sizeof(kLog_HONDA_LID_PDDR_STATUS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141573D);
      b.name = "HONDA_CUSTOMIZE_LID_PDAS_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LID_PDAS_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_LID_PDAS_STATUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_LID_PDAS_STATUS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415740);
      b.name = "HONDA_CUSTOMIZE_LID_PDRD_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LID_PDRD_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_LID_PDRD_STATUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_LID_PDRD_STATUS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415743);
      b.name = "HONDA_CUSTOMIZE_LID_PDRA_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LID_PDRA_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_LID_PDRA_STATUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_LID_PDRA_STATUS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415746);
      b.name = "HONDA_LID_PW_DOORLOCK_DR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_PW_DOORLOCK_DR;
      b.logOutputCount = sizeof(kLog_HONDA_LID_PW_DOORLOCK_DR) /
                         sizeof(kLog_HONDA_LID_PW_DOORLOCK_DR[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415747);
      b.name = "HONDA_LID_PW_DOORLOCK_AS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_PW_DOORLOCK_AS;
      b.logOutputCount = sizeof(kLog_HONDA_LID_PW_DOORLOCK_AS) /
                         sizeof(kLog_HONDA_LID_PW_DOORLOCK_AS[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415757);
      b.name = "HONDA_METER_HUD_ROTATION";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_HUD_ROTATION;
      b.logOutputCount = sizeof(kLog_HONDA_METER_HUD_ROTATION) /
                         sizeof(kLog_HONDA_METER_HUD_ROTATION[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::HOLD_REPEAT;
      b.requestTimeoutMs = 100;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415758);
      b.name = "HONDA_METER_HUD_HEIGHT";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_HUD_HEIGHT;
      b.logOutputCount = sizeof(kLog_HONDA_METER_HUD_HEIGHT) /
                         sizeof(kLog_HONDA_METER_HUD_HEIGHT[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::HOLD_REPEAT;
      b.requestTimeoutMs = 100;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141576C);
      b.name = "HONDA_LID_OPCL_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_LID_OPCL_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_LID_OPCL_SW_SET) /
                         sizeof(kLog_HONDA_LID_OPCL_SW_SET[0]);
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.request = RequestSequence::PUSH;
      b.requestTimeoutMs = 1000;
      b.operableSignalId =
          static_cast<int32_t>(0x2140E000); // NAVI_SW_OPR_STATUS_07CD6A26
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141576F);
      b.name = "HONDA_SEAT_ADJUST_STATE_AS_GET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_SEAT_ADJUST_STATE_AS_GET;
      b.logOutputCount = sizeof(kLog_HONDA_SEAT_ADJUST_STATE_AS_GET) /
                         sizeof(kLog_HONDA_SEAT_ADJUST_STATE_AS_GET[0]);
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1, -1, -1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705760);
      b.name = "HONDA_METER_HUD_ONOFF_SET";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_HUD_ONOFF_SET;
      b.logOutputCount = sizeof(kLog_HONDA_METER_HUD_ONOFF_SET) /
                         sizeof(kLog_HONDA_METER_HUD_ONOFF_SET[0]);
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
      b.propId = static_cast<int32_t>(0x21705761);
      b.name = "HONDA_METER_HUD_ONOFF";
      b.transport = Transport::IPC_METER;
      b.logOutputs = kLog_HONDA_METER_HUD_ONOFF;
      b.logOutputCount = sizeof(kLog_HONDA_METER_HUD_ONOFF) /
                         sizeof(kLog_HONDA_METER_HUD_ONOFF[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaQuickcontrolModule::HondaQuickcontrolModule(
    ::honda::oem::VehiclePropertyStore *propStore,
    ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaQuickcontrolModule::~HondaQuickcontrolModule() {
  // The wiper timers reach this class's members; stop them first.
  mRequestTimer.reset();
}

bool HondaQuickcontrolModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         isWiperProp(propId);
}

void HondaQuickcontrolModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigQuickcontrol, kHondaConfigQuickcontrolCount);
  seedBindings(kBindings, kBindingCount);
  wiperCreated();
}

VehiclePropValuePtr
HondaQuickcontrolModule::get(const VehiclePropValue &request,
                             StatusCode *outStatus) {
  VehiclePropValue v{};
  StatusCode status = StatusCode::OK;
  if (wiperGet(request, &v, &status)) {
    if (outStatus) *outStatus = status;
    if (status != StatusCode::OK) {
      return nullptr;
    }
    return getValuePool()->obtain(v);
  }
  return handleGet(request, outStatus);
}

StatusCode HondaQuickcontrolModule::set(const VehiclePropValue &value) {
  if (isWiperProp(value.prop)) {
    return wiperWrite(value);
  }
  return handleSet(value);
}

bool HondaQuickcontrolModule::setPropertyFromVehicle(
    const VehiclePropValue &value) {
  const bool taken = handleInbound(value);
  wiperObserve(value);
  return taken;
}

} // namespace modules
} // namespace oem
} // namespace honda
