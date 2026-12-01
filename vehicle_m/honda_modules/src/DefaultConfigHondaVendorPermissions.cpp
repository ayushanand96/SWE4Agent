/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaVendorPermissions.cpp — the one
 * SUPPORT_CUSTOMIZE_VENDOR_PERMISSION configArray CarService reads.
 *
 * Generated: 2026-09-14T06:22:27.458508+00:00
 *
 * Permissions are Honda's, from
 * vendor/honda_inputs/SUPPORT_CUSTOMIZE_VENDOR_PERMISSION.txt, in the
 * order Honda wrote them. PropIds are this build's — Honda's list is
 * symbolic, and the number has to be the one the modules publish.
 */
#include <honda/oem/modules/DefaultConfigHondaVendorPermissions.h>

#include <iterator>
#include <utility>

namespace honda {
namespace oem {
namespace modules {
namespace {

using VVP = ::honda::oem::VehicleVendorPermission;

// The whole configArray as one static table — Honda's 1386 triples,
// in the order Honda wrote them.
inline const int32_t kTriples[] = {
    static_cast<int32_t>(0x21703200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SRS_COLLISION
    static_cast<int32_t>(0x21203202),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SRS_FAILURE
    static_cast<int32_t>(0x21203090),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_5),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CGW_NMFRAME
    static_cast<int32_t>(0x21413201),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EDR_VMAX
    static_cast<int32_t>(0x21703203),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BELT_STATUS
    static_cast<int32_t>(0x21703204),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SRS_PS_OCCUPIED
    static_cast<int32_t>(0x21703011),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_2),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TCU_TEL_MUTE
    static_cast<int32_t>(0x21403012),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_2),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ECL_CANCELDISP_REQ
    static_cast<int32_t>(0x2141B000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ACC_LKAS_STRG_SW_STATUS
    static_cast<int32_t>(0x2141B001),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LKAS_RDM_STATUS
    static_cast<int32_t>(0x2141B002),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BSI_STATUS
    static_cast<int32_t>(0x2141B003),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LSAEB_STATUS
    static_cast<int32_t>(0x2141B004),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_PKS_STATUS
    static_cast<int32_t>(0x2141B005),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ACC_CMBS_STATUS
    static_cast<int32_t>(0x2141B006),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_STATUS
    static_cast<int32_t>(0x2141B007),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LCCM_STATUS
    static_cast<int32_t>(0x2141B008),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ALCA_STATUS
    static_cast<int32_t>(0x2141B009),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_FCTW_STATUS
    static_cast<int32_t>(0x2140B020),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_C_RAIN
    static_cast<int32_t>(0x2140B021),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_C_FRWIPMTR_2
    static_cast<int32_t>(0x2140B040),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_LASTINPUT
    static_cast<int32_t>(0x2140B041),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_LASTINPUT
    static_cast<int32_t>(0x2140B042),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HSW_LASTINPUT
    static_cast<int32_t>(0x2141B043),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_PERSONAL_ACSET
    static_cast<int32_t>(0x2120B044),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_RAPID_HOT_ON
    static_cast<int32_t>(0x2120B045),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_RECOMMEND_ON
    static_cast<int32_t>(0x2540B046),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_STATE_FRFANAUTO
    static_cast<int32_t>(0x2540B047),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_STATE_MODEAUTO
    static_cast<int32_t>(0x2540B048),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_STATE_RECFRSAUTO
    static_cast<int32_t>(0x2540B049),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_STATE_HCSAUTO
    static_cast<int32_t>(0x2541B04A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_STATE_DR_AS_AC
    static_cast<int32_t>(0x2540B04B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_STATE_HCSCOOPERATION
    static_cast<int32_t>(0x2140B04C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_ACTIVE
    static_cast<int32_t>(0x2140B04D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_ACTIVE
    static_cast<int32_t>(0x2140B04E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HSW_ACTIVE
    static_cast<int32_t>(0x2141B04F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_FEATURE
    static_cast<int32_t>(0x2141B050),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HSW_FEATURE
    static_cast<int32_t>(0x2120B051),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_RAPID_COOL_ON
    static_cast<int32_t>(0x2141B052),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_MAX_COOL_FEATURE
    static_cast<int32_t>(0x2540B053),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_STATE_NOTIMER
    static_cast<int32_t>(0x2141B054),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_PERSONAL_ACSET_RR
    static_cast<int32_t>(0x2141B055),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_RR_FEATURE
    static_cast<int32_t>(0x2141B057),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_PERSONAL_ACSET_WITH_RR
    static_cast<int32_t>(0x2141B058),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_STATE_DR_AS_HIP
    static_cast<int32_t>(0x2140B059),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_ASIA_MODE
    static_cast<int32_t>(0x2140B05A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_ASIA_MODE_FEATURE
    static_cast<int32_t>(0x2140B0B0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_COLORMODE
    static_cast<int32_t>(0x2140B0C6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_COLORMODE_RGB
    static_cast<int32_t>(0x2141B0D9),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_THEME_COLOR_FADE
    static_cast<int32_t>(0x2141B0DA),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_THEME_COLOR_FADE_SET
    static_cast<int32_t>(0x2140B0C2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_COLORMODE_VC
    static_cast<int32_t>(0x2140B0B1),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_THEME_COLOR
    static_cast<int32_t>(0x2140B0C7),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_THEME_COLOR_RGB
    static_cast<int32_t>(0x2140B0B2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_THEME_COLOR_VC
    static_cast<int32_t>(0x2141B0B3),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_RECOMMEND_COLOR
    static_cast<int32_t>(0x2141B0B4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_COLOR_RGB
    static_cast<int32_t>(0x2140B0B6),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_COLOR_CHANGE
    static_cast<int32_t>(0x2140B0B7),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_COLOR_NEGATIVE_FB
    static_cast<int32_t>(0x2140B0B8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_ACCENT
    static_cast<int32_t>(0x2140B0C8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_BRI_ACCENT_RGB
    static_cast<int32_t>(0x2140B0B9),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_AMBIENCE
    static_cast<int32_t>(0x2140B0C9),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_BRI_AMBIENCE_RGB
    static_cast<int32_t>(0x2140B0BA),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_VOL_ACCENT
    static_cast<int32_t>(0x2141B0BB),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_VOL_AMBIENCE
    static_cast<int32_t>(0x2140B0BC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_FACTORY_RESET
    static_cast<int32_t>(0x2140B0BD),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_AMBIENT_REL
    static_cast<int32_t>(0x2140B0BE),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_AMBIENT_ONOFF
    static_cast<int32_t>(0x2140B0BF),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_AMBIENT_ABS
    static_cast<int32_t>(0x2140B0C0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_MESSAGE
    static_cast<int32_t>(0x2141B0C1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_PERSONAL_SET
    static_cast<int32_t>(0x2140B0C3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_AMBIENT_REL_VC
    static_cast<int32_t>(0x2140B0C4),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_BRI_AMBIENT_ABS_VC
    static_cast<int32_t>(0x2170B0C5),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_FAIL_RGB
    static_cast<int32_t>(0x2140B0CA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_LIGHTS_ILL_LINK
    static_cast<int32_t>(0x2140B0CB),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_NAV_MENU
    static_cast<int32_t>(0x2140B0CC),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LIGHTS_UNIT_TYPE
    static_cast<int32_t>(0x2141B0CD),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ROFMOD_THEME_COLOR
    static_cast<int32_t>(0x2141B0CE),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ROFMOD_BRI
    static_cast<int32_t>(0x2141B0CF),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ROFMOD_SETTING_FB
    static_cast<int32_t>(0x2141B060),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MID_DISPLAY_ID
    static_cast<int32_t>(0x2140B061),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_AVERAGE_SPEED
    static_cast<int32_t>(0x2140B062),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_ELAPSED_TIME
    static_cast<int32_t>(0x2141B063),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MID_IND_NORMAL
    static_cast<int32_t>(0x2140B064),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_CUSTOMIZEMODE
    static_cast<int32_t>(0x2170B066),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CUSTOMIZE_HPA_MET_MID1
    static_cast<int32_t>(0x2141B068),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CUSTOMIZE_HPA_MET_MID_HIDESHOW
    static_cast<int32_t>(0x2141B06B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MET_HPA_MID1
    static_cast<int32_t>(0x2141B06D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW1
    static_cast<int32_t>(0x2141B06E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW2
    static_cast<int32_t>(0x2160B071),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_AVERAGE_FUEL
    static_cast<int32_t>(0x2140B072),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_AVG_FUEL_SPEED_UNIT
    static_cast<int32_t>(0x2160B073),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_AVERAGE_FUEL_HISTORY
    static_cast<int32_t>(0x2160B074),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_AVERAGE_FUEL_HISTORY_1
    static_cast<int32_t>(0x2140B075),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_AVERAGE_FUEL_HISTORY_UNIT
    static_cast<int32_t>(0x2140B076),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_ATTENTION_LEVEL
    static_cast<int32_t>(0x2120B077),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_NOTIFY_PERSONAL_SETTING
    static_cast<int32_t>(0x2140B078),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_SMART_MAINT_US
    static_cast<int32_t>(0x2110B079),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_ITEM_CODE
    static_cast<int32_t>(0x2140B07A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_SET_MID_ILLUMI_SHIFT
    static_cast<int32_t>(0x2170B140),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CUSTOMIZE_SET_HUD_CONTENTS
    static_cast<int32_t>(0x2140B141),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_GET_HUD_CONTENTS
    static_cast<int32_t>(0x2170B142),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CUSTOMIZE_SET_HUD_SETTING
    static_cast<int32_t>(0x2141B143),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CUSTOMIZE_SET_HUD_HIDESHOW
    static_cast<int32_t>(0x2141B144),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_GET_HUD_SETTING
    static_cast<int32_t>(0x2141B145),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_GET_HUD_HIDESHOW
    static_cast<int32_t>(0x2140B146),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_GET_SET_HUD_ILLUMI
    static_cast<int32_t>(0x2140B147),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_GET_SET_HUD_POSITION
    static_cast<int32_t>(0x2140B148),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_GET_SET_HUD_ROTATION
    static_cast<int32_t>(0x2170B149),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CUSTOMIZE_PS_MET_MID
    static_cast<int32_t>(0x2170B14A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MET_PS_MID
    static_cast<int32_t>(0x2170B14B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CUSTOMIZE_SET_DID_SETTING
    static_cast<int32_t>(0x2170B14C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_GET_DID_SETTING
    static_cast<int32_t>(0x2140B200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_WACL_AUTH_STATUS
    static_cast<int32_t>(0x2140B201),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_WACL_SW_DISP_REQ
    static_cast<int32_t>(0x2140B202),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_DISPLAY_STATUS
    static_cast<int32_t>(0x2140B203),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_NAVI_REG_MODE
    static_cast<int32_t>(0x2141B204),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_NAVI_INTERFACE
    static_cast<int32_t>(0x2141B205),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_NAVI_CONTROLLER
    static_cast<int32_t>(0x2140B206),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_NAVI_PIN_ENABLE
    static_cast<int32_t>(0x2141B207),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_NAVI_PIN_INTERFACE
    static_cast<int32_t>(0x2141B208),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_NAVI_BIOENT_INTERFACE
    static_cast<int32_t>(0x2140B209),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_NAVI_DISPLAY_STATUS_RES
    static_cast<int32_t>(0x2140B20A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_NAVI_DR_WACL_SW
    static_cast<int32_t>(0x2140B20B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_NAVI_DR_WACL_CANCEL_SW
    static_cast<int32_t>(0x2141B20C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_NAVI_BIOENT_AUTH_MANAGER
    static_cast<int32_t>(0x2141B20D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOM_MENU_BIOENT_CONTROLLER
    static_cast<int32_t>(0x2141B20E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_BIOENT_CUSTOM_MENU_BIOENT_INTERFACE
    static_cast<int32_t>(0x2541B080),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_SEAT_MEMORY
    static_cast<int32_t>(0x2541B081),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_FOB_USERID
    static_cast<int32_t>(0x2541B082),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_USER_ID
    static_cast<int32_t>(0x2541B083),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SEAT_MEMORY_RESULT
    static_cast<int32_t>(0x2541B084),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SEAT_FOB_RECALL_STATUS
    static_cast<int32_t>(0x2541B085),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SEAT_MANUAL_STATUS
    static_cast<int32_t>(0x2541B086),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_DIGIKEY_USERID
    static_cast<int32_t>(0x2340F248),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_SUNSHADE_ACT
    static_cast<int32_t>(0x2340F249),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_SUNSHADE_LOC
    static_cast<int32_t>(0x2140B0A2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_SUNROOF_TILT_MOVE
    static_cast<int32_t>(0x2140B0A3),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_SUNROOF_TILT_POS
    static_cast<int32_t>(0x2320B0A4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WINDOW_STATE_ANTIPINCHI
    static_cast<int32_t>(0x2120B0A5),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SUNSHADE_STATE_ANTIPINCHI
    static_cast<int32_t>(0x2320B0A6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WINDOW_STATE_CONFLICT
    static_cast<int32_t>(0x2120B0A7),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SUNSHADE_STATE_CONFLICT
    static_cast<int32_t>(0x2120B0A8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WINDOW_STATE_VOICEACTOIN
    static_cast<int32_t>(0x2140B0A9),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_SUNROOF_SUNSHADE_MOVE
    static_cast<int32_t>(0x2120B0AA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WINDOW_PWTIMER
    static_cast<int32_t>(0x21202002),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_6), // HONDA_DIAG_DISPLAY_STATUS
    static_cast<int32_t>(0x21702003),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_BCAN_LIST_DATA
    static_cast<int32_t>(0x21202004),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_HARD_WIRE_BACKLT_SIGNAL
    static_cast<int32_t>(0x21202008),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_6), // HONDA_DIAG_DISPLAY_STATUS_FCAN
    static_cast<int32_t>(0x21702009),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_FCAN_LIST_DATA
    static_cast<int32_t>(0x21413082),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_VK_INFO
    static_cast<int32_t>(0x21413085),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DK_MANAGEMENT_RES
    static_cast<int32_t>(0x21403086),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DK_REGISTERD_KEY_INFO
    static_cast<int32_t>(0x21403087),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_DK_KEYID_SEARCH_REQ
    static_cast<int32_t>(0x21703088),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DK_REG_KEY_INFO
    static_cast<int32_t>(0x21403089),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DK_USER_LINK_RES
    static_cast<int32_t>(0x2140308A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DK_USER_UNLINK_RES
    static_cast<int32_t>(0x2140308B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DK_MANAGEMENT_DISP_REQ
    static_cast<int32_t>(0x2140308C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_DK_INFO_REQ
    static_cast<int32_t>(0x2141308D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_DK_MANAGEMENT_REQ
    static_cast<int32_t>(0x2141308E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_DK_USER_UNLINK_REQ
    static_cast<int32_t>(0x2140308F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_DK_LOGIN_USERID
    static_cast<int32_t>(0x21410A00),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_RANGE_VALUE
    static_cast<int32_t>(0x21410A01),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_EV_RANGE_VALUE
    static_cast<int32_t>(0x21400A0A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_METER_EV_RANGE
    static_cast<int32_t>(0x21700C05),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CAMERA_PARKSENS
    static_cast<int32_t>(0x21700C06),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CAMERA_BSI_CTM_STATUS
    static_cast<int32_t>(0x21200C23),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CAMERA_CTM_SW_STATUS
    static_cast<int32_t>(0x21700C24),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CAMERA_FCTW_MONI
    static_cast<int32_t>(0x21200C25),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_CAMERA_FCTW_SW_PUSH
    static_cast<int32_t>(0x21410100),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_FAN_SPEED
    static_cast<int32_t>(0x21410101),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_TEMPERATURE_VALUE
    static_cast<int32_t>(0x21400102),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_SYNC
    static_cast<int32_t>(0x21410103),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_MODE
    static_cast<int32_t>(0x21400104),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_AC_ON
    static_cast<int32_t>(0x21400105),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_RECIRC
    static_cast<int32_t>(0x23400106),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_DEFROSTER
    static_cast<int32_t>(0x21200107),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_SYSTEM_ON
    static_cast<int32_t>(0x21200108),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_SILENTMODE
    static_cast<int32_t>(0x21410109),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_HVAC_SEND_SUN_ANGLE
    static_cast<int32_t>(0x2141010A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_SUN_ANGLE
    static_cast<int32_t>(0x2141010B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_FEEDBACK
    static_cast<int32_t>(0x2140010C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_MAXCOOL_ON
    static_cast<int32_t>(0x2140010D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_PERSONAL_ON
    static_cast<int32_t>(0x2141010E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_HCS_FEEDBACK
    static_cast<int32_t>(0x2140010F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_ACVARIATION
    static_cast<int32_t>(0x21400110),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_LHRH_DISP
    static_cast<int32_t>(0x21410111),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_TEMPERATURE_UPDOWN
    static_cast<int32_t>(0x21400112),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_FAN_UPDOWN
    static_cast<int32_t>(0x21410113),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_AUTO_SET
    static_cast<int32_t>(0x21700114),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_SET_TOGGLE_OPERATION
    static_cast<int32_t>(0x21700115),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_SET_PARAM_OPERATION
    static_cast<int32_t>(0x21200118),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_ION
    static_cast<int32_t>(0x2140011A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_HEATEDMIRROR_FEATURE
    static_cast<int32_t>(0x2141011B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SFD_RECOM_TARGET_TEMP
    static_cast<int32_t>(0x2120011C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_AUTO_ON
    static_cast<int32_t>(0x2141011D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_CURRENT_TEMP
    static_cast<int32_t>(0x2120011E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_REAR_LOCK
    static_cast<int32_t>(0x2170011F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_HVAC_SET_PARAM_RR_OPERATION
    static_cast<int32_t>(0x21410121),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_RR_AUTO
    static_cast<int32_t>(0x21400122),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_HSW_STATE
    static_cast<int32_t>(0x2140012A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_VAR_FR
    static_cast<int32_t>(0x21400132),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ELT_FEATURE
    static_cast<int32_t>(0x21400136),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_ACTIVE_FR
    static_cast<int32_t>(0x21410123),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_HIP_STATE
    static_cast<int32_t>(0x21410129),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_EQUIP_FEATURE
    static_cast<int32_t>(0x21705418),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC
    static_cast<int32_t>(0x21705419),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET
    static_cast<int32_t>(0x21700120),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ELT_MODE_SET_OPERATION
    static_cast<int32_t>(0x21410124),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_ELT_MODE
    static_cast<int32_t>(0x21410125),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HCS_SEAT_AUTO
    static_cast<int32_t>(0x21400127),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_TEMPVARIATION
    static_cast<int32_t>(0x21410128),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_RR_FUNC_FEATURE
    static_cast<int32_t>(0x21410131),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_FR_AUTO
    static_cast<int32_t>(0x21410135),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ELT_STATE
    static_cast<int32_t>(0x21700200),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REQUEST
    static_cast<int32_t>(0x21700201),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_CUSTOMCHECK
    static_cast<int32_t>(0x21700202),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CUSTOM_GET_REQUEST
    static_cast<int32_t>(0x21700203),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CUSTOM_SET_REQUEST
    static_cast<int32_t>(0x21700204),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_CUSTOM_GET_RESPONSE
    static_cast<int32_t>(0x21700205),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_CUSTOM_SET_RESPONSE
    static_cast<int32_t>(0x21202100),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_BACKUP_INITIALIZE_FLAG
    static_cast<int32_t>(0x21102200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_INFO_VIN
    static_cast<int32_t>(0x2141500B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BSI_CTM_STATUS
    static_cast<int32_t>(0x2140500C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_UI_COLOR
    static_cast<int32_t>(0x21409200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_OUTSIDE_TEMPERATURE_10BIT
    static_cast<int32_t>(0x21402007),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_6), // HONDA_DIAG_INLINE_STATUS
    static_cast<int32_t>(0x2140200A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_USBBOX_STATUS
    static_cast<int32_t>(0x2140200B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_RADIO_MAIN_ANT_STATUS
    static_cast<int32_t>(0x2140200C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_RADIO_DAB_ANT_STATUS
    static_cast<int32_t>(0x2140200D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_RN_ANC_STATUS
    static_cast<int32_t>(0x2140200E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_RWC_STATUS
    static_cast<int32_t>(0x2140200F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_LWC_STATUS
    static_cast<int32_t>(0x21402010),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_MVC_STATUS
    static_cast<int32_t>(0x21402011),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_EXTAMP_STATUS
    static_cast<int32_t>(0x21402012),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_MIC_STATUS
    static_cast<int32_t>(0x21402013),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_ETC_STATUS
    static_cast<int32_t>(0x21412014),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_DTV_ANT_STATUS
    static_cast<int32_t>(0x21402015),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_GPS_ANT_STATUS
    static_cast<int32_t>(0x21402016),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_CENTER_DISPLAY_STATUS
    static_cast<int32_t>(0x21402017),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_XM_ANT_STATUS
    static_cast<int32_t>(0x21402018),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_CANFD_STATUS
    static_cast<int32_t>(0x21402019),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_PID_STATUS
    static_cast<int32_t>(0x2140201A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_AD_CAMERA_STATUS
    static_cast<int32_t>(0x2140201B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_IC_CAMERA_STATUS
    static_cast<int32_t>(0x21707100),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_MAS_WRITE_DRIVER_MODE
    static_cast<int32_t>(0x21709300),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DSAC_STATE_GET
    static_cast<int32_t>(0x2141A224),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_VEHICLE_STANDSTILL
    static_cast<int32_t>(0x2141A225),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GEAR_POSITION
    static_cast<int32_t>(0x2141C104),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_ELEVATION_PLOT_RECEIVE
    static_cast<int32_t>(0x2141201C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_RID_STATUS
    static_cast<int32_t>(0x2141201D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_RADIO_ANT_STATUS
    static_cast<int32_t>(0x2140201E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_6),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIAG_DVR_STATUS
    static_cast<int32_t>(0x21707101),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAS_READ_DRIVER_STATUS
    static_cast<int32_t>(0x21707102),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_MAS_WRITE_PASSENGER_MODE
    static_cast<int32_t>(0x21707103),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAS_READ_PASSENGER_STATUS
    static_cast<int32_t>(0x21405100),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_SW_STATUS_ONEP_SET
    static_cast<int32_t>(0x21405101),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_SW_STATUS_ONEP
    static_cast<int32_t>(0x21405102),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_CUSTOM_SNP_CRP_SET
    static_cast<int32_t>(0x21405103),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_CUSTOM_SNP_CRP
    static_cast<int32_t>(0x21405105),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_CUSTOM_SNP_DECPDL
    static_cast<int32_t>(0x21405108),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_DECPDL_SETENB_IND_REQ
    static_cast<int32_t>(0x21415109),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_HPA_ESB_SET
    static_cast<int32_t>(0x2141510A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_HPA_SNP_PREIG_STATE_SET
    static_cast<int32_t>(0x2140510D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_SW_STATUS_BHOLD_SET
    static_cast<int32_t>(0x21405119),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_VSA_OFF_SWITCH_DISPLAY
    static_cast<int32_t>(0x2140511E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_STATUS_SET
    static_cast<int32_t>(0x2140511F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_STATUS_CMBS_SET
    static_cast<int32_t>(0x21415121),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_STATUS_CMBS_DNY
    static_cast<int32_t>(0x21405122),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_DROWSY_SET
    static_cast<int32_t>(0x21405125),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_DIST_SET
    static_cast<int32_t>(0x21405123),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_DROWSY
    static_cast<int32_t>(0x21405126),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_DIST
    static_cast<int32_t>(0x21405124),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_DROWSY_DNY
    static_cast<int32_t>(0x21405127),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_DIST_DNY
    static_cast<int32_t>(0x21405128),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_EW_FUNC_SET
    static_cast<int32_t>(0x21405129),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_EW_FUNC
    static_cast<int32_t>(0x2140512A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_EW_FUNC_DNY
    static_cast<int32_t>(0x2140512B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_FCTW_SET
    static_cast<int32_t>(0x2140512C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_FCTW
    static_cast<int32_t>(0x2140512D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_FCTW_DNY
    static_cast<int32_t>(0x2140512E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_BSI_LCCM_SET
    static_cast<int32_t>(0x2140512F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_LCCM
    static_cast<int32_t>(0x21405130),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_LCCM_DNY
    static_cast<int32_t>(0x21405131),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_BSI_RANGE_SET
    static_cast<int32_t>(0x21405132),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_RANGE
    static_cast<int32_t>(0x21405133),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_RANGE_DNY
    static_cast<int32_t>(0x21405134),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_RDM_SET
    static_cast<int32_t>(0x21405135),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_RDM
    static_cast<int32_t>(0x21405136),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_RDM_DNY
    static_cast<int32_t>(0x21405120),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_STATUS_CMBS
    static_cast<int32_t>(0x21415137),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_FCTW_FAIL
    static_cast<int32_t>(0x21405138),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_RDM_FAIL
    static_cast<int32_t>(0x21405139),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_FAIL
    static_cast<int32_t>(0x2141513A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_EW_FAIL
    static_cast<int32_t>(0x2140513B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_CMBS_FAIL
    static_cast<int32_t>(0x2140513C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_CUSTOM_SNP_UPDW_SET
    static_cast<int32_t>(0x2140513D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_VSA_DA_PERMIT_STATUS
    static_cast<int32_t>(0x2140513E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_VSA_LAMP_STATUS_FOR_TFT
    static_cast<int32_t>(0x2140513F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_MID_LAMP_STATUS_VSA_OFF
    static_cast<int32_t>(0x21405140),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_VSA_BUZZER_STATUS
    static_cast<int32_t>(0x21405141),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AD_MAIN_DNY
    static_cast<int32_t>(0x21405142),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_CC_MODE_DNY
    static_cast<int32_t>(0x21405143),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_LIM_MODE_DNY
    static_cast<int32_t>(0x21405144),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_LKAS_ENABLEDNY
    static_cast<int32_t>(0x21405145),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AILD_RANGE_DNY
    static_cast<int32_t>(0x21405146),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AILD_ENABLE_DNY
    static_cast<int32_t>(0x21405147),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_DIST_DNY
    static_cast<int32_t>(0x21405148),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_CSA_DNY
    static_cast<int32_t>(0x21405149),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_BUZZER_ONOFF_DNY
    static_cast<int32_t>(0x2140514A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_IACC_ONOF_DNY
    static_cast<int32_t>(0x2140514B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_BLINK_AXEL_DNY
    static_cast<int32_t>(0x2140514C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_RESUME_ONOF_DNY
    static_cast<int32_t>(0x2140514D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_AXELMODE_DNY
    static_cast<int32_t>(0x2140514E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_SLA_MODE_WO_AUTO_DNY
    static_cast<int32_t>(0x2140514F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_SLA_MODE_W_AUTO_DNY_DNY
    static_cast<int32_t>(0x21405150),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_SLA_OFFSET_MPH_DNY
    static_cast<int32_t>(0x21405151),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ACC_SLA_START_SPEED_DNY
    static_cast<int32_t>(0x21415152),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADA_ONOFF_DNY
    static_cast<int32_t>(0x21405153),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADA_FUNC_DNY
    static_cast<int32_t>(0x21405154),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADA_LONINTENSITY_DNY
    static_cast<int32_t>(0x21405155),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADA_LONCURVE_DNY
    static_cast<int32_t>(0x21405156),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADA_LATINTENSITY_DNY
    static_cast<int32_t>(0x21405157),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AES_ONOFF_DNY
    static_cast<int32_t>(0x21405158),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AILD_HANDS_OFF_ALARM_DNY
    static_cast<int32_t>(0x21415159),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALCA_ONOFF_CUST_DNY
    static_cast<int32_t>(0x2140515A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALCA_GAP_SEARCH_CUST_DNY
    static_cast<int32_t>(0x2140515B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALCA_TURN_LEVER_CUST_DNY
    static_cast<int32_t>(0x2141515C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALCR_ONOFF_CUST_DNY
    static_cast<int32_t>(0x2141515D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALCR_ALC_ONOFF_CUST_DNY
    static_cast<int32_t>(0x2141515E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALC_ONOFF_CUST_DNY
    static_cast<int32_t>(0x2140515F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALC_PASS_CUST_DNY
    static_cast<int32_t>(0x21405160),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALC_NAVI_CUST_DNY
    static_cast<int32_t>(0x21405161),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALC_NAVI_NOTIF_START_DNY
    static_cast<int32_t>(0x21405162),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AMN_ONOFF_DNY
    static_cast<int32_t>(0x21405163),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AMN_NAV_TIMING_DNY
    static_cast<int32_t>(0x21405164),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AMN_HOV_ENABLE_DNY
    static_cast<int32_t>(0x21405165),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AMN_EXPRESS_ENABLE_DNY
    static_cast<int32_t>(0x21405166),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AMN_INTERRUPT_DISP_DNY
    static_cast<int32_t>(0x21405167),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADAS_CMBS_FCW_TIMING_DNY
    static_cast<int32_t>(0x21405168),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_DESS_CUST_DNY
    static_cast<int32_t>(0x21405169),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_EW_LV1_ONOFF_DNY
    static_cast<int32_t>(0x2140516A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_EW_ELATCH_ONOFF_DNY
    static_cast<int32_t>(0x2140516B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_EW_ELATCH_SENSE_DNY
    static_cast<int32_t>(0x2140516C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_EW_BUZZER_ONOFF_DNY
    static_cast<int32_t>(0x2140516D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_FCTW_ATT_DNY
    static_cast<int32_t>(0x2140516E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_LCCM_CUSTOM_DNY
    static_cast<int32_t>(0x2140516F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_BUZZER_VOLUME_DNY
    static_cast<int32_t>(0x21405170),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_2R_DNY
    static_cast<int32_t>(0x21405171),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_TRAILER_DNY
    static_cast<int32_t>(0x21405172),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_TRAILER_TYPE_DNY
    static_cast<int32_t>(0x21405173),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_TRAILER_WIDTH_DNY
    static_cast<int32_t>(0x21405174),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_TRAILER_LENGTH_DNY
    static_cast<int32_t>(0x21405175),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_ONOFF_DNY
    static_cast<int32_t>(0x21405176),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_CUST_DNY
    static_cast<int32_t>(0x21405177),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_RANGE_DNY
    static_cast<int32_t>(0x21405178),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_2R_DNY
    static_cast<int32_t>(0x21405179),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_DNY
    static_cast<int32_t>(0x2140517A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_TYPE_DNY
    static_cast<int32_t>(0x2140517B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_WIDTH_DNY
    static_cast<int32_t>(0x2140517C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_LENGTH_DNY
    static_cast<int32_t>(0x2140517D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_LKAS_BUZZER_DNY
    static_cast<int32_t>(0x2140517E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_PCDW_ONOFF_DNY
    static_cast<int32_t>(0x2140517F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_RDM_CUSTOM_WO_WARNONLY_DNY
    static_cast<int32_t>(0x21405180),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_RDM_CUSTOM_DNY
    static_cast<int32_t>(0x21405181),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_TSR_DISP_ONOFF_DNY
    static_cast<int32_t>(0x21405182),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_TSR_WARN_STATUS_DNY
    static_cast<int32_t>(0x21405183),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_TSR_WARN_KPH_DNY
    static_cast<int32_t>(0x21405184),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_TSR_WARN_MPH_DNY
    static_cast<int32_t>(0x21405185),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_TSR_SRBUZ_ONOFF_DNY
    static_cast<int32_t>(0x21405186),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADAS_AILD_FAIL
    static_cast<int32_t>(0x21415187),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ADAS_ACC_SPEED_FAIL
    static_cast<int32_t>(0x21415188),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_LKAS_ALC_FAIL
    static_cast<int32_t>(0x21415189),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_PCDW_FAIL
    static_cast<int32_t>(0x2140518A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_PKS_FAIL
    static_cast<int32_t>(0x2140518B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_LSAEB_FAIL
    static_cast<int32_t>(0x2140518C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_STATUS_ADA_SET
    static_cast<int32_t>(0x2140518D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_CDC_RESET
    static_cast<int32_t>(0x2140518E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_DAM_ALLOFF_SW_SET
    static_cast<int32_t>(0x2140518F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_DAM_ALLOFF_SW
    static_cast<int32_t>(0x21405190),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_BSI_TRAILER_SIZE_DISP_UNIT
    static_cast<int32_t>(0x21405191),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_E_BSI_TRAILER_SIZE_DISP_UNIT
    static_cast<int32_t>(0x21405192),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_PARKSR_PKS_AUTOJUDGE
    static_cast<int32_t>(0x21405193),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_PARKSR_LSAEB_AUTOJUDGE
    static_cast<int32_t>(0x21405194),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ACC_INFO_IND_ACCLSF_ENGAGE
    static_cast<int32_t>(0x21405195),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_AILD_ENABLE_SET
    static_cast<int32_t>(0x21405196),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_AILD_ENABLE
    static_cast<int32_t>(0x21405197),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_ALC_ONOFF_CUST_SET
    static_cast<int32_t>(0x21405198),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_ALC_ONOFF_CUST
    static_cast<int32_t>(0x21405199),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_E_BSI_CUST_SET
    static_cast<int32_t>(0x2140519A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_CUST
    static_cast<int32_t>(0x2140519B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_PKS_SET
    static_cast<int32_t>(0x2140519C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_PKS
    static_cast<int32_t>(0x2140519D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_LSAEB_SET
    static_cast<int32_t>(0x2140519E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_LSAEB
    static_cast<int32_t>(0x2140519F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_PKS_RR_STATUS_SET
    static_cast<int32_t>(0x214051A0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_PKS_RR_STATUS
    static_cast<int32_t>(0x214051A1),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_ONOFF
    static_cast<int32_t>(0x214051A2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_RANGE
    static_cast<int32_t>(0x214051A3),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_2R
    static_cast<int32_t>(0x214051A4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER
    static_cast<int32_t>(0x214051A5),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_TYPE
    static_cast<int32_t>(0x214051A6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_WIDTH
    static_cast<int32_t>(0x214051A7),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_LENGTH
    static_cast<int32_t>(0x214051A8),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_PS_ABH_SETTING_REQ
    static_cast<int32_t>(0x214051A9),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_RDM_MID_FAIL
    static_cast<int32_t>(0x214051AA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_BSI_SYSTEM_FAIL
    static_cast<int32_t>(0x21415200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_SOH
    static_cast<int32_t>(0x21405202),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_KINDNESSCOOL_STATUS
    static_cast<int32_t>(0x21405203),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_HIGHVOLT_BATTERY_KINDNESSCOOL_REQ
    static_cast<int32_t>(0x21405204),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_ENHANCEDCOOL_STATUS
    static_cast<int32_t>(0x21405205),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_HIGHVOLT_BATTERY_ENHANCEDCOOL_REQ
    static_cast<int32_t>(0x21405206),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_PRECOLWRM_STATUS
    static_cast<int32_t>(0x21405207),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_HIGHVOLT_BATTERY_PRECOLWRM_REQ
    static_cast<int32_t>(0x21405208),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_PRECOLWRM_INFO
    static_cast<int32_t>(0x21415209),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_ACC2
    static_cast<int32_t>(0x2141520A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_ENB
    static_cast<int32_t>(0x2141520B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HIGHVOLT_BATTERY_FAIL
    static_cast<int32_t>(0x2110F010),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_LT_IND_SETTING_REQ
    static_cast<int32_t>(0x2110F810),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_LT_IND_SETTING_RES
    static_cast<int32_t>(0x2110F011),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_AVAS_SETTING_REQ
    static_cast<int32_t>(0x2110F811),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_AVAS_SETTING_RES
    static_cast<int32_t>(0x2110F812),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_DISCHARGE_SETTING_LIMIT_STATUS
    static_cast<int32_t>(0x2110F013),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_CHARGE_CURRENT_LIMIT_REQ
    static_cast<int32_t>(0x2110F813),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_CHARGE_CURRENT_LIMIT_RES
    static_cast<int32_t>(0x2110F014),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_HOME_AWAY_STATE
    static_cast<int32_t>(0x2110F815),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_CANCEL_DISP_REQ
    static_cast<int32_t>(0x2110F015),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_CANCEL_REQ
    static_cast<int32_t>(0x2110F016),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_DISCHARGE_LIMIT_REQ
    static_cast<int32_t>(0x2110F816),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_DISCHARGE_LIMIT_RES
    static_cast<int32_t>(0x2110F017),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_CHARGE_LIMIT_REQ
    static_cast<int32_t>(0x2110F817),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_CHARGE_LIMIT_RES
    static_cast<int32_t>(0x2110F018),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_HOME_LOCATION_CDC_REQ
    static_cast<int32_t>(0x2110F819),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_HOME_LOCATION_CORE_REQ
    static_cast<int32_t>(0x2110F019),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_HOME_STATUS
    static_cast<int32_t>(0x2110F81A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_HOME_STATUS_RES
    static_cast<int32_t>(0x2110F01B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_USER_SETTING_REQ
    static_cast<int32_t>(0x2110F81C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_USER_SETTING_STATUS
    static_cast<int32_t>(0x2110F81D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_PLAN_STATUS
    static_cast<int32_t>(0x2110F81E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_NOTIFICATION_REQ
    static_cast<int32_t>(0x2110F81F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_ACTIVATION_STATUS
    static_cast<int32_t>(0x2110F020),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_SETTING_REQ
    static_cast<int32_t>(0x2110F820),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_SETTING_STATUS
    static_cast<int32_t>(0x2110F021),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_SCHEDULE_TYPE_REQ
    static_cast<int32_t>(0x2110F821),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_TIMER_CHARGER_SCHEDULE_TYPE_STATUS
    static_cast<int32_t>(0x2110F022),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_PNC_CERT_INSTALL_REQ
    static_cast<int32_t>(0x2110F822),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_PNC_CERT_INSTALL_RES
    static_cast<int32_t>(0x2110F823),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_PNC_CERT_INSTALL_STATUS
    static_cast<int32_t>(0x2110F024),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_PNC_USER_SETTING_REQ
    static_cast<int32_t>(0x2110F824),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_PNC_USER_SETTING_RES
    static_cast<int32_t>(0x2110F825),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_PNC_CERT_DEADLINE_INFO
    static_cast<int32_t>(0x2110520C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_METER_HOME_RESULT
    static_cast<int32_t>(0x2110520D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_METER_TMRCG_LIMIT
    static_cast<int32_t>(0x2110520E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_METER_TMRCG_DEPARTURE
    static_cast<int32_t>(0x2110520F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_METER_TMRCG_START
    static_cast<int32_t>(0x21105210),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_METER_TMRCG_MODE
    static_cast<int32_t>(0x21605211),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_CHARGE_LIMIT_AOSP_REQ
    static_cast<int32_t>(0x21615212),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_4), // HONDA_CHG_CHARGE_LIMIT_AOSP_RES
    static_cast<int32_t>(0x2110F830),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_RUN_OUT_OF_CHARGE
    static_cast<int32_t>(0x21705300),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_IN_CUSTOM_MODE
    static_cast<int32_t>(0x21405301),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_ONOFF_STATUS
    static_cast<int32_t>(0x21405302),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_ONOFF_REQ
    static_cast<int32_t>(0x21405303),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_IDS_COLLABO_STATUS
    static_cast<int32_t>(0x21405304),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_IDS_COLLABO_REQ
    static_cast<int32_t>(0x21405305),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_SOUND_TYPE_STATUS
    static_cast<int32_t>(0x21405306),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_SOUND_TYPE_REQ
    static_cast<int32_t>(0x21405307),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_VOLUME_STATUS
    static_cast<int32_t>(0x21405308),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_VOLUME_REQ
    static_cast<int32_t>(0x21405309),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_BALANCE_TYPE_ALL_STATUS
    static_cast<int32_t>(0x2140530A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_BALANCE_TYPE_ALL_REQ
    static_cast<int32_t>(0x2140530B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_BALANCE_TYPE_DR_STATUS
    static_cast<int32_t>(0x2140530C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_BALANCE_TYPE_DR_REQ
    static_cast<int32_t>(0x2140530D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_BALANCE_TYPE_FR_STATUS
    static_cast<int32_t>(0x2140530E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_BALANCE_TYPE_FR_REQ
    static_cast<int32_t>(0x2140530F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_BALANCE_TYPE_RR_STATUS
    static_cast<int32_t>(0x21405310),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_BALANCE_TYPE_RR_REQ
    static_cast<int32_t>(0x21405311),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_RESET_REQ
    static_cast<int32_t>(0x21415312),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_SOUND_TYPE_PRESET_STATUS
    static_cast<int32_t>(0x21415313),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_SOUND_TYPE_PRESET_REQ
    static_cast<int32_t>(0x21405314),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_SOUND_TYPE_DISPLAY
    static_cast<int32_t>(0x21405315),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_WARN_REQ_METER
    static_cast<int32_t>(0x21405316),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_DIAG_START
    static_cast<int32_t>(0x21405317),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_DIAG_COMPLETE
    static_cast<int32_t>(0x21405318),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_DIAG_RNANC_OFF
    static_cast<int32_t>(0x21405319),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_SOUND_TYPE_CHANGE_FLG
    static_cast<int32_t>(0x2140531A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_PS_INH
    static_cast<int32_t>(0x2170531B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EVS_BALANCE_STAT
    static_cast<int32_t>(0x2170531C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_EVS_BALANCE_STAT_SET
    static_cast<int32_t>(0x2140510F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_SW_STATUS_BHOLD_PAUSE_SET
    static_cast<int32_t>(0x21405110),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_SW_STATUS_BHOLD_PAUSE
    static_cast<int32_t>(0x21415111),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_POPUP_STATUS_BHOLD
    static_cast<int32_t>(0x21405112),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_PS_BHOLD_SET
    static_cast<int32_t>(0x2170542C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE
    static_cast<int32_t>(0x21707000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAD_READ_DRIVER_STATUS
    static_cast<int32_t>(0x21707001),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAD_READ_PASSENGER_STATUS
    static_cast<int32_t>(0x21204200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ICB_HIGH_TEMPERATURE
    static_cast<int32_t>(0x21403093),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_5),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EAT_TRANS_SPEED
    static_cast<int32_t>(0x21403094),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_5), // HONDA_SEND_CANNM_OTA
    static_cast<int32_t>(0x21503097),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_5),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIGITAL_MARKING
    static_cast<int32_t>(0x21203098),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_5),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LET_CONNECT
    static_cast<int32_t>(0x21410800),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_METER_CLOCK_DISPLAY
    static_cast<int32_t>(0x21410801),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_MVC_CLOCK_DATA
    static_cast<int32_t>(0x21100802),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_METER_TM_DISPLAYTIME
    static_cast<int32_t>(0x21400138),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_LIMITDISP
    static_cast<int32_t>(0x21400139),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_PM_FEATURE
    static_cast<int32_t>(0x2140013A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_PM_INDENSITY
    static_cast<int32_t>(0x2140013B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_CLEANAIR_STATE
    static_cast<int32_t>(0x2140013C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_HVAC_NAVI_STATUS
    static_cast<int32_t>(0x2140013D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_ION_VARIATION
    static_cast<int32_t>(0x2140013E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_LEAVINGAC_STARTUP
    static_cast<int32_t>(0x2110F040),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_AC_SETTING_PCC
    static_cast<int32_t>(0x2110F041),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_IVI_REQ_ACSETTING_PREAC
    static_cast<int32_t>(0x2110F841),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_CORE_RES_ACSETTING_PREAC
    static_cast<int32_t>(0x2110F042),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_IVI_REQ_ACSETTING_LEAVINGAC
    static_cast<int32_t>(0x2110F842),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_CORE_RES_ACSETTING_LEAVINGAC
    static_cast<int32_t>(0x2110013F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_METER_TMRAC_ONOFF
    static_cast<int32_t>(0x21400140),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_DEICER_EQUIP_INFO
    static_cast<int32_t>(0x21400141),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_REAR_DEF_EQUIP_INFO
    static_cast<int32_t>(0x21400142),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HVAC_GET_DEICER
    static_cast<int32_t>(0x21400143),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_HVAC), // HONDA_HVAC_SET_DEICER_SW
    static_cast<int32_t>(0x21410A02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_AVG_FUEL_CURRENT
    static_cast<int32_t>(0x21410A05),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_DISPLAY_A
    static_cast<int32_t>(0x21410A06),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_DISPLAY_B
    static_cast<int32_t>(0x21100A03),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_AVG_FUEL_UNIT_DISPLAY
    static_cast<int32_t>(0x21100A04),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AVG_FUEL_UNIT_DISPLAY
    static_cast<int32_t>(0x21400A07),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_RANGE_ACON
    static_cast<int32_t>(0x21400A08),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_CLIMATEOFF_RANGE
    static_cast<int32_t>(0x21400A09),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRIP_ACON_JUDGE
    static_cast<int32_t>(0x21100A1A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CRUISING_DISTANCE_DISPLAY
    static_cast<int32_t>(0x21100A1B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CRSNGDIST_UNIT_DISPLAY
    static_cast<int32_t>(0x21410A1C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_RANGE_TOTAL
    static_cast<int32_t>(0x21700206),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IN_CUSTOM_MODE
    static_cast<int32_t>(0x21700207),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DWS_INIT_REQUEST
    static_cast<int32_t>(0x21700208),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DWS_INIT_REQUEST_RECEIVED
    static_cast<int32_t>(0x2170020F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_RDMS_SET
    static_cast<int32_t>(0x21700210),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_RDMS
    static_cast<int32_t>(0x21700213),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IACC_SETUP
    static_cast<int32_t>(0x21700214),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IACC_SETUP_SET
    static_cast<int32_t>(0x21700217),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REV_MATCH
    static_cast<int32_t>(0x21700218),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REV_MATCH_SET
    static_cast<int32_t>(0x21700219),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HSS
    static_cast<int32_t>(0x2170021B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADB
    static_cast<int32_t>(0x2170021A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_HSS_ADB_SET
    static_cast<int32_t>(0x21700235),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TSR_SRBUZ
    static_cast<int32_t>(0x21700236),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TSR_SRBUZ_SET
    static_cast<int32_t>(0x2170023D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING
    static_cast<int32_t>(0x2170023E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING_SET
    static_cast<int32_t>(0x2170023F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DMC_DIST_SETTING
    static_cast<int32_t>(0x21700240),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DMC_DIST_SETTING_SET
    static_cast<int32_t>(0x21700247),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AILD_ALARM_CUST
    static_cast<int32_t>(0x21700248),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_AILD_ALARM_CUST_SET
    static_cast<int32_t>(0x21700249),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IN_CUSTOM_MODE_F
    static_cast<int32_t>(0x2170024A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DEFAULT_REQ
    static_cast<int32_t>(0x2170024B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_GAUGE_PATTERN
    static_cast<int32_t>(0x2170024C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_GAUGE_PATTERN_SET
    static_cast<int32_t>(0x2170024D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WARNING_MSG
    static_cast<int32_t>(0x2170024E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_WARNING_MSG_SET
    static_cast<int32_t>(0x2170024F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EXTEMP_DISP_C
    static_cast<int32_t>(0x21700250),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET
    static_cast<int32_t>(0x21700251),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EXTEMP_DISP_F
    static_cast<int32_t>(0x21700252),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET
    static_cast<int32_t>(0x21700253),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MTGEAR_DISP
    static_cast<int32_t>(0x21700254),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_MTGEAR_DISP_SET
    static_cast<int32_t>(0x21700255),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPA_RESET_GAS
    static_cast<int32_t>(0x21700256),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET
    static_cast<int32_t>(0x21700257),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV
    static_cast<int32_t>(0x21700258),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET
    static_cast<int32_t>(0x21700259),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPA_RESET_BEV
    static_cast<int32_t>(0x2170025A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET
    static_cast<int32_t>(0x2170025B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPA_RESET_FCV
    static_cast<int32_t>(0x2170025C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET
    static_cast<int32_t>(0x2170025D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPB_RESET_GAS
    static_cast<int32_t>(0x2170025E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET
    static_cast<int32_t>(0x2170025F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV
    static_cast<int32_t>(0x21700260),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET
    static_cast<int32_t>(0x21700261),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPB_RESET_BEV
    static_cast<int32_t>(0x21700262),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET
    static_cast<int32_t>(0x21700263),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRIPB_RESET_FCV
    static_cast<int32_t>(0x21700264),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET
    static_cast<int32_t>(0x21700265),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALARM_VOL
    static_cast<int32_t>(0x21700266),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ALARM_VOL_SET
    static_cast<int32_t>(0x21700267),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REVERSE_ALARM
    static_cast<int32_t>(0x21700268),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REVERSE_ALARM_SET
    static_cast<int32_t>(0x21700269),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REV_INDICATOR
    static_cast<int32_t>(0x2170026A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REV_INDICATOR_SET
    static_cast<int32_t>(0x2170026B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AMBIENT_METER
    static_cast<int32_t>(0x2170026C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_AMBIENT_METER_SET
    static_cast<int32_t>(0x2170026D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE
    static_cast<int32_t>(0x2170026E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET
    static_cast<int32_t>(0x2170026F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TBT_DISPLAY
    static_cast<int32_t>(0x21700270),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TBT_DISPLAY_SET
    static_cast<int32_t>(0x21700271),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REARSEAT_REMINDER
    static_cast<int32_t>(0x21700272),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET
    static_cast<int32_t>(0x21700273),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY
    static_cast<int32_t>(0x21700274),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET
    static_cast<int32_t>(0x21700275),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TIREANGLE_MONITOR
    static_cast<int32_t>(0x21700276),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET
    static_cast<int32_t>(0x21700277),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DRIVE_UNIT
    static_cast<int32_t>(0x21700278),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DRIVE_UNIT_SET
    static_cast<int32_t>(0x21700279),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM
    static_cast<int32_t>(0x2170027A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET
    static_cast<int32_t>(0x2170027B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM
    static_cast<int32_t>(0x2170027C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET
    static_cast<int32_t>(0x2170027D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LANGUAGE_EU
    static_cast<int32_t>(0x2170027E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_LANGUAGE_EU_SET
    static_cast<int32_t>(0x2170027F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LANGUAGE_US
    static_cast<int32_t>(0x21700280),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_LANGUAGE_US_SET
    static_cast<int32_t>(0x21700281),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LANGUAGE_CN
    static_cast<int32_t>(0x21700282),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_LANGUAGE_CN_SET
    static_cast<int32_t>(0x21700283),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LANGUAGE_PT
    static_cast<int32_t>(0x21700284),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_LANGUAGE_PT_SET
    static_cast<int32_t>(0x21700285),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LANGUAGE_KR
    static_cast<int32_t>(0x21700286),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_LANGUAGE_KR_SET
    static_cast<int32_t>(0x21700287),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3
    static_cast<int32_t>(0x21700288),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET
    static_cast<int32_t>(0x21700289),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD
    static_cast<int32_t>(0x2170028A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET
    static_cast<int32_t>(0x2170028B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD
    static_cast<int32_t>(0x2170028C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET
    static_cast<int32_t>(0x2170028D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD
    static_cast<int32_t>(0x2170028E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD_SET
    static_cast<int32_t>(0x2170028F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD
    static_cast<int32_t>(0x21700290),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET
    static_cast<int32_t>(0x21700291),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD
    static_cast<int32_t>(0x21700292),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET
    static_cast<int32_t>(0x21700293),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TRAIL_GAUGE
    static_cast<int32_t>(0x21700294),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TRAIL_GAUGE_SET
    static_cast<int32_t>(0x21700295),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HUD_CONTENTS
    static_cast<int32_t>(0x21700296),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_HUD_CONTENTS_SET
    static_cast<int32_t>(0x21700297),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DID_CONTENTS
    static_cast<int32_t>(0x21700298),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DID_CONTENTS_SET
    static_cast<int32_t>(0x21700299),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TBT_DISPLAY_DID
    static_cast<int32_t>(0x2170029A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170029B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AMN_DISPLAY_DID
    static_cast<int32_t>(0x2170029C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170029D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID
    static_cast<int32_t>(0x2170029E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170029F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HFL_DISPLAY_DID
    static_cast<int32_t>(0x21700600),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700601),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SR_DISPLAY_DID
    static_cast<int32_t>(0x21700602),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700603),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SMS_DISPLAY_DID
    static_cast<int32_t>(0x21700604),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700605),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID
    static_cast<int32_t>(0x21700606),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET
    static_cast<int32_t>(0x21700607),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HUD_TBT_EXST
    static_cast<int32_t>(0x21700608),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HUD_ADAS_EXST
    static_cast<int32_t>(0x21700609),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HUD_SPDTSR_EXST
    static_cast<int32_t>(0x2170060A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HUD_SPEED_EXST
    static_cast<int32_t>(0x2170060B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HUD_DETAIL_EXST
    static_cast<int32_t>(0x2170060C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_VOL_DISPLAY_DID
    static_cast<int32_t>(0x2170060D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET
    static_cast<int32_t>(0x2170060E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DID_SPEED_ENABLE
    static_cast<int32_t>(0x21700300),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_MAINT_RESET_MODE
    static_cast<int32_t>(0x21700301),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_MAINT_RESET_REQ
    static_cast<int32_t>(0x21700302),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAINT_INFO
    static_cast<int32_t>(0x21700304),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAINT_SUBMAINT
    static_cast<int32_t>(0x21410305),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAINT_TIMING
    static_cast<int32_t>(0x21700306),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAINT_ITEM_APPLIED
    static_cast<int32_t>(0x21700307),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAINT_RESULT
    static_cast<int32_t>(0x21200308),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HUD_INFO
    static_cast<int32_t>(0x21700225),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PEAEMG
    static_cast<int32_t>(0x21700226),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PEAEMG_SET
    static_cast<int32_t>(0x2170022F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PKS_RR
    static_cast<int32_t>(0x21700230),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PKS_RR_SET
    static_cast<int32_t>(0x21700231),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EAS_PH
    static_cast<int32_t>(0x21700232),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EAS_PH_SET
    static_cast<int32_t>(0x21700233),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EAS_LC
    static_cast<int32_t>(0x21700234),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EAS_LC_SET
    static_cast<int32_t>(0x214002F1),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_OPERATION_MODE
    static_cast<int32_t>(0x214002F2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_DISP_SOC_SEG
    static_cast<int32_t>(0x214002F4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_DRIVE_MODE
    static_cast<int32_t>(0x214002F5),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_EAWD_MODE
    static_cast<int32_t>(0x214002F6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_AWDTRC_SEG
    static_cast<int32_t>(0x214002F7),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_AWDSMU_SEG
    static_cast<int32_t>(0x214002F8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_AWDDRIVERVS_STUTS
    static_cast<int32_t>(0x214002F9),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_EQUIP_JUDG
    static_cast<int32_t>(0x214002FB),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_MG_ZAN_MID
    static_cast<int32_t>(0x214002FC),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_DISP_SOC_SEG_COREE
    static_cast<int32_t>(0x214002FA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_E4WD_FLOW_STATUS
    static_cast<int32_t>(0x21400702),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ILLUMI_AID_ENABLE
    static_cast<int32_t>(0x21400703),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ILLUMI_AID_MASTER
    static_cast<int32_t>(0x21410704),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ILLUMI_METER_ILL_STATUS_CANCEL
    static_cast<int32_t>(0x21410705),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ILLUMI_METER_ILL_STEP
    static_cast<int32_t>(0x21400706),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY
    static_cast<int32_t>(0x2141A000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AT
    static_cast<int32_t>(0x2141A001),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ESL_WHEEL
    static_cast<int32_t>(0x2141A002),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MAINTENANCE
    static_cast<int32_t>(0x2141A004),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_VSPNE
    static_cast<int32_t>(0x21415004),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_STR_ANGLE
    static_cast<int32_t>(0x21415005),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_YAW1
    static_cast<int32_t>(0x2141A009),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_YAW1_WRITE
    static_cast<int32_t>(0x21415001),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SRS_G
    static_cast<int32_t>(0x21415007),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_SRS_G_WRITE
    static_cast<int32_t>(0x21415008),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_TRIP_NORESET_REQ
    static_cast<int32_t>(0x21415002),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BRAKE_INFO
    static_cast<int32_t>(0x21415003),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AP_ABS_VSA_INFO
    static_cast<int32_t>(0x21419000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IND_FAIL1
    static_cast<int32_t>(0x21709001),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IND_FAIL2
    static_cast<int32_t>(0x21709002),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDLING_STOP
    static_cast<int32_t>(0x21409003),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENGINE_ATMOSPHERIC_PRESSURE
    static_cast<int32_t>(0x21709004),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENGINE_COOLANT_TEMPERATURE
    static_cast<int32_t>(0x21709005),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EV_REMAINING_BATTERY_CAPACITY
    static_cast<int32_t>(0x21419006),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MET_PHONE2
    static_cast<int32_t>(0x21409007),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_EXPECTED_CHARGING_COMPLETION_TIME
    static_cast<int32_t>(0x21419008),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_4),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MET_TCU2
    static_cast<int32_t>(0x21419010),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_GW_2
    static_cast<int32_t>(0x21409011),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_GW_3
    static_cast<int32_t>(0x21419012),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ODO_TRIP
    static_cast<int32_t>(0x21709013),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SEATBELT
    static_cast<int32_t>(0x21419014),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SRS
    static_cast<int32_t>(0x21419015),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRICOM1
    static_cast<int32_t>(0x21419016),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRICOM6
    static_cast<int32_t>(0x21419017),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_VSPNE_ECON_EV
    static_cast<int32_t>(0x21419018),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IGNITION_CYCLE_COUNT
    static_cast<int32_t>(0x2141B0D1),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ROFMOD_ROOMLIGHT
    static_cast<int32_t>(0x2141B0D2),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_ROOMLIGHT_SET
    static_cast<int32_t>(0x2141B0D3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_THEME_COLOR_SET
    static_cast<int32_t>(0x2141B0D4),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_BRI_SET
    static_cast<int32_t>(0x2141B0D5),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_SETTING_FB_SET
    static_cast<int32_t>(0x2141B0D6),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_BRI_VOL_SET
    static_cast<int32_t>(0x2140B0D7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_ROFMOD_DRIVEDROWSINESS_SET
    static_cast<int32_t>(0x2140B0D8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ROFMOD_AUTOJUDGE
    static_cast<int32_t>(0x2140C000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ADAS_ALC_MESSAGE_READ
    static_cast<int32_t>(0x2140C001),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ADAS_MAP_VERSION_READ
    static_cast<int32_t>(0x2120C002),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ADAS_MAP_AVAILABLE_READ
    static_cast<int32_t>(0x21700400),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDS_REQ_ANSBACK
    static_cast<int32_t>(0x21700423),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDS_REQ_MID
    static_cast<int32_t>(0x21700427),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_IDS_HPA_MEMMODE
    static_cast<int32_t>(0x21700428),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDS_HPA_SETTING_ANSBACK
    static_cast<int32_t>(0x21700442),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_IDS_HPA_ALL_SET
    static_cast<int32_t>(0x21700429),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_IDS_DRVREQ_IDS_MODE
    static_cast<int32_t>(0x2170042B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDS_CHANGE_DISABLE_REQ
    static_cast<int32_t>(0x2170042E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_AWD_SET
    static_cast<int32_t>(0x2170042F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_AWD
    static_cast<int32_t>(0x21400430),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_SETTING_STATUS2
    static_cast<int32_t>(0x21400431),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_RESET2
    static_cast<int32_t>(0x21400432),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_RESET_STATUS2
    static_cast<int32_t>(0x21400433),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_ENGINE2_SET
    static_cast<int32_t>(0x21400434),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_STEERING2_SET
    static_cast<int32_t>(0x21400435),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET
    static_cast<int32_t>(0x21400436),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_AWD2_SET
    static_cast<int32_t>(0x21400437),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_PTSOUND2_SET
    static_cast<int32_t>(0x21400438),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_ENGINE2
    static_cast<int32_t>(0x21400439),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_SUSPENSION2
    static_cast<int32_t>(0x2140043A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_STEERING2
    static_cast<int32_t>(0x2140043B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_PTSOUND2
    static_cast<int32_t>(0x2140043C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_AWD2
    static_cast<int32_t>(0x2140043D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT
    static_cast<int32_t>(0x2140043E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT
    static_cast<int32_t>(0x2140043F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_INITMODE
    static_cast<int32_t>(0x21400440),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDS_HARD_SW_STATUS
    static_cast<int32_t>(0x21700441),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP
    static_cast<int32_t>(0x21104300),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_SUPPORTED_LANGUAGES_READ
    static_cast<int32_t>(0x21104301),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_LANGUAGE_READ
    static_cast<int32_t>(0x21104302),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_METER_LANGUAGE_SEND_REQUEST
    static_cast<int32_t>(0x21204303),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_LANGUAGE_RECEIVE_RESPONSE
    static_cast<int32_t>(0x21200401),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_IDS_RES_ANSBACK_SET
    static_cast<int32_t>(0x21200402),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_IDS_CUSTOMIZE_SET
    static_cast<int32_t>(0x21700403),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDS_REQ_DISP_CUSTOMIZE
    static_cast<int32_t>(0x21700404),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_IDS_DISP_CUSTOMIZE_SET
    static_cast<int32_t>(0x21700405),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IDS_SYSTEM_STATUS
    static_cast<int32_t>(0x21700406),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE
    static_cast<int32_t>(0x2120041F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_ENABLE_LIGHTING
    static_cast<int32_t>(0x21700422),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP
    static_cast<int32_t>(0x21700407),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_ENGINE
    static_cast<int32_t>(0x21700408),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_SUSPENSION
    static_cast<int32_t>(0x21700409),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_STEERING
    static_cast<int32_t>(0x2170040A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_GAUGE
    static_cast<int32_t>(0x2170040B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_IDLESTOP
    static_cast<int32_t>(0x2170040C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_REVMATCH
    static_cast<int32_t>(0x2170040D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_PTSOUND
    static_cast<int32_t>(0x2170040F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_ACC
    static_cast<int32_t>(0x21700420),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_LIGHTING
    static_cast<int32_t>(0x21700410),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_ENGINE_SET
    static_cast<int32_t>(0x21700411),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_SUSPENSION_SET
    static_cast<int32_t>(0x21700412),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_STEERING_SET
    static_cast<int32_t>(0x21700413),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_GAUGE_SET
    static_cast<int32_t>(0x21700414),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_IDLESTOP_SET
    static_cast<int32_t>(0x21700415),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_REVMATCH_SET
    static_cast<int32_t>(0x21700416),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_PTSOUND_SET
    static_cast<int32_t>(0x21700417),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_ACC_SET
    static_cast<int32_t>(0x21700421),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_LIGHTING_SET
    static_cast<int32_t>(0x2170041E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_ALL_SET
    static_cast<int32_t>(0x21700418),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_SETTING_STATUS
    static_cast<int32_t>(0x21700419),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_ENABLE
    static_cast<int32_t>(0x2120041A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_IDS_RESET
    static_cast<int32_t>(0x2170041B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IDS_RESET_STATUS
    static_cast<int32_t>(0x2120041C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DISP_VEH_SETTING
    static_cast<int32_t>(0x2120041D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DISP_SYS_SETTING
    static_cast<int32_t>(0x21415000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ADAS_APP_DATA
    static_cast<int32_t>(0x2141A005),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WIPSW_BCM
    static_cast<int32_t>(0x2141500A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ADAS_STATUS
    static_cast<int32_t>(0x21700500),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_7), // HONDA_SAFETY_CONFIG_TX_BSI
    static_cast<int32_t>(0x21700501),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAFETY_CONFIG_RX_BSI
    static_cast<int32_t>(0x21700502),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_7), // HONDA_SAFETY_CONFIG_TX_CMBS
    static_cast<int32_t>(0x21700503),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAFETY_CONFIG_RX_CMBS
    static_cast<int32_t>(0x21700504),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_7), // HONDA_SAFETY_CONFIG_TX_RDM
    static_cast<int32_t>(0x21700505),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAFETY_CONFIG_RX_RDM
    static_cast<int32_t>(0x21700506),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_7), // HONDA_SAFETY_CONFIG_TX_PKSWB
    static_cast<int32_t>(0x21700507),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAFETY_CONFIG_RX_PKSWB
    static_cast<int32_t>(0x21700508),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_7), // HONDA_SAFETY_CONFIG_TX_PKS
    static_cast<int32_t>(0x21700509),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAFETY_CONFIG_RX_PKS
    static_cast<int32_t>(0x2170050A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_7), // HONDA_SAFETY_CONFIG_TX_VSA
    static_cast<int32_t>(0x2170050B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SAFETY_CONFIG_RX_VSA
    static_cast<int32_t>(0x2141A200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_POWER_WINDOW_STATUS
    static_cast<int32_t>(0x2141A201),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_EPS_INFO
    static_cast<int32_t>(0x2141A203),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ATF_INDICATOR
    static_cast<int32_t>(0x2141A204),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BCMSW_STATUS
    static_cast<int32_t>(0x2141A205),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BELT_REMINDER
    static_cast<int32_t>(0x2141A206),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIM_STATUS
    static_cast<int32_t>(0x2141A207),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_BIS_STATUS
    static_cast<int32_t>(0x2141A209),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CLUTCH_PEDAL
    static_cast<int32_t>(0x2141A20B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DOORLOCK_STATUS
    static_cast<int32_t>(0x2141A20C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENGINE_HOOD
    static_cast<int32_t>(0x2141A20D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENGINE_STATUS
    static_cast<int32_t>(0x2141A20E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IND_NORMAL
    static_cast<int32_t>(0x2141A20F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MODE_INFO
    static_cast<int32_t>(0x2141A210),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_OUTTEMP
    static_cast<int32_t>(0x2140A300),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_UXS_RR_HW_SW_GET
    static_cast<int32_t>(0x2170A400),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_SCREEN_STATUS_WRITE
    static_cast<int32_t>(0x2170A401),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_TRANS_REQ_READ
    static_cast<int32_t>(0x2170A402),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_INACTIVE_STATUS_READ
    static_cast<int32_t>(0x2170A403),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_OPERATION_RESTRICT_STATUS_WRITE
    static_cast<int32_t>(0x2170A404),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_PLAY_RESTRICT_STATUS_WRITE
    static_cast<int32_t>(0x2141A405),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_OPERATION_STATUS_WRITE
    static_cast<int32_t>(0x2170A406),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_EXPORT_STATUS_READ
    static_cast<int32_t>(0x2170A407),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_EXPORT_CANCEL_WRITE
    static_cast<int32_t>(0x2170A408),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_LINK_STATUS_READ
    static_cast<int32_t>(0x2170A409),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_FAILURE_READ
    static_cast<int32_t>(0x2170A40A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_BUZZER_OPERATION_READ
    static_cast<int32_t>(0x2170A40B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_NG_BUZZER_OPERATION_READ
    static_cast<int32_t>(0x2141A40C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_GPS_POS_WRITE
    static_cast<int32_t>(0x2170A40D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_FR_RESOLUTION_WRITE
    static_cast<int32_t>(0x2170A40E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_FR_RESOLUTION_READ
    static_cast<int32_t>(0x2170A40F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_REC_TIME_WRITE
    static_cast<int32_t>(0x2170A410),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_REC_TIME_READ
    static_cast<int32_t>(0x2170A411),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_G_SENSOR_WRITE
    static_cast<int32_t>(0x2170A412),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_G_SENSOR_READ
    static_cast<int32_t>(0x2170A413),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_REC_ON_OFF_WRITE
    static_cast<int32_t>(0x2170A414),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_REC_ON_OFF_READ
    static_cast<int32_t>(0x2170A415),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_REQ_AUDIO_WRITE
    static_cast<int32_t>(0x2170A416),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_REQ_AUDIO_READ
    static_cast<int32_t>(0x2170A417),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_NOTICE_WRITE
    static_cast<int32_t>(0x2170A418),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_NOTICE_READ
    static_cast<int32_t>(0x2170A419),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_SD_INIT_WRITE
    static_cast<int32_t>(0x2170A41A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DVR_SD_INIT_READ
    static_cast<int32_t>(0x2170A41B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DVR_FDR_WRITE
    static_cast<int32_t>(0x2141A211),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SRS_SENSOR_STATUS
    static_cast<int32_t>(0x2141A226),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_SRS_SENSOR_STATUS_WRITE
    static_cast<int32_t>(0x2141A213),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TRAFFIC_SIGN
    static_cast<int32_t>(0x2141A215),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ADAS_APP_COMSTATUS
    static_cast<int32_t>(0x2141A216),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HEADLIGHT_SW
    static_cast<int32_t>(0x2141A217),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CRUISE_STATUS
    static_cast<int32_t>(0x2141A218),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DISTANCE_TRAVELLED
    static_cast<int32_t>(0x2640A21A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DOOR_POS
    static_cast<int32_t>(0x2141A21B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_HVAC),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_OUTTEMP_UNIT
    static_cast<int32_t>(0x21700309),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_HDS_CONNECT
    static_cast<int32_t>(0x21700315),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK
    static_cast<int32_t>(0x21700316),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET
    static_cast<int32_t>(0x21700317),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE
    static_cast<int32_t>(0x21700318),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET
    static_cast<int32_t>(0x21700319),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO
    static_cast<int32_t>(0x2170031A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET
    static_cast<int32_t>(0x2170031B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO
    static_cast<int32_t>(0x2170031C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET
    static_cast<int32_t>(0x2170031F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SECURITY_ANSWER
    static_cast<int32_t>(0x21700320),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SECURITY_ANSWER_SET
    static_cast<int32_t>(0x21700321),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_KEYLESS_RELOCK
    static_cast<int32_t>(0x21700322),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET
    static_cast<int32_t>(0x21700323),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_INTERIOR_LIGHT
    static_cast<int32_t>(0x21700324),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET
    static_cast<int32_t>(0x21700325),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_FRONT_AUTO
    static_cast<int32_t>(0x21700326),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_FRONT_AUTO_SET
    static_cast<int32_t>(0x21700327),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_FRONT_SPEED
    static_cast<int32_t>(0x21700328),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_FRONT_SPEED_SET
    static_cast<int32_t>(0x21700329),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_FRONT_WASHER
    static_cast<int32_t>(0x2170032A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_FRONT_WASHER_SET
    static_cast<int32_t>(0x2170032B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_FRONT_START
    static_cast<int32_t>(0x2170032C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_FRONT_START_SET
    static_cast<int32_t>(0x2170032D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REAR_START
    static_cast<int32_t>(0x2170032E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REAR_START_SET
    static_cast<int32_t>(0x2170032F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REAR_WASHER
    static_cast<int32_t>(0x21700330),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REAR_WASHER_SET
    static_cast<int32_t>(0x21700331),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REAR_REVERSE
    static_cast<int32_t>(0x21700332),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REAR_REVERSE_SET
    static_cast<int32_t>(0x21700333),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SECURITY
    static_cast<int32_t>(0x21700334),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SECURITY_SET
    static_cast<int32_t>(0x21700335),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL
    static_cast<int32_t>(0x21700336),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET
    static_cast<int32_t>(0x21700337),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA
    static_cast<int32_t>(0x21700338),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET
    static_cast<int32_t>(0x21700339),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AUTO_POWER
    static_cast<int32_t>(0x2170033A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_8), // HONDA_CUSTOMIZE_AUTO_POWER_SET
    static_cast<int32_t>(0x2170033B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_RAIN_SENSOR
    static_cast<int32_t>(0x2170033C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_RAIN_SENSOR_SET
    static_cast<int32_t>(0x2170033D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WINTER_MODE
    static_cast<int32_t>(0x2170033E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_WINTER_MODE_SET
    static_cast<int32_t>(0x2140033F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_WIP_MAINTENANCE_MODE
    static_cast<int32_t>(0x21400340),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_WIP_MAINTENANCE_MODE_SET
    static_cast<int32_t>(0x2170030A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_FOB_KEY
    static_cast<int32_t>(0x2170030B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF
    static_cast<int32_t>(0x2170030C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET
    static_cast<int32_t>(0x2170030D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO
    static_cast<int32_t>(0x2170030E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET
    static_cast<int32_t>(0x2170030F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE
    static_cast<int32_t>(0x21700310),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET
    static_cast<int32_t>(0x21700311),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO
    static_cast<int32_t>(0x21700312),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET
    static_cast<int32_t>(0x21700313),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BCM_ALL_SETING
    static_cast<int32_t>(0x21700314),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_BCM_ALL_SETING_SET
    static_cast<int32_t>(0x2141A003),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MICU_BCM
    static_cast<int32_t>(0x2120A006),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_IGNITION_STATE
    static_cast<int32_t>(0x2140A007),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DISPLAY_UNIT
    static_cast<int32_t>(0x2140A008),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_VEHICLE_SPEED
    static_cast<int32_t>(0x2170A100),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_PARKING_BRAKE
    static_cast<int32_t>(0x21709100),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DOOR_OPEN_STATE
    static_cast<int32_t>(0x21709101),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_EBB_BRAKE_PEDAL
    static_cast<int32_t>(0x21700C0B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CAMERA_HLSW_BCM
    static_cast<int32_t>(0x21410700),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_ILLUMI_AID_STEP
    static_cast<int32_t>(0x21703000),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVIINFO1
    static_cast<int32_t>(0x21703001),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVIINFO2
    static_cast<int32_t>(0x21703002),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVIFCDPOS
    static_cast<int32_t>(0x21703003),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVIFCDPOS2
    static_cast<int32_t>(0x21703004),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVI_FCD_GPSTIME
    static_cast<int32_t>(0x21703005),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVIGPSPOS
    static_cast<int32_t>(0x21703006),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVIGPSPOS2
    static_cast<int32_t>(0x21703007),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_DAQ_NAVI_GPSTIME
    static_cast<int32_t>(0x21414103),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_POWER_TIMER_EVENT
    static_cast<int32_t>(0x21414104),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_POWER_GUIDE_DISP
    static_cast<int32_t>(0x21414105),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_8), // HONDA_POWER_GUIDE_REQ
    static_cast<int32_t>(0x21414107),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_INTERNAL_STATE_REPORT
    static_cast<int32_t>(0x21410D01),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WLC_CHARGE_INFO
    static_cast<int32_t>(0x21410D02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WLC_CHARGE_INFO_SECOND
    static_cast<int32_t>(0x21400D03),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_WLC_EQUIP
    static_cast<int32_t>(0x21700E00),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_APS_AUTO_EPB
    static_cast<int32_t>(0x21700E01),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_APS_AUTO_EPB_SET
    static_cast<int32_t>(0x21700E02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_APS_DETECT_SOUND
    static_cast<int32_t>(0x21700E03),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_APS_DETECT_SOUND_SET
    static_cast<int32_t>(0x21700E04),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_APS_MEMORY_DELE
    static_cast<int32_t>(0x21700E05),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_APS_MEMORY_DELE_SET
    static_cast<int32_t>(0x21700E06),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_APS_MEMORY_INVALID
    static_cast<int32_t>(0x21700E07),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_CUSTOMIZE_VALID
    static_cast<int32_t>(0x21700E09),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_TRAILER_CALIB_REQ
    static_cast<int32_t>(0x21700E0A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_TRAILER_SETDISP
    static_cast<int32_t>(0x21700E0B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_DISP_STATUS
    static_cast<int32_t>(0x21700E0C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_LANGUAGE_SET
    static_cast<int32_t>(0x21700E0D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_APS_RECOMMEND
    static_cast<int32_t>(0x21700E0E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_APS_START_REQ
    static_cast<int32_t>(0x21700E0F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_SCMS_FAILURE
    static_cast<int32_t>(0x21700E10),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK_SET
    static_cast<int32_t>(0x21700E11),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK
    static_cast<int32_t>(0x21700E12),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE_SET
    static_cast<int32_t>(0x21700E13),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE
    static_cast<int32_t>(0x21700E14),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL_SET
    static_cast<int32_t>(0x21700E15),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL
    static_cast<int32_t>(0x21700E16),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK_SET
    static_cast<int32_t>(0x21700E17),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK
    static_cast<int32_t>(0x21410F00),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_8), // HONDA_SSSW_REQ
    static_cast<int32_t>(0x21400F01),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SSSW_EQUIP
    static_cast<int32_t>(0x21400F02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SSSW_ACTIVE
    static_cast<int32_t>(0x21400F03),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SSSW_GUIDE_MANUAL_PWROFF
    static_cast<int32_t>(0x21400F04),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENTRY_RP_MODE
    static_cast<int32_t>(0x21400F05),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_8),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CENTER_C_RESSTA
    static_cast<int32_t>(0x21400F06),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DOG_STARTUP
    static_cast<int32_t>(0x21400F07),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CPD_VEHICLE_CONFIG
    static_cast<int32_t>(0x2110F000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_DOG_FIX_DATA_REQ
    static_cast<int32_t>(0x2110F800),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_DOG_FIX_DATA_RES
    static_cast<int32_t>(0x2110F001),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_DOG_ALV_MONI_REQ
    static_cast<int32_t>(0x2110F801),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_DOG_ALV_MONI_RES
    static_cast<int32_t>(0x2110F802),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_DOG_STATUS
    static_cast<int32_t>(0x2110F003),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_DOG_SET_REQ
    static_cast<int32_t>(0x2110F803),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_DOG_SET_RES
    static_cast<int32_t>(0x21201081),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_3), // HONDA_DISABLE_KEYEVENT
    static_cast<int32_t>(0x21200C34),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CAMERA_LWC_SW
    static_cast<int32_t>(0x21703092),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_5),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENG_BATT_IGOFF_OTA_ENABLE
    static_cast<int32_t>(0x21700209),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ACC_BUZZER_SET
    static_cast<int32_t>(0x2170020A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_BUZZER
    static_cast<int32_t>(0x2170020B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CMBS_ALART_SET
    static_cast<int32_t>(0x2170020C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_CMBS_ALART
    static_cast<int32_t>(0x2170020D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_LKAS_BUZZER_SET
    static_cast<int32_t>(0x2170020E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LKAS_BUZZER
    static_cast<int32_t>(0x21700211),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_DAAS_SET
    static_cast<int32_t>(0x21700212),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DAAS
    static_cast<int32_t>(0x21700215),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SIF
    static_cast<int32_t>(0x21700216),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SIF_SET
    static_cast<int32_t>(0x21705612),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_RDMS_ONE
    static_cast<int32_t>(0x21705613),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_RDMS_ONE_SET
    static_cast<int32_t>(0x21705614),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_RDMS_TWO
    static_cast<int32_t>(0x21705615),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_RDMS_TWO_SET
    static_cast<int32_t>(0x2170021D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TSR_DISP_ONOFF
    static_cast<int32_t>(0x2170021E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TSR_DISP_ONOFF_SET
    static_cast<int32_t>(0x2170021F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TSR_WARN_STATUS
    static_cast<int32_t>(0x21700220),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TSR_WARN_STATUS_SET
    static_cast<int32_t>(0x21700221),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TSR_WARN_KPH
    static_cast<int32_t>(0x21700222),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TSR_WARN_KPH_SET
    static_cast<int32_t>(0x21700223),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_TSR_WARN_MPH
    static_cast<int32_t>(0x21700224),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_TSR_WARN_MPH_SET
    static_cast<int32_t>(0x21700237),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALCA_ALC_CUST
    static_cast<int32_t>(0x21700238),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET
    static_cast<int32_t>(0x21700239),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EW_CUST_RESULT
    static_cast<int32_t>(0x2170023A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EW_CUST_RESULT_SET
    static_cast<int32_t>(0x2170023B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AHD_CUST_ONOFF
    static_cast<int32_t>(0x2170023C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET
    static_cast<int32_t>(0x21700241),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT
    static_cast<int32_t>(0x21700242),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET
    static_cast<int32_t>(0x21700243),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT
    static_cast<int32_t>(0x21700244),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET
    static_cast<int32_t>(0x21700245),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALCR_ABV_CUST_RESULT
    static_cast<int32_t>(0x21700246),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ALCR_ABV_CUST_RESULT_SET
    static_cast<int32_t>(0x21700227),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALC_CUST
    static_cast<int32_t>(0x21700228),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ALC_CUST_SET
    static_cast<int32_t>(0x21700229),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_SCM_CUST
    static_cast<int32_t>(0x2170022A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_BSI_SCM_CUST_SET
    static_cast<int32_t>(0x2170022B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_FCTW_ATT
    static_cast<int32_t>(0x2170022C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_FCTW_ATT_SET
    static_cast<int32_t>(0x2170022D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_CSA
    static_cast<int32_t>(0x2170022E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ACC_CSA_SET
    static_cast<int32_t>(0x21705680),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AD_MAIN_STT
    static_cast<int32_t>(0x21705681),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AD_MAIN_STT_SET
    static_cast<int32_t>(0x21705682),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_CC_MODE_STT
    static_cast<int32_t>(0x21705683),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_CC_MODE_STT_SET
    static_cast<int32_t>(0x21705684),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_LIM_MODE_STT
    static_cast<int32_t>(0x21705686),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LKAS_ENABLE_STT
    static_cast<int32_t>(0x21705687),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_LKAS_ENABLE_STT_SET
    static_cast<int32_t>(0x21705688),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_DIST_STT
    static_cast<int32_t>(0x21705689),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_DIST_STT_SET
    static_cast<int32_t>(0x2170568A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_SLA_START_SPEED_STT
    static_cast<int32_t>(0x2170568B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_SLA_START_SPEED_STT_SET
    static_cast<int32_t>(0x2170568C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_IACC_ONOFF_STT
    static_cast<int32_t>(0x2170568D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_IACC_ONOFF_STT_SET
    static_cast<int32_t>(0x2170568E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_SLA_MODE_WO_AUTO_STT
    static_cast<int32_t>(0x2170568F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_WO_AUTO_STT_SET
    static_cast<int32_t>(0x21705690),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_SLA_MODE_W_AUTO_STT
    static_cast<int32_t>(0x21705691),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_W_AUTO_STT_SET
    static_cast<int32_t>(0x21705692),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_STT
    static_cast<int32_t>(0x21705693),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_KPH_STT_SET
    static_cast<int32_t>(0x21705694),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_MPH_STT
    static_cast<int32_t>(0x21705695),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_MPH_STT_SET
    static_cast<int32_t>(0x21705696),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_BLINK_AXEL_STT
    static_cast<int32_t>(0x21705697),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_BLINK_AXEL_STT_SET
    static_cast<int32_t>(0x21705698),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_RESUME_ONOFF_STT
    static_cast<int32_t>(0x21705699),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_RESUME_ONOFF_STT_SET
    static_cast<int32_t>(0x2170569A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ACC_AXELMODE_STT
    static_cast<int32_t>(0x2170569B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ACC_AXELMODE_STT_SET
    static_cast<int32_t>(0x2170569C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADA_ONOFF_STT
    static_cast<int32_t>(0x2170569D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET
    static_cast<int32_t>(0x2170569E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADA_FUNC_STT
    static_cast<int32_t>(0x2170569F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ADA_FUNC_STT_SET
    static_cast<int32_t>(0x217056A0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADA_LONINTENSITY_STT
    static_cast<int32_t>(0x217056A1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ADA_LONINTENSITY_STT_SET
    static_cast<int32_t>(0x217056A2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADA_LONCURVE_STT
    static_cast<int32_t>(0x217056A3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ADA_LONCURVE_STT_SET
    static_cast<int32_t>(0x217056A4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADA_LATINTENSITY_STT
    static_cast<int32_t>(0x217056A5),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ADA_LATINTENSITY_STT_SET
    static_cast<int32_t>(0x217056A6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AES_ONOFF_STT
    static_cast<int32_t>(0x217056A7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AES_ONOFF_STT_SET
    static_cast<int32_t>(0x217056A8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AILD_HANDS_OFF_ALARM_STT
    static_cast<int32_t>(0x217056A9),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AILD_HANDS_OFF_ALARM_STT_SET
    static_cast<int32_t>(0x217056AA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALCA_GAP_SEARCH_CUST_STT
    static_cast<int32_t>(0x217056AB),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ALCA_GAP_SEARCH_CUST_STT_SET
    static_cast<int32_t>(0x217056AC),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALCA_TURN_LEVER_CUST_STT
    static_cast<int32_t>(0x217056AD),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ALCA_TURN_LEVER_CUST_STT_SET
    static_cast<int32_t>(0x217056AE),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALCR_ALC_ONOFF_CUST_STT
    static_cast<int32_t>(0x217056B0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALC_NAVI_CUST_STT
    static_cast<int32_t>(0x217056B1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_ALC_NAVI_CUST_STT_SET
    static_cast<int32_t>(0x217056B2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AMN_ONOFF_STT
    static_cast<int32_t>(0x217056B3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AMN_ONOFF_STT_SET
    static_cast<int32_t>(0x217056B4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AMN_NAV_TIMING_STT
    static_cast<int32_t>(0x217056B5),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AMN_NAV_TIMING_STT_SET
    static_cast<int32_t>(0x217056B6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AMN_HOV_ENABLE_STT
    static_cast<int32_t>(0x217056B7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AMN_HOV_ENABLE_STT_SET
    static_cast<int32_t>(0x217056B8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AMN_EXPRESS_ENABLE_STT
    static_cast<int32_t>(0x217056B9),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AMN_EXPRESS_ENABLE_STT_SET
    static_cast<int32_t>(0x217056BA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AMN_INTERRUPT_DISP_STT
    static_cast<int32_t>(0x217056BB),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_AMN_INTERRUPT_DISP_STT_SET
    static_cast<int32_t>(0x217056BC),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DESS_CUST_STT
    static_cast<int32_t>(0x217056BD),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_DESS_CUST_STT_SET
    static_cast<int32_t>(0x217056BE),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EW_FUNC_ONOFF_STT
    static_cast<int32_t>(0x217056BF),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_EW_FUNC_ONOFF_STT_SET
    static_cast<int32_t>(0x217056C0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EW_LV1_ONOFF_STT
    static_cast<int32_t>(0x217056C1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_EW_LV1_ONOFF_STT_SET
    static_cast<int32_t>(0x217056C2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EW_ELATCH_ONOFF_STT
    static_cast<int32_t>(0x217056C3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_EW_ELATCH_ONOFF_STT_SET
    static_cast<int32_t>(0x217056C4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EW_ELATCH_SENSE_STT
    static_cast<int32_t>(0x217056C5),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_EW_ELATCH_SENSE_STT_SET
    static_cast<int32_t>(0x217056C6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF
    static_cast<int32_t>(0x217056C7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF_SET
    static_cast<int32_t>(0x217056C8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ALARM_TYPE
    static_cast<int32_t>(0x217056C9),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ALARM_TYPE_SET
    static_cast<int32_t>(0x217056CA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_BUZZER_VOLUME_STT
    static_cast<int32_t>(0x217056CB),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_BSI_BUZZER_VOLUME_STT_SET
    static_cast<int32_t>(0x217056CC),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_RANGE_STT
    static_cast<int32_t>(0x217056CD),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_BSI_RANGE_STT_SET
    static_cast<int32_t>(0x217056CE),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_2R_STT
    static_cast<int32_t>(0x217056CF),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_BSI_2R_STT_SET
    static_cast<int32_t>(0x217056D0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_TRAILER_STT
    static_cast<int32_t>(0x217056D1),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_STT_SET
    static_cast<int32_t>(0x217056D2),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_TRAILER_TYPE_STT
    static_cast<int32_t>(0x217056D3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_TYPE_STT_SET
    static_cast<int32_t>(0x217056D4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_TRAILER_WIDTH_STT
    static_cast<int32_t>(0x217056D5),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_WIDTH_STT_SET
    static_cast<int32_t>(0x217056D6),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_BSI_TRAILER_LENGTH_STT
    static_cast<int32_t>(0x217056D7),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_LENGTH_STT_SET
    static_cast<int32_t>(0x217056D8),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PCDW_ONOFF_STT
    static_cast<int32_t>(0x217056D9),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_CDC_PCDW_ONOFF_STT_SET
    static_cast<int32_t>(0x217056DA),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ODSF_ONOFF
    static_cast<int32_t>(0x217056DB),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ODSF_ONOFF_SET
    static_cast<int32_t>(0x217056DF),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_FCM_INFO_TSR_SRBUZ_ONOFF
    static_cast<int32_t>(0x217056E0),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_METER_TSR_SRBUZ_ONOFF_SET
    static_cast<int32_t>(0x217056E2),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT_SET
    static_cast<int32_t>(0x217056E1),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT
    static_cast<int32_t>(0x217056E3),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ADAS_IN_PERSONAL_MODE
    static_cast<int32_t>(0x217056E4),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADAS_SETTINGS_INITIALIZE_STATUS
    static_cast<int32_t>(0x217056E5),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ADAS_PERSONAL_STT_SEND_REQ
    static_cast<int32_t>(0x21405700),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET
    static_cast<int32_t>(0x21415701),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE
    static_cast<int32_t>(0x21405702),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET
    static_cast<int32_t>(0x21405703),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE
    static_cast<int32_t>(0x21405704),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET
    static_cast<int32_t>(0x21405705),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE
    static_cast<int32_t>(0x21405707),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE
    static_cast<int32_t>(0x21405709),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE
    static_cast<int32_t>(0x2140570B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE
    static_cast<int32_t>(0x2141570D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC
    static_cast<int32_t>(0x21415710),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET
    static_cast<int32_t>(0x21405712),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET
    static_cast<int32_t>(0x2140571A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET
    static_cast<int32_t>(0x21415713),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU
    static_cast<int32_t>(0x21405714),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET
    static_cast<int32_t>(0x21415715),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT
    static_cast<int32_t>(0x21415716),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET
    static_cast<int32_t>(0x21415717),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE
    static_cast<int32_t>(0x21405718),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS
    static_cast<int32_t>(0x21415719),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW
    static_cast<int32_t>(0x2140571C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET
    static_cast<int32_t>(0x2141571E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET
    static_cast<int32_t>(0x2141571F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE
    static_cast<int32_t>(0x21405720),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS
    static_cast<int32_t>(0x21405722),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET
    static_cast<int32_t>(0x21405726),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET
    static_cast<int32_t>(0x21405727),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET
    static_cast<int32_t>(0x21405728),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC
    static_cast<int32_t>(0x21405729),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_MODE_ORDER
    static_cast<int32_t>(0x2140572A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIPER_FRMIST
    static_cast<int32_t>(0x2140572B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET
    static_cast<int32_t>(0x2140572C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE
    static_cast<int32_t>(0x2140572D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_MIRROR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1
    static_cast<int32_t>(0x2140572E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_MIRROR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_MIR_SELECT
    static_cast<int32_t>(0x2140572F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET
    static_cast<int32_t>(0x21405730),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_MIRROR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE
    static_cast<int32_t>(0x21405731),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_MIRROR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MIR_MEM_FEATURE
    static_cast<int32_t>(0x21415732),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_ST_POS_AS
    static_cast<int32_t>(0x21405733),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS
    static_cast<int32_t>(0x21415734),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET
    static_cast<int32_t>(0x21415735),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET
    static_cast<int32_t>(0x21405736),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET
    static_cast<int32_t>(0x21405737),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET
    static_cast<int32_t>(0x21405738),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_DR_OPCL_SW_SET
    static_cast<int32_t>(0x21405739),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_DR_OPCL_SW
    static_cast<int32_t>(0x2141573A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_PDDR_STATUS
    static_cast<int32_t>(0x2140573B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_AS_OPCL_SW_SET
    static_cast<int32_t>(0x2140573C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_AS_OPCL_SW
    static_cast<int32_t>(0x2141573D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LID_PDAS_STATUS
    static_cast<int32_t>(0x2140573E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_RD_OPCL_SW_SET
    static_cast<int32_t>(0x2140573F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_RD_OPCL_SW
    static_cast<int32_t>(0x21415740),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LID_PDRD_STATUS
    static_cast<int32_t>(0x21405741),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_RA_OPCL_SW_SET
    static_cast<int32_t>(0x21405742),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_RA_OPCL_SW
    static_cast<int32_t>(0x21415743),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LID_PDRA_STATUS
    static_cast<int32_t>(0x21405744),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_DOORLOCK_SW_SET
    static_cast<int32_t>(0x21405745),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_DOORLOCK_SW
    static_cast<int32_t>(0x21415746),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_PW_DOORLOCK_DR
    static_cast<int32_t>(0x21415747),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_PW_DOORLOCK_AS
    static_cast<int32_t>(0x21405748),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_ACCLID_OPCL_SW_SET
    static_cast<int32_t>(0x21405749),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_ACCLID_OPCL_SW
    static_cast<int32_t>(0x2140574A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_DCCLID_OPCL_SW_SET
    static_cast<int32_t>(0x2140574B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_DCCLID_OPCL_SW
    static_cast<int32_t>(0x2140574C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_CMBCLID_OPCL_SW_SET
    static_cast<int32_t>(0x2140574D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_CMBCLID_OPCL_SW
    static_cast<int32_t>(0x2140574E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_RD_RLS_TEMP_PERMISSION_SET
    static_cast<int32_t>(0x2140574F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_RD_RLS_TEMP_PERMISSION
    static_cast<int32_t>(0x21405750),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_RA_RLS_TEMP_PERMISSION_SET
    static_cast<int32_t>(0x21405751),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_RA_RLS_TEMP_PERMISSION
    static_cast<int32_t>(0x21405752),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_PTG_OPCL_SW_SW_SET
    static_cast<int32_t>(0x21405753),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_PTG_OPCL_SW_SW
    static_cast<int32_t>(0x21405754),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_LID_PTG_STATUS
    static_cast<int32_t>(0x21405755),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_HUD_DSPINFO
    static_cast<int32_t>(0x21415757),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_HUD_ROTATION
    static_cast<int32_t>(0x21415758),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_HUD_HEIGHT
    static_cast<int32_t>(0x21405759),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_SELECTSW
    static_cast<int32_t>(0x2140575A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_NAVI_DIMMING_GLASS_REQ
    static_cast<int32_t>(0x21707201),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MVC_INTERLOCK
    static_cast<int32_t>(0x21707203),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REFERLINE
    static_cast<int32_t>(0x2140575D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_NAVI_DIMMING_GLASS_REQ_PS
    static_cast<int32_t>(0x21707202),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_MVC_INTERLOCK_SET
    static_cast<int32_t>(0x21707205),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SCMS_FAIL
    static_cast<int32_t>(0x21707204),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REFERLINE_SET
    static_cast<int32_t>(0x2140575E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_NAVI_PS_DIMMING_GLASS_REQ
    static_cast<int32_t>(0x21705760),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_METER_HUD_ONOFF_SET
    static_cast<int32_t>(0x21405723),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET
    static_cast<int32_t>(0x2140575C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_3),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_DID_EQUIP_INFO
    static_cast<int32_t>(0x2140575B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_DIMMING_GLASS_STATE
    static_cast<int32_t>(0x2140575F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_PS_DIMMING_GLASS_STATE
    static_cast<int32_t>(0x21415117),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CORE_DA_VSA_CONFIG_SET
    static_cast<int32_t>(0x214051AB),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_NOTIF_VIB_CST_OP_DNY
    static_cast<int32_t>(0x214051AC),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_VSA_MID_REQUEST_IDS
    static_cast<int32_t>(0x214051AD),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PARKSR_LSAEB_STATUS_TRAILINH
    static_cast<int32_t>(0x214051AE),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_CUSTOM_ADAS_NOA_PROFILE_STATUS_SET
    static_cast<int32_t>(0x214051AF),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_NOA_PROFILE_STATUS
    static_cast<int32_t>(0x214051B0),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_NOA_PROFILE_OPERATION_DENY
    static_cast<int32_t>(0x214051B1),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOM_ADAS_NOA_PROFILE_STATUS_DENY_REASON
    static_cast<int32_t>(0x21705761),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_HUD_ONOFF
    static_cast<int32_t>(0x21405762),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_SCMS_SELECT_SW_REQ
    static_cast<int32_t>(0x21405763),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_SCMS_ADJUST_REQ
    static_cast<int32_t>(0x21405764),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_SCMS_ADJUST_RESET_REQ
    static_cast<int32_t>(0x21405765),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_MIRROR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SCMS_EQUIP_INFO
    static_cast<int32_t>(0x21405766),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_MIRROR),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SCMS_FAILURE
    static_cast<int32_t>(0x21405767),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_MIRROR), // HONDA_METER_SCMS_SELECT_SW
    static_cast<int32_t>(0x21405768),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MSC_DRLGTE_AREA
    static_cast<int32_t>(0x21405769),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MSC_TEZS_ERROR
    static_cast<int32_t>(0x2140576A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MSC_DR_PNEUMATIC_TYPE
    static_cast<int32_t>(0x2140576B),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_MSCAS_AS_PNEUMATIC_TYPE
    static_cast<int32_t>(0x2141576C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_LID_OPCL_SW_SET
    static_cast<int32_t>(0x2140576D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_HUD_ILLUMI_SET
    static_cast<int32_t>(0x2140576E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_METER_HUD_ILLUMI
    static_cast<int32_t>(0x2141576F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_SEAT_ADJUST_STATE_AS_GET
    static_cast<int32_t>(0x21405810),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MSC_MASG_SPEED
    static_cast<int32_t>(0x21405811),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_MSC_MASG_SPEED_SET
    static_cast<int32_t>(0x21405812),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MSC_MASG_TIME
    static_cast<int32_t>(0x21405813),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_MSC_MASG_TIME_SET
    static_cast<int32_t>(0x21405814),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_MSC_MASG_INT
    static_cast<int32_t>(0x21405815),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_MSC_MASG_INT_SET
    static_cast<int32_t>(0x21405816),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SEAT_DIRECTION
    static_cast<int32_t>(0x21405817),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_SEAT_DIRECTION_SET
    static_cast<int32_t>(0x21405818),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_SEAT),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION
    static_cast<int32_t>(0x21405819),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_SEAT), // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION_SET
    static_cast<int32_t>(0x21705900),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CORE_NAVI_SW_OPR_STATUS
    static_cast<int32_t>(0x21705901),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CORE_NAVI_STATUS
    static_cast<int32_t>(0x21405902),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_TM_DISPLAYED_GEAR
    static_cast<int32_t>(0x21405903),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_EAT_TRANS_SPEED
    static_cast<int32_t>(0x21705904),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS
    static_cast<int32_t>(0x21705905),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CORE_NAVI_SW_OPR_MIR_STATUS
    static_cast<int32_t>(0x21705906),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS
    static_cast<int32_t>(0x21705907),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CORE_NAVI_SW_OPR_PTG_STATUS
    static_cast<int32_t>(0x21405908),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION
    static_cast<int32_t>(0x21405A01),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_AHB_SET
    static_cast<int32_t>(0x21405A00),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_AHB
    static_cast<int32_t>(0x21405A03),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_ADB_SET
    static_cast<int32_t>(0x21405A02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_ADB
    static_cast<int32_t>(0x21405A05),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET
    static_cast<int32_t>(0x21405A04),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE
    static_cast<int32_t>(0x21405A07),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET
    static_cast<int32_t>(0x21405A06),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER
    static_cast<int32_t>(0x21405A09),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_DRL_SET
    static_cast<int32_t>(0x21405A08),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_DRL
    static_cast<int32_t>(0x21405A0B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET
    static_cast<int32_t>(0x21405A0A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN
    static_cast<int32_t>(0x21405A0D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET
    static_cast<int32_t>(0x21405A0C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM
    static_cast<int32_t>(0x21405A0F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET
    static_cast<int32_t>(0x21405A0E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN
    static_cast<int32_t>(0x21405A11),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET
    static_cast<int32_t>(0x21405A10),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_SEQ_TURN
    static_cast<int32_t>(0x21405A13),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET
    static_cast<int32_t>(0x21405A12),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_ACL_PLUS
    static_cast<int32_t>(0x21405A14),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_OTHER_LAMP
    static_cast<int32_t>(0x21405A15),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET
    static_cast<int32_t>(0x21705A17),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HEADLIGHT_TIMER
    static_cast<int32_t>(0x21705A18),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET
    static_cast<int32_t>(0x21705A19),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1
    static_cast<int32_t>(0x21705A1B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET
    static_cast<int32_t>(0x21705A1A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WELCOM_LIGHT_2
    static_cast<int32_t>(0x21705A1C),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET
    static_cast<int32_t>(0x21705A1D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2
    static_cast<int32_t>(0x21705A1E),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_LIGHT), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET
    static_cast<int32_t>(0x21405A16),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_LIGHT),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS
    static_cast<int32_t>(0x21415B00),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AAS_SWITCH
    static_cast<int32_t>(0x21415B01),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AAS_STATE_DISP
    static_cast<int32_t>(0x21415B02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AAS_CIDWARN
    static_cast<int32_t>(0x21415B03),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AAS_MAINTENANCEDISP
    static_cast<int32_t>(0x21415B04),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_AAS_MOVECOMMAND
    static_cast<int32_t>(0x21405B05),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_AAS_EQUIP
    static_cast<int32_t>(0x21705C01),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AVAS
    static_cast<int32_t>(0x21705C02),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_AVAS_SET
    static_cast<int32_t>(0x21405C03),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WELCOME_SOUND
    static_cast<int32_t>(0x21405C04),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_WELCOME_SOUND_SET
    static_cast<int32_t>(0x21705D00),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_C_LID_AUTO
    static_cast<int32_t>(0x21705D01),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_C_LID_AUTO_SET
    static_cast<int32_t>(0x21705D02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER
    static_cast<int32_t>(0x21705D03),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET
    static_cast<int32_t>(0x21705D04),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE
    static_cast<int32_t>(0x21705D05),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET
    static_cast<int32_t>(0x21705E01),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EAS_AUTOJUDGE
    static_cast<int32_t>(0x21705E02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO
    static_cast<int32_t>(0x21705E04),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO_SET
    static_cast<int32_t>(0x21405E07),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EAS_WELCOME_MODE
    static_cast<int32_t>(0x21405E08),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EAS_WELCOME_MODE_SET
    static_cast<int32_t>(0x21405E09),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_EAS_PARK_MODE
    static_cast<int32_t>(0x21405E0A),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_EAS_PARK_MODE_SET
    static_cast<int32_t>(0x21705E05),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LEVEL_CONTROL
    static_cast<int32_t>(0x21705E06),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_LEVEL_CONTROL_SET
    static_cast<int32_t>(0x21705F00),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SELECTABLE
    static_cast<int32_t>(0x21705F01),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SELECTABLE_SET
    static_cast<int32_t>(0x21705F02),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL
    static_cast<int32_t>(0x21705F03),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET
    static_cast<int32_t>(0x21705F04),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD
    static_cast<int32_t>(0x21705F05),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET
    static_cast<int32_t>(0x21705F06),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER
    static_cast<int32_t>(0x21705F07),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET
    static_cast<int32_t>(0x21705F08),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REMOTE_START
    static_cast<int32_t>(0x21705F09),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_ENGINE), // HONDA_CUSTOMIZE_REMOTE_START_SET
    static_cast<int32_t>(0x21705F0A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK
    static_cast<int32_t>(0x21705F0B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET
    static_cast<int32_t>(0x21705F0C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_LOCKOUT_PROTECT
    static_cast<int32_t>(0x21705F0D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET
    static_cast<int32_t>(0x21705F0E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_APPROACH_UNLOCK
    static_cast<int32_t>(0x21705F0F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET
    static_cast<int32_t>(0x21705F10),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_DOOR),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_RESERVE_LOCK
    static_cast<int32_t>(0x21705F11),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_DOOR), // HONDA_CUSTOMIZE_RESERVE_LOCK_SET
    static_cast<int32_t>(0x21705F12),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS
    static_cast<int32_t>(0x21705F13),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET
    static_cast<int32_t>(0x21705F14),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_REMOTE_PARKING
    static_cast<int32_t>(0x21705F15),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_REMOTE_PARKING_SET
    static_cast<int32_t>(0x21405F16),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SW_TURN_MODE
    static_cast<int32_t>(0x21405F17),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_SW_TURN_MODE_SET
    static_cast<int32_t>(0x21706000),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PHD_MAIN_SW
    static_cast<int32_t>(0x21706001),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PHD_MAIN_SW_SET
    static_cast<int32_t>(0x21706002),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST
    static_cast<int32_t>(0x21706003),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET
    static_cast<int32_t>(0x21706004),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE
    static_cast<int32_t>(0x21706005),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET
    static_cast<int32_t>(0x21706006),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PHD_BRAKE
    static_cast<int32_t>(0x21706007),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PHD_BRAKE_SET
    static_cast<int32_t>(0x21706008),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION
    static_cast<int32_t>(0x21706009),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET
    static_cast<int32_t>(0x2170600A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_OHC_CUSTOM
    static_cast<int32_t>(0x2170600B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_OHC_CUSTOM_SET
    static_cast<int32_t>(0x21706100),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN
    static_cast<int32_t>(0x21706101),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PTG_HANDS_FREE
    static_cast<int32_t>(0x21706102),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER
    static_cast<int32_t>(0x21706103),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::
            PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION
    static_cast<int32_t>(0x21706104),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH
    static_cast<int32_t>(0x21706105),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET
    static_cast<int32_t>(0x21706106),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET
    static_cast<int32_t>(0x21706107),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET
    static_cast<int32_t>(0x21706108),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET
    static_cast<int32_t>(0x21706109),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET
    static_cast<int32_t>(0x2170610A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_RETRACT_MIRROR
    static_cast<int32_t>(0x2170610B),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_RETRACT_MIRROR_SET
    static_cast<int32_t>(0x2170610C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PW_KEYLESS
    static_cast<int32_t>(0x2170610D),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_CUSTOMIZE_PW_KEYLESS_SET
    static_cast<int32_t>(0x2170610E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_WINDOW_LOCK
    static_cast<int32_t>(0x2170610F),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_CUSTOMIZE_WINDOW_LOCK_SET
    static_cast<int32_t>(0x21406110),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_PW_SW_LOCK
    static_cast<int32_t>(0x21406111),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_CUSTOMIZE_PW_SW_LOCK_SET
    static_cast<int32_t>(0x21406112),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_WINDOW),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS
    static_cast<int32_t>(0x21406113),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_WINDOW), // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET
    static_cast<int32_t>(0x21706200),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_HMI_VARIATION
    static_cast<int32_t>(0x21706201),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_RCP_SET_STATUS
    static_cast<int32_t>(0x21706202),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_RCP_SET_ANSWERBACK
    static_cast<int32_t>(0x21706203),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_TPMS_RESET_START
    static_cast<int32_t>(0x21706204),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_WARN_STATUS
    static_cast<int32_t>(0x21416205),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_TIREPRESS
    static_cast<int32_t>(0x21406206),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_MESSAGE_DISPLAY
    static_cast<int32_t>(0x21406207),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_TPMS_FUNC_JUDG
    static_cast<int32_t>(0x21416300),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENTRY_CPD_VEHICLE_CONFIG
    static_cast<int32_t>(0x21706301),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_1), // HONDA_ENTRY_NAVI_CHILDCHECK_REQ
    static_cast<int32_t>(0x21406302),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENTRY_CPD_VEHICLE_EQUIPMENT
    static_cast<int32_t>(0x21406303),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENTRY_CPD_TEMP_DISPLAY_DISABLE
    static_cast<int32_t>(0x21406304),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENTRY_CPD_OFF_CONTINUE
    static_cast<int32_t>(0x21406305),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_1),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_ENTRY_CPD_DISABLE_SETTING
    static_cast<int32_t>(0x2141A21C),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_BATTERY_INFO
    static_cast<int32_t>(0x2141A21D),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_ENGINE_ACTUAL_RPM
    static_cast<int32_t>(0x2141A21E),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_ENGINE_RPM_TORQUE
    static_cast<int32_t>(0x2141A21F),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_ENGINE_TARGET_TORQUE
    static_cast<int32_t>(0x2141A222),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_SMATIC_INFO
    static_cast<int32_t>(0x2141A223),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_INFO),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_SINGLE_PEDAL
    static_cast<int32_t>(0x2140C100),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_RESET_ELEVATION_SEND
    static_cast<int32_t>(0x2140C101),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_GET_VENDOR_CATEGORY_INFO), // HONDA_METER_RESET_ELEVATION_RECEIVE
    static_cast<int32_t>(0x2141C102),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_VEHICLE_LOCATION_SEND
    static_cast<int32_t>(0x2141C103),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_INFO), // HONDA_METER_VEHICLE_ROTATION_SEND
    static_cast<int32_t>(0x2141A220),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_MOTOR_POWER_INFO
    static_cast<int32_t>(0x2141A227),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_ENGINE), // HONDA_GET_MOTOR_POWER_INFO_WRITE
    static_cast<int32_t>(0x2141A228),
    static_cast<int32_t>(VVP::PERMISSION_NOT_ACCESSIBLE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_ENGINE), // HONDA_GET_MOTOR_TORQUE_WRITE
    static_cast<int32_t>(0x2141A221),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::PERMISSION_NOT_ACCESSIBLE), // HONDA_GET_MOTOR_TORQUE
    static_cast<int32_t>(0x2160A229),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_ENGINE), // HONDA_GET_REAR_MOTOR_TORQUE
    static_cast<int32_t>(0x2141A22A),
    static_cast<int32_t>(VVP::PERMISSION_GET_VENDOR_CATEGORY_ENGINE),
    static_cast<int32_t>(
        VVP::
            PERMISSION_SET_VENDOR_CATEGORY_ENGINE), // HONDA_GET_REAR_MOTOR_POWER_INFO
};

} // namespace

std::vector<int32_t> makeHondaVendorPermissionConfigArray() {
  // One constructing return, nothing named — so no cleanup path
  // through the end of the function for the 100% line gate to trip on.
  return std::vector<int32_t>(std::begin(kTriples), std::end(kTriples));
}

// Same shape as Panasonic's kVehiclePropertiesCommon[] entry: READ,
// STATIC (AOSP annotates the property that way and Honda's file agrees),
// one GLOBAL areaConfig, and an initialValue of 1 — the property reports
// that the VHAL supports customized vendor permissions at all.
::honda::oem::ConfigDeclaration makeHondaVendorPermissionConfig() {
  // Both vectors are built before the declaration so that everything
  // after it is a scalar or move assignment — nothing that can throw,
  // hence no cleanup path through the end of the function.
  std::vector<int32_t> triples = makeHondaVendorPermissionConfigArray();
  std::vector<int32_t> supported(1, 1);

  ::honda::oem::ConfigDeclaration d{};
  d.config.prop = kSupportCustomizeVendorPermissionPropId;
  d.config.access = ::honda::oem::VehiclePropertyAccess::READ;
  d.config.changeMode = ::honda::oem::VehiclePropertyChangeMode::STATIC;
  d.config.areaConfigs.resize(1); // one GLOBAL area, areaId 0
  d.config.configArray = std::move(triples);
  d.initialValue.int32Values = std::move(supported);
  return d;
}

} // namespace modules
} // namespace oem
} // namespace honda
