/*
 * HondaIntLightUnit.cpp — the 23 VendorVehicleProperty-INT.LIGHT r4.11
 * properties with 26M signals, in HondaIntLightModule: the roof module's
 * frames ROFMOD_10E1AA18 / ROFMOD_10E1AA19 in, NAVI_10E1AA1C /
 * NAVI_10E1AA1D out. Each _SET signal sits at the same bits as the signal
 * it sets.
 *
 *   - NAVI_10E1AA1C is kept here whole and sent every 300 ms. A _SET signal
 *     no request drives echoes the value last received (the frame's initial
 *     value before that); the +/- operations, ROFMOD_RESET, FAIL_RGB_SET,
 *     SETTING_FAIL_SET and the DMC requests other than drowsiness stay at 0.
 *     ROFMOD_SETTING_FB_*_SET is the inverse of the property value (0 ON,
 *     1 OFF), the echo included.
 *   - a write is a request: its _SET signals with ROFMOD_CHANGE_FLAG_SET 1.
 *     Refused until ROFMOD_10E1AA18 has been received, since the echo needs
 *     it. It ends when, after a change, every signal it set is received
 *     back, after 2000 ms, or (where the sheet says so) on
 *     ROFMOD_SETTING_FAIL turning 1 while it runs. The flag stays 1 while
 *     any request on the frame runs. A write taking a signal another request
 *     drives ends that request.
 *     While a request runs, the properties reading its signals keep their
 *     value; when it ends they take the latest received.
 *   - FACTORY_RESET sends ROFMOD_RESET 1 with the flag for 1200 ms.
 *   - NAVI_10E1AA1D is sent every 300 ms with every signal at 0: the room
 *     light statuses, DOOR_LINKAGE_SET, CARGOLT_*_SET and INTRLT_STATUS_SET
 *     at "No Request", FAIL_MAP_SET at "OK", and ROFMOD_INTR_LT_PWM_SET at 0,
 *     which the CAN master names "0%" (its no-request value is question Q7
 *     in int-light-audit.md). A ROOMLIGHT_SET request sends its statuses
 *     until they are received back or 2000 ms pass.
 *   - THEME_COLOR_FADE_SET: an element out of range keeps the value
 *     transmitted when the write is made.
 *   - DRIVEDROWSINESS_SET stays in the frame as written; no request.
 *   - reads pass the signals through; ERROR / UNAVAILABLE and the
 *     FAIL_RGB / communication-loss behaviour per sheet; AUTOJUDGE keeps 1
 *     once received.
 *   - one log row per signal under its CAN name, each when it changes, and
 *     the rows of a write on every accepted write.
 *
 * The AOSP CABIN_LIGHTS_SWITCH and READING_LIGHTS_SWITCH
 * (HAPPIDesignSpecification(VehicleProperty-INT.LIGHT) r1.13, decisions
 * IL1-IL9 in aosp-int-light-audit.md) use the same room-light signals:
 *   - reads: ROFMOD_INTRLT_STATUS (CABIN) and the FRL / FRR / 2NDL / 2NDR
 *     map statuses (READING ROW_1_LEFT / ROW_1_RIGHT / ROW_2_LEFT /
 *     ROW_2_RIGHT), 1 -> OFF 0, 2 -> ON 1; 0 and 3 keep the value.
 *   - writes: OFF / ON as 1 / 2, CABIN on all four map _SET signals,
 *     READING on its area's; held in NAVI_10E1AA1D until the status it reads
 *     shows the value on a frame received after the write, or 3000 ms. The
 *     area is UNAVAILABLE meanwhile. Idle _SET signals stay "No Request".
 *   - ROFMOD_FAIL_MAP = 1: ERROR, the last value received while not FAIL
 *     kept, writes NOT_AVAILABLE. ROFMOD_10E1AA19 lost for 2000 ms: writes
 *     NOT_AVAILABLE, values and status kept.
 *   - READING's front area on the driver's side (INFO_DRIVER_SEAT, left when
 *     unknown) is UNAVAILABLE and refuses writes while CORE_C_VSP is 2-0xFF.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaIntLightModule"

#include "HondaIntLightModule.h"

#include <cstdint>
#include <iterator>
#include <memory>
#include <mutex>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kColorMode = 0x2140B0B0;
constexpr int32_t kFactoryReset = 0x2140B0BC;
constexpr int32_t kMessage = 0x2140B0C0;
constexpr int32_t kColorModeVc = 0x2140B0C2;
constexpr int32_t kColorModeRgb = 0x2140B0C6;
constexpr int32_t kDrowsinessSet = 0x2140B0D7;
constexpr int32_t kAutoJudge = 0x2140B0D8;
constexpr int32_t kRecommend = 0x2141B0B3;
constexpr int32_t kPersonalSet = 0x2141B0C1;
constexpr int32_t kThemeColor = 0x2141B0CD;
constexpr int32_t kBri = 0x2141B0CE;
constexpr int32_t kSettingFb = 0x2141B0CF;
constexpr int32_t kRoomLight = 0x2141B0D1;
constexpr int32_t kRoomLightSet = 0x2141B0D2;
constexpr int32_t kThemeColorSet = 0x2141B0D3;
constexpr int32_t kBriSet = 0x2141B0D4;
constexpr int32_t kSettingFbSet = 0x2141B0D5;
constexpr int32_t kBriVolSet = 0x2141B0D6;
constexpr int32_t kThemeColorFade = 0x2141B0D9;
constexpr int32_t kThemeColorFadeSet = 0x2141B0DA;
constexpr int32_t kThemeColorColorMode = 0x2141B0DB;
constexpr int32_t kColorModeFade = 0x2141B0DC;
constexpr int32_t kFailRgbProp = 0x2170B0C5;
constexpr int32_t kCabinLights = 0x11400F02;    // CABIN_LIGHTS_SWITCH
constexpr int32_t kReadingLights = 0x15400F04;  // READING_LIGHTS_SWITCH

constexpr int32_t kRoofTx = 0x10E1AA1C;  // NAVI_10E1AA1C
constexpr int32_t kRoomTx = 0x10E1AA1D;  // NAVI_10E1AA1D

constexpr int32_t kCycleMs = 300;
constexpr int32_t kRequestMs = 2000;
constexpr int32_t kAospRequestMs = 3000;
constexpr int32_t kResetMs = 1200;
constexpr int32_t kLossMs = 2000;
// A frame's signals arrive one by one; the properties are published once
// they have all been taken.
constexpr int32_t kSettleMs = 10;

constexpr int32_t kUnknown = -1;

// Timer keys.
constexpr int64_t kCycleKey = 1;
constexpr int64_t kLossKey = 2;
constexpr int64_t kRoomLossKey = 3;
constexpr int64_t kSettleKey = 4;
int64_t timeoutKey(int writer) { return int64_t{8} + writer; }

// Signals, ROFMOD_10E1AA18 / NAVI_10E1AA1C (frame 0) and ROFMOD_10E1AA19 /
// NAVI_10E1AA1D (frame 1). The first kInputCount are received, under
// kFirstInput + index (module_input_signals.csv); the first kEchoCount of
// them are echoed. CORE_C_VSP (frame 2) is received and never sent.
enum Sig {
  kColA1Main, kColA1Sub, kColA2Main, kColA2Sub, kColFootMain, kColFootSub, kColAmbMain,
  kColAmbSub, kBriA1, kBriAmb, kBriA2, kBriFoot, kFadeA1Main, kFadeA1Sub, kFadeA2Main,
  kFadeA2Sub, kFadeFootMain, kFadeFootSub, kFadeAmbMain, kFadeAmbSub, kMode, kPref1, kPref2,
  kPref3, kPref4, kPref5, kPref6, kPref7, kPref8, kPref9, kPref10, kPref11, kPref12, kPref13,
  kPref14, kPref15, kFbShifter, kFbHpa, kFbAc, kFbDoor, kFbExwarn, kEchoCount,
  kFailRgb = kEchoCount, kSettingFail, kRoom2ndL, kRoom2ndR, kRoomFrL, kRoomFrR, kRoom3rdCtr,
  kRoom2ndCtr, kRoom3rdL, kRoom3rdR, kIntrlt, kFailMap, kVsp, kInputCount,
  kVolA1 = kInputCount, kVolA2, kVolFoot, kVolAmb, kDrowsiness, kReset, kChangeFlag, kSigCount
};
static_assert(kSigCount <= 64, "signal masks are 64 bits");

constexpr int32_t kFirstInput = 0x2140F100;

struct SigDef {
  const char *rx;
  const char *tx;
  uint8_t frame;
  uint8_t byte;
  uint8_t hi;
  uint8_t lo;
};
constexpr SigDef kSigs[kSigCount] = {
    {"ROFMOD_COL_ACCENT1_MAIN = %d", "ROFMOD_COL_ACCENT1_MAIN_SET = %d", 0, 8, 7, 0},
    {"ROFMOD_COL_ACCENT1_SUB = %d", "ROFMOD_COL_ACCENT1_SUB_SET = %d", 0, 9, 7, 0},
    {"ROFMOD_COL_ACCENT2_MAIN = %d", "ROFMOD_COL_ACCENT2_MAIN_SET = %d", 0, 10, 7, 0},
    {"ROFMOD_COL_ACCENT2_SUB = %d", "ROFMOD_COL_ACCENT2_SUB_SET = %d", 0, 11, 7, 0},
    {"ROFMOD_COL_FOOT_MAIN = %d", "ROFMOD_COL_FOOT_MAIN_SET = %d", 0, 12, 7, 0},
    {"ROFMOD_COL_FOOT_SUB = %d", "ROFMOD_COL_FOOT_SUB_SET = %d", 0, 13, 7, 0},
    {"ROFMOD_COL_AMBIENCE_MAIN = %d", "ROFMOD_COL_AMBIENCE_MAIN_SET = %d", 0, 14, 7, 0},
    {"ROFMOD_COL_AMBIENCE_SUB = %d", "ROFMOD_COL_AMBIENCE_SUB_SET = %d", 0, 15, 7, 0},
    {"ROFMOD_BRI_ACCENT1 = %d", "ROFMOD_BRI_ACCENT1_SET = %d", 0, 0, 7, 4},
    {"ROFMOD_BRI_AMBIENCE = %d", "ROFMOD_BRI_AMBIENCE_SET = %d", 0, 1, 3, 0},
    {"ROFMOD_BRI_ACCENT2 = %d", "ROFMOD_BRI_ACCENT2_SET = %d", 0, 0, 3, 0},
    {"ROFMOD_BRI_FOOT = %d", "ROFMOD_BRI_FOOT_SET = %d", 0, 1, 7, 4},
    {"ROFMOD_FADE_ACCENT1_MAIN = %d", "ROFMOD_FADE_ACCENT1_MAIN_SET = %d", 0, 3, 3, 0},
    {"ROFMOD_FADE_ACCENT1_SUB = %d", "ROFMOD_FADE_ACCENT1_SUB_SET = %d", 0, 3, 7, 4},
    {"ROFMOD_FADE_ACCENT2_MAIN = %d", "ROFMOD_FADE_ACCENT2_MAIN_SET = %d", 0, 4, 3, 0},
    {"ROFMOD_FADE_ACCENT2_SUB = %d", "ROFMOD_FADE_ACCENT2_SUB_SET = %d", 0, 4, 7, 4},
    {"ROFMOD_FADE_FOOT_MAIN = %d", "ROFMOD_FADE_FOOT_MAIN_SET = %d", 0, 6, 3, 0},
    {"ROFMOD_FADE_FOOT_SUB = %d", "ROFMOD_FADE_FOOT_SUB_SET = %d", 0, 6, 7, 4},
    {"ROFMOD_FADE_AMBIENCE_MAIN = %d", "ROFMOD_FADE_AMBIENCE_MAIN_SET = %d", 0, 5, 3, 0},
    {"ROFMOD_FADE_AMBIENCE_SUB = %d", "ROFMOD_FADE_AMBIENCE_SUB_SET = %d", 0, 5, 7, 4},
    {"ROFMOD_COLORMODE = %d", "ROFMOD_COLORMODE_SET = %d", 0, 7, 4, 0},
    {"ROFMOD_PREFERENCE1 = %d", "ROFMOD_PREFERENCE1_SET = %d", 0, 16, 0, 0},
    {"ROFMOD_PREFERENCE2 = %d", "ROFMOD_PREFERENCE2_SET = %d", 0, 16, 1, 1},
    {"ROFMOD_PREFERENCE3 = %d", "ROFMOD_PREFERENCE3_SET = %d", 0, 16, 2, 2},
    {"ROFMOD_PREFERENCE4 = %d", "ROFMOD_PREFERENCE4_SET = %d", 0, 16, 3, 3},
    {"ROFMOD_PREFERENCE5 = %d", "ROFMOD_PREFERENCE5_SET = %d", 0, 16, 4, 4},
    {"ROFMOD_PREFERENCE6 = %d", "ROFMOD_PREFERENCE6_SET = %d", 0, 16, 5, 5},
    {"ROFMOD_PREFERENCE7 = %d", "ROFMOD_PREFERENCE7_SET = %d", 0, 16, 6, 6},
    {"ROFMOD_PREFERENCE8 = %d", "ROFMOD_PREFERENCE8_SET = %d", 0, 16, 7, 7},
    {"ROFMOD_PREFERENCE9 = %d", "ROFMOD_PREFERENCE9_SET = %d", 0, 17, 0, 0},
    {"ROFMOD_PREFERENCE10 = %d", "ROFMOD_PREFERENCE10_SET = %d", 0, 17, 1, 1},
    {"ROFMOD_PREFERENCE11 = %d", "ROFMOD_PREFERENCE11_SET = %d", 0, 17, 2, 2},
    {"ROFMOD_PREFERENCE12 = %d", "ROFMOD_PREFERENCE12_SET = %d", 0, 17, 3, 3},
    {"ROFMOD_PREFERENCE13 = %d", "ROFMOD_PREFERENCE13_SET = %d", 0, 17, 4, 4},
    {"ROFMOD_PREFERENCE14 = %d", "ROFMOD_PREFERENCE14_SET = %d", 0, 17, 5, 5},
    {"ROFMOD_PREFERENCE15 = %d", "ROFMOD_PREFERENCE15_SET = %d", 0, 17, 6, 6},
    {"ROFMOD_SETTING_FB_SHIFTER = %d", "ROFMOD_SETTING_FB_SHIFTER_SET = %d", 0, 18, 4, 4},
    {"ROFMOD_SETTING_FB_HPA = %d", "ROFMOD_SETTING_FB_HPA_SET = %d", 0, 18, 3, 3},
    {"ROFMOD_SETTING_FB_AC = %d", "ROFMOD_SETTING_FB_AC_SET = %d", 0, 18, 2, 2},
    {"ROFMOD_SETTING_FB_DOOR = %d", "ROFMOD_SETTING_FB_DOOR_SET = %d", 0, 18, 1, 1},
    {"ROFMOD_SETTING_FB_EXWARN = %d", "ROFMOD_SETTING_FB_EXWARN_SET = %d", 0, 18, 0, 0},
    {"ROFMOD_FAIL_RGB = %d", nullptr, 0, 18, 7, 7},
    {"ROFMOD_SETTING_FAIL = %d", nullptr, 0, 18, 6, 6},
    {"ROFMOD_2NDLMAP_STATUS = %d", "ROFMOD_2NDLMAP_STATUS_SET = %d", 1, 0, 1, 0},
    {"ROFMOD_2NDRMAP_STATUS = %d", "ROFMOD_2NDRMAP_STATUS_SET = %d", 1, 0, 3, 2},
    {"ROFMOD_FRLMAP_STATUS = %d", "ROFMOD_FRLMAP_STATUS_SET = %d", 1, 0, 5, 4},
    {"ROFMOD_FRRMAP_STATUS = %d", "ROFMOD_FRRMAP_STATUS_SET = %d", 1, 0, 7, 6},
    {"ROFMOD_3RDCTR_STATUS = %d", "ROFMOD_3RDCTR_STATUS_SET = %d", 1, 1, 1, 0},
    {"ROFMOD_2NDCTR_STATUS = %d", "ROFMOD_2NDCTR_STATUS_SET = %d", 1, 1, 3, 2},
    {"ROFMOD_3RDLMAP_STATUS = %d", "ROFMOD_3RDLMAP_STATUS_SET = %d", 1, 1, 5, 4},
    {"ROFMOD_3RDRMAP_STATUS = %d", "ROFMOD_3RDRMAP_STATUS_SET = %d", 1, 1, 7, 6},
    {"ROFMOD_INTRLT_STATUS = %d", nullptr, 1, 2, 1, 0},
    {"ROFMOD_FAIL_MAP = %d", nullptr, 1, 3, 7, 7},
    {nullptr, nullptr, 2, 0, 7, 0},  // CORE_C_VSP, CORE_0D785042
    {nullptr, "ROFMOD_BRI_ACCENT1_VOL_SET = %d", 0, 2, 7, 6},
    {nullptr, "ROFMOD_BRI_ACCENT2_VOL_SET = %d", 0, 2, 5, 4},
    {nullptr, "ROFMOD_BRI_FOOT_VOL_SET = %d", 0, 2, 3, 2},
    {nullptr, "ROFMOD_BRI_AMBIENCE_VOL_SET = %d", 0, 2, 1, 0},
    {nullptr, "ROFMOD_DMC_DRIVER_DROWSINESS_SET = %d", 0, 7, 7, 7},
    {nullptr, "ROFMOD_RESET = %d", 0, 18, 5, 5},
    {nullptr, nullptr, 0, 19, 0, 0},  // ROFMOD_CHANGE_FLAG_SET
};

constexpr int32_t maxOf(int s) { return (1 << (kSigs[s].hi - kSigs[s].lo + 1)) - 1; }
constexpr bool inverted(int s) { return s >= kFbShifter && s <= kFbExwarn; }
constexpr uint64_t bit(int s) { return uint64_t{1} << s; }

// Log rows: each received signal (row = signal), AUTOJUDGE, then each
// transmitted signal (row = kTxRow + signal) a sheet logs: no sheet has a
// row for ROFMOD_CHANGE_FLAG_SET, FAIL_RGB_SET or SETTING_FAIL_SET.
constexpr int kAutoJudgeRow = kInputCount;
constexpr int kTxRow = kInputCount + 1;
constexpr int kRowCount = kTxRow + kSigCount;

const HondaBinding &logBinding() {
  static const std::vector<LogOutput> rows = [] {
    std::vector<LogOutput> r;
    for (int s = 0; s < kInputCount; ++s) {
      if (kSigs[s].rx != nullptr) {
        r.push_back({kSigs[s].rx, static_cast<uint8_t>(s)});
      }
    }
    r.push_back({"HMI360_HIGH_AUTOJUDGE = %d", static_cast<uint8_t>(kAutoJudgeRow)});
    for (int s = 0; s < kSigCount; ++s) {
      if (kSigs[s].tx != nullptr) {
        r.push_back({kSigs[s].tx, static_cast<uint8_t>(kTxRow + s)});
      }
    }
    return r;
  }();
  static const HondaBinding b = [] {
    HondaBinding r;
    r.propId = kColorMode;
    r.name = "HONDA_LIGHTS_COLORMODE";
    r.logOutputs = rows.data();
    r.logOutputCount = rows.size();
    return r;
  }();
  return b;
}

// What the module publishes, one vector each, from the signals listed.
enum Fail { kFailNone, kFailError, kFailErrorKeep, kFailInitial };
struct Reader {
  int32_t propId;
  int32_t initial;
  Fail onFail;
  std::vector<int> sigs;
};
const std::vector<Reader> &readers() {
  static const std::vector<Reader> r = {
      {kColorMode, 0, kFailErrorKeep, {kMode}},
      {kColorModeRgb, 0, kFailErrorKeep, {kMode}},
      {kColorModeVc, 0, kFailError, {kMode}},
      {kRecommend, 0, kFailErrorKeep,
       {kPref1, kPref2, kPref3, kPref4, kPref5, kPref6, kPref7, kPref8, kPref9, kPref10, kPref11,
        kPref12, kPref13, kPref14, kPref15}},
      {kMessage, 0, kFailNone, {kSettingFail}},
      {kThemeColor, -1, kFailError,
       {kColA1Main, kColA1Sub, kColA2Main, kColA2Sub, kColFootMain, kColFootSub, kColAmbMain,
        kColAmbSub}},
      {kBri, -1, kFailError, {kBriA1, kBriAmb, kBriA2, kBriFoot}},
      {kSettingFb, -1, kFailError, {kFbShifter, kFbHpa, kFbAc, kFbDoor, kFbExwarn}},
      {kRoomLight, 0, kFailNone,
       {kRoom2ndL, kRoom2ndR, kRoomFrL, kRoomFrR, kRoom3rdCtr, kRoom2ndCtr, kRoom3rdL,
        kRoom3rdR}},
      {kThemeColorFade, -1, kFailError,
       {kColA1Main, kColA1Sub, kColA2Main, kColA2Sub, kColFootMain, kColFootSub, kColAmbMain,
        kColAmbSub, kFadeA1Main, kFadeA1Sub, kFadeA2Main, kFadeA2Sub, kFadeFootMain,
        kFadeFootSub, kFadeAmbMain, kFadeAmbSub}},
      {kThemeColorColorMode, -1, kFailInitial,
       {kColA1Main, kColA1Sub, kColA2Main, kColA2Sub, kColFootMain, kColFootSub, kColAmbMain,
        kColAmbSub, kMode}},
      {kColorModeFade, -1, kFailInitial,
       {kMode, kFadeA1Main, kFadeA1Sub, kFadeA2Main, kFadeA2Sub, kFadeFootMain, kFadeFootSub,
        kFadeAmbMain, kFadeAmbSub}},
  };
  return r;
}

// Writes. `lights`: refused while ROFMOD_10E1AA18 is not received or
// reports FAIL_RGB. `failEnds`: ROFMOD_SETTING_FAIL ends the request.
enum Range { kWhole, kPerElement };
struct Writer {
  int32_t propId;
  bool lights;
  bool failEnds;
  Range range;
  std::vector<int> sigs;
};
constexpr int kWriterCount = 14;
const std::vector<Writer> &writers() {
  static const Writer table[] = {
      {kColorMode, true, true, kWhole, {kMode}},
      {kColorModeVc, true, false, kWhole, {kMode}},
      {kRecommend, true, true, kWhole,
       {kPref1, kPref2, kPref3, kPref4, kPref5, kPref6, kPref7, kPref8, kPref9, kPref10, kPref11,
        kPref12, kPref13, kPref14, kPref15}},
      {kFactoryReset, true, false, kWhole, {kReset}},
      {kPersonalSet, true, false, kWhole,
       {kMode,        kColA1Main,   kPref1,       kPref2,       kPref3,      kPref4,
        kPref5,       kPref6,       kPref7,       kPref8,       kPref9,      kPref10,
        kBriA1,       kBriAmb,      kPref11,      kPref12,      kPref13,     kPref14,
        kPref15,      kBriA2,       kBriFoot,     kColA1Sub,    kColA2Main,  kColA2Sub,
        kColFootMain, kColFootSub,  kColAmbMain,  kColAmbSub,   kFbShifter,  kFbHpa,
        kFbAc,        kFbDoor,      kFbExwarn,    kFadeA1Sub,   kFadeA1Main, kFadeA2Sub,
        kFadeA2Main,  kFadeAmbSub,  kFadeAmbMain, kFadeFootSub, kFadeFootMain}},
      {kThemeColorSet, false, true, kWhole,
       {kColA1Main, kColA1Sub, kColA2Main, kColA2Sub, kColFootMain, kColFootSub, kColAmbMain,
        kColAmbSub}},
      {kBriSet, false, true, kWhole, {kBriA1, kBriAmb, kBriA2, kBriFoot}},
      {kSettingFbSet, false, true, kWhole, {kFbShifter, kFbHpa, kFbAc, kFbDoor, kFbExwarn}},
      {kBriVolSet, false, true, kWhole, {}},
      {kDrowsinessSet, false, false, kWhole, {kDrowsiness}},
      {kRoomLightSet, false, false, kWhole,
       {kRoom2ndL, kRoom2ndR, kRoomFrL, kRoomFrR, kRoom3rdCtr, kRoom2ndCtr, kRoom3rdL,
        kRoom3rdR}},
      {kThemeColorFadeSet, false, true, kPerElement,
       {kColA1Main, kColA1Sub, kColA2Main, kColA2Sub, kColFootMain, kColFootSub, kColAmbMain,
        kColAmbSub, kFadeA1Main, kFadeA1Sub, kFadeA2Main, kFadeA2Sub, kFadeFootMain,
        kFadeFootSub, kFadeAmbMain, kFadeAmbSub}},
      {kThemeColorColorMode, false, true, kWhole,
       {kColA1Main, kColA1Sub, kColA2Main, kColA2Sub, kColFootMain, kColFootSub, kColAmbMain,
        kColAmbSub, kMode}},
      {kColorModeFade, false, true, kWhole,
       {kMode, kFadeA1Main, kFadeA1Sub, kFadeA2Main, kFadeA2Sub, kFadeFootMain, kFadeFootSub,
        kFadeAmbMain, kFadeAmbSub}},
  };
  static_assert(sizeof(table) / sizeof(table[0]) == kWriterCount, "one Request per writer");
  static const std::vector<Writer> w(std::begin(table), std::end(table));
  return w;
}

// Request slots after the writers': CABIN, then READING per area.
constexpr int kCabinSlot = kWriterCount;
constexpr int kReadingSlot = kWriterCount + 1;
constexpr int kAospCount = 5;
constexpr int kRequestCount = kWriterCount + kAospCount;

// Per AOSP target (CABIN, READING ROW_1_LEFT, ROW_1_RIGHT, ROW_2_LEFT,
// ROW_2_RIGHT): the area and the status it reads.
constexpr int32_t kAospArea[kAospCount] = {0, 0x1, 0x4, 0x10, 0x40};
constexpr int kAospSig[kAospCount] = {kIntrlt, kRoomFrL, kRoomFrR, kRoom2ndL, kRoom2ndR};

int aospTarget(int32_t propId, int32_t areaId) {
  for (int t = 0; t < kAospCount; ++t) {
    if ((t == 0) == (propId == kCabinLights) && kAospArea[t] == areaId) return t;
  }
  return -1;
}

int writerOf(int32_t propId) {
  const std::vector<Writer> &w = writers();
  for (std::size_t i = 0; i < w.size(); ++i) {
    if (w[i].propId == propId) return static_cast<int>(i);
  }
  return -1;
}

struct Request {
  bool active = false;
  int frame = 0;
  uint64_t drives = 0;  // the signals it sets
  uint64_t awaits = 0;  // the signals that must come back as set
  bool changed = false;
  // An AOSP write: the value each awaited signal must show, on any frame
  // received after the write (-1: the vendor rule, a change and then the
  // signals as sent).
  int32_t expect = -1;
  bool failEnds = false;
  // ROFMOD_SETTING_FAIL turned 1 while it ran.
  bool failed = false;
  uint32_t gen = 0;
};

}  // namespace

struct HondaIntLightUnitState {
  int32_t rx[kInputCount];
  int32_t tx[kSigCount] = {};  // wire values
  // ROFMOD_10E1AA18; ROFMOD_10E1AA19 has no loss behaviour.
  bool received = false;
  bool lost = false;
  uint32_t lossGen = 0U;
  bool roomLost = false;
  uint32_t roomLossGen = 0U;
  // Per AOSP target: the value (OFF 0 / ON 1) and the status published.
  int32_t aospValue[kAospCount] = {};
  int aospShown[kAospCount] = {-1, -1, -1, -1, -1};
  int32_t aospShownValue[kAospCount] = {-1, -1, -1, -1, -1};
  int32_t autoJudge = 0;
  int32_t autoJudgeRx = kUnknown;
  Request req[kRequestCount];
  std::vector<std::vector<int32_t>> shown;
  std::vector<int> shownStatus;
  int32_t shownFail = -1;
  HondaIntLightUnitState() {
    for (int32_t &v : rx) v = kUnknown;
    shown.resize(readers().size());
    shownStatus.assign(readers().size(), -1);
  }
};

namespace {

using Unit = HondaIntLightUnitState;

bool known(int32_t v) { return v != kUnknown; }

int32_t encode(int s, int32_t v) { return inverted(s) ? 1 - v : v; }

uint64_t driven(const Unit &u) {
  uint64_t m = 0;
  for (const Request &r : u.req) {
    if (r.active) m |= r.drives;
  }
  return m;
}

// A signal no request drives: the echo of the received value, 0 for the
// rest.
int32_t idleValue(const Unit &u, int s) {
  if (s == kDrowsiness) return u.tx[s];
  if (s < kEchoCount && known(u.rx[s])) return encode(s, u.rx[s]);
  return 0;
}

void refreshIdle(Unit &u) {
  const uint64_t busy = driven(u);
  bool flag = false;
  for (const Request &r : u.req) {
    flag = flag || (r.active && r.frame == 0);
  }
  for (int s = 0; s < kSigCount; ++s) {
    if (s == kChangeFlag) {
      u.tx[s] = flag ? 1 : 0;
    } else if ((busy & bit(s)) == 0U) {
      u.tx[s] = idleValue(u, s);
    }
  }
}

std::vector<uint8_t> frameBytes(const Unit &u, int frame) {
  std::vector<uint8_t> data(frame == 0 ? 24U : 8U, 0U);
  for (int s = 0; s < kSigCount; ++s) {
    const SigDef &d = kSigs[s];
    if (d.frame == frame) {
      data[d.byte] = static_cast<uint8_t>(data[d.byte] | ((u.tx[s] & maxOf(s)) << d.lo));
    }
  }
  return data;
}

std::vector<int32_t> rowValues(const Unit &u) {
  std::vector<int32_t> v(kRowCount, 0);
  for (int s = 0; s < kInputCount; ++s) v[s] = u.rx[s];
  v[kAutoJudgeRow] = u.autoJudgeRx;
  for (int s = 0; s < kSigCount; ++s) v[kTxRow + s] = u.tx[s];
  return v;
}

bool matched(const Unit &u, const Request &r) {
  if (r.awaits == 0U || !r.changed) return false;
  for (int s = 0; s < kInputCount; ++s) {
    if ((r.awaits & bit(s)) == 0U) continue;
    if (r.expect >= 0 ? u.rx[s] != r.expect : encode(s, u.rx[s]) != u.tx[s]) return false;
  }
  return true;
}

}  // namespace

bool HondaIntLightModule::isIntLightInput(int32_t propId) {
  return propId >= kFirstInput && propId < kFirstInput + kInputCount;
}

HondaIntLightModule::HondaIntLightModule(::honda::oem::VehiclePropertyStore *propStore,
                                         ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal), mUnit(std::make_unique<HondaIntLightUnitState>()) {}

HondaIntLightModule::~HondaIntLightModule() { stopIntLight(); }

void HondaIntLightModule::stopIntLight() {
  {
    std::lock_guard<std::mutex> lock(mLightMutex);
    mLightStopped = true;
  }
  // Waits for a running callback; none is armed after this.
  mRequestTimer.reset();
  mRevertTimer.reset();
}

void HondaIntLightModule::intLightCreated() {
  {
    std::lock_guard<std::mutex> lock(mLightMutex);
    *mUnit = Unit{};
  }
  ConfigDeclaration d[2]{};
  for (int p = 0; p < 2; ++p) {
    d[p].config.prop = p == 0 ? kCabinLights : kReadingLights;
    d[p].config.access = VehiclePropertyAccess::READ_WRITE;
    d[p].config.changeMode = VehiclePropertyChangeMode::ON_CHANGE;
    RawPropValues off{};
    off.int32Values = {0};  // VehicleLightSwitch OFF
    for (int t = p == 0 ? 0 : 1; t < (p == 0 ? 1 : kAospCount); ++t) {
      VehicleAreaConfig area{};
      area.areaId = kAospArea[t];
      area.minInt32Value = 0;
      area.maxInt32Value = 1;
      area.supportedEnumValues = std::vector<int64_t>{0, 1};
      d[p].config.areaConfigs.push_back(area);
      d[p].initialAreaValues[kAospArea[t]] = off;
    }
  }
  initStaticConfig(d, 2U);
  intLightCycle();
}

void HondaIntLightModule::intLightCycle() {
  // Re-armed under the lock, so stopIntLight() cannot interleave with it.
  std::lock_guard<std::mutex> lock(mLightMutex);
  if (mLightStopped) {
    return;  // GCOVR_EXCL_LINE: a cycle popped as the module goes away
  }
  sendLightFrame(0);
  sendLightFrame(1);
  scheduleKeyed(kCycleKey, kCycleMs, [this] { intLightCycle(); });
}

void HondaIntLightModule::sendLightFrame(int frame) {
  Unit &u = *mUnit;
  refreshIdle(u);
  (void)transmitFrameBytes(frame == 0 ? kRoofTx : kRoomTx, frameBytes(u, frame));
  const std::vector<int32_t> rows = rowValues(u);
  for (int s = 0; s < kSigCount; ++s) {
    if (kSigs[s].frame == frame) {
      logSpecOutputs(logBinding(), 0, rows, kTxRow + s);
    }
  }
}

bool HondaIntLightModule::takeIntLightInput(const VehiclePropValue &value) {
  if (value.prop == kAutoJudge) {
    {
      std::lock_guard<std::mutex> lock(mLightMutex);
      Unit &u = *mUnit;
      u.autoJudgeRx = value.value.int32Values.empty() ? kUnknown : value.value.int32Values[0];
      logSpecOutputs(logBinding(), 0, rowValues(u), kAutoJudgeRow);
      if (u.autoJudge == 1 || u.autoJudgeRx != 1) {
        return true;
      }
      u.autoJudge = 1;
    }
    VehiclePropValue v{};
    v.prop = kAutoJudge;
    v.value.int32Values = {1};
    v.status = statusFor(PropStatus::AVAILABLE);
    (void)writeAndNotify(v);
    return true;
  }
  if (!isIntLightInput(value.prop)) {
    return false;
  }
  const int s = value.prop - kFirstInput;
  const int frame = kSigs[s].frame;
  bool back = false;
  {
    std::lock_guard<std::mutex> lock(mLightMutex);
    if (mLightStopped) {
      return true;  // GCOVR_EXCL_LINE: a frame delivered as the module goes away
    }
    Unit &u = *mUnit;
    const int32_t was = u.rx[s];
    u.rx[s] = value.value.int32Values.empty() ? kUnknown : value.value.int32Values[0];
    for (Request &r : u.req) {
      if (r.active && (r.awaits & bit(s)) != 0U && (u.rx[s] != was || r.expect >= 0)) {
        r.changed = true;
      }
    }
    if (s == kSettingFail && u.rx[s] == 1 && was != 1) {
      for (Request &r : u.req) {
        r.failed = r.failed || (r.active && r.failEnds);
      }
    }
    if (frame == 0) {
      back = u.lost;
      u.received = true;
      u.lost = false;
      const uint32_t gen = ++u.lossGen;
      scheduleKeyed(kLossKey, kLossMs, [this, gen] { intLightLost(0, gen); });
    } else if (frame == 1) {
      back = u.roomLost;
      u.roomLost = false;
      const uint32_t gen = ++u.roomLossGen;
      scheduleKeyed(kRoomLossKey, kLossMs, [this, gen] { intLightLost(1, gen); });
    }
    scheduleKeyed(kSettleKey, kSettleMs, [this] { publishIntLight(); });
    if (kSigs[s].rx != nullptr) {
      logSpecOutputs(logBinding(), 0, rowValues(u), s);
    }
  }
  if (back) {
    emitSpecLog(frame == 0 ? "Connected ROFMOD_10E1AA18" : "Connected ROFMOD_10E1AA19");
  }
  return true;
}

void HondaIntLightModule::intLightLost(int frame, uint32_t gen) {
  {
    std::lock_guard<std::mutex> lock(mLightMutex);
    if ((frame == 0 ? mUnit->lossGen : mUnit->roomLossGen) != gen) {
      return;  // GCOVR_EXCL_LINE: received again as the timer fired
    }
    (frame == 0 ? mUnit->lost : mUnit->roomLost) = true;
  }
  if (frame == 1) {
    // Values and status are kept; only writes are refused.
    emitSpecLog("ConnectionFailed ROFMOD_10E1AA19");
    return;
  }
  emitSpecLog("ConnectionFailed ROFMOD_10E1AA18");
  publishIntLight();
}

void HondaIntLightModule::endRequest(int w) {
  Unit &u = *mUnit;
  Request &r = u.req[w];
  r.active = false;
  ++r.gen;
  scheduleKeyed(timeoutKey(w), 0, {});
  sendLightFrame(r.frame);
}

void HondaIntLightModule::publishIntLight() {
  std::lock_guard<std::mutex> lock(mLightMutex);
  Unit &u = *mUnit;
  for (int w = 0; w < kRequestCount; ++w) {
    Request &r = u.req[w];
    if (r.active && (matched(u, r) || r.failed)) {
      endRequest(w);
    }
  }
  const uint64_t busy = driven(u);
  const bool fail = u.rx[kFailRgb] == 1;
  const std::vector<Reader> &rd = readers();
  for (std::size_t t = 0; t < rd.size(); ++t) {
    const Reader &reader = rd[t];
    bool held = false;
    for (int s : reader.sigs) {
      held = held || (busy & bit(s)) != 0U;
    }
    std::vector<int32_t> next = u.shown[t];
    if (!held) {
      const bool initial = reader.onFail == kFailInitial && (fail || u.lost);
      if (reader.onFail == kFailErrorKeep && fail) {
        // The last value received while not FAIL, else the initial value.
        if (next.empty()) {
          next.assign(reader.sigs.size(), reader.initial);
        }
      } else {
        next.clear();
        for (int s : reader.sigs) {
          next.push_back(!initial && known(u.rx[s]) ? u.rx[s] : reader.initial);
        }
      }
    }
    PropStatus status = PropStatus::AVAILABLE;
    if (fail && (reader.onFail == kFailError || reader.onFail == kFailErrorKeep)) {
      status = PropStatus::ERROR_DEVICE;
    } else if (reader.propId == kColorModeVc && u.rx[kBriA1] == 1 && u.rx[kBriAmb] == 1) {
      status = PropStatus::UNAVAILABLE;
    }
    if (next.empty() || (next == u.shown[t] && u.shownStatus[t] == static_cast<int>(status))) {
      continue;
    }
    u.shown[t] = next;
    u.shownStatus[t] = static_cast<int>(status);
    setStatus(reader.propId, 0, status);
    VehiclePropValue v{};
    v.prop = reader.propId;
    v.value.int32Values = next;
    v.status = statusFor(status);
    (void)writeAndNotify(v);
  }
  const int32_t failRgb = fail || u.lost ? 1 : 0;
  if (failRgb != u.shownFail && (u.received || u.shownFail == -1)) {
    u.shownFail = failRgb;
    VehiclePropValue v{};
    v.prop = kFailRgbProp;
    v.value.byteValues = {static_cast<uint8_t>(failRgb)};
    v.status = statusFor(PropStatus::AVAILABLE);
    (void)writeAndNotify(v);
  }
  publishAospLights();
}

int HondaIntLightModule::driverTarget() const {
  int32_t side = 0;
  return steeringSide(&side) && side == 2 ? 2 : 1;  // READING ROW_1_RIGHT : ROW_1_LEFT
}

bool HondaIntLightModule::aospLightLocked(int target) const {
  const Unit &u = *mUnit;
  const int32_t vsp = u.rx[kVsp];
  return target == driverTarget() && vsp >= 2 && vsp <= 0xFF;
}

void HondaIntLightModule::publishAospLights() {
  Unit &u = *mUnit;
  const bool fail = u.rx[kFailMap] == 1;
  const uint64_t busy = driven(u);
  for (int t = 0; t < kAospCount; ++t) {
    const int s = kAospSig[t];
    const bool held = t == 0 ? u.req[kCabinSlot].active : (busy & bit(s)) != 0U;
    if (!held && !fail && (u.rx[s] == 1 || u.rx[s] == 2)) {
      u.aospValue[t] = u.rx[s] - 1;
    }
    PropStatus status = PropStatus::AVAILABLE;
    if (fail) {
      status = PropStatus::ERROR_DEVICE;
    } else if (held || aospLightLocked(t)) {
      status = PropStatus::UNAVAILABLE;
    }
    if (u.aospShown[t] == static_cast<int>(status) && u.aospShownValue[t] == u.aospValue[t]) {
      continue;
    }
    u.aospShown[t] = static_cast<int>(status);
    u.aospShownValue[t] = u.aospValue[t];
    const int32_t prop = t == 0 ? kCabinLights : kReadingLights;
    setStatus(prop, kAospArea[t], status);
    VehiclePropValue v{};
    v.prop = prop;
    v.areaId = kAospArea[t];
    v.value.int32Values = {u.aospValue[t]};
    v.status = statusFor(status);
    (void)writeAndNotify(v);
  }
}

bool HondaIntLightModule::isAospLight(int32_t propId) {
  return propId == kCabinLights || propId == kReadingLights;
}

bool HondaIntLightModule::aospLightGet(const VehiclePropValue &request, VehiclePropValue *out,
                                       StatusCode *status) {
  if (!isAospLight(request.prop)) {
    return false;
  }
  const int t = aospTarget(request.prop, request.areaId);
  if (t < 0) {
    *status = StatusCode::INVALID_ARG;
    return true;
  }
  std::lock_guard<std::mutex> lock(mLightMutex);
  const Unit &u = *mUnit;
  out->prop = request.prop;
  out->areaId = request.areaId;
  out->value.int32Values = {u.aospValue[t]};
  out->status = statusFor(u.aospShown[t] < 0 ? PropStatus::NOT_INITIALIZED
                                              : static_cast<PropStatus>(u.aospShown[t]));
  *status = StatusCode::OK;
  return true;
}

StatusCode HondaIntLightModule::aospLightWrite(const VehiclePropValue &value) {
  const int t = aospTarget(value.prop, value.areaId);
  if (t < 0 || value.value.int32Values.empty() || value.value.int32Values[0] < 0 ||
      value.value.int32Values[0] > 1) {
    return StatusCode::INVALID_ARG;
  }
  const int32_t wire = value.value.int32Values[0] + 1;  // 1 OFF, 2 ON
  std::vector<int> sigs;
  if (t == 0) {
    sigs = {kRoomFrR, kRoomFrL, kRoom2ndR, kRoom2ndL};
  } else {
    sigs = {kAospSig[t]};
  }
  {
    std::lock_guard<std::mutex> lock(mLightMutex);
    Unit &u = *mUnit;
    if (mLightStopped || u.rx[kFailMap] == 1 || u.roomLost || aospLightLocked(t)) {
      return StatusCode::NOT_AVAILABLE;
    }
    const int slot = t == 0 ? kCabinSlot : kReadingSlot + t - 1;
    uint64_t drives = 0;
    for (int s : sigs) drives |= bit(s);
    for (int o = 0; o < kRequestCount; ++o) {
      if (o == slot || (u.req[o].active && (u.req[o].drives & drives) != 0U)) {
        u.req[o].active = false;
        ++u.req[o].gen;
        scheduleKeyed(timeoutKey(o), 0, {});
      }
    }
    refreshIdle(u);
    Request &r = u.req[slot];
    r.frame = 1;
    r.drives = drives;
    r.awaits = bit(kAospSig[t]);
    r.expect = wire;
    r.changed = false;
    r.failEnds = false;
    r.failed = false;
    r.active = true;
    std::vector<int32_t> rows = rowValues(u);
    for (int s : sigs) {
      u.tx[s] = wire;
      rows[kTxRow + s] = wire;
    }
    const uint32_t gen = ++r.gen;
    scheduleKeyed(timeoutKey(slot), kAospRequestMs, [this, slot, gen] {
      intLightTimeout(slot, gen);
    });
    for (int s : sigs) {
      logRows(logBinding(), 0, rows, kTxRow + s, kCurrentStatus, false, true);
    }
    sendLightFrame(1);
  }
  publishIntLight();
  return StatusCode::OK;
}

void HondaIntLightModule::intLightTimeout(int w, uint32_t gen) {
  {
    std::lock_guard<std::mutex> lock(mLightMutex);
    if (!mUnit->req[w].active || mUnit->req[w].gen != gen) {
      return;  // GCOVR_EXCL_LINE: a request that ended as its timer fired
    }
    endRequest(w);
  }
  publishIntLight();
}

bool HondaIntLightModule::intLightWrite(const VehiclePropValue &value, StatusCode *result) {
  if (isAospLight(value.prop)) {
    *result = aospLightWrite(value);
    return true;
  }
  const int w = writerOf(value.prop);
  if (w < 0) {
    return false;
  }
  const Writer &writer = writers()[w];
  const std::vector<int32_t> &in = value.value.int32Values;
  std::vector<int> sigs = writer.sigs;
  std::vector<int32_t> want = in;
  if (value.prop == kBriVolSet) {
    if (in.size() != 2U || in[0] < 0 || in[0] > 5 || (in[0] != 0 && in[1] != 1 && in[1] != 2)) {
      *result = StatusCode::INVALID_ARG;
      return true;
    }
    if (in[0] == 0) {
      *result = StatusCode::OK;
      return true;
    }
  } else if (in.size() != sigs.size()) {
    *result = StatusCode::INVALID_ARG;
    return true;
  }
  int32_t timeout = kRequestMs;
  // Elements of a per-element write that are out of range: driven at the
  // value transmitted when the write is made, not awaited.
  std::vector<int> heldSigs;
  std::vector<int32_t> heldTx;
  {
    std::lock_guard<std::mutex> lock(mLightMutex);
    Unit &u = *mUnit;
    const bool roofRequest = value.prop != kRoomLightSet && value.prop != kDrowsinessSet;
    if (mLightStopped || (roofRequest && !u.received) ||
        (writer.lights && (u.lost || u.rx[kFailRgb] == 1))) {
      *result = StatusCode::NOT_AVAILABLE;
      return true;
    }
    if (value.prop == kBriVolSet) {
      static constexpr int kZone[4] = {kBriA1, kBriAmb, kBriA2, kBriFoot};
      static constexpr int kVol[4] = {kVolA1, kVolAmb, kVolA2, kVolFoot};
      std::vector<int> zones;
      if (in[0] == 5) {
        zones = {0, 2};
      } else {
        zones = {in[0] - 1};
      }
      sigs.clear();
      want.clear();
      for (int z : zones) {
        // 1: 0 (OFF) .. 0xB: 10 (MAX); 0 is "Not use", 0xC-0xF reserve.
        const int32_t ref = u.rx[kZone[z]];
        if (ref < 1 || ref > 11) {
          *result = StatusCode::NOT_AVAILABLE;
          return true;
        }
        const int32_t step = ref + (in[1] == 1 ? 1 : -1);
        if (step < 1 || step > 11) {
          *result = StatusCode::INVALID_ARG;
          return true;
        }
        sigs.push_back(kZone[z]);
        want.push_back(step);
        sigs.push_back(kVol[z]);
        want.push_back(in[1]);
      }
    } else {
      if (value.prop == kBriSet && u.req[writerOf(kBriVolSet)].active) {
        *result = StatusCode::TRY_AGAIN;
        return true;
      }
      std::vector<int> keep;
      std::vector<int32_t> keepWant;
      for (std::size_t i = 0; i < sigs.size(); ++i) {
        if (want[i] >= 0 && want[i] <= maxOf(sigs[i])) {
          keep.push_back(sigs[i]);
          keepWant.push_back(want[i]);
        } else if (writer.range == kWhole) {
          *result = StatusCode::INVALID_ARG;
          return true;
        } else {
          heldSigs.push_back(sigs[i]);
          heldTx.push_back(u.tx[sigs[i]]);
        }
      }
      if (keep.empty()) {
        *result = StatusCode::INVALID_ARG;
        return true;
      }
      sigs = keep;
      want = keepWant;
    }
    bool none = true;
    for (int32_t v : want) none = none && v == 0;
    if ((value.prop == kFactoryReset || value.prop == kRoomLightSet) && none) {
      *result = StatusCode::OK;
      return true;
    }
    uint64_t drives = 0;
    for (int s : sigs) drives |= bit(s);
    for (int s : heldSigs) drives |= bit(s);
    for (int o = 0; o < kRequestCount; ++o) {
      if (o == w || (u.req[o].active && (u.req[o].drives & drives) != 0U)) {
        u.req[o].active = false;
        ++u.req[o].gen;
        scheduleKeyed(timeoutKey(o), 0, {});
      }
    }
    refreshIdle(u);
    Request &r = u.req[w];
    r.frame = kSigs[sigs[0]].frame;
    r.drives = drives;
    r.awaits = 0;
    r.changed = false;
    r.expect = -1;
    r.failEnds = writer.failEnds;
    r.failed = false;
    std::vector<int32_t> rows = rowValues(u);
    for (std::size_t i = 0; i < sigs.size(); ++i) {
      const int s = sigs[i];
      u.tx[s] = s < kInputCount ? encode(s, want[i]) : want[i];
      rows[kTxRow + s] = u.tx[s];
      if (s < kInputCount && !(r.frame == 1 && want[i] == 0)) {
        r.awaits |= bit(s);
      }
    }
    for (std::size_t i = 0; i < heldSigs.size(); ++i) {
      u.tx[heldSigs[i]] = heldTx[i];
      rows[kTxRow + heldSigs[i]] = heldTx[i];
      sigs.push_back(heldSigs[i]);
    }
    if (value.prop == kFactoryReset) {
      timeout = kResetMs;
    }
    if (value.prop == kDrowsinessSet) {
      r.active = false;
    } else {
      r.active = true;
      const uint32_t gen = ++r.gen;
      scheduleKeyed(timeoutKey(w), timeout, [this, w, gen] { intLightTimeout(w, gen); });
    }
    for (int s : sigs) {
      logRows(logBinding(), 0, rows, kTxRow + s, kCurrentStatus, false, true);
    }
    sendLightFrame(r.frame);
    if (!r.active) {
      *result = StatusCode::OK;
      return true;
    }
  }
  publishIntLight();
  *result = StatusCode::OK;
  return true;
}

bool HondaIntLightModule::isIntLightRead(int32_t propId) {
  for (const Reader &r : readers()) {
    if (r.propId == propId) return true;
  }
  return propId == kFailRgbProp;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
