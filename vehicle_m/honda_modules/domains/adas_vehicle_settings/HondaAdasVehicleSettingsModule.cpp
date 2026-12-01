/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAdasVehicleSettingsModule.cpp — the 174 26M properties of
 * HAPPIDesignSpecification(Vehicle_Property-ADAS_Vehicle_settings) r1.09.
 *
 *   - Seq 1, each write with the read it is paired with: the write's
 *     initial value sent at cold start and resume; every received value sent
 *     back while no request runs; a write waits 1000 ms for the read to
 *     report the written value, and a timeout with nothing received shows
 *     the read's initial value and sends the write's (D1); a read not
 *     received for 2000 ms is ERROR with its initial value, its write sends
 *     the value it last sent again, and a write is refused while the read is
 *     lost. The five ADA writes raise NAVI_SW_OPR_STATUS_RES_SW_ADA while
 *     they wait.
 *   - Seq 2 (ADAS_IN_PERSONAL_MODE): the initial value at start, then each
 *     write; no read-back.
 *   - Seq 3: reads, ERROR with the initial value after 2000 ms without them.
 *   - Seq 4 (ADA_LON_AUTOJUDGE, ADA_LAT_AUTOJUDGE): a received value is
 *     taken only once it has arrived five times in a row.
 *   - Seq 5 (ADA_ONOFF_STT_FBD): while the app holds FBD at 0, display
 *     operation is disabled and CDC_ADA_ONOFF_STT carries 3 whatever else
 *     would be sent; FBD 1 sends the received ADA_ONOFF_STT back and the
 *     Seq 1 behaviour resumes.
 *   - Seq 6 (ADAS_BULK_SET): each element other than -1 is written to its
 *     own property, which runs its Seq 1.
 * Values are the raw signal values: the 26M ranges are the signal's own.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaAdasVehicleSettingsModule"

#include "HondaAdasVehicleSettingsModule.h"
#include "DefaultConfigHondaAdasVehicleSettings.h"

#include <algorithm>
#include <memory>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kLossMs = 2000;            // HAPPI Common CANMsgInterruptionDef
constexpr int32_t kRequestTimeoutMs = 1000;  // Communication specifications, column I
constexpr int32_t kCidOperable = 0x2140518C;  // NAVI_SW_OPR_STATUS_RES_SW_ADA
constexpr int32_t kFbd = 0x214056FD;          // HONDA_CUSTOMIZE_ADA_ONOFF_STT_FBD
constexpr int32_t kBulk = 0x214156FE;      // HONDA_CUSTOMIZE_ADAS_BULK_SET
constexpr int32_t kAdaSet = 0x2170569D;    // HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET
constexpr int32_t kAdaRead = 0x2170569C;  // HONDA_CUSTOMIZE_ADA_ONOFF_STT
constexpr int32_t kAutojudge[] = {static_cast<int32_t>(0x214056F5), static_cast<int32_t>(0x214056F6)};
constexpr int32_t kDisplayOperationDisabled = 3;  // CDC_ADA_ONOFF_STT
constexpr int kAutojudgeRepeats = 5;
constexpr std::size_t kBulkCount = 41U;

// Sorted, for isManagedProperty().
const int32_t kManagedIds[] = {
    static_cast<int32_t>(0x214051A1), // HONDA_CUSTOM_ADAS_E_BSI_ONOFF
    static_cast<int32_t>(0x214051A2), // HONDA_CUSTOM_ADAS_E_BSI_RANGE
    static_cast<int32_t>(0x214051A3), // HONDA_CUSTOM_ADAS_E_BSI_2R
    static_cast<int32_t>(0x21405600), // HONDA_CUSTOM_ADAS_E_BSI_ONOFF_SET
    static_cast<int32_t>(0x21405601), // HONDA_CUSTOM_ADAS_E_BSI_RANGE_SET
    static_cast<int32_t>(0x21405602), // HONDA_CUSTOM_ADAS_E_BSI_2R_SET
    static_cast<int32_t>(0x21405603), // HONDA_CUSTOMIZE_ADAS_MODE
    static_cast<int32_t>(0x21405606), // HONDA_CUSTOMIZE_ADAS_MODE_SET
    static_cast<int32_t>(0x21405607), // HONDA_CUSTOMIZE_ADAS_MODE_DNY
    static_cast<int32_t>(0x21405608), // HONDA_CUSTOMIZE_ADAS_MODE_RSN
    static_cast<int32_t>(0x214056E6), // HONDA_CUSTOMIZE_PCDW_INH_REASON
    static_cast<int32_t>(0x214056E7), // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT_SET
    static_cast<int32_t>(0x214056E8), // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT
    static_cast<int32_t>(0x214056E9), // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_OP_DNY
    static_cast<int32_t>(0x214056EA), // HONDA_CUSTOMIZE_SIF_OP_DNY
    static_cast<int32_t>(0x214056EB), // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_DNY
    static_cast<int32_t>(0x214056EC), // HONDA_CUSTOMIZE_ACC_MODE_STT_DNY_RSN
    static_cast<int32_t>(0x214056ED), // HONDA_CUSTOMIZE_BSI_FAIL_LAMP_ON
    static_cast<int32_t>(0x214056EE), // HONDA_CUSTOMIZE_BSI_FSYSTEM_FAIL
    static_cast<int32_t>(0x214056EF), // HONDA_CUSTOMIZE_TLI_RED_FUN_SET
    static_cast<int32_t>(0x214056F0), // HONDA_CUSTOMIZE_TLI_RED_FUN
    static_cast<int32_t>(0x214056F1), // HONDA_CUSTOMIZE_TLI_RED_FUNC_OP_DNY
    static_cast<int32_t>(0x214056F2), // HONDA_CUSTOMIZE_TLI_GREEN_FUN_SET
    static_cast<int32_t>(0x214056F3), // HONDA_CUSTOMIZE_TLI_GREEN_FUN
    static_cast<int32_t>(0x214056F4), // HONDA_CUSTOMIZE_TLI_GREEN_FUNC_OP_DNY
    static_cast<int32_t>(0x214056F5), // HONDA_CUSTOMIZE_ADA_LON_AUTOJUDGE
    static_cast<int32_t>(0x214056F6), // HONDA_CUSTOMIZE_ADA_LAT_AUTOJUDGE
    static_cast<int32_t>(0x214056F7), // HONDA_CUSTOMIZE_CDC_INTELLIGENT_LED_CST_STT
    static_cast<int32_t>(0x214056F8), // HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_STT
    static_cast<int32_t>(0x214056F9), // HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_OP_DNY
    static_cast<int32_t>(0x214056FA), // HONDA_CUSTOMIZE_DAM_EYECLOSED_STT
    static_cast<int32_t>(0x214056FB), // HONDA_CUSTOMIZE_DAM_EYECLOSED_STT_SET
    static_cast<int32_t>(0x214056FC), // HONDA_CUSTOMIZE_DAM_EYECLOSED_OP_DNY
    static_cast<int32_t>(0x214056FD), // HONDA_CUSTOMIZE_ADA_ONOFF_STT_FBD
    static_cast<int32_t>(0x214156FE), // HONDA_CUSTOMIZE_ADAS_BULK_SET
    static_cast<int32_t>(0x21700209), // HONDA_CUSTOMIZE_ACC_BUZZER_SET
    static_cast<int32_t>(0x2170020A), // HONDA_CUSTOMIZE_ACC_BUZZER
    static_cast<int32_t>(0x2170020B), // HONDA_CUSTOMIZE_CMBS_ALART_SET
    static_cast<int32_t>(0x2170020C), // HONDA_CUSTOMIZE_CMBS_ALART
    static_cast<int32_t>(0x2170020D), // HONDA_CUSTOMIZE_LKAS_BUZZER_SET
    static_cast<int32_t>(0x2170020E), // HONDA_CUSTOMIZE_LKAS_BUZZER
    static_cast<int32_t>(0x21700215), // HONDA_CUSTOMIZE_SIF
    static_cast<int32_t>(0x21700216), // HONDA_CUSTOMIZE_SIF_SET
    static_cast<int32_t>(0x2170021D), // HONDA_CUSTOMIZE_TSR_DISP_ONOFF
    static_cast<int32_t>(0x2170021E), // HONDA_CUSTOMIZE_TSR_DISP_ONOFF_SET
    static_cast<int32_t>(0x2170021F), // HONDA_CUSTOMIZE_TSR_WARN_STATUS
    static_cast<int32_t>(0x21700220), // HONDA_CUSTOMIZE_TSR_WARN_STATUS_SET
    static_cast<int32_t>(0x21700221), // HONDA_CUSTOMIZE_TSR_WARN_KPH
    static_cast<int32_t>(0x21700222), // HONDA_CUSTOMIZE_TSR_WARN_KPH_SET
    static_cast<int32_t>(0x21700223), // HONDA_CUSTOMIZE_TSR_WARN_MPH
    static_cast<int32_t>(0x21700224), // HONDA_CUSTOMIZE_TSR_WARN_MPH_SET
    static_cast<int32_t>(0x21700227), // HONDA_CUSTOMIZE_ALC_CUST
    static_cast<int32_t>(0x21700228), // HONDA_CUSTOMIZE_ALC_CUST_SET
    static_cast<int32_t>(0x2170022B), // HONDA_CUSTOMIZE_FCTW_ATT
    static_cast<int32_t>(0x2170022C), // HONDA_CUSTOMIZE_FCTW_ATT_SET
    static_cast<int32_t>(0x2170022D), // HONDA_CUSTOMIZE_ACC_CSA
    static_cast<int32_t>(0x2170022E), // HONDA_CUSTOMIZE_ACC_CSA_SET
    static_cast<int32_t>(0x21700237), // HONDA_CUSTOMIZE_ALCA_ALC_CUST
    static_cast<int32_t>(0x21700238), // HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET
    static_cast<int32_t>(0x21700239), // HONDA_CUSTOMIZE_EW_CUST_RESULT
    static_cast<int32_t>(0x2170023A), // HONDA_CUSTOMIZE_EW_CUST_RESULT_SET
    static_cast<int32_t>(0x2170023B), // HONDA_CUSTOMIZE_AHD_CUST_ONOFF
    static_cast<int32_t>(0x2170023C), // HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET
    static_cast<int32_t>(0x2170023D), // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING
    static_cast<int32_t>(0x2170023E), // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING_SET
    static_cast<int32_t>(0x2170023F), // HONDA_CUSTOMIZE_DMC_DIST_SETTING
    static_cast<int32_t>(0x21700240), // HONDA_CUSTOMIZE_DMC_DIST_SETTING_SET
    static_cast<int32_t>(0x21700241), // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT
    static_cast<int32_t>(0x21700242), // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET
    static_cast<int32_t>(0x21700243), // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT
    static_cast<int32_t>(0x21700244), // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET
    static_cast<int32_t>(0x21705612), // HONDA_CUSTOMIZE_RDMS_ONE
    static_cast<int32_t>(0x21705613), // HONDA_CUSTOMIZE_RDMS_ONE_SET
    static_cast<int32_t>(0x21705614), // HONDA_CUSTOMIZE_RDMS_TWO
    static_cast<int32_t>(0x21705615), // HONDA_CUSTOMIZE_RDMS_TWO_SET
    static_cast<int32_t>(0x21705680), // HONDA_CUSTOMIZE_AD_MAIN_STT
    static_cast<int32_t>(0x21705681), // HONDA_CUSTOMIZE_CDC_AD_MAIN_STT_SET
    static_cast<int32_t>(0x21705682), // HONDA_CUSTOMIZE_ACC_CC_MODE_STT
    static_cast<int32_t>(0x21705683), // HONDA_CUSTOMIZE_CDC_ACC_CC_MODE_STT_SET
    static_cast<int32_t>(0x21705684), // HONDA_CUSTOMIZE_ACC_LIM_MODE_STT
    static_cast<int32_t>(0x21705685), // HONDA_CUSTOMIZE_CDC_ACC_LIM_MODE_STT_SET
    static_cast<int32_t>(0x21705686), // HONDA_CUSTOMIZE_LKAS_ENABLE_STT
    static_cast<int32_t>(0x21705687), // HONDA_CUSTOMIZE_CDC_LKAS_ENABLE_STT_SET
    static_cast<int32_t>(0x21705688), // HONDA_CUSTOMIZE_ACC_DIST_STT
    static_cast<int32_t>(0x21705689), // HONDA_CUSTOMIZE_CDC_ACC_DIST_STT_SET
    static_cast<int32_t>(0x2170568A), // HONDA_CUSTOMIZE_ACC_SLA_START_SPEED_STT
    static_cast<int32_t>(0x2170568B), // HONDA_CUSTOMIZE_CDC_ACC_SLA_START_SPEED_STT_SET
    static_cast<int32_t>(0x2170568C), // HONDA_CUSTOMIZE_IACC_ONOFF_STT
    static_cast<int32_t>(0x2170568D), // HONDA_CUSTOMIZE_CDC_IACC_ONOFF_STT_SET
    static_cast<int32_t>(0x2170568E), // HONDA_CUSTOMIZE_ACC_SLA_MODE_WO_AUTO_STT
    static_cast<int32_t>(0x2170568F), // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_WO_AUTO_STT_SET
    static_cast<int32_t>(0x21705690), // HONDA_CUSTOMIZE_ACC_SLA_MODE_W_AUTO_STT
    static_cast<int32_t>(0x21705691), // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_W_AUTO_STT_SET
    static_cast<int32_t>(0x21705692), // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_STT
    static_cast<int32_t>(0x21705693), // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_KPH_STT_SET
    static_cast<int32_t>(0x21705694), // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_MPH_STT
    static_cast<int32_t>(0x21705695), // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_MPH_STT_SET
    static_cast<int32_t>(0x21705696), // HONDA_CUSTOMIZE_ACC_BLINK_AXEL_STT
    static_cast<int32_t>(0x21705697), // HONDA_CUSTOMIZE_CDC_ACC_BLINK_AXEL_STT_SET
    static_cast<int32_t>(0x21705698), // HONDA_CUSTOMIZE_ACC_RESUME_ONOFF_STT
    static_cast<int32_t>(0x21705699), // HONDA_CUSTOMIZE_CDC_ACC_RESUME_ONOFF_STT_SET
    static_cast<int32_t>(0x2170569A), // HONDA_CUSTOMIZE_ACC_AXELMODE_STT
    static_cast<int32_t>(0x2170569B), // HONDA_CUSTOMIZE_CDC_ACC_AXELMODE_STT_SET
    static_cast<int32_t>(0x2170569C), // HONDA_CUSTOMIZE_ADA_ONOFF_STT
    static_cast<int32_t>(0x2170569D), // HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET
    static_cast<int32_t>(0x2170569E), // HONDA_CUSTOMIZE_ADA_FUNC_STT
    static_cast<int32_t>(0x2170569F), // HONDA_CUSTOMIZE_CDC_ADA_FUNC_STT_SET
    static_cast<int32_t>(0x217056A0), // HONDA_CUSTOMIZE_ADA_LONINTENSITY_STT
    static_cast<int32_t>(0x217056A1), // HONDA_CUSTOMIZE_CDC_ADA_LONINTENSITY_STT_SET
    static_cast<int32_t>(0x217056A2), // HONDA_CUSTOMIZE_ADA_LONCURVE_STT
    static_cast<int32_t>(0x217056A3), // HONDA_CUSTOMIZE_CDC_ADA_LONCURVE_STT_SET
    static_cast<int32_t>(0x217056A4), // HONDA_CUSTOMIZE_ADA_LATINTENSITY_STT
    static_cast<int32_t>(0x217056A5), // HONDA_CUSTOMIZE_CDC_ADA_LATINTENSITY_STT_SET
    static_cast<int32_t>(0x217056A6), // HONDA_CUSTOMIZE_AES_ONOFF_STT
    static_cast<int32_t>(0x217056A7), // HONDA_CUSTOMIZE_CDC_AES_ONOFF_STT_SET
    static_cast<int32_t>(0x217056A8), // HONDA_CUSTOMIZE_AILD_HANDS_OFF_ALARM_STT
    static_cast<int32_t>(0x217056A9), // HONDA_CUSTOMIZE_CDC_AILD_HANDS_OFF_ALARM_STT_SET
    static_cast<int32_t>(0x217056AA), // HONDA_CUSTOMIZE_ALCA_GAP_SEARCH_CUST_STT
    static_cast<int32_t>(0x217056AB), // HONDA_CUSTOMIZE_CDC_ALCA_GAP_SEARCH_CUST_STT_SET
    static_cast<int32_t>(0x217056AC), // HONDA_CUSTOMIZE_ALCA_TURN_LEVER_CUST_STT
    static_cast<int32_t>(0x217056AD), // HONDA_CUSTOMIZE_CDC_ALCA_TURN_LEVER_CUST_STT_SET
    static_cast<int32_t>(0x217056AE), // HONDA_CUSTOMIZE_ALCR_ALC_ONOFF_CUST_STT
    static_cast<int32_t>(0x217056AF), // HONDA_CUSTOMIZE_CDC_ALCR_ALC_ONOFF_CUST_STT_SET
    static_cast<int32_t>(0x217056B0), // HONDA_CUSTOMIZE_ALC_NAVI_CUST_STT
    static_cast<int32_t>(0x217056B1), // HONDA_CUSTOMIZE_CDC_ALC_NAVI_CUST_STT_SET
    static_cast<int32_t>(0x217056B2), // HONDA_CUSTOMIZE_AMN_ONOFF_STT
    static_cast<int32_t>(0x217056B3), // HONDA_CUSTOMIZE_CDC_AMN_ONOFF_STT_SET
    static_cast<int32_t>(0x217056B4), // HONDA_CUSTOMIZE_AMN_NAV_TIMING_STT
    static_cast<int32_t>(0x217056B5), // HONDA_CUSTOMIZE_CDC_AMN_NAV_TIMING_STT_SET
    static_cast<int32_t>(0x217056B6), // HONDA_CUSTOMIZE_AMN_HOV_ENABLE_STT
    static_cast<int32_t>(0x217056B7), // HONDA_CUSTOMIZE_CDC_AMN_HOV_ENABLE_STT_SET
    static_cast<int32_t>(0x217056B8), // HONDA_CUSTOMIZE_AMN_EXPRESS_ENABLE_STT
    static_cast<int32_t>(0x217056B9), // HONDA_CUSTOMIZE_CDC_AMN_EXPRESS_ENABLE_STT_SET
    static_cast<int32_t>(0x217056BA), // HONDA_CUSTOMIZE_AMN_INTERRUPT_DISP_STT
    static_cast<int32_t>(0x217056BB), // HONDA_CUSTOMIZE_CDC_AMN_INTERRUPT_DISP_STT_SET
    static_cast<int32_t>(0x217056BC), // HONDA_CUSTOMIZE_DESS_CUST_STT
    static_cast<int32_t>(0x217056BD), // HONDA_CUSTOMIZE_CDC_DESS_CUST_STT_SET
    static_cast<int32_t>(0x217056BE), // HONDA_CUSTOMIZE_EW_FUNC_ONOFF_STT
    static_cast<int32_t>(0x217056BF), // HONDA_CUSTOMIZE_CDC_EW_FUNC_ONOFF_STT_SET
    static_cast<int32_t>(0x217056C0), // HONDA_CUSTOMIZE_EW_LV1_ONOFF_STT
    static_cast<int32_t>(0x217056C1), // HONDA_CUSTOMIZE_CDC_EW_LV1_ONOFF_STT_SET
    static_cast<int32_t>(0x217056C2), // HONDA_CUSTOMIZE_EW_ELATCH_ONOFF_STT
    static_cast<int32_t>(0x217056C3), // HONDA_CUSTOMIZE_CDC_EW_ELATCH_ONOFF_STT_SET
    static_cast<int32_t>(0x217056C4), // HONDA_CUSTOMIZE_EW_ELATCH_SENSE_STT
    static_cast<int32_t>(0x217056C5), // HONDA_CUSTOMIZE_CDC_EW_ELATCH_SENSE_STT_SET
    static_cast<int32_t>(0x217056C6), // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF
    static_cast<int32_t>(0x217056C7), // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF_SET
    static_cast<int32_t>(0x217056C8), // HONDA_CUSTOMIZE_ALARM_TYPE
    static_cast<int32_t>(0x217056C9), // HONDA_CUSTOMIZE_ALARM_TYPE_SET
    static_cast<int32_t>(0x217056CA), // HONDA_CUSTOMIZE_BSI_BUZZER_VOLUME_STT
    static_cast<int32_t>(0x217056CB), // HONDA_CUSTOMIZE_CDC_BSI_BUZZER_VOLUME_STT_SET
    static_cast<int32_t>(0x217056CC), // HONDA_CUSTOMIZE_BSI_RANGE_STT
    static_cast<int32_t>(0x217056CD), // HONDA_CUSTOMIZE_CDC_BSI_RANGE_STT_SET
    static_cast<int32_t>(0x217056CE), // HONDA_CUSTOMIZE_BSI_2R_STT
    static_cast<int32_t>(0x217056CF), // HONDA_CUSTOMIZE_CDC_BSI_2R_STT_SET
    static_cast<int32_t>(0x217056D0), // HONDA_CUSTOMIZE_BSI_TRAILER_STT
    static_cast<int32_t>(0x217056D1), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_STT_SET
    static_cast<int32_t>(0x217056D2), // HONDA_CUSTOMIZE_BSI_TRAILER_TYPE_STT
    static_cast<int32_t>(0x217056D3), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_TYPE_STT_SET
    static_cast<int32_t>(0x217056D4), // HONDA_CUSTOMIZE_BSI_TRAILER_WIDTH_STT
    static_cast<int32_t>(0x217056D5), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_WIDTH_STT_SET
    static_cast<int32_t>(0x217056D6), // HONDA_CUSTOMIZE_BSI_TRAILER_LENGTH_STT
    static_cast<int32_t>(0x217056D7), // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_LENGTH_STT_SET
    static_cast<int32_t>(0x217056D8), // HONDA_CUSTOMIZE_PCDW_ONOFF_STT
    static_cast<int32_t>(0x217056D9), // HONDA_CUSTOMIZE_CDC_PCDW_ONOFF_STT_SET
    static_cast<int32_t>(0x217056DA), // HONDA_CUSTOMIZE_ODSF_ONOFF
    static_cast<int32_t>(0x217056DB), // HONDA_CUSTOMIZE_ODSF_ONOFF_SET
    static_cast<int32_t>(0x217056DF), // HONDA_CUSTOMIZE_FCM_INFO_TSR_SRBUZ_ONOFF
    static_cast<int32_t>(0x217056E0), // HONDA_CUSTOMIZE_METER_TSR_SRBUZ_ONOFF_SET
    static_cast<int32_t>(0x217056E1), // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT
    static_cast<int32_t>(0x217056E2), // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT_SET
    static_cast<int32_t>(0x217056E3), // HONDA_CUSTOMIZE_ADAS_IN_PERSONAL_MODE
    static_cast<int32_t>(0x217056E4), // HONDA_CUSTOMIZE_ADAS_SETTINGS_INITIALIZE_STATUS
    static_cast<int32_t>(0x217056E5), // HONDA_CUSTOMIZE_ADAS_PERSONAL_STT_SEND_REQ
};

// ADAS_BULK_SET element -> the write it sets.
const int32_t kBulkElements[kBulkCount] = {
    static_cast<int32_t>(0x21705681), // [0] HONDA_CUSTOMIZE_CDC_AD_MAIN_STT_SET
    static_cast<int32_t>(0x21705683), // [1] HONDA_CUSTOMIZE_CDC_ACC_CC_MODE_STT_SET
    static_cast<int32_t>(0x21705685), // [2] HONDA_CUSTOMIZE_CDC_ACC_LIM_MODE_STT_SET
    static_cast<int32_t>(0x21705687), // [3] HONDA_CUSTOMIZE_CDC_LKAS_ENABLE_STT_SET
    static_cast<int32_t>(0x2170023C), // [4] HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET
    static_cast<int32_t>(0x21705689), // [5] HONDA_CUSTOMIZE_CDC_ACC_DIST_STT_SET
    static_cast<int32_t>(0x2170568B), // [6] HONDA_CUSTOMIZE_CDC_ACC_SLA_START_SPEED_STT_SET
    static_cast<int32_t>(0x2170022E), // [7] HONDA_CUSTOMIZE_ACC_CSA_SET
    static_cast<int32_t>(0x21700209), // [8] HONDA_CUSTOMIZE_ACC_BUZZER_SET
    static_cast<int32_t>(0x2170568D), // [9] HONDA_CUSTOMIZE_CDC_IACC_ONOFF_STT_SET
    static_cast<int32_t>(0x2170568F), // [10] HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_WO_AUTO_STT_SET
    static_cast<int32_t>(0x21705691), // [11] HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_W_AUTO_STT_SET
    static_cast<int32_t>(0x21705693), // [12] HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_KPH_STT_SET
    static_cast<int32_t>(0x21705695), // [13] HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_MPH_STT_SET
    static_cast<int32_t>(0x21705697), // [14] HONDA_CUSTOMIZE_CDC_ACC_BLINK_AXEL_STT_SET
    static_cast<int32_t>(0x21705699), // [15] HONDA_CUSTOMIZE_CDC_ACC_RESUME_ONOFF_STT_SET
    static_cast<int32_t>(0x2170569B), // [16] HONDA_CUSTOMIZE_CDC_ACC_AXELMODE_STT_SET
    static_cast<int32_t>(0x2170569D), // [17] HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET
    static_cast<int32_t>(0x2170569F), // [18] HONDA_CUSTOMIZE_CDC_ADA_FUNC_STT_SET
    static_cast<int32_t>(0x217056A1), // [19] HONDA_CUSTOMIZE_CDC_ADA_LONINTENSITY_STT_SET
    static_cast<int32_t>(0x217056A3), // [20] HONDA_CUSTOMIZE_CDC_ADA_LONCURVE_STT_SET
    static_cast<int32_t>(0x217056A5), // [21] HONDA_CUSTOMIZE_CDC_ADA_LATINTENSITY_STT_SET
    static_cast<int32_t>(0x217056A9), // [22] HONDA_CUSTOMIZE_CDC_AILD_HANDS_OFF_ALARM_STT_SET
    static_cast<int32_t>(0x21700228), // [23] HONDA_CUSTOMIZE_ALC_CUST_SET
    static_cast<int32_t>(0x217056AB), // [24] HONDA_CUSTOMIZE_CDC_ALCA_GAP_SEARCH_CUST_STT_SET
    static_cast<int32_t>(0x217056AD), // [25] HONDA_CUSTOMIZE_CDC_ALCA_TURN_LEVER_CUST_STT_SET
    static_cast<int32_t>(0x21700238), // [26] HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET
    static_cast<int32_t>(0x217056AF), // [27] HONDA_CUSTOMIZE_CDC_ALCR_ALC_ONOFF_CUST_STT_SET
    static_cast<int32_t>(0x21700244), // [28] HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET
    static_cast<int32_t>(0x217056B1), // [29] HONDA_CUSTOMIZE_CDC_ALC_NAVI_CUST_STT_SET
    static_cast<int32_t>(0x21700242), // [30] HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET
    static_cast<int32_t>(0x217056B3), // [31] HONDA_CUSTOMIZE_CDC_AMN_ONOFF_STT_SET
    static_cast<int32_t>(0x217056B5), // [32] HONDA_CUSTOMIZE_CDC_AMN_NAV_TIMING_STT_SET
    static_cast<int32_t>(0x217056B7), // [33] HONDA_CUSTOMIZE_CDC_AMN_HOV_ENABLE_STT_SET
    static_cast<int32_t>(0x217056B9), // [34] HONDA_CUSTOMIZE_CDC_AMN_EXPRESS_ENABLE_STT_SET
    static_cast<int32_t>(0x217056BB), // [35] HONDA_CUSTOMIZE_CDC_AMN_INTERRUPT_DISP_STT_SET
    static_cast<int32_t>(0x2170020D), // [36] HONDA_CUSTOMIZE_LKAS_BUZZER_SET
    static_cast<int32_t>(0x21700216), // [37] HONDA_CUSTOMIZE_SIF_SET
    static_cast<int32_t>(0x217056E2), // [38] HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT_SET
    static_cast<int32_t>(0x214056E7), // [39] HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT_SET
    static_cast<int32_t>(0x214056F7), // [40] HONDA_CUSTOMIZE_CDC_INTELLIGENT_LED_CST_STT
};

// The tables below are data, excluded from the line gate: the std::vector
// initialisers give gcov a cleanup landing pad on each lambda's closing
// line that no test can reach.
// GCOVR_EXCL_START
constexpr LogOutput kLog_0[] = {{"HONDA_CUSTOM_ADAS_E_BSI_ONOFF(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_1[] = {{"HONDA_CUSTOM_ADAS_E_BSI_RANGE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_2[] = {{"HONDA_CUSTOM_ADAS_E_BSI_2R(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_3[] = {{"HONDA_CUSTOM_ADAS_E_BSI_ONOFF_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_4[] = {{"HONDA_CUSTOM_ADAS_E_BSI_RANGE_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_5[] = {{"HONDA_CUSTOM_ADAS_E_BSI_2R_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_6[] = {{"HONDA_CUSTOMIZE_ADAS_MODE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_7[] = {{"HONDA_CUSTOMIZE_ADAS_MODE_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_8[] = {{"HONDA_CUSTOMIZE_ADAS_MODE_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_9[] = {{"HONDA_CUSTOMIZE_ADAS_MODE_RSN(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_10[] = {{"HONDA_CUSTOMIZE_PCDW_INH_REASON(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_11[] = {{"HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_12[] = {{"HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_13[] = {{"HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_OP_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_14[] = {{"HONDA_CUSTOMIZE_SIF_OP_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_15[] = {{"HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_16[] = {{"HONDA_CUSTOMIZE_ACC_MODE_STT_DNY_RSN(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_17[] = {{"HONDA_CUSTOMIZE_BSI_FAIL_LAMP_ON(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_18[] = {{"HONDA_CUSTOMIZE_BSI_FSYSTEM_FAIL(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_19[] = {{"HONDA_CUSTOMIZE_TLI_RED_FUN_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_20[] = {{"HONDA_CUSTOMIZE_TLI_RED_FUN(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_21[] = {{"HONDA_CUSTOMIZE_TLI_RED_FUNC_OP_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_22[] = {{"HONDA_CUSTOMIZE_TLI_GREEN_FUN_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_23[] = {{"HONDA_CUSTOMIZE_TLI_GREEN_FUN(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_24[] = {{"HONDA_CUSTOMIZE_TLI_GREEN_FUNC_OP_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_25[] = {{"HONDA_CUSTOMIZE_ADA_LON_AUTOJUDGE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_26[] = {{"HONDA_CUSTOMIZE_ADA_LAT_AUTOJUDGE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_27[] = {{"HONDA_CUSTOMIZE_CDC_INTELLIGENT_LED_CST_STT(v=%d)", 0, false}};
constexpr LogOutput kLog_28[] = {{"HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_29[] = {{"HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_OP_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_30[] = {{"HONDA_CUSTOMIZE_DAM_EYECLOSED_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_31[] = {{"HONDA_CUSTOMIZE_DAM_EYECLOSED_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_32[] = {{"HONDA_CUSTOMIZE_DAM_EYECLOSED_OP_DNY(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_33[] = {{"HONDA_CUSTOMIZE_ACC_BUZZER_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_34[] = {{"HONDA_CUSTOMIZE_ACC_BUZZER(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_35[] = {{"HONDA_CUSTOMIZE_CMBS_ALART_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_36[] = {{"HONDA_CUSTOMIZE_CMBS_ALART(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_37[] = {{"HONDA_CUSTOMIZE_LKAS_BUZZER_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_38[] = {{"HONDA_CUSTOMIZE_LKAS_BUZZER(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_39[] = {{"HONDA_CUSTOMIZE_SIF(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_40[] = {{"HONDA_CUSTOMIZE_SIF_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_41[] = {{"HONDA_CUSTOMIZE_TSR_DISP_ONOFF(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_42[] = {{"HONDA_CUSTOMIZE_TSR_DISP_ONOFF_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_43[] = {{"HONDA_CUSTOMIZE_TSR_WARN_STATUS(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_44[] = {{"HONDA_CUSTOMIZE_TSR_WARN_STATUS_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_45[] = {{"HONDA_CUSTOMIZE_TSR_WARN_KPH(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_46[] = {{"HONDA_CUSTOMIZE_TSR_WARN_KPH_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_47[] = {{"HONDA_CUSTOMIZE_TSR_WARN_MPH(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_48[] = {{"HONDA_CUSTOMIZE_TSR_WARN_MPH_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_49[] = {{"HONDA_CUSTOMIZE_ALC_CUST(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_50[] = {{"HONDA_CUSTOMIZE_ALC_CUST_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_51[] = {{"HONDA_CUSTOMIZE_FCTW_ATT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_52[] = {{"HONDA_CUSTOMIZE_FCTW_ATT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_53[] = {{"HONDA_CUSTOMIZE_ACC_CSA(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_54[] = {{"HONDA_CUSTOMIZE_ACC_CSA_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_55[] = {{"HONDA_CUSTOMIZE_ALCA_ALC_CUST(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_56[] = {{"HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_57[] = {{"HONDA_CUSTOMIZE_EW_CUST_RESULT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_58[] = {{"HONDA_CUSTOMIZE_EW_CUST_RESULT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_59[] = {{"HONDA_CUSTOMIZE_AHD_CUST_ONOFF(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_60[] = {{"HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_61[] = {{"HONDA_CUSTOMIZE_DMC_DROWSY_SETTING(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_62[] = {{"HONDA_CUSTOMIZE_DMC_DROWSY_SETTING_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_63[] = {{"HONDA_CUSTOMIZE_DMC_DIST_SETTING(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_64[] = {{"HONDA_CUSTOMIZE_DMC_DIST_SETTING_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_65[] = {{"HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_66[] = {{"HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_67[] = {{"HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_68[] = {{"HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_69[] = {{"HONDA_CUSTOMIZE_RDMS_ONE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_70[] = {{"HONDA_CUSTOMIZE_RDMS_ONE_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_71[] = {{"HONDA_CUSTOMIZE_RDMS_TWO(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_72[] = {{"HONDA_CUSTOMIZE_RDMS_TWO_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_73[] = {{"HONDA_CUSTOMIZE_AD_MAIN_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_74[] = {{"HONDA_CUSTOMIZE_CDC_AD_MAIN_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_75[] = {{"HONDA_CUSTOMIZE_ACC_CC_MODE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_76[] = {{"HONDA_CUSTOMIZE_CDC_ACC_CC_MODE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_77[] = {{"HONDA_CUSTOMIZE_ACC_LIM_MODE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_78[] = {{"HONDA_CUSTOMIZE_CDC_ACC_LIM_MODE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_79[] = {{"HONDA_CUSTOMIZE_LKAS_ENABLE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_80[] = {{"HONDA_CUSTOMIZE_CDC_LKAS_ENABLE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_81[] = {{"HONDA_CUSTOMIZE_ACC_DIST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_82[] = {{"HONDA_CUSTOMIZE_CDC_ACC_DIST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_83[] = {{"HONDA_CUSTOMIZE_ACC_SLA_START_SPEED_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_84[] = {{"HONDA_CUSTOMIZE_CDC_ACC_SLA_START_SPEED_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_85[] = {{"HONDA_CUSTOMIZE_IACC_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_86[] = {{"HONDA_CUSTOMIZE_CDC_IACC_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_87[] = {{"HONDA_CUSTOMIZE_ACC_SLA_MODE_WO_AUTO_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_88[] = {{"HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_WO_AUTO_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_89[] = {{"HONDA_CUSTOMIZE_ACC_SLA_MODE_W_AUTO_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_90[] = {{"HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_W_AUTO_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_91[] = {{"HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_92[] = {{"HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_KPH_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_93[] = {{"HONDA_CUSTOMIZE_ACC_SLA_OFFSET_MPH_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_94[] = {{"HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_MPH_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_95[] = {{"HONDA_CUSTOMIZE_ACC_BLINK_AXEL_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_96[] = {{"HONDA_CUSTOMIZE_CDC_ACC_BLINK_AXEL_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_97[] = {{"HONDA_CUSTOMIZE_ACC_RESUME_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_98[] = {{"HONDA_CUSTOMIZE_CDC_ACC_RESUME_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_99[] = {{"HONDA_CUSTOMIZE_ACC_AXELMODE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_100[] = {{"HONDA_CUSTOMIZE_CDC_ACC_AXELMODE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_101[] = {{"HONDA_CUSTOMIZE_ADA_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_102[] = {{"HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_103[] = {{"HONDA_CUSTOMIZE_ADA_FUNC_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_104[] = {{"HONDA_CUSTOMIZE_CDC_ADA_FUNC_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_105[] = {{"HONDA_CUSTOMIZE_ADA_LONINTENSITY_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_106[] = {{"HONDA_CUSTOMIZE_CDC_ADA_LONINTENSITY_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_107[] = {{"HONDA_CUSTOMIZE_ADA_LONCURVE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_108[] = {{"HONDA_CUSTOMIZE_CDC_ADA_LONCURVE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_109[] = {{"HONDA_CUSTOMIZE_ADA_LATINTENSITY_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_110[] = {{"HONDA_CUSTOMIZE_CDC_ADA_LATINTENSITY_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_111[] = {{"HONDA_CUSTOMIZE_AES_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_112[] = {{"HONDA_CUSTOMIZE_CDC_AES_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_113[] = {{"HONDA_CUSTOMIZE_AILD_HANDS_OFF_ALARM_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_114[] = {{"HONDA_CUSTOMIZE_CDC_AILD_HANDS_OFF_ALARM_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_115[] = {{"HONDA_CUSTOMIZE_ALCA_GAP_SEARCH_CUST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_116[] = {{"HONDA_CUSTOMIZE_CDC_ALCA_GAP_SEARCH_CUST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_117[] = {{"HONDA_CUSTOMIZE_ALCA_TURN_LEVER_CUST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_118[] = {{"HONDA_CUSTOMIZE_CDC_ALCA_TURN_LEVER_CUST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_119[] = {{"HONDA_CUSTOMIZE_ALCR_ALC_ONOFF_CUST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_120[] = {{"HONDA_CUSTOMIZE_CDC_ALCR_ALC_ONOFF_CUST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_121[] = {{"HONDA_CUSTOMIZE_ALC_NAVI_CUST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_122[] = {{"HONDA_CUSTOMIZE_CDC_ALC_NAVI_CUST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_123[] = {{"HONDA_CUSTOMIZE_AMN_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_124[] = {{"HONDA_CUSTOMIZE_CDC_AMN_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_125[] = {{"HONDA_CUSTOMIZE_AMN_NAV_TIMING_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_126[] = {{"HONDA_CUSTOMIZE_CDC_AMN_NAV_TIMING_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_127[] = {{"HONDA_CUSTOMIZE_AMN_HOV_ENABLE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_128[] = {{"HONDA_CUSTOMIZE_CDC_AMN_HOV_ENABLE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_129[] = {{"HONDA_CUSTOMIZE_AMN_EXPRESS_ENABLE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_130[] = {{"HONDA_CUSTOMIZE_CDC_AMN_EXPRESS_ENABLE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_131[] = {{"HONDA_CUSTOMIZE_AMN_INTERRUPT_DISP_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_132[] = {{"HONDA_CUSTOMIZE_CDC_AMN_INTERRUPT_DISP_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_133[] = {{"HONDA_CUSTOMIZE_DESS_CUST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_134[] = {{"HONDA_CUSTOMIZE_CDC_DESS_CUST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_135[] = {{"HONDA_CUSTOMIZE_EW_FUNC_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_136[] = {{"HONDA_CUSTOMIZE_CDC_EW_FUNC_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_137[] = {{"HONDA_CUSTOMIZE_EW_LV1_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_138[] = {{"HONDA_CUSTOMIZE_CDC_EW_LV1_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_139[] = {{"HONDA_CUSTOMIZE_EW_ELATCH_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_140[] = {{"HONDA_CUSTOMIZE_CDC_EW_ELATCH_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_141[] = {{"HONDA_CUSTOMIZE_EW_ELATCH_SENSE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_142[] = {{"HONDA_CUSTOMIZE_CDC_EW_ELATCH_SENSE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_143[] = {{"HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_144[] = {{"HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_145[] = {{"HONDA_CUSTOMIZE_ALARM_TYPE(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_146[] = {{"HONDA_CUSTOMIZE_ALARM_TYPE_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_147[] = {{"HONDA_CUSTOMIZE_BSI_BUZZER_VOLUME_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_148[] = {{"HONDA_CUSTOMIZE_CDC_BSI_BUZZER_VOLUME_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_149[] = {{"HONDA_CUSTOMIZE_BSI_RANGE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_150[] = {{"HONDA_CUSTOMIZE_CDC_BSI_RANGE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_151[] = {{"HONDA_CUSTOMIZE_BSI_2R_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_152[] = {{"HONDA_CUSTOMIZE_CDC_BSI_2R_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_153[] = {{"HONDA_CUSTOMIZE_BSI_TRAILER_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_154[] = {{"HONDA_CUSTOMIZE_CDC_BSI_TRAILER_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_155[] = {{"HONDA_CUSTOMIZE_BSI_TRAILER_TYPE_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_156[] = {{"HONDA_CUSTOMIZE_CDC_BSI_TRAILER_TYPE_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_157[] = {{"HONDA_CUSTOMIZE_BSI_TRAILER_WIDTH_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_158[] = {{"HONDA_CUSTOMIZE_CDC_BSI_TRAILER_WIDTH_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_159[] = {{"HONDA_CUSTOMIZE_BSI_TRAILER_LENGTH_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_160[] = {{"HONDA_CUSTOMIZE_CDC_BSI_TRAILER_LENGTH_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_161[] = {{"HONDA_CUSTOMIZE_PCDW_ONOFF_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_162[] = {{"HONDA_CUSTOMIZE_CDC_PCDW_ONOFF_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_163[] = {{"HONDA_CUSTOMIZE_ODSF_ONOFF(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_164[] = {{"HONDA_CUSTOMIZE_ODSF_ONOFF_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_165[] = {{"HONDA_CUSTOMIZE_FCM_INFO_TSR_SRBUZ_ONOFF(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_166[] = {{"HONDA_CUSTOMIZE_METER_TSR_SRBUZ_ONOFF_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_167[] = {{"HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_168[] = {{"HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT_SET(v=%d)", 0, false}};
constexpr LogOutput kLog_169[] = {{"HONDA_CUSTOMIZE_ADAS_IN_PERSONAL_MODE(v=%d)", 0, false}};
constexpr LogOutput kLog_170[] = {{"HONDA_CUSTOMIZE_ADAS_SETTINGS_INITIALIZE_STATUS(s=%d, v=%d)", 0, false, true}};
constexpr LogOutput kLog_171[] = {{"HONDA_CUSTOMIZE_ADAS_PERSONAL_STT_SEND_REQ(s=%d, v=%d)", 0, false, true}};

const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214051A1);
      b.name = "HONDA_CUSTOM_ADAS_E_BSI_ONOFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_0;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214051A2);
      b.name = "HONDA_CUSTOM_ADAS_E_BSI_RANGE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_1;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214051A3);
      b.name = "HONDA_CUSTOM_ADAS_E_BSI_2R";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_2;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405600);
      b.name = "HONDA_CUSTOM_ADAS_E_BSI_ONOFF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214051A1); // HONDA_CUSTOM_ADAS_E_BSI_ONOFF
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_3;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405601);
      b.name = "HONDA_CUSTOM_ADAS_E_BSI_RANGE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214051A2); // HONDA_CUSTOM_ADAS_E_BSI_RANGE
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_4;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405602);
      b.name = "HONDA_CUSTOM_ADAS_E_BSI_2R_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214051A3); // HONDA_CUSTOM_ADAS_E_BSI_2R
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_5;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405603);
      b.name = "HONDA_CUSTOMIZE_ADAS_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_6;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405606);
      b.name = "HONDA_CUSTOMIZE_ADAS_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21405603); // HONDA_CUSTOMIZE_ADAS_MODE
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_7;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405607);
      b.name = "HONDA_CUSTOMIZE_ADAS_MODE_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_8;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405608);
      b.name = "HONDA_CUSTOMIZE_ADAS_MODE_RSN";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_9;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056E6);
      b.name = "HONDA_CUSTOMIZE_PCDW_INH_REASON";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_10;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056E7);
      b.name = "HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214056E8); // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_11;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056E8);
      b.name = "HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_12;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056E9);
      b.name = "HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_OP_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_13;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056EA);
      b.name = "HONDA_CUSTOMIZE_SIF_OP_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_14;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056EB);
      b.name = "HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_15;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056EC);
      b.name = "HONDA_CUSTOMIZE_ACC_MODE_STT_DNY_RSN";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_16;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056ED);
      b.name = "HONDA_CUSTOMIZE_BSI_FAIL_LAMP_ON";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_17;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056EE);
      b.name = "HONDA_CUSTOMIZE_BSI_FSYSTEM_FAIL";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_18;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056EF);
      b.name = "HONDA_CUSTOMIZE_TLI_RED_FUN_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214056F0); // HONDA_CUSTOMIZE_TLI_RED_FUN
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_19;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F0);
      b.name = "HONDA_CUSTOMIZE_TLI_RED_FUN";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_20;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F1);
      b.name = "HONDA_CUSTOMIZE_TLI_RED_FUNC_OP_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_21;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F2);
      b.name = "HONDA_CUSTOMIZE_TLI_GREEN_FUN_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214056F3); // HONDA_CUSTOMIZE_TLI_GREEN_FUN
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_22;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F3);
      b.name = "HONDA_CUSTOMIZE_TLI_GREEN_FUN";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_23;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F4);
      b.name = "HONDA_CUSTOMIZE_TLI_GREEN_FUNC_OP_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_24;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F5);
      b.name = "HONDA_CUSTOMIZE_ADA_LON_AUTOJUDGE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_25;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F6);
      b.name = "HONDA_CUSTOMIZE_ADA_LAT_AUTOJUDGE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_26;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F7);
      b.name = "HONDA_CUSTOMIZE_CDC_INTELLIGENT_LED_CST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214056F8); // HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_27;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F8);
      b.name = "HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_28;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056F9);
      b.name = "HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_OP_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_29;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056FA);
      b.name = "HONDA_CUSTOMIZE_DAM_EYECLOSED_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_30;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056FB);
      b.name = "HONDA_CUSTOMIZE_DAM_EYECLOSED_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x214056FA); // HONDA_CUSTOMIZE_DAM_EYECLOSED_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_31;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x214056FC);
      b.name = "HONDA_CUSTOMIZE_DAM_EYECLOSED_OP_DNY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_32;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700209);
      b.name = "HONDA_CUSTOMIZE_ACC_BUZZER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170020A); // HONDA_CUSTOMIZE_ACC_BUZZER
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_33;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170020A);
      b.name = "HONDA_CUSTOMIZE_ACC_BUZZER";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_34;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170020B);
      b.name = "HONDA_CUSTOMIZE_CMBS_ALART_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170020C); // HONDA_CUSTOMIZE_CMBS_ALART
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_35;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170020C);
      b.name = "HONDA_CUSTOMIZE_CMBS_ALART";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_36;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      // Sent only, with no Seq 1 wait or echo, until Honda answers Q7:
      // its read is the guidance status, not this setting.
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170020D);
      b.name = "HONDA_CUSTOMIZE_LKAS_BUZZER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_37;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170020E);
      b.name = "HONDA_CUSTOMIZE_LKAS_BUZZER";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_38;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700215);
      b.name = "HONDA_CUSTOMIZE_SIF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_39;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700216);
      b.name = "HONDA_CUSTOMIZE_SIF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700215); // HONDA_CUSTOMIZE_SIF
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_40;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170021D);
      b.name = "HONDA_CUSTOMIZE_TSR_DISP_ONOFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_41;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170021E);
      b.name = "HONDA_CUSTOMIZE_TSR_DISP_ONOFF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170021D); // HONDA_CUSTOMIZE_TSR_DISP_ONOFF
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_42;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170021F);
      b.name = "HONDA_CUSTOMIZE_TSR_WARN_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_43;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      // Sent only, with no Seq 1 wait or echo, until Honda answers Q6:
      // its read reports ON / OFF in the opposite coding.
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700220);
      b.name = "HONDA_CUSTOMIZE_TSR_WARN_STATUS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_44;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700221);
      b.name = "HONDA_CUSTOMIZE_TSR_WARN_KPH";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_45;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700222);
      b.name = "HONDA_CUSTOMIZE_TSR_WARN_KPH_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700221); // HONDA_CUSTOMIZE_TSR_WARN_KPH
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_46;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700223);
      b.name = "HONDA_CUSTOMIZE_TSR_WARN_MPH";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_47;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700224);
      b.name = "HONDA_CUSTOMIZE_TSR_WARN_MPH_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700223); // HONDA_CUSTOMIZE_TSR_WARN_MPH
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_48;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700227);
      b.name = "HONDA_CUSTOMIZE_ALC_CUST";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_49;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700228);
      b.name = "HONDA_CUSTOMIZE_ALC_CUST_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700227); // HONDA_CUSTOMIZE_ALC_CUST
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_50;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170022B);
      b.name = "HONDA_CUSTOMIZE_FCTW_ATT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_51;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170022C);
      b.name = "HONDA_CUSTOMIZE_FCTW_ATT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170022B); // HONDA_CUSTOMIZE_FCTW_ATT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_52;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170022D);
      b.name = "HONDA_CUSTOMIZE_ACC_CSA";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_53;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170022E);
      b.name = "HONDA_CUSTOMIZE_ACC_CSA_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170022D); // HONDA_CUSTOMIZE_ACC_CSA
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_54;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700237);
      b.name = "HONDA_CUSTOMIZE_ALCA_ALC_CUST";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_55;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700238);
      b.name = "HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700237); // HONDA_CUSTOMIZE_ALCA_ALC_CUST
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_56;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700239);
      b.name = "HONDA_CUSTOMIZE_EW_CUST_RESULT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_57;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170023A);
      b.name = "HONDA_CUSTOMIZE_EW_CUST_RESULT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700239); // HONDA_CUSTOMIZE_EW_CUST_RESULT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_58;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170023B);
      b.name = "HONDA_CUSTOMIZE_AHD_CUST_ONOFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_59;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170023C);
      b.name = "HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170023B); // HONDA_CUSTOMIZE_AHD_CUST_ONOFF
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_60;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170023D);
      b.name = "HONDA_CUSTOMIZE_DMC_DROWSY_SETTING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_61;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170023E);
      b.name = "HONDA_CUSTOMIZE_DMC_DROWSY_SETTING_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170023D); // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_62;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170023F);
      b.name = "HONDA_CUSTOMIZE_DMC_DIST_SETTING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_63;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700240);
      b.name = "HONDA_CUSTOMIZE_DMC_DIST_SETTING_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170023F); // HONDA_CUSTOMIZE_DMC_DIST_SETTING
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_64;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700241);
      b.name = "HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_65;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700242);
      b.name = "HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700241); // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_66;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700243);
      b.name = "HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_67;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700244);
      b.name = "HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21700243); // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_68;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705612);
      b.name = "HONDA_CUSTOMIZE_RDMS_ONE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_69;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705613);
      b.name = "HONDA_CUSTOMIZE_RDMS_ONE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705612); // HONDA_CUSTOMIZE_RDMS_ONE
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_70;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705614);
      b.name = "HONDA_CUSTOMIZE_RDMS_TWO";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_71;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705615);
      b.name = "HONDA_CUSTOMIZE_RDMS_TWO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705614); // HONDA_CUSTOMIZE_RDMS_TWO
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_72;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705680);
      b.name = "HONDA_CUSTOMIZE_AD_MAIN_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_73;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705681);
      b.name = "HONDA_CUSTOMIZE_CDC_AD_MAIN_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705680); // HONDA_CUSTOMIZE_AD_MAIN_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_74;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705682);
      b.name = "HONDA_CUSTOMIZE_ACC_CC_MODE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_75;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705683);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_CC_MODE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705682); // HONDA_CUSTOMIZE_ACC_CC_MODE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_76;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705684);
      b.name = "HONDA_CUSTOMIZE_ACC_LIM_MODE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_77;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705685);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_LIM_MODE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705684); // HONDA_CUSTOMIZE_ACC_LIM_MODE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_78;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705686);
      b.name = "HONDA_CUSTOMIZE_LKAS_ENABLE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_79;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705687);
      b.name = "HONDA_CUSTOMIZE_CDC_LKAS_ENABLE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705686); // HONDA_CUSTOMIZE_LKAS_ENABLE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_80;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705688);
      b.name = "HONDA_CUSTOMIZE_ACC_DIST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_81;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705689);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_DIST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705688); // HONDA_CUSTOMIZE_ACC_DIST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_82;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170568A);
      b.name = "HONDA_CUSTOMIZE_ACC_SLA_START_SPEED_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_83;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170568B);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_SLA_START_SPEED_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170568A); // HONDA_CUSTOMIZE_ACC_SLA_START_SPEED_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_84;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170568C);
      b.name = "HONDA_CUSTOMIZE_IACC_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_85;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170568D);
      b.name = "HONDA_CUSTOMIZE_CDC_IACC_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170568C); // HONDA_CUSTOMIZE_IACC_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_86;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170568E);
      b.name = "HONDA_CUSTOMIZE_ACC_SLA_MODE_WO_AUTO_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_87;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170568F);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_WO_AUTO_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170568E); // HONDA_CUSTOMIZE_ACC_SLA_MODE_WO_AUTO_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_88;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705690);
      b.name = "HONDA_CUSTOMIZE_ACC_SLA_MODE_W_AUTO_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_89;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705691);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_W_AUTO_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705690); // HONDA_CUSTOMIZE_ACC_SLA_MODE_W_AUTO_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_90;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705692);
      b.name = "HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_91;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705693);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_KPH_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 8 bits
      b.minValue = 0;
      b.maxValue = 255;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705692); // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_92;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705694);
      b.name = "HONDA_CUSTOMIZE_ACC_SLA_OFFSET_MPH_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_93;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705695);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_MPH_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 8 bits
      b.minValue = 0;
      b.maxValue = 255;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705694); // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_MPH_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_94;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705696);
      b.name = "HONDA_CUSTOMIZE_ACC_BLINK_AXEL_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_95;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705697);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_BLINK_AXEL_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705696); // HONDA_CUSTOMIZE_ACC_BLINK_AXEL_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_96;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705698);
      b.name = "HONDA_CUSTOMIZE_ACC_RESUME_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_97;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705699);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_RESUME_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x21705698); // HONDA_CUSTOMIZE_ACC_RESUME_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_98;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170569A);
      b.name = "HONDA_CUSTOMIZE_ACC_AXELMODE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_99;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170569B);
      b.name = "HONDA_CUSTOMIZE_CDC_ACC_AXELMODE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170569A); // HONDA_CUSTOMIZE_ACC_AXELMODE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_100;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170569C);
      b.name = "HONDA_CUSTOMIZE_ADA_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_101;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170569D);
      b.name = "HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 3;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170569C); // HONDA_CUSTOMIZE_ADA_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.operableSignalId = kCidOperable;
      b.logOutputs = kLog_102;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170569E);
      b.name = "HONDA_CUSTOMIZE_ADA_FUNC_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_103;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170569F);
      b.name = "HONDA_CUSTOMIZE_CDC_ADA_FUNC_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x2170569E); // HONDA_CUSTOMIZE_ADA_FUNC_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.operableSignalId = kCidOperable;
      b.logOutputs = kLog_104;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A0);
      b.name = "HONDA_CUSTOMIZE_ADA_LONINTENSITY_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_105;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A1);
      b.name = "HONDA_CUSTOMIZE_CDC_ADA_LONINTENSITY_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056A0); // HONDA_CUSTOMIZE_ADA_LONINTENSITY_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.operableSignalId = kCidOperable;
      b.logOutputs = kLog_106;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A2);
      b.name = "HONDA_CUSTOMIZE_ADA_LONCURVE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_107;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A3);
      b.name = "HONDA_CUSTOMIZE_CDC_ADA_LONCURVE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056A2); // HONDA_CUSTOMIZE_ADA_LONCURVE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.operableSignalId = kCidOperable;
      b.logOutputs = kLog_108;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A4);
      b.name = "HONDA_CUSTOMIZE_ADA_LATINTENSITY_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_109;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A5);
      b.name = "HONDA_CUSTOMIZE_CDC_ADA_LATINTENSITY_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056A4); // HONDA_CUSTOMIZE_ADA_LATINTENSITY_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.operableSignalId = kCidOperable;
      b.logOutputs = kLog_110;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A6);
      b.name = "HONDA_CUSTOMIZE_AES_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_111;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A7);
      b.name = "HONDA_CUSTOMIZE_CDC_AES_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056A6); // HONDA_CUSTOMIZE_AES_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_112;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A8);
      b.name = "HONDA_CUSTOMIZE_AILD_HANDS_OFF_ALARM_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_113;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056A9);
      b.name = "HONDA_CUSTOMIZE_CDC_AILD_HANDS_OFF_ALARM_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056A8); // HONDA_CUSTOMIZE_AILD_HANDS_OFF_ALARM_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_114;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056AA);
      b.name = "HONDA_CUSTOMIZE_ALCA_GAP_SEARCH_CUST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_115;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056AB);
      b.name = "HONDA_CUSTOMIZE_CDC_ALCA_GAP_SEARCH_CUST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056AA); // HONDA_CUSTOMIZE_ALCA_GAP_SEARCH_CUST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_116;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056AC);
      b.name = "HONDA_CUSTOMIZE_ALCA_TURN_LEVER_CUST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_117;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056AD);
      b.name = "HONDA_CUSTOMIZE_CDC_ALCA_TURN_LEVER_CUST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056AC); // HONDA_CUSTOMIZE_ALCA_TURN_LEVER_CUST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_118;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056AE);
      b.name = "HONDA_CUSTOMIZE_ALCR_ALC_ONOFF_CUST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_119;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056AF);
      b.name = "HONDA_CUSTOMIZE_CDC_ALCR_ALC_ONOFF_CUST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056AE); // HONDA_CUSTOMIZE_ALCR_ALC_ONOFF_CUST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_120;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B0);
      b.name = "HONDA_CUSTOMIZE_ALC_NAVI_CUST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_121;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B1);
      b.name = "HONDA_CUSTOMIZE_CDC_ALC_NAVI_CUST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056B0); // HONDA_CUSTOMIZE_ALC_NAVI_CUST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_122;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B2);
      b.name = "HONDA_CUSTOMIZE_AMN_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_123;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B3);
      b.name = "HONDA_CUSTOMIZE_CDC_AMN_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056B2); // HONDA_CUSTOMIZE_AMN_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_124;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B4);
      b.name = "HONDA_CUSTOMIZE_AMN_NAV_TIMING_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_125;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B5);
      b.name = "HONDA_CUSTOMIZE_CDC_AMN_NAV_TIMING_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056B4); // HONDA_CUSTOMIZE_AMN_NAV_TIMING_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_126;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B6);
      b.name = "HONDA_CUSTOMIZE_AMN_HOV_ENABLE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_127;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B7);
      b.name = "HONDA_CUSTOMIZE_CDC_AMN_HOV_ENABLE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056B6); // HONDA_CUSTOMIZE_AMN_HOV_ENABLE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_128;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B8);
      b.name = "HONDA_CUSTOMIZE_AMN_EXPRESS_ENABLE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_129;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056B9);
      b.name = "HONDA_CUSTOMIZE_CDC_AMN_EXPRESS_ENABLE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056B8); // HONDA_CUSTOMIZE_AMN_EXPRESS_ENABLE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_130;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056BA);
      b.name = "HONDA_CUSTOMIZE_AMN_INTERRUPT_DISP_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_131;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056BB);
      b.name = "HONDA_CUSTOMIZE_CDC_AMN_INTERRUPT_DISP_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056BA); // HONDA_CUSTOMIZE_AMN_INTERRUPT_DISP_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_132;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056BC);
      b.name = "HONDA_CUSTOMIZE_DESS_CUST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_133;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056BD);
      b.name = "HONDA_CUSTOMIZE_CDC_DESS_CUST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056BC); // HONDA_CUSTOMIZE_DESS_CUST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_134;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056BE);
      b.name = "HONDA_CUSTOMIZE_EW_FUNC_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_135;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056BF);
      b.name = "HONDA_CUSTOMIZE_CDC_EW_FUNC_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056BE); // HONDA_CUSTOMIZE_EW_FUNC_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_136;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C0);
      b.name = "HONDA_CUSTOMIZE_EW_LV1_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_137;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C1);
      b.name = "HONDA_CUSTOMIZE_CDC_EW_LV1_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056C0); // HONDA_CUSTOMIZE_EW_LV1_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_138;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C2);
      b.name = "HONDA_CUSTOMIZE_EW_ELATCH_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_139;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C3);
      b.name = "HONDA_CUSTOMIZE_CDC_EW_ELATCH_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056C2); // HONDA_CUSTOMIZE_EW_ELATCH_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_140;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C4);
      b.name = "HONDA_CUSTOMIZE_EW_ELATCH_SENSE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_141;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      // Sent only, with no Seq 1 wait or echo, until Honda answers Q8:
      // its read reports another quantity (low / standard).
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C5);
      b.name = "HONDA_CUSTOMIZE_CDC_EW_ELATCH_SENSE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_142;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C6);
      b.name = "HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_143;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C7);
      b.name = "HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056C6); // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_144;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C8);
      b.name = "HONDA_CUSTOMIZE_ALARM_TYPE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_145;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056C9);
      b.name = "HONDA_CUSTOMIZE_ALARM_TYPE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056C8); // HONDA_CUSTOMIZE_ALARM_TYPE
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_146;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056CA);
      b.name = "HONDA_CUSTOMIZE_BSI_BUZZER_VOLUME_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_147;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      // Sent only, with no Seq 1 wait or echo, until Honda answers Q9:
      // its read has no 26M signal.
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056CB);
      b.name = "HONDA_CUSTOMIZE_CDC_BSI_BUZZER_VOLUME_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_148;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056CC);
      b.name = "HONDA_CUSTOMIZE_BSI_RANGE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_149;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056CD);
      b.name = "HONDA_CUSTOMIZE_CDC_BSI_RANGE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056CC); // HONDA_CUSTOMIZE_BSI_RANGE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_150;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056CE);
      b.name = "HONDA_CUSTOMIZE_BSI_2R_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_151;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056CF);
      b.name = "HONDA_CUSTOMIZE_CDC_BSI_2R_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056CE); // HONDA_CUSTOMIZE_BSI_2R_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_152;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D0);
      b.name = "HONDA_CUSTOMIZE_BSI_TRAILER_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_153;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D1);
      b.name = "HONDA_CUSTOMIZE_CDC_BSI_TRAILER_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056D0); // HONDA_CUSTOMIZE_BSI_TRAILER_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_154;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D2);
      b.name = "HONDA_CUSTOMIZE_BSI_TRAILER_TYPE_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_155;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D3);
      b.name = "HONDA_CUSTOMIZE_CDC_BSI_TRAILER_TYPE_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056D2); // HONDA_CUSTOMIZE_BSI_TRAILER_TYPE_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_156;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D4);
      b.name = "HONDA_CUSTOMIZE_BSI_TRAILER_WIDTH_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_157;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D5);
      b.name = "HONDA_CUSTOMIZE_CDC_BSI_TRAILER_WIDTH_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 4 bits
      b.minValue = 0;
      b.maxValue = 15;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056D4); // HONDA_CUSTOMIZE_BSI_TRAILER_WIDTH_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_158;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D6);
      b.name = "HONDA_CUSTOMIZE_BSI_TRAILER_LENGTH_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_159;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D7);
      b.name = "HONDA_CUSTOMIZE_CDC_BSI_TRAILER_LENGTH_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 8 bits
      b.minValue = 0;
      b.maxValue = 255;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056D6); // HONDA_CUSTOMIZE_BSI_TRAILER_LENGTH_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_160;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D8);
      b.name = "HONDA_CUSTOMIZE_PCDW_ONOFF_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_161;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056D9);
      b.name = "HONDA_CUSTOMIZE_CDC_PCDW_ONOFF_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056D8); // HONDA_CUSTOMIZE_PCDW_ONOFF_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_162;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056DA);
      b.name = "HONDA_CUSTOMIZE_ODSF_ONOFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_163;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056DB);
      b.name = "HONDA_CUSTOMIZE_ODSF_ONOFF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056DA); // HONDA_CUSTOMIZE_ODSF_ONOFF
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_164;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056DF);
      b.name = "HONDA_CUSTOMIZE_FCM_INFO_TSR_SRBUZ_ONOFF";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_165;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056E0);
      b.name = "HONDA_CUSTOMIZE_METER_TSR_SRBUZ_ONOFF_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056DF); // HONDA_CUSTOMIZE_FCM_INFO_TSR_SRBUZ_ONOFF
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_166;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056E1);
      b.name = "HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_167;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056E2);
      b.name = "HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 2 bits
      b.minValue = 0;
      b.maxValue = 3;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(0x217056E1); // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT
      b.requestTimeoutMs = kRequestTimeoutMs;
      b.interruptionPrevious = true;
      b.noAnswerDefault = true;
      b.logOutputs = kLog_168;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056E3);
      b.name = "HONDA_CUSTOMIZE_ADAS_IN_PERSONAL_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.hasRange = true;  // the signal's 3 bits
      b.minValue = 0;
      b.maxValue = 7;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_169;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056E4);
      b.name = "HONDA_CUSTOMIZE_ADAS_SETTINGS_INITIALIZE_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_170;
      b.logOutputCount = 1U;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x217056E5);
      b.name = "HONDA_CUSTOMIZE_ADAS_PERSONAL_STT_SEND_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = kLossMs;
      b.logOutputs = kLog_171;
      b.logOutputCount = 1U;
      return b;
    }(),
};
// GCOVR_EXCL_STOP

bool firstRaw(const VehiclePropValue &v, int32_t *out) {
  if (!v.value.int32Values.empty()) {
    *out = v.value.int32Values[0];
    return true;
  }
  if (!v.value.byteValues.empty()) {
    *out = v.value.byteValues[0];
    return true;
  }
  return false;
}

}  // namespace

HondaAdasVehicleSettingsModule::HondaAdasVehicleSettingsModule(
    ::honda::oem::VehiclePropertyStore *propStore, ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}

HondaAdasVehicleSettingsModule::~HondaAdasVehicleSettingsModule() {
  // The timers outlive this class's members; stop them first.
  mRequestTimer.reset();
}

bool HondaAdasVehicleSettingsModule::isManagedProperty(int32_t propId) {
  return std::binary_search(std::begin(kManagedIds), std::end(kManagedIds), propId);
}

void HondaAdasVehicleSettingsModule::onCreate() {
  initStaticConfig(kHondaConfigAdasVehicleSettings, kHondaConfigAdasVehicleSettingsCount);
  seedBindings(kBindings, sizeof(kBindings) / sizeof(kBindings[0]));
}

VehiclePropValuePtr HondaAdasVehicleSettingsModule::get(const VehiclePropValue &request,
                                                        StatusCode *outStatus) {
  if (request.prop != kFbd && request.prop != kBulk) {
    return handleGet(request, outStatus);
  }
  VehiclePropValue v{};
  v.prop = request.prop;
  if (request.prop == kFbd) {
    v.value.int32Values = {mFbd.load()};
  } else {
    std::lock_guard<std::mutex> lock(mMutex);
    v.value.int32Values = mBulk;
  }
  if (outStatus) *outStatus = StatusCode::OK;
  return getValuePool()->obtain(v);
}

StatusCode HondaAdasVehicleSettingsModule::set(const VehiclePropValue &value) {
  if (value.prop == kFbd) {
    return setFbd(value);
  }
  if (value.prop == kBulk) {
    return setBulk(value);
  }
  const HondaBinding *b = binding(value.prop);
  if (b != nullptr && b->request == RequestSequence::SETTING &&
      getStatus(b->requestResponsePropId, 0) == PropStatus::ERROR_COMM) {
    return StatusCode::NOT_AVAILABLE;  // its read is interrupted
  }
  if (value.prop == kAdaSet && mFbd.load() == 0) {
    return StatusCode::NOT_AVAILABLE;  // 3 is held while display operation is disabled
  }
  return handleSet(value);
}

void HondaAdasVehicleSettingsModule::onPowerStateChanged(bool fullPower) {
  HondaModuleBase::onPowerStateChanged(fullPower);
  if (!fullPower) {
    return;
  }
  {
    std::lock_guard<std::mutex> lock(mRequestMutex);
    mFbd.store(0);
  }
  {
    std::lock_guard<std::mutex> lock(mMutex);
    for (Repeat &r : mRepeat) {
      r = Repeat{};
    }
  }
  VehiclePropValue shown{};
  shown.prop = kFbd;
  shown.value.int32Values = {0};
  (void)writeAndNotify(shown);
}

StatusCode HondaAdasVehicleSettingsModule::setFbd(const VehiclePropValue &value) {
  if (value.value.int32Values.empty() ||
      (value.value.int32Values[0] != 0 && value.value.int32Values[0] != 1)) {
    return StatusCode::INVALID_ARG;
  }
  const int32_t fbd = value.value.int32Values[0];
  StatusCode sent = StatusCode::OK;
  {
    // Under the request lock, as the idle echo of ADA_ONOFF_STT sends.
    std::lock_guard<std::mutex> lock(mRequestMutex);
    mFbd.store(fbd);
    const HondaBinding *b = binding(kAdaSet);
    VehiclePropValue out{};
    out.prop = kAdaSet;
    int32_t raw = kDisplayOperationDisabled;
    if (fbd == 1) {
      std::lock_guard<std::mutex> inputs(mMutex);
      raw = mAdaRead;
    }
    if (raw >= 0) {  // nothing received yet: nothing to send back
      out.value.int32Values = {raw};
      sent = HondaModuleBase::sendValue(*b, out);
      if (sent == StatusCode::OK) {
        RequestState &st = mRequests[kAdaSet];
        st.haveSent = true;
        st.sent = raw;
      }
    }
  }
  VehiclePropValue shown{};
  shown.prop = kFbd;
  shown.value.int32Values = {fbd};
  (void)writeAndNotify(shown);
  return sent;
}

StatusCode HondaAdasVehicleSettingsModule::setBulk(const VehiclePropValue &value) {
  if (value.value.int32Values.size() != kBulkCount) {
    return StatusCode::INVALID_ARG;
  }
  {
    std::lock_guard<std::mutex> lock(mMutex);
    mBulk = value.value.int32Values;
  }
  (void)writeAndNotify(value);
  // -1 = not configured; an element its write refuses is left as it is.
  for (std::size_t i = 0; i < kBulkCount; ++i) {
    const int32_t v = value.value.int32Values[i];
    if (v < 0) {
      continue;
    }
    VehiclePropValue element{};
    element.prop = kBulkElements[i];
    element.value.int32Values = {v};
    (void)set(element);
  }
  return StatusCode::OK;
}

bool HondaAdasVehicleSettingsModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  if (value.prop == kFbd) {
    return true;  // FBD is the app's; the field decoded under its id is ADA_ONOFF_STT
  }
  int32_t raw = 0;
  if (value.prop == kAdaRead && firstRaw(value, &raw)) {
    std::lock_guard<std::mutex> lock(mMutex);
    mAdaRead = raw;
  }
  for (std::size_t i = 0; i < sizeof(kAutojudge) / sizeof(kAutojudge[0]); ++i) {
    if (value.prop != kAutojudge[i] || !firstRaw(value, &raw)) {
      continue;
    }
    const bool lost = getStatus(value.prop, 0) == PropStatus::ERROR_COMM;
    {
      std::lock_guard<std::mutex> lock(mMutex);
      Repeat &r = mRepeat[i];
      if (lost && !r.recount) {
        r.count = 0;  // after a loss the five are counted again
        r.recount = true;
      }
      r.count = (r.count > 0 && r.raw == raw) ? r.count + 1 : 1;
      r.raw = raw;
      if (r.count >= kAutojudgeRepeats) {
        r.recount = false;
        break;
      }
    }
    // Not taken yet, but received: the read is not interrupted.
    restartReception(value.prop);
    return true;
  }
  return handleInbound(value);
}

StatusCode HondaAdasVehicleSettingsModule::sendValue(const HondaBinding &b,
                                                     const VehiclePropValue &value) {
  if (b.propId == kAdaSet && mFbd.load() == 0) {
    VehiclePropValue held = value;
    held.value.int32Values = {kDisplayOperationDisabled};
    held.value.byteValues.clear();
    return HondaModuleBase::sendValue(b, held);
  }
  return HondaModuleBase::sendValue(b, value);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
