/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaVehicleSettingsModule — the Other_ECU vehicle settings of the ELM,
 * PHDDR, AVAS, ENTRY, PTG, COREE, SCMS and TPMS workbooks
 * (21_Vehicle_Property-Other_ECU/6-8_Vehicle_Settings), as
 * integration/reports/other-ecu-vs-audit.md describes them, with the
 * decisions D1-D4 of other-ecu-vs-decision-review.md.
 *
 * The tables (kLog_*, kManagedIds, kBindings) are the generator's output for
 * those workbooks, from configs/request_sequences.csv,
 * request_sequence_overrides.csv, comm_loss_common.csv and start_values.csv:
 *   - every →Seq 1 write is SETTING with a 1000 ms wait, its start value at
 *     cold start and resume, its initial value sent while its read is lost
 *     (interruptionDefault) and when a request gets no answer at all
 *     (noAnswerDefault, D1);
 *   - every read is lost after 2000 ms: status ERROR, its initial value (D2).
 * The code below adds what no binding field covers:
 *   - a write is refused while the read that answers it is lost (D2);
 *   - an ENTRY write is also sent in METER_0CD9AE00 (D3a);
 *   - WELCOM_LIGHT_1_2 is derived from two signals and its write split into
 *     them (D3d);
 *   - TPMS_HMI_VARIATION changes only after 5 equal receptions (Seq_TPMS).
 * Every write goes into the frame the platform holds for its id, so the
 * frame's cycle, alive counter and checksum stay with its transmitter
 * (D4b).
 *
 * The vehicle_m tree registers this module ahead of honda_all_porp, which
 * keeps the properties of these workbooks the audit marks blocked or out of
 * scope for 26M.
 */
// LOG_TAG must be defined BEFORE any include: Panasonic's Logger.h builds
// its tag from it and liblog defines it as NULL when it is unset.
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaVehicleSettingsModule"

#include "HondaVehicleSettingsModule.h"
#include "DefaultConfigHondaVehicleSettings.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {
// HONDA_CUSTOMIZE_ELM_AHB — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_AHB[] = {
    {"HONDA_CUSTOMIZE_ELM_AHB(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_AHB_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_AHB_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_AHB_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_ADB — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ADB[] = {
    {"HONDA_CUSTOMIZE_ELM_ADB(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_ADB_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ADB_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_ADB_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE[] = {
    {"HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER[] = {
    {"HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_DRL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_DRL[] = {
    {"HONDA_CUSTOMIZE_ELM_DRL(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_DRL_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_DRL_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_DRL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN[] = {
    {"HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM[] = {
    {"HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN[] = {
    {"HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_SEQ_TURN — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN[] = {
    {"HONDA_CUSTOMIZE_ELM_SEQ_TURN(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_ACL_PLUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS[] = {
    {"HONDA_CUSTOMIZE_ELM_ACL_PLUS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_OTHER_LAMP — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP[] = {
    {"HONDA_CUSTOMIZE_ELM_OTHER_LAMP(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET[] = {
    {"HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS[] = {
    {"HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WELCOME_SOUND — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOME_SOUND[] = {
    {"HONDA_CUSTOMIZE_WELCOME_SOUND(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WELCOME_SOUND_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOME_SOUND_SET[] = {
    {"HONDA_CUSTOMIZE_WELCOME_SOUND_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_SW_TURN_MODE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SW_TURN_MODE[] = {
    {"HONDA_CUSTOMIZE_SW_TURN_MODE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_SW_TURN_MODE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SW_TURN_MODE_SET[] = {
    {"HONDA_CUSTOMIZE_SW_TURN_MODE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PW_SW_LOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PW_SW_LOCK[] = {
    {"HONDA_CUSTOMIZE_PW_SW_LOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PW_SW_LOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PW_SW_LOCK_SET[] = {
    {"HONDA_CUSTOMIZE_PW_SW_LOCK_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_SUNLOOF_KEYLESS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS[] = {
    {"HONDA_CUSTOMIZE_SUNLOOF_KEYLESS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET[] = {
    {"HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HEADLIGHT_TIMER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER[] = {
    {"HONDA_CUSTOMIZE_HEADLIGHT_TIMER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET[] = {
    {"HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_WELCOM_LIGHT_1 — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1[] = {
    {"HONDA_CUSTOMIZE_WELCOM_LIGHT_1(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WELCOM_LIGHT_2 — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2[] = {
    {"HONDA_CUSTOMIZE_WELCOM_LIGHT_2(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET[] = {
    {"HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET[] = {
    {"HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2 — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2[] = {
    {"HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET[] = {
    {"HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_AVAS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AVAS[] = {
    {"HONDA_CUSTOMIZE_AVAS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_AVAS_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AVAS_SET[] = {
    {"HONDA_CUSTOMIZE_AVAS_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_C_LID_AUTO — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_C_LID_AUTO[] = {
    {"HONDA_CUSTOMIZE_C_LID_AUTO(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_C_LID_AUTO_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_C_LID_AUTO_SET[] = {
    {"HONDA_CUSTOMIZE_C_LID_AUTO_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER[] = {
    {"HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET[] = {
    {"HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE[] = {
    {"HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET[] = {
    {"HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_SELECTABLE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SELECTABLE[] = {
    {"HONDA_CUSTOMIZE_SELECTABLE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_SELECTABLE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SELECTABLE_SET[] = {
    {"HONDA_CUSTOMIZE_SELECTABLE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL[] = {
    {"HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET[] = {
    {"HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD[] = {
    {"HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET[] = {
    {"HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER[] = {
    {"HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET[] = {
    {"HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_REMOTE_START — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REMOTE_START[] = {
    {"HONDA_CUSTOMIZE_REMOTE_START(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_REMOTE_START_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REMOTE_START_SET[] = {
    {"HONDA_CUSTOMIZE_REMOTE_START_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_AUTO_DOOR_LOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK[] = {
    {"HONDA_CUSTOMIZE_AUTO_DOOR_LOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET[] = {
    {"HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_LOCKOUT_PROTECT — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT[] = {
    {"HONDA_CUSTOMIZE_LOCKOUT_PROTECT(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET[] = {
    {"HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_APPROACH_UNLOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK[] = {
    {"HONDA_CUSTOMIZE_APPROACH_UNLOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET[] = {
    {"HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_RESERVE_LOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_RESERVE_LOCK[] = {
    {"HONDA_CUSTOMIZE_RESERVE_LOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_RESERVE_LOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_RESERVE_LOCK_SET[] = {
    {"HONDA_CUSTOMIZE_RESERVE_LOCK_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_HANDS_FREE_ACCESS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS[] = {
    {"HONDA_CUSTOMIZE_HANDS_FREE_ACCESS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET[] = {
    {"HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_REMOTE_PARKING — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REMOTE_PARKING[] = {
    {"HONDA_CUSTOMIZE_REMOTE_PARKING(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_REMOTE_PARKING_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REMOTE_PARKING_SET[] = {
    {"HONDA_CUSTOMIZE_REMOTE_PARKING_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PHD_MAIN_SW — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW[] = {
    {"HONDA_CUSTOMIZE_PHD_MAIN_SW(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PHD_MAIN_SW_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW_SET[] = {
    {"HONDA_CUSTOMIZE_PHD_MAIN_SW_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST[] = {
    {"HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET[] = {
    {"HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE[] = {
    {"HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET[] = {
    {"HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PHD_BRAKE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_BRAKE[] = {
    {"HONDA_CUSTOMIZE_PHD_BRAKE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PHD_BRAKE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_BRAKE_SET[] = {
    {"HONDA_CUSTOMIZE_PHD_BRAKE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION[] = {
    {"HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET[] = {
    {"HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_OHC_CUSTOM — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_OHC_CUSTOM[] = {
    {"HONDA_CUSTOMIZE_OHC_CUSTOM(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_OHC_CUSTOM_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_OHC_CUSTOM_SET[] = {
    {"HONDA_CUSTOMIZE_OHC_CUSTOM_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN[] = {
    {"HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PTG_HANDS_FREE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE[] = {
    {"HONDA_CUSTOMIZE_PTG_HANDS_FREE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER[] = {
    {"HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION — HAPPI "Expected Log Output"
// (1 row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION[] = {
    {"HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION(s=%d, v=%d)", 0, false,
     true},
};
// HONDA_CUSTOMIZE_PTG_MAINS_SWITCH — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH[] = {
    {"HONDA_CUSTOMIZE_PTG_MAINS_SWITCH(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET[] = {
    {"HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET[] = {
    {"HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET — HAPPI "Expected Log Output" (1
// row), RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET[] = {
    {"HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET — HAPPI "Expected Log
// Output" (1 row), RAW wire value from int32Values[valueIndex], logged on
// change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET[] =
    {
        {"HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET[] = {
    {"HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_RETRACT_MIRROR — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR[] = {
    {"HONDA_CUSTOMIZE_RETRACT_MIRROR(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_RETRACT_MIRROR_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR_SET[] = {
    {"HONDA_CUSTOMIZE_RETRACT_MIRROR_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_PW_KEYLESS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PW_KEYLESS[] = {
    {"HONDA_CUSTOMIZE_PW_KEYLESS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_PW_KEYLESS_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_PW_KEYLESS_SET[] = {
    {"HONDA_CUSTOMIZE_PW_KEYLESS_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_WINDOW_LOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WINDOW_LOCK[] = {
    {"HONDA_CUSTOMIZE_WINDOW_LOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_WINDOW_LOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_WINDOW_LOCK_SET[] = {
    {"HONDA_CUSTOMIZE_WINDOW_LOCK_SET(v=%d)", 0, false},
};
// HONDA_TPMS_HMI_VARIATION — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TPMS_HMI_VARIATION[] = {
    {"HONDA_TPMS_HMI_VARIATION(s=%d, v=%d)", 0, false, true},
};
// HONDA_TPMS_RCP_SET_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TPMS_RCP_SET_STATUS[] = {
    {"HONDA_TPMS_RCP_SET_STATUS(s=%d, v=%d)", 0, false, true},
};
// HONDA_TPMS_RCP_SET_ANSWERBACK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TPMS_RCP_SET_ANSWERBACK[] = {
    {"HONDA_TPMS_RCP_SET_ANSWERBACK(s=%d, v=%d)", 0, false, true},
};
// HONDA_TPMS_RESET_START — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TPMS_RESET_START[] = {
    {"HONDA_TPMS_RESET_START(v=%d)", 0, false},
};
// HONDA_TPMS_WARN_STATUS — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TPMS_WARN_STATUS[] = {
    {"HONDA_TPMS_WARN_STATUS(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_MVC_INTERLOCK — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK[] = {
    {"HONDA_CUSTOMIZE_MVC_INTERLOCK(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_MVC_INTERLOCK_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK_SET[] = {
    {"HONDA_CUSTOMIZE_MVC_INTERLOCK_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_REFERLINE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REFERLINE[] = {
    {"HONDA_CUSTOMIZE_REFERLINE(s=%d, v=%d)", 0, false, true},
};
// HONDA_CUSTOMIZE_REFERLINE_SET — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_REFERLINE_SET[] = {
    {"HONDA_CUSTOMIZE_REFERLINE_SET(v=%d)", 0, false},
};
// HONDA_CUSTOMIZE_SCMS_FAIL — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_CUSTOMIZE_SCMS_FAIL[] = {
    {"HONDA_CUSTOMIZE_SCMS_FAIL(s=%d, v=%d)", 0, false, true},
};

constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21405A00), // HONDA_CUSTOMIZE_ELM_AHB
    static_cast<int32_t>(0x21405A01), // HONDA_CUSTOMIZE_ELM_AHB_SET
    static_cast<int32_t>(0x21405A02), // HONDA_CUSTOMIZE_ELM_ADB
    static_cast<int32_t>(0x21405A03), // HONDA_CUSTOMIZE_ELM_ADB_SET
    static_cast<int32_t>(0x21405A04), // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE
    static_cast<int32_t>(0x21405A05), // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET
    static_cast<int32_t>(0x21405A06), // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER
    static_cast<int32_t>(0x21405A07), // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET
    static_cast<int32_t>(0x21405A08), // HONDA_CUSTOMIZE_ELM_DRL
    static_cast<int32_t>(0x21405A09), // HONDA_CUSTOMIZE_ELM_DRL_SET
    static_cast<int32_t>(0x21405A0A), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN
    static_cast<int32_t>(0x21405A0B), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET
    static_cast<int32_t>(0x21405A0C), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM
    static_cast<int32_t>(0x21405A0D), // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET
    static_cast<int32_t>(0x21405A0E), // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN
    static_cast<int32_t>(0x21405A0F), // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET
    static_cast<int32_t>(0x21405A10), // HONDA_CUSTOMIZE_ELM_SEQ_TURN
    static_cast<int32_t>(0x21405A11), // HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET
    static_cast<int32_t>(0x21405A12), // HONDA_CUSTOMIZE_ELM_ACL_PLUS
    static_cast<int32_t>(0x21405A13), // HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET
    static_cast<int32_t>(0x21405A14), // HONDA_CUSTOMIZE_ELM_OTHER_LAMP
    static_cast<int32_t>(0x21405A15), // HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET
    static_cast<int32_t>(0x21405A16), // HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS
    static_cast<int32_t>(0x21405C03), // HONDA_CUSTOMIZE_WELCOME_SOUND
    static_cast<int32_t>(0x21405C04), // HONDA_CUSTOMIZE_WELCOME_SOUND_SET
    static_cast<int32_t>(0x21405F16), // HONDA_CUSTOMIZE_SW_TURN_MODE
    static_cast<int32_t>(0x21405F17), // HONDA_CUSTOMIZE_SW_TURN_MODE_SET
    static_cast<int32_t>(0x21406110), // HONDA_CUSTOMIZE_PW_SW_LOCK
    static_cast<int32_t>(0x21406111), // HONDA_CUSTOMIZE_PW_SW_LOCK_SET
    static_cast<int32_t>(0x21406112), // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS
    static_cast<int32_t>(0x21406113), // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET
    static_cast<int32_t>(0x21705A17), // HONDA_CUSTOMIZE_HEADLIGHT_TIMER
    static_cast<int32_t>(0x21705A18), // HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET
    static_cast<int32_t>(0x21705A19), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1
    static_cast<int32_t>(0x21705A1A), // HONDA_CUSTOMIZE_WELCOM_LIGHT_2
    static_cast<int32_t>(0x21705A1B), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET
    static_cast<int32_t>(0x21705A1C), // HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET
    static_cast<int32_t>(0x21705A1D), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2
    static_cast<int32_t>(0x21705A1E), // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET
    static_cast<int32_t>(0x21705C01), // HONDA_CUSTOMIZE_AVAS
    static_cast<int32_t>(0x21705C02), // HONDA_CUSTOMIZE_AVAS_SET
    static_cast<int32_t>(0x21705D00), // HONDA_CUSTOMIZE_C_LID_AUTO
    static_cast<int32_t>(0x21705D01), // HONDA_CUSTOMIZE_C_LID_AUTO_SET
    static_cast<int32_t>(0x21705D02), // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER
    static_cast<int32_t>(0x21705D03), // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET
    static_cast<int32_t>(0x21705D04), // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE
    static_cast<int32_t>(0x21705D05), // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET
    static_cast<int32_t>(0x21705F00), // HONDA_CUSTOMIZE_SELECTABLE
    static_cast<int32_t>(0x21705F01), // HONDA_CUSTOMIZE_SELECTABLE_SET
    static_cast<int32_t>(0x21705F02), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL
    static_cast<int32_t>(0x21705F03), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET
    static_cast<int32_t>(0x21705F04), // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD
    static_cast<int32_t>(0x21705F05), // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET
    static_cast<int32_t>(0x21705F06), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER
    static_cast<int32_t>(0x21705F07), // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET
    static_cast<int32_t>(0x21705F08), // HONDA_CUSTOMIZE_REMOTE_START
    static_cast<int32_t>(0x21705F09), // HONDA_CUSTOMIZE_REMOTE_START_SET
    static_cast<int32_t>(0x21705F0A), // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK
    static_cast<int32_t>(0x21705F0B), // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET
    static_cast<int32_t>(0x21705F0C), // HONDA_CUSTOMIZE_LOCKOUT_PROTECT
    static_cast<int32_t>(0x21705F0D), // HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET
    static_cast<int32_t>(0x21705F0E), // HONDA_CUSTOMIZE_APPROACH_UNLOCK
    static_cast<int32_t>(0x21705F0F), // HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET
    static_cast<int32_t>(0x21705F10), // HONDA_CUSTOMIZE_RESERVE_LOCK
    static_cast<int32_t>(0x21705F11), // HONDA_CUSTOMIZE_RESERVE_LOCK_SET
    static_cast<int32_t>(0x21705F12), // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS
    static_cast<int32_t>(0x21705F13), // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET
    static_cast<int32_t>(0x21705F14), // HONDA_CUSTOMIZE_REMOTE_PARKING
    static_cast<int32_t>(0x21705F15), // HONDA_CUSTOMIZE_REMOTE_PARKING_SET
    static_cast<int32_t>(0x21706000), // HONDA_CUSTOMIZE_PHD_MAIN_SW
    static_cast<int32_t>(0x21706001), // HONDA_CUSTOMIZE_PHD_MAIN_SW_SET
    static_cast<int32_t>(0x21706002), // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST
    static_cast<int32_t>(0x21706003), // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET
    static_cast<int32_t>(0x21706004), // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE
    static_cast<int32_t>(0x21706005), // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET
    static_cast<int32_t>(0x21706006), // HONDA_CUSTOMIZE_PHD_BRAKE
    static_cast<int32_t>(0x21706007), // HONDA_CUSTOMIZE_PHD_BRAKE_SET
    static_cast<int32_t>(0x21706008), // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION
    static_cast<int32_t>(0x21706009), // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET
    static_cast<int32_t>(0x2170600A), // HONDA_CUSTOMIZE_OHC_CUSTOM
    static_cast<int32_t>(0x2170600B), // HONDA_CUSTOMIZE_OHC_CUSTOM_SET
    static_cast<int32_t>(0x21706100), // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN
    static_cast<int32_t>(0x21706101), // HONDA_CUSTOMIZE_PTG_HANDS_FREE
    static_cast<int32_t>(0x21706102), // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER
    static_cast<int32_t>(0x21706103), // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION
    static_cast<int32_t>(0x21706104), // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH
    static_cast<int32_t>(0x21706105), // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET
    static_cast<int32_t>(0x21706106), // HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET
    static_cast<int32_t>(0x21706107), // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET
    static_cast<int32_t>(0x21706108), // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET
    static_cast<int32_t>(0x21706109), // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET
    static_cast<int32_t>(0x2170610A), // HONDA_CUSTOMIZE_RETRACT_MIRROR
    static_cast<int32_t>(0x2170610B), // HONDA_CUSTOMIZE_RETRACT_MIRROR_SET
    static_cast<int32_t>(0x2170610C), // HONDA_CUSTOMIZE_PW_KEYLESS
    static_cast<int32_t>(0x2170610D), // HONDA_CUSTOMIZE_PW_KEYLESS_SET
    static_cast<int32_t>(0x2170610E), // HONDA_CUSTOMIZE_WINDOW_LOCK
    static_cast<int32_t>(0x2170610F), // HONDA_CUSTOMIZE_WINDOW_LOCK_SET
    static_cast<int32_t>(0x21706200), // HONDA_TPMS_HMI_VARIATION
    static_cast<int32_t>(0x21706201), // HONDA_TPMS_RCP_SET_STATUS
    static_cast<int32_t>(0x21706202), // HONDA_TPMS_RCP_SET_ANSWERBACK
    static_cast<int32_t>(0x21706203), // HONDA_TPMS_RESET_START
    static_cast<int32_t>(0x21706204), // HONDA_TPMS_WARN_STATUS
    static_cast<int32_t>(0x21707201), // HONDA_CUSTOMIZE_MVC_INTERLOCK
    static_cast<int32_t>(0x21707202), // HONDA_CUSTOMIZE_MVC_INTERLOCK_SET
    static_cast<int32_t>(0x21707203), // HONDA_CUSTOMIZE_REFERLINE
    static_cast<int32_t>(0x21707204), // HONDA_CUSTOMIZE_REFERLINE_SET
    static_cast<int32_t>(0x21707205), // HONDA_CUSTOMIZE_SCMS_FAIL
};
constexpr std::size_t kManagedIdCount = sizeof(kManagedIds) / sizeof(kManagedIds[0]);

// Constant table, built once at static initialisation. Excluded from
// the line gate: the std::vector initialisers give gcov a cleanup
// landing pad on each lambda's closing line that no test can reach.
// GCOVR_EXCL_START
const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A00);
      b.name = "HONDA_CUSTOMIZE_ELM_AHB";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_AHB;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_AHB) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_AHB[0]);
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
      b.propId = static_cast<int32_t>(0x21405A01);
      b.name = "HONDA_CUSTOMIZE_ELM_AHB_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_AHB_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_AHB_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_AHB_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A00); // HONDA_CUSTOMIZE_ELM_AHB
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A02);
      b.name = "HONDA_CUSTOMIZE_ELM_ADB";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ADB;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ADB) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ADB[0]);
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
      b.propId = static_cast<int32_t>(0x21405A03);
      b.name = "HONDA_CUSTOMIZE_ELM_ADB_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ADB_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ADB_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ADB_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A02); // HONDA_CUSTOMIZE_ELM_ADB
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A04);
      b.name = "HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE[0]);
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
      b.propId = static_cast<int32_t>(0x21405A05);
      b.name = "HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A04); // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A06);
      b.name = "HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER[0]);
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
      b.propId = static_cast<int32_t>(0x21405A07);
      b.name = "HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A06); // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A08);
      b.name = "HONDA_CUSTOMIZE_ELM_DRL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_DRL;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_DRL) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_DRL[0]);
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
      b.propId = static_cast<int32_t>(0x21405A09);
      b.name = "HONDA_CUSTOMIZE_ELM_DRL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_DRL_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_DRL_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_DRL_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A08); // HONDA_CUSTOMIZE_ELM_DRL
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A0A);
      b.name = "HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN[0]);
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
      b.propId = static_cast<int32_t>(0x21405A0B);
      b.name = "HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A0A); // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A0C);
      b.name = "HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM[0]);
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
      b.propId = static_cast<int32_t>(0x21405A0D);
      b.name = "HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21405A0C); // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A0E);
      b.name = "HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN[0]);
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
      b.propId = static_cast<int32_t>(0x21405A0F);
      b.name = "HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A0E); // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A10);
      b.name = "HONDA_CUSTOMIZE_ELM_SEQ_TURN";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN[0]);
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
      b.propId = static_cast<int32_t>(0x21405A11);
      b.name = "HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A10); // HONDA_CUSTOMIZE_ELM_SEQ_TURN
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A12);
      b.name = "HONDA_CUSTOMIZE_ELM_ACL_PLUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS[0]);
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
      b.propId = static_cast<int32_t>(0x21405A13);
      b.name = "HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A12); // HONDA_CUSTOMIZE_ELM_ACL_PLUS
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A14);
      b.name = "HONDA_CUSTOMIZE_ELM_OTHER_LAMP";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP[0]);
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
      b.propId = static_cast<int32_t>(0x21405A15);
      b.name = "HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405A14); // HONDA_CUSTOMIZE_ELM_OTHER_LAMP
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405A16);
      b.name = "HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS) /
          sizeof(kLog_HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS[0]);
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
      b.propId = static_cast<int32_t>(0x21405C03);
      b.name = "HONDA_CUSTOMIZE_WELCOME_SOUND";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOME_SOUND;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOME_SOUND) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOME_SOUND[0]);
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
      b.propId = static_cast<int32_t>(0x21405C04);
      b.name = "HONDA_CUSTOMIZE_WELCOME_SOUND_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOME_SOUND_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOME_SOUND_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOME_SOUND_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405C03); // HONDA_CUSTOMIZE_WELCOME_SOUND
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405F16);
      b.name = "HONDA_CUSTOMIZE_SW_TURN_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SW_TURN_MODE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SW_TURN_MODE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SW_TURN_MODE[0]);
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
      b.propId = static_cast<int32_t>(0x21405F17);
      b.name = "HONDA_CUSTOMIZE_SW_TURN_MODE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SW_TURN_MODE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SW_TURN_MODE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SW_TURN_MODE_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21405F16); // HONDA_CUSTOMIZE_SW_TURN_MODE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21406110);
      b.name = "HONDA_CUSTOMIZE_PW_SW_LOCK";
      b.transport = Transport::SETTING_GCC;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PW_SW_LOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PW_SW_LOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PW_SW_LOCK[0]);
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
      b.propId = static_cast<int32_t>(0x21406111);
      b.name = "HONDA_CUSTOMIZE_PW_SW_LOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PW_SW_LOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PW_SW_LOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PW_SW_LOCK_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21406110); // HONDA_CUSTOMIZE_PW_SW_LOCK
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21406112);
      b.name = "HONDA_CUSTOMIZE_SUNLOOF_KEYLESS";
      b.transport = Transport::SETTING_GCC;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS[0]);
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
      b.propId = static_cast<int32_t>(0x21406113);
      b.name = "HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21406112); // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705A17);
      b.name = "HONDA_CUSTOMIZE_HEADLIGHT_TIMER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER[0]);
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
      b.propId = static_cast<int32_t>(0x21705A18);
      b.name = "HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET[0]);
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
          static_cast<int32_t>(0x21705A17); // HONDA_CUSTOMIZE_HEADLIGHT_TIMER
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705A19);
      b.name = "HONDA_CUSTOMIZE_WELCOM_LIGHT_1";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1[0]);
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
      b.propId = static_cast<int32_t>(0x21705A1A);
      b.name = "HONDA_CUSTOMIZE_WELCOM_LIGHT_2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2[0]);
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
      b.propId = static_cast<int32_t>(0x21705A1B);
      b.name = "HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET[0]);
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
          static_cast<int32_t>(0x21705A19); // HONDA_CUSTOMIZE_WELCOM_LIGHT_1
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705A1C);
      b.name = "HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET[0]);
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
          static_cast<int32_t>(0x21705A1A); // HONDA_CUSTOMIZE_WELCOM_LIGHT_2
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705A1D);
      b.name = "HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2[0]);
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
      b.propId = static_cast<int32_t>(0x21705A1E);
      b.name = "HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET[0]);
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
          static_cast<int32_t>(0x21705A1D); // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705C01);
      b.name = "HONDA_CUSTOMIZE_AVAS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AVAS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_AVAS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_AVAS[0]);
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
      b.propId = static_cast<int32_t>(0x21705C02);
      b.name = "HONDA_CUSTOMIZE_AVAS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AVAS_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_AVAS_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_AVAS_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21705C01); // HONDA_CUSTOMIZE_AVAS
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D00);
      b.name = "HONDA_CUSTOMIZE_C_LID_AUTO";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_C_LID_AUTO;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_C_LID_AUTO) /
                         sizeof(kLog_HONDA_CUSTOMIZE_C_LID_AUTO[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // both listed signals (D3c)
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D01);
      b.name = "HONDA_CUSTOMIZE_C_LID_AUTO_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_C_LID_AUTO_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_C_LID_AUTO_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_C_LID_AUTO_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21705D00); // HONDA_CUSTOMIZE_C_LID_AUTO
      b.responseElement = 1;
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D02);
      b.name = "HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // both listed signals (D3c)
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D03);
      b.name = "HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId = static_cast<int32_t>(
          0x21705D02); // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER
      b.responseElement = 1;
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D04);
      b.name = "HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // both listed signals (D3c)
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705D05);
      b.name = "HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21705D04); // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE
      b.responseElement = 1;
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F00);
      b.name = "HONDA_CUSTOMIZE_SELECTABLE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SELECTABLE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SELECTABLE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SELECTABLE[0]);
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
      b.propId = static_cast<int32_t>(0x21705F01);
      b.name = "HONDA_CUSTOMIZE_SELECTABLE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SELECTABLE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SELECTABLE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SELECTABLE_SET[0]);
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
          static_cast<int32_t>(0x21705F00); // HONDA_CUSTOMIZE_SELECTABLE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F02);
      b.name = "HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL[0]);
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
      b.propId = static_cast<int32_t>(0x21705F03);
      b.name = "HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET[0]);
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
          0x21705F02); // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F04);
      b.name = "HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD[0]);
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
      b.propId = static_cast<int32_t>(0x21705F05);
      b.name = "HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET[0]);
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
          0x21705F04); // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F06);
      b.name = "HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER[0]);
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
      b.propId = static_cast<int32_t>(0x21705F07);
      b.name = "HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET[0]);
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
          0x21705F06); // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F08);
      b.name = "HONDA_CUSTOMIZE_REMOTE_START";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REMOTE_START;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_START) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_START[0]);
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
      b.propId = static_cast<int32_t>(0x21705F09);
      b.name = "HONDA_CUSTOMIZE_REMOTE_START_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REMOTE_START_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_START_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_START_SET[0]);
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
          static_cast<int32_t>(0x21705F08); // HONDA_CUSTOMIZE_REMOTE_START
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F0A);
      b.name = "HONDA_CUSTOMIZE_AUTO_DOOR_LOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK[0]);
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
      b.propId = static_cast<int32_t>(0x21705F0B);
      b.name = "HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET[0]);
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
          static_cast<int32_t>(0x21705F0A); // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F0C);
      b.name = "HONDA_CUSTOMIZE_LOCKOUT_PROTECT";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT) /
                         sizeof(kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT[0]);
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
      b.propId = static_cast<int32_t>(0x21705F0D);
      b.name = "HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET[0]);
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
          static_cast<int32_t>(0x21705F0C); // HONDA_CUSTOMIZE_LOCKOUT_PROTECT
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F0E);
      b.name = "HONDA_CUSTOMIZE_APPROACH_UNLOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK[0]);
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
      b.propId = static_cast<int32_t>(0x21705F0F);
      b.name = "HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET[0]);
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
          static_cast<int32_t>(0x21705F0E); // HONDA_CUSTOMIZE_APPROACH_UNLOCK
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F10);
      b.name = "HONDA_CUSTOMIZE_RESERVE_LOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_RESERVE_LOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_RESERVE_LOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_RESERVE_LOCK[0]);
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
      b.propId = static_cast<int32_t>(0x21705F11);
      b.name = "HONDA_CUSTOMIZE_RESERVE_LOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_RESERVE_LOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_RESERVE_LOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_RESERVE_LOCK_SET[0]);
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
          static_cast<int32_t>(0x21705F10); // HONDA_CUSTOMIZE_RESERVE_LOCK
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F12);
      b.name = "HONDA_CUSTOMIZE_HANDS_FREE_ACCESS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS[0]);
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
      b.propId = static_cast<int32_t>(0x21705F13);
      b.name = "HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET[0]);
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
          static_cast<int32_t>(0x21705F12); // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705F14);
      b.name = "HONDA_CUSTOMIZE_REMOTE_PARKING";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REMOTE_PARKING;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_PARKING) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_PARKING[0]);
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
      b.propId = static_cast<int32_t>(0x21705F15);
      b.name = "HONDA_CUSTOMIZE_REMOTE_PARKING_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REMOTE_PARKING_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_PARKING_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REMOTE_PARKING_SET[0]);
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
          static_cast<int32_t>(0x21705F14); // HONDA_CUSTOMIZE_REMOTE_PARKING
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706000);
      b.name = "HONDA_CUSTOMIZE_PHD_MAIN_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW[0]);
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
      b.propId = static_cast<int32_t>(0x21706001);
      b.name = "HONDA_CUSTOMIZE_PHD_MAIN_SW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_MAIN_SW_SET[0]);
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
          static_cast<int32_t>(0x21706000); // HONDA_CUSTOMIZE_PHD_MAIN_SW
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706002);
      b.name = "HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST[0]);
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
      b.propId = static_cast<int32_t>(0x21706003);
      b.name = "HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET[0]);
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
          static_cast<int32_t>(0x21706002); // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706004);
      b.name = "HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE[0]);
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
      b.propId = static_cast<int32_t>(0x21706005);
      b.name = "HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET[0]);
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
          0x21706004); // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706006);
      b.name = "HONDA_CUSTOMIZE_PHD_BRAKE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_BRAKE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_BRAKE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_BRAKE[0]);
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
      b.propId = static_cast<int32_t>(0x21706007);
      b.name = "HONDA_CUSTOMIZE_PHD_BRAKE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_BRAKE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_BRAKE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_BRAKE_SET[0]);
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
          static_cast<int32_t>(0x21706006); // HONDA_CUSTOMIZE_PHD_BRAKE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706008);
      b.name = "HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION[0]);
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
      b.propId = static_cast<int32_t>(0x21706009);
      b.name = "HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET[0]);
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
          0x21706008); // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170600A);
      b.name = "HONDA_CUSTOMIZE_OHC_CUSTOM";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_OHC_CUSTOM;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_OHC_CUSTOM) /
                         sizeof(kLog_HONDA_CUSTOMIZE_OHC_CUSTOM[0]);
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
      b.propId = static_cast<int32_t>(0x2170600B);
      b.name = "HONDA_CUSTOMIZE_OHC_CUSTOM_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_OHC_CUSTOM_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_OHC_CUSTOM_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_OHC_CUSTOM_SET[0]);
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
          static_cast<int32_t>(0x2170600A); // HONDA_CUSTOMIZE_OHC_CUSTOM
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706100);
      b.name = "HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN[0]);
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
      b.propId = static_cast<int32_t>(0x21706101);
      b.name = "HONDA_CUSTOMIZE_PTG_HANDS_FREE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE[0]);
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
      b.propId = static_cast<int32_t>(0x21706102);
      b.name = "HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER[0]);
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
      b.propId = static_cast<int32_t>(0x21706103);
      b.name = "HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION) /
          sizeof(kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION[0]);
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
      b.propId = static_cast<int32_t>(0x21706104);
      b.name = "HONDA_CUSTOMIZE_PTG_MAINS_SWITCH";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH[0]);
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
      b.propId = static_cast<int32_t>(0x21706105);
      b.name = "HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET[0]);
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
          static_cast<int32_t>(0x21706100); // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706106);
      b.name = "HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET[0]);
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
          static_cast<int32_t>(0x21706101); // HONDA_CUSTOMIZE_PTG_HANDS_FREE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706107);
      b.name = "HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET[0]);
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
          0x21706102); // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706108);
      b.name = "HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET;
      b.logOutputCount =
          sizeof(kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET) /
          sizeof(kLog_HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET[0]);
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
          0x21706103); // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706109);
      b.name = "HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET[0]);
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
          static_cast<int32_t>(0x21706104); // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170610A);
      b.name = "HONDA_CUSTOMIZE_RETRACT_MIRROR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR) /
                         sizeof(kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR[0]);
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
      b.propId = static_cast<int32_t>(0x2170610B);
      b.name = "HONDA_CUSTOMIZE_RETRACT_MIRROR_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_RETRACT_MIRROR_SET[0]);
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
          static_cast<int32_t>(0x2170610A); // HONDA_CUSTOMIZE_RETRACT_MIRROR
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170610C);
      b.name = "HONDA_CUSTOMIZE_PW_KEYLESS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PW_KEYLESS;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PW_KEYLESS) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PW_KEYLESS[0]);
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
      b.propId = static_cast<int32_t>(0x2170610D);
      b.name = "HONDA_CUSTOMIZE_PW_KEYLESS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_PW_KEYLESS_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_PW_KEYLESS_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_PW_KEYLESS_SET[0]);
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
          static_cast<int32_t>(0x2170610C); // HONDA_CUSTOMIZE_PW_KEYLESS
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170610E);
      b.name = "HONDA_CUSTOMIZE_WINDOW_LOCK";
      b.transport = Transport::SETTING_GCC;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WINDOW_LOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WINDOW_LOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WINDOW_LOCK[0]);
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
      b.propId = static_cast<int32_t>(0x2170610F);
      b.name = "HONDA_CUSTOMIZE_WINDOW_LOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_WINDOW_LOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_WINDOW_LOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_WINDOW_LOCK_SET[0]);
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
          static_cast<int32_t>(0x2170610E); // HONDA_CUSTOMIZE_WINDOW_LOCK
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21706200);
      b.name = "HONDA_TPMS_HMI_VARIATION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TPMS_HMI_VARIATION;
      b.logOutputCount = sizeof(kLog_HONDA_TPMS_HMI_VARIATION) /
                         sizeof(kLog_HONDA_TPMS_HMI_VARIATION[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21706201);
      b.name = "HONDA_TPMS_RCP_SET_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TPMS_RCP_SET_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_TPMS_RCP_SET_STATUS) /
                         sizeof(kLog_HONDA_TPMS_RCP_SET_STATUS[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21706202);
      b.name = "HONDA_TPMS_RCP_SET_ANSWERBACK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TPMS_RCP_SET_ANSWERBACK;
      b.logOutputCount = sizeof(kLog_HONDA_TPMS_RCP_SET_ANSWERBACK) /
                         sizeof(kLog_HONDA_TPMS_RCP_SET_ANSWERBACK[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21706203);
      b.name = "HONDA_TPMS_RESET_START";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TPMS_RESET_START;
      b.logOutputCount = sizeof(kLog_HONDA_TPMS_RESET_START) /
                         sizeof(kLog_HONDA_TPMS_RESET_START[0]);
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
      b.propId = static_cast<int32_t>(0x21706204);
      b.name = "HONDA_TPMS_WARN_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TPMS_WARN_STATUS;
      b.logOutputCount = sizeof(kLog_HONDA_TPMS_WARN_STATUS) /
                         sizeof(kLog_HONDA_TPMS_WARN_STATUS[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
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
      b.propId = static_cast<int32_t>(0x21707201);
      b.name = "HONDA_CUSTOMIZE_MVC_INTERLOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK) /
                         sizeof(kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK[0]);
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
      b.propId = static_cast<int32_t>(0x21707202);
      b.name = "HONDA_CUSTOMIZE_MVC_INTERLOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_MVC_INTERLOCK_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21707201); // HONDA_CUSTOMIZE_MVC_INTERLOCK
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21707203);
      b.name = "HONDA_CUSTOMIZE_REFERLINE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REFERLINE;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REFERLINE) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REFERLINE[0]);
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
      b.propId = static_cast<int32_t>(0x21707204);
      b.name = "HONDA_CUSTOMIZE_REFERLINE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_REFERLINE_SET;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_REFERLINE_SET) /
                         sizeof(kLog_HONDA_CUSTOMIZE_REFERLINE_SET[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      b.sendInitialAtStart = true;
      b.request = RequestSequence::SETTING;
      b.requestResponsePropId =
          static_cast<int32_t>(0x21707203); // HONDA_CUSTOMIZE_REFERLINE
      b.requestTimeoutMs = 1000;
      b.interruptionDefault = true;
      b.noAnswerDefault = true;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21707205);
      b.name = "HONDA_CUSTOMIZE_SCMS_FAIL";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CUSTOMIZE_SCMS_FAIL;
      b.logOutputCount = sizeof(kLog_HONDA_CUSTOMIZE_SCMS_FAIL) /
                         sizeof(kLog_HONDA_CUSTOMIZE_SCMS_FAIL[0]);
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
};
// GCOVR_EXCL_STOP

constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

// ENTRY (D3a): each write is sent in METER_0CD9ADE1 under its property id
// and in METER_0CD9AE00 under the id of its CUSTOM_MENU_ENTRY_n signal.
constexpr int32_t kEntrySecondFrame = 0x0CD9AE00;
struct SecondSignal {
  int32_t propId;
  int32_t signalId;
};
constexpr SecondSignal kEntrySecond[] = {
    {0x21705F01, 0x2170E035}, // HONDA_CUSTOMIZE_SELECTABLE_SET
    {0x21705F03, 0x2170E036}, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET
    {0x21705F05, 0x2170E037}, // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET
    {0x21705F07, 0x2170E038}, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET
    {0x21705F09, 0x2170E039}, // HONDA_CUSTOMIZE_REMOTE_START_SET
    {0x21705F0B, 0x2170E03A}, // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET
    {0x21705F0D, 0x2170E03B}, // HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET
    {0x21705F0F, 0x2170E03C}, // HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET
    {0x21705F11, 0x2170E03D}, // HONDA_CUSTOMIZE_RESERVE_LOCK_SET
    {0x21705F13, 0x2170E03E}, // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET
    {0x21705F15, 0x2170E03F}, // HONDA_CUSTOMIZE_REMOTE_PARKING_SET
};

// ELM WELCOM_LIGHT_1_2 (D3d, sheets WELCOM_LIGHT_1_2 rows 35-40 and
// WELCOM_LIGHT_1_2_SET rows 35-39). The read is decoded under its own id
// (ELM_WELCOM_LT1_STATUS) and 0x2170E02F (ELM_WELCOM_LT2_STATUS); the write
// under its own id (METER_WELCOM_LT1_STATUS) and 0x2170E003
// (METER_WELCOM_LT2_STATUS), in METER_0CD9AB1E.
constexpr int32_t kWelcomRead = 0x21705A1D;
constexpr int32_t kWelcomReadLt2 = 0x2170E02F;
constexpr int32_t kWelcomWrite = 0x21705A1E;
constexpr int32_t kWelcomWriteLt2 = 0x2170E003;
constexpr int32_t kWelcomWriteFrame = 0x0CD9AB1E;
// [value] = {LT1, LT2}, for the write values 0x00-0x04.
constexpr int32_t kWelcomSignals[][2] = {{0, 0}, {1, 1}, {1, 2}, {2, 1}, {2, 2}};
constexpr int32_t kWelcomUndefined = 0x05;

int32_t welcomFromSignals(int32_t lt1, int32_t lt2) {
  if (lt1 == 0 || lt2 == 0) {
    return 0x00;  // No equipment
  }
  for (int32_t v = 1; v < 5; ++v) {
    if (kWelcomSignals[v][0] == lt1 && kWelcomSignals[v][1] == lt2) {
      return v;
    }
  }
  return kWelcomUndefined;
}

// TPMS_HMI_VARIATION (→Seq_TPMS): a value is taken once it has been
// received this many times in a row.
constexpr int32_t kTpmsHmiVariation = 0x21706200;
constexpr int32_t kTpmsSameReceptions = 5;

bool firstOf(const VehiclePropValue &value, int32_t *out) {
  if (!value.value.int32Values.empty()) {
    *out = value.value.int32Values[0];
    return true;
  }
  if (!value.value.byteValues.empty()) {
    *out = static_cast<int32_t>(value.value.byteValues[0]);
    return true;
  }
  return false;
}

const SecondSignal *entrySecond(int32_t propId) {
  for (const SecondSignal &s : kEntrySecond) {
    if (s.propId == propId) {
      return &s;
    }
  }
  return nullptr;
}

} // namespace

HondaVehicleSettingsModule::HondaVehicleSettingsModule(
    ::honda::oem::VehiclePropertyStore *propStore,
    ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaVehicleSettingsModule::~HondaVehicleSettingsModule() = default;

bool HondaVehicleSettingsModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaVehicleSettingsModule::onCreate() {
  // Registration is first-writer-wins, so this module is registered ahead
  // of honda_all_porp, which declares the same properties.
  initStaticConfig(kHondaConfigVehicleSettings, kHondaConfigVehicleSettingsCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaVehicleSettingsModule::get(const VehiclePropValue &request,
                                                    StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaVehicleSettingsModule::set(const VehiclePropValue &value) {
  const HondaBinding *b = binding(value.prop);
  if (b != nullptr && b->request == RequestSequence::SETTING &&
      getStatus(b->requestResponsePropId, value.areaId) == PropStatus::ERROR_COMM) {
    return StatusCode::NOT_AVAILABLE;  // D2: refused while the read is lost
  }
  return handleSet(value);
}

bool HondaVehicleSettingsModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  if (value.prop == kWelcomRead || value.prop == kWelcomReadLt2) {
    return receiveWelcomSignal(value);
  }
  if (value.prop == kTpmsHmiVariation) {
    return receiveHmiVariation(value);
  }
  return handleInbound(value);
}

bool HondaVehicleSettingsModule::receiveWelcomSignal(const VehiclePropValue &value) {
  int32_t raw = 0;
  if (!firstOf(value, &raw)) {
    return false;
  }
  int32_t lt1 = 0;
  int32_t lt2 = 0;
  bool both = false;
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    const int i = value.prop == kWelcomRead ? 0 : 1;
    mWelcom[i] = raw;
    mWelcomFresh[i] = true;
    both = mWelcomFresh[0] && mWelcomFresh[1];
    if (both) {
      lt1 = mWelcom[0];
      lt2 = mWelcom[1];
      mWelcomFresh[0] = false;
      mWelcomFresh[1] = false;
    }
  }
  if (!both) {
    restartReception(kWelcomRead);
    return true;  // the other signal of the frame follows
  }
  VehiclePropValue derived = value;
  derived.prop = kWelcomRead;
  derived.value.int32Values.clear();
  derived.value.byteValues = {static_cast<uint8_t>(welcomFromSignals(lt1, lt2))};
  return receiveOwn(derived);
}

bool HondaVehicleSettingsModule::receiveHmiVariation(const VehiclePropValue &value) {
  int32_t raw = 0;
  if (!firstOf(value, &raw)) {
    return false;
  }
  bool take = false;
  const bool lost = getStatus(kTpmsHmiVariation, 0) == PropStatus::ERROR_COMM;
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    if (lost && !mHmiRecount) {
      mHmiState = -1;  // after a loss the value is counted again
      mHmiRecount = true;
    }
    mHmiCount = raw == mHmiState ? mHmiCount + 1 : 1;
    mHmiState = raw;
    take = mHmiCount >= kTpmsSameReceptions;
    if (take) {
      mHmiRecount = false;
    }
  }
  if (!take) {
    restartReception(kTpmsHmiVariation);
    return true;
  }
  return handleInbound(value);
}

StatusCode HondaVehicleSettingsModule::sendValue(const HondaBinding &b,
                                                 const VehiclePropValue &value) {
  if (b.propId == kWelcomWrite) {
    return sendWelcom(b, value);
  }
  const StatusCode sent = HondaModuleBase::sendValue(b, value);
  const SecondSignal *second = entrySecond(b.propId);
  int32_t raw = 0;
  if (sent != StatusCode::OK || second == nullptr || !firstOf(value, &raw)) {
    return sent;
  }
  HondaWritePlan plan;
  plan.frameId = kEntrySecondFrame;
  plan.fields.push_back({second->signalId, raw});
  std::lock_guard<std::mutex> tx(mTxMutex);
  return transmitMulti(plan);
}

StatusCode HondaVehicleSettingsModule::sendWelcom(const HondaBinding &b,
                                                  const VehiclePropValue &value) {
  int32_t v = 0;
  if (!firstOf(value, &v) || v < 0 || v >= kWelcomUndefined) {
    return StatusCode::INVALID_ARG;  // only 0x00-0x04 can be written
  }
  HondaWritePlan plan;
  plan.frameId = kWelcomWriteFrame;
  plan.fields.push_back({kWelcomWrite, kWelcomSignals[v][0]});
  plan.fields.push_back({kWelcomWriteLt2, kWelcomSignals[v][1]});
  {
    std::lock_guard<std::mutex> tx(mTxMutex);
    const StatusCode sent = transmitMulti(plan);
    if (sent != StatusCode::OK) {
      return sent;
    }
  }
  logWrittenOutputs(b, value.areaId, {v});
  // The store keeps the value written, not the two signals it became, as
  // the BYTES the property is: the base's own sends carry it in int32Values.
  VehiclePropValue stored = value;
  stored.value.int32Values.clear();
  stored.value.byteValues = {static_cast<uint8_t>(v)};
  return writeAndNotify(stored);
}

} // namespace modules
} // namespace oem
} // namespace honda
