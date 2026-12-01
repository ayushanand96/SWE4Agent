/*
 * HondaWindowUnit.cpp — the window unit's properties in HondaWindowModule:
 * the eleven VendorVehicleProperty-WINDOW r2.03 properties on 26M and the
 * AOSP WINDOW_LOCK, WINDOW_MOVE and WINDOW_POS of
 * HAPPIDesignSpecification(VehicleProperty-WINDOW) r1.14. The window unit's
 * frames PW_11F99B78 / PW_11F84478 in, NAVI_0DF99955 (windows) and
 * NAVI_0DF99A55 (sunroof, sunshade) out.
 *
 *   - NAVI_0DF99955 and NAVI_0DF99A55 are kept here whole and sent every
 *     300 ms with "no request" in every idle field, whatever the properties'
 *     status; a command goes out once as an event and its fields return to
 *     "no request". Each transmitted frame carries its own alive counter (+1
 *     per frame, 0 at start) and checksum (the eight bytes sum to 0 mod 256).
 *     The mirror and RSS / SSS fields stay at "no request".
 *   - the AOSP properties' window areas follow INFO_DRIVER_SEAT: on a
 *     left-hand drive ROW_1_LEFT is the driver's (DR) window, on a
 *     right-hand drive the passenger's (AS); left when not reported.
 *   - a PW frame's signals arrive one by one; the frame is judged once
 *     none of them has come for kSettleMs, so no value or status is
 *     published from a mix of two frames
 *   - each property's value from the PW signals as its sheet converts it;
 *     a value the sheet does not convert keeps the last one received
 *   - each property's UNAVAILABLE conditions; "within 100 ms of the bus
 *     becoming active" is the 100 ms after the PW frames arrive, at start or
 *     back after their loss. A feature bit 0 (no sunroof, no roof sunshade,
 *     no automatic window) makes the property, or the window area, read
 *     UNAVAILABLE rather than unregistered.
 *   - a write: refused while UNAVAILABLE, before both PW frames have arrived,
 *     after either is lost (one that never arrives is lost 2000 ms after
 *     start), or a sunshade close while PW_C_SS_POS_LIMIT is 1; after it,
 *     the written value is shown until the part starts moving or 500 ms
 *     pass, then the last value received
 *   - one log row per signal, under its 26M name, each when its value changes
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaWindowModule"

#include "HondaWindowModule.h"

#include <climits>
#include <memory>
#include <mutex>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

// HONDA_SUNSHADE_ACT / _LOC, area ROOF_TOP_1: r2.03's 26M forms of
// HONDA_SUNSHADE_MOVE / _POS (GLOBAL, 23M only). Placeholder ids
// (configs/provisional_property_ids.csv) until Honda assigns them.
constexpr int32_t kSunshadeAct = 0x2340F248;
constexpr int32_t kSunshadeLoc = 0x2340F249;
constexpr int32_t kTiltMove = 0x2140B0A2;
constexpr int32_t kTiltPos = 0x2140B0A3;
constexpr int32_t kWindowAntiPinch = 0x2320B0A4;
constexpr int32_t kSunshadeAntiPinch = 0x2120B0A5;
constexpr int32_t kWindowConflict = 0x2320B0A6;
constexpr int32_t kSunshadeConflict = 0x2120B0A7;
constexpr int32_t kVoiceAction = 0x2120B0A8;
constexpr int32_t kRoofMove = 0x2140B0A9;  // HONDA_SUNROOF_SUNSHADE_MOVE
constexpr int32_t kPwTimer = 0x2120B0AA;
constexpr int32_t kWindowPos = 0x13400BC0;   // WINDOW_POS
constexpr int32_t kWindowMove = 0x13400BC1;  // WINDOW_MOVE
constexpr int32_t kWindowLock = 0x13200BC4;  // WINDOW_LOCK
constexpr int32_t kPwActReq = 0x0DF99A55;    // NAVI_0DF99A55
constexpr int32_t kPwActReq1 = 0x0DF99955;   // NAVI_0DF99955

// VehicleAreaWindow
constexpr int32_t kRow1Left = 0x0010;
constexpr int32_t kRow1Right = 0x0040;
constexpr int32_t kRow2Left = 0x0100;
constexpr int32_t kRow2Right = 0x0400;
constexpr int32_t kRoofTop1 = 0x10000;

// Inputs, module_input_signals.csv: id = kFirstInput + index.
constexpr int32_t kFirstInput = 0x2140F0B0;
enum Input {
  kSsState, kSsOpen, kSsClose, kPosLimit, kWindowFail, kTimer, kSsFeature, kVoice,
  kDrState, kAsState, kRrState, kRlState, kSrSlide, kSrTiltUp, kSrOpen, kSrClose,
  kSrFeature, kDrAuto, kFrAuto, kAllAuto,
  kPwLock, kComfortFeature, kDrDown, kDrUp, kAsDown, kAsUp, kRrDown, kRrUp, kRlDown, kRlUp,
  kComfortPos, kInputCount
};
// 0 PW_11F99B78, 1 PW_11F84478
constexpr int kFrameOf[kInputCount] = {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
                                       1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// The NAVI_0DF99955 windows, in the frame's byte order.
enum PwWindow { kPwDr, kPwAs, kPwRr, kPwRl, kPwWindowCount };

constexpr int32_t kCycleMs = 300;
constexpr int32_t kHoldMs = 500;
constexpr int32_t kActiveMs = 100;
constexpr int32_t kSettleMs = 10;
constexpr int32_t kLossMs = 2000;  // HAPPI Common: 5 cycles, at least 2000 ms

// Timer keys. One cycle sends both frames.
constexpr int64_t kCycleKey = (int64_t{3} << 40) | kPwActReq;
int64_t lossKey(int frame) { return (int64_t{4} << 40) | frame; }
int64_t holdKey(int target) { return (int64_t{5} << 40) | target; }
constexpr int64_t kActiveKey = int64_t{6} << 40;
int64_t settleKey(int frame) { return (int64_t{7} << 40) | frame; }

// "No request" values of the fields the sheets list.
constexpr int32_t kSrTovIdle = 12;
constexpr int32_t kSsTovIdle = 21;
constexpr int32_t kPwTovIdle = 11;
// NAVI_C_SR_SILDETOVACT_REQ 11: the sunroof's comfort position.
constexpr int32_t kSrTovComfort = 11;

constexpr int32_t kUnknown = -1;

// One log row per signal: the inputs, IG1, the NAVI_0DF99A55 fields, then
// the NAVI_0DF99955 fields.
enum Row {
  kRowIg1 = kInputCount, kRowSrTov, kRowSrAct, kRowSsTov, kRowSsAct, kRowMirOpen, kRowMirClose,
  kRowSssRl, kRowRss, kRowSssRr, kRowUnit, kRowCounter, kRowSum,
  kRowDrTov, kRowDrAct, kRowAsTov, kRowAsAct, kRowRrTov, kRowRrAct, kRowRlTov, kRowRlAct,
  kRowUnit1, kRowCounter1, kRowSum1, kRowCount
};
constexpr LogOutput kLogRows[] = {
    {"PW_C_SS_STATE = %d", kSsState},
    {"PW_C_SS_STATE_OPEN = %d", kSsOpen},
    {"PW_C_SS_STATE_CLOSE = %d", kSsClose},
    {"PW_C_SS_POS_LIMIT = %d", kPosLimit},
    {"PW_C_WINDOWFAIL = %d", kWindowFail},
    {"PW_C_PWTIMER = %d", kTimer},
    {"PW_C_SS_FEATURE = %d", kSsFeature},
    {"PW_C_VOICEACTION = %d", kVoice},
    {"PW_C_PW_DRSTATE_WINDOW = %d", kDrState},
    {"PW_C_PW_ASSTATE_WINDOW = %d", kAsState},
    {"PW_C_PW_RRSTATE_WINDOW = %d", kRrState},
    {"PW_C_PW_RLSTATE_WINDOW = %d", kRlState},
    {"PW_C_SR_STATE_SLIDE = %d", kSrSlide},
    {"PW_C_SR_STATE_TILTUP = %d", kSrTiltUp},
    {"PW_C_SR_STATE_SLIDE_OPEN = %d", kSrOpen},
    {"PW_C_SR_STATE_SLIDE_CLOSE = %d", kSrClose},
    {"PW_C_SR_FEATURE = %d", kSrFeature},
    {"PW_C_DRAUTO_FEATURE = %d", kDrAuto},
    {"PW_C_FRAUTO_FEATURE = %d", kFrAuto},
    {"PW_C_ALLAUTO_FEATURE = %d", kAllAuto},
    {"PW_C_PWLOCK = %d", kPwLock},
    {"PW_C_SR_CONFORTPOS_FEATURE = %d", kComfortFeature},
    {"PW_C_PW_DRSTATE_DOWN = %d", kDrDown},
    {"PW_C_PW_DRSTATE_UP = %d", kDrUp},
    {"PW_C_PW_ASSTATE_DOWN = %d", kAsDown},
    {"PW_C_PW_ASSTATE_UP = %d", kAsUp},
    {"PW_C_PW_RRSTATE_DOWN = %d", kRrDown},
    {"PW_C_PW_RRSTATE_UP = %d", kRrUp},
    {"PW_C_PW_RLSTATE_DOWN = %d", kRlDown},
    {"PW_C_PW_RLSTATE_UP = %d", kRlUp},
    {"PW_C_CONFORTPOS = %d", kComfortPos},
    {"CENTER_C_IG1_11F81018 = %d", kRowIg1},
    {"NAVI_C_SR_SILDETOVACT_REQ = %d", kRowSrTov},
    {"NAVI_C_SR_ACT_REQ = %d", kRowSrAct},
    {"NAVI_C_SS_TOVACT_REQ = %d", kRowSsTov},
    {"NAVI_C_SS_ACT_REQ = %d", kRowSsAct},
    {"NAVI_C_MIR_OPEN_REQ = %d", kRowMirOpen},
    {"NAVI_C_MIR_CLOSE_REQ = %d", kRowMirClose},
    {"NAVI_C_SSS_RL_ACT_REQ = %d", kRowSssRl},
    {"NAVI_C_RSS_ACT_REQ = %d", kRowRss},
    {"NAVI_C_SSS_RR_ACT_REQ = %d", kRowSssRr},
    {"NAVI_C_PW_TOVACT_REQ2UNIT = %d", kRowUnit},
    {"NAVI_C_PWCOUNT2ACT_REQ = %d", kRowCounter},
    {"NAVI_C_PWSUM2ACT_REQ = %d", kRowSum},
    {"NAVI_C_PW_DRTOVACT_REQ = %d", kRowDrTov},
    {"NAVI_C_PW_DRACT_REQ = %d", kRowDrAct},
    {"NAVI_C_PW_ASTOVACT_REQ = %d", kRowAsTov},
    {"NAVI_C_PW_ASACT_REQ = %d", kRowAsAct},
    {"NAVI_C_PW_RRTOVACT_REQ = %d", kRowRrTov},
    {"NAVI_C_PW_RRACT_REQ = %d", kRowRrAct},
    {"NAVI_C_PW_RLTOVACT_REQ = %d", kRowRlTov},
    {"NAVI_C_PW_RLACT_REQ = %d", kRowRlAct},
    {"NAVI_C_PW_TOVACT_REQUNIT = %d", kRowUnit1},
    {"NAVI_C_PWCOUNT1ACT_REQ = %d", kRowCounter1},
    {"NAVI_C_PWSUM1ACT_REQ = %d", kRowSum1},
};
static_assert(sizeof(kLogRows) / sizeof(kLogRows[0]) == kRowCount, "one log row per Row");
constexpr int kTxRows[] = {kRowSrTov, kRowSrAct, kRowSsTov,  kRowSsAct,   kRowMirOpen, kRowMirClose,
                           kRowSssRl, kRowRss,   kRowSssRr,  kRowUnit,    kRowCounter, kRowSum};
constexpr int kTx1Rows[] = {kRowDrTov, kRowDrAct, kRowAsTov, kRowAsAct, kRowRrTov,    kRowRrAct,
                            kRowRlTov, kRowRlAct, kRowUnit1, kRowCounter1, kRowSum1};

const HondaBinding &logBinding() {
  static const HondaBinding b = [] {
    HondaBinding r;
    r.propId = kSunshadeAct;
    r.name = "HONDA_SUNSHADE_ACT";
    r.logOutputs = kLogRows;
    r.logOutputCount = sizeof(kLogRows) / sizeof(kLogRows[0]);
    return r;
  }();
  return b;
}

// What the module publishes: one value and status per (property, area).
struct Target {
  int32_t propId;
  int32_t areaId;
};
constexpr Target kTargets[] = {
    {kSunshadeAct, kRoofTop1}, {kSunshadeLoc, kRoofTop1}, {kTiltMove, 0},
    {kTiltPos, 0},         {kRoofMove, 0},        {kSunshadeAntiPinch, 0},
    {kSunshadeConflict, 0}, {kVoiceAction, 0},    {kPwTimer, 0},
    {kWindowAntiPinch, kRow1Left},  {kWindowAntiPinch, kRow1Right},
    {kWindowAntiPinch, kRow2Left},  {kWindowAntiPinch, kRow2Right},
    {kWindowAntiPinch, kRoofTop1},  {kWindowConflict, kRow1Left},
    {kWindowConflict, kRow1Right},  {kWindowConflict, kRow2Left},
    {kWindowConflict, kRow2Right},  {kWindowConflict, kRoofTop1},
    {kWindowLock, kRow1Left},       {kWindowLock, kRow1Right},
    {kWindowLock, kRow2Left},       {kWindowLock, kRow2Right},
    {kWindowLock, kRoofTop1},       {kWindowMove, kRow1Left},
    {kWindowMove, kRow1Right},      {kWindowMove, kRow2Left},
    {kWindowMove, kRow2Right},      {kWindowMove, kRoofTop1},
    {kWindowPos, kRow1Left},        {kWindowPos, kRow1Right},
    {kWindowPos, kRow2Left},        {kWindowPos, kRow2Right},
    {kWindowPos, kRoofTop1},
};
constexpr int kTargetCount = sizeof(kTargets) / sizeof(kTargets[0]);

int targetAt(int32_t propId, int32_t areaId) {
  for (int i = 0; i < kTargetCount; ++i) {
    if (kTargets[i].propId == propId && kTargets[i].areaId == areaId) {
      return i;
    }
  }
  return -1;
}

// The one area of each vendor property: ROOF_TOP_1 for the sunshade,
// 0 (GLOBAL) for the others.
int32_t vendorArea(int32_t propId) {
  return propId == kSunshadeAct || propId == kSunshadeLoc ? kRoofTop1 : 0;
}

int targetOf(int32_t propId) { return targetAt(propId, vendorArea(propId)); }

bool isAospWindowProp(int32_t propId) {
  return propId == kWindowLock || propId == kWindowMove || propId == kWindowPos;
}

constexpr int32_t kWindowAreas[] = {kRow1Left, kRow1Right, kRow2Left, kRow2Right, kRoofTop1};

// The AOSP WINDOW configs: every area registered (decision AW11).
std::vector<ConfigDeclaration> aospWindowConfigs() {
  std::vector<ConfigDeclaration> out;
  for (int32_t prop : {kWindowLock, kWindowMove, kWindowPos}) {
    ConfigDeclaration d{};
    d.config.prop = prop;
    d.config.access =
        prop == kWindowLock ? VehiclePropertyAccess::READ : VehiclePropertyAccess::READ_WRITE;
    d.config.changeMode = VehiclePropertyChangeMode::ON_CHANGE;
    for (int32_t area : kWindowAreas) {
      VehicleAreaConfig a{};
      a.areaId = area;
      if (prop == kWindowMove) {
        a.minInt32Value = -1;
        a.maxInt32Value = 1;
      } else if (prop == kWindowPos) {
        a.minInt32Value = area == kRoofTop1 ? -1 : 0;
        a.maxInt32Value = 10;
      }
      d.config.areaConfigs.push_back(a);
      RawPropValues init{};
      init.int32Values = {0};
      d.initialAreaValues[area] = init;
    }
    out.push_back(std::move(d));
  }
  return out;
}  // GCOVR_EXCL_LINE: the vector's cleanup landing pad

}  // namespace

struct HondaWindowUnitState {
  // NAVI_0DF99A55
  int32_t srTov = kSrTovIdle;
  int32_t srAct = 0;
  int32_t ssTov = kSsTovIdle;
  int32_t ssAct = 0;
  int32_t unit = 0;
  int32_t counter = 0;
  int32_t sum = 0;
  // NAVI_0DF99955
  int32_t pwTov[kPwWindowCount] = {kPwTovIdle, kPwTovIdle, kPwTovIdle, kPwTovIdle};
  int32_t pwAct[kPwWindowCount] = {};
  int32_t unit1 = 0;
  int32_t counter1 = 0;
  int32_t sum1 = 0;
  // As each signal arrives, and as last judged (a whole frame at a time).
  int32_t raw[kInputCount];
  int32_t in[kInputCount];
  int32_t ig1 = kUnknown;
  bool received[2] = {false, false};
  bool lost[2] = {false, false};
  uint32_t lossGen[2] = {0U, 0U};
  int64_t activeUntilMs = 0;
  // The last value received, and the value shown (the written one while
  // holding).
  int32_t lastReceived[kTargetCount] = {};
  int32_t value[kTargetCount] = {};
  int32_t shown[kTargetCount];
  int shownStatus[kTargetCount];
  bool holding[kTargetCount] = {};
  uint32_t holdGen[kTargetCount] = {};
  HondaWindowUnitState() {
    for (int32_t &v : raw) v = kUnknown;
    for (int32_t &v : in) v = kUnknown;
    for (int32_t &v : shown) v = INT_MIN;
    for (int &v : shownStatus) v = -1;
  }
};

namespace {

using WindowUnit = HondaWindowUnitState;

bool known(int32_t v) { return v != kUnknown; }
bool outside(int32_t v, int32_t hi) { return known(v) && (v < 0 || v > hi); }

std::vector<int32_t> rowValues(const WindowUnit &u) {
  std::vector<int32_t> v(kRowCount, 0);
  for (int i = 0; i < kInputCount; ++i) v[i] = u.raw[i];
  v[kRowIg1] = u.ig1;
  v[kRowSrTov] = u.srTov;
  v[kRowSrAct] = u.srAct;
  v[kRowSsTov] = u.ssTov;
  v[kRowSsAct] = u.ssAct;
  v[kRowUnit] = u.unit;
  v[kRowCounter] = u.counter;
  v[kRowSum] = u.sum;
  v[kRowDrTov] = u.pwTov[kPwDr];
  v[kRowDrAct] = u.pwAct[kPwDr];
  v[kRowAsTov] = u.pwTov[kPwAs];
  v[kRowAsAct] = u.pwAct[kPwAs];
  v[kRowRrTov] = u.pwTov[kPwRr];
  v[kRowRrAct] = u.pwAct[kPwRr];
  v[kRowRlTov] = u.pwTov[kPwRl];
  v[kRowRlAct] = u.pwAct[kPwRl];
  v[kRowUnit1] = u.unit1;
  v[kRowCounter1] = u.counter1;
  v[kRowSum1] = u.sum1;
  return v;
}

// The window a front-row area is on this vehicle; rows 2 are fixed.
PwWindow pwWindowOf(int32_t areaId, bool rightHand) {
  switch (areaId) {
    case kRow1Left: return rightHand ? kPwAs : kPwDr;
    case kRow1Right: return rightHand ? kPwDr : kPwAs;
    case kRow2Left: return kPwRl;
    default: return kPwRr;  // kRow2Right
  }
}

// The opening (DOWN, sunroof SLIDE_OPEN) and closing (UP, SLIDE_CLOSE)
// signals of an area's part.
void directionOf(const WindowUnit &u, int32_t areaId, bool rightHand, int32_t *opening,
                 int32_t *closing) {
  if (areaId == kRoofTop1) {
    *opening = u.in[kSrOpen];
    *closing = u.in[kSrClose];
    return;
  }
  static constexpr int kDown[kPwWindowCount] = {kDrDown, kAsDown, kRrDown, kRlDown};
  static constexpr int kUp[kPwWindowCount] = {kDrUp, kAsUp, kRrUp, kRlUp};
  const PwWindow w = pwWindowOf(areaId, rightHand);
  *opening = u.in[kDown[w]];
  *closing = u.in[kUp[w]];
}

// The area's part is moving (the sunroof also when tilting up).
bool areaMoving(const WindowUnit &u, int32_t areaId, bool rightHand) {
  int32_t opening = kUnknown;
  int32_t closing = kUnknown;
  directionOf(u, areaId, rightHand, &opening, &closing);
  return opening == 1 || closing == 1 || (areaId == kRoofTop1 && u.in[kSrTiltUp] == 1);
}

// WINDOW_POS of the sunroof from PW_C_SR_STATE_SLIDE: 0-10 as is, tilt (13,
// 15) -1, comfort (14) 5-8 by PW_C_CONFORTPOS; INT_MIN keeps the last value.
int32_t roofPosition(const WindowUnit &u) {
  const int32_t slide = u.in[kSrSlide];
  if (slide >= 0 && slide <= 10) return slide;
  if (slide == 13 || slide == 15) return -1;
  if (slide == 14 && u.in[kComfortPos] >= 0 && u.in[kComfortPos] <= 3) {
    return 5 + u.in[kComfortPos];
  }
  return INT_MIN;
}

bool sunshadeMoving(const WindowUnit &u) { return u.in[kSsOpen] == 1 || u.in[kSsClose] == 1; }
bool sunroofMoving(const WindowUnit &u) {
  return u.in[kSrTiltUp] == 1 || u.in[kSrOpen] == 1 || u.in[kSrClose] == 1;
}

// Whether the part a write moves is moving; its start ends the hold.
bool targetMoving(const WindowUnit &u, int32_t propId, int32_t areaId, bool rightHand) {
  switch (propId) {
    case kSunshadeAct:
    case kSunshadeLoc: return sunshadeMoving(u);
    case kTiltMove:
    case kTiltPos: return sunroofMoving(u);
    case kWindowMove:
    case kWindowPos: return areaMoving(u, areaId, rightHand);
    default: return sunroofMoving(u) || sunshadeMoving(u);  // kRoofMove
  }
}

// The window state a window area reads; -1 when not received.
int32_t windowState(const WindowUnit &u, int32_t areaId, bool rightHand) {
  switch (areaId) {
    case kRow1Left: return rightHand ? u.in[kAsState] : u.in[kDrState];
    case kRow1Right: return rightHand ? u.in[kDrState] : u.in[kAsState];
    case kRow2Left: return u.in[kRlState];
    case kRow2Right: return u.in[kRrState];
    default: return u.in[kSrSlide];
  }
}

// The variation removes the window area (it reads UNAVAILABLE).
bool areaRemoved(const WindowUnit &u, int32_t areaId, bool rightHand) {
  const bool frontOnly = u.in[kDrAuto] == 0 && u.in[kFrAuto] == 1 && u.in[kAllAuto] == 0;
  const bool driverOnly = u.in[kDrAuto] == 1 && u.in[kFrAuto] == 0 && u.in[kAllAuto] == 0;
  switch (areaId) {
    case kRow1Left: return driverOnly && rightHand;
    case kRow1Right: return driverOnly && !rightHand;
    case kRow2Left:
    case kRow2Right: return frontOnly || driverOnly;
    default: return u.in[kSrFeature] == 0;
  }
}

}  // namespace

bool HondaWindowModule::isWindowInput(int32_t propId) {
  return propId >= kFirstInput && propId < kFirstInput + kInputCount;
}

HondaWindowModule::HondaWindowModule(::honda::oem::VehiclePropertyStore *propStore,
                                     ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal), mUnit(std::make_unique<HondaWindowUnitState>()) {}

HondaWindowModule::~HondaWindowModule() { stopWindow(); }

void HondaWindowModule::stopWindow() {
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    mWindowStopped = true;
  }
  // Waits for a running callback; none is armed after this.
  mRequestTimer.reset();
  mRevertTimer.reset();
}

bool HondaWindowModule::isAospWindow(int32_t propId) { return isAospWindowProp(propId); }

void HondaWindowModule::windowCreated() {
  const std::vector<ConfigDeclaration> aosp = aospWindowConfigs();
  initStaticConfig(aosp.data(), aosp.size());
  std::lock_guard<std::mutex> lock(mWindowMutex);
  *mUnit = WindowUnit{};
  // Every area's status entry exists before an RX or binder thread reads one.
  for (const Target &t : kTargets) {
    if (t.areaId != 0) {
      setStatus(t.propId, t.areaId, PropStatus::NOT_INITIALIZED);
    }
  }
  scheduleKeyed(kCycleKey, kCycleMs, [this] { windowCycle(); });
  for (int frame = 0; frame < 2; ++frame) {
    scheduleKeyed(lossKey(frame), kLossMs, [this, frame] { windowLost(frame, 0U); });
  }
}

void HondaWindowModule::windowCycle() {
  // Re-armed under the lock, so stopWindow() cannot interleave with it.
  std::lock_guard<std::mutex> lock(mWindowMutex);
  if (mWindowStopped) {
    return;  // GCOVR_EXCL_LINE: a cycle popped as the module goes away
  }
  (void)sendPwActReq();
  (void)sendPwActReq1();
  scheduleKeyed(kCycleKey, kCycleMs, [this] { windowCycle(); });
}

StatusCode HondaWindowModule::sendPwActReq1() {
  WindowUnit &u = *mUnit;
  std::vector<uint8_t> data(8U, 0U);
  for (int w = 0; w < kPwWindowCount; ++w) {
    data[w] = static_cast<uint8_t>(((u.pwTov[w] & 0x3F) << 2) | (u.pwAct[w] & 0x03));
  }
  data[5] = static_cast<uint8_t>(u.unit1);
  data[6] = static_cast<uint8_t>(u.counter1);
  uint32_t total = 0U;
  for (std::size_t i = 0U; i < 7U; ++i) {
    total += data[i];
  }
  data[7] = static_cast<uint8_t>((0x100U - (total & 0xFFU)) & 0xFFU);
  u.sum1 = data[7];
  const StatusCode sent = transmitFrameBytes(kPwActReq1, data);
  const std::vector<int32_t> rows = rowValues(u);
  for (int row : kTx1Rows) {
    logSpecOutputs(logBinding(), 0, rows, row);
  }
  if (sent == StatusCode::OK) {
    u.counter1 = (u.counter1 + 1) & 0xFF;
  }
  return sent;
}

StatusCode HondaWindowModule::sendPwActReq() {
  WindowUnit &u = *mUnit;
  std::vector<uint8_t> data(8U, 0U);
  data[0] = static_cast<uint8_t>(((u.srTov & 0x1F) << 3) | (u.srAct & 0x07));
  data[1] = static_cast<uint8_t>(((u.ssTov & 0x3F) << 2) | (u.ssAct & 0x03));
  data[5] = static_cast<uint8_t>(u.unit);
  data[6] = static_cast<uint8_t>(u.counter);
  uint32_t total = 0U;
  for (std::size_t i = 0U; i < 7U; ++i) {
    total += data[i];
  }
  data[7] = static_cast<uint8_t>((0x100U - (total & 0xFFU)) & 0xFFU);
  u.sum = data[7];
  const StatusCode sent = transmitFrameBytes(kPwActReq, data);
  const std::vector<int32_t> rows = rowValues(u);
  for (int row : kTxRows) {
    logSpecOutputs(logBinding(), 0, rows, row);
  }
  if (sent == StatusCode::OK) {
    u.counter = (u.counter + 1) & 0xFF;
  }
  return sent;
}

bool HondaWindowModule::takeWindowInput(const VehiclePropValue &value) {
  if (!isWindowInput(value.prop)) {
    return false;
  }
  const int index = value.prop - kFirstInput;
  const int frame = kFrameOf[index];
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    if (mWindowStopped) {
      return true;  // GCOVR_EXCL_LINE: a frame delivered as the module goes away
    }
    WindowUnit &u = *mUnit;
    u.raw[index] = value.value.int32Values.empty() ? kUnknown : value.value.int32Values[0];
    // The bus becomes active: the first PW frame after none, or a frame
    // back after its loss.
    const bool becameActive = (!u.received[0] && !u.received[1]) || u.lost[frame];
    if (becameActive) {
      u.activeUntilMs = nowMs() + kActiveMs;
      scheduleKeyed(kActiveKey, kActiveMs, [this] { publishWindow(); });
    }
    u.received[frame] = true;
    u.lost[frame] = false;
    const uint32_t gen = ++u.lossGen[frame];
    scheduleKeyed(lossKey(frame), kLossMs, [this, frame, gen] { windowLost(frame, gen); });
    scheduleKeyed(settleKey(frame), kSettleMs, [this, frame] { windowSettle(frame); });
    logSpecOutputs(logBinding(), 0, rowValues(u), index);
  }
  return true;
}

void HondaWindowModule::windowSettle(int frame) {
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    WindowUnit &u = *mUnit;
    int32_t side = 1;
    const bool rightHand = steeringSide(&side) && side == 2;
    bool wasMoving[kTargetCount];
    for (int t = 0; t < kTargetCount; ++t) {
      wasMoving[t] = targetMoving(u, kTargets[t].propId, kTargets[t].areaId, rightHand);
    }
    for (int i = 0; i < kInputCount; ++i) {
      if (kFrameOf[i] == frame) {
        u.in[i] = u.raw[i];
      }
    }
    for (int t = 0; t < kTargetCount; ++t) {
      if (u.holding[t] && !wasMoving[t] &&
          targetMoving(u, kTargets[t].propId, kTargets[t].areaId, rightHand)) {
        u.holding[t] = false;
      }
    }
  }
  publishWindow();
}

void HondaWindowModule::windowLost(int frame, uint32_t gen) {
  std::lock_guard<std::mutex> lock(mWindowMutex);
  if (mUnit->lossGen[frame] == gen) {
    mUnit->lost[frame] = true;
  }
}

void HondaWindowModule::windowIg1(bool on) {
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    mUnit->ig1 = on ? 1 : 0;
    logSpecOutputs(logBinding(), 0, rowValues(*mUnit), kRowIg1);
  }
  publishWindow();
}

bool HondaWindowModule::windowUnavailable(int32_t propId, int32_t areaId) const {
  const WindowUnit &u = *mUnit;
  const int32_t *in = u.in;
  const bool fail = in[kWindowFail] == 0;
  const bool settling = nowMs() < u.activeUntilMs;
  const bool parked = u.ig1 == 0 && in[kTimer] == 0;
  const bool silent = in[kVoice] == 0;
  const bool ssOut = outside(in[kSsState], 22);
  // PW_C_SR_STATE_SLIDE is 4 bits and the CAN master assigns all 16 values,
  // so the sunroof's "state out of range" condition cannot occur.
  switch (propId) {
    case kSunshadeAct:
    case kSunshadeLoc:
      // Decisions W18 / D11: only the all-area "moving without voice
      // operation" condition; ROOF_TOP_1's "sunshade moving" condition is not
      // applied, so a voice stop can be sent while the sunshade moves.
      return fail || settling || parked || in[kSsFeature] == 0 || ssOut ||
             (silent && sunshadeMoving(u));
    case kTiltMove:
    case kTiltPos:
      return fail || settling || parked || (silent && sunroofMoving(u)) || in[kSrFeature] == 0;
    case kRoofMove:
      return fail || ssOut || settling || parked ||
             (silent && (sunroofMoving(u) || sunshadeMoving(u))) || in[kSrFeature] == 0 ||
             in[kSsFeature] == 0;
    case kSunshadeAntiPinch:
    case kSunshadeConflict:
      return fail || ssOut || in[kSsFeature] == 0 || windowUnavailable(kSunshadeLoc, kRoofTop1);
    case kVoiceAction:
    case kPwTimer:
    case kWindowLock:
      return fail || settling;
    case kWindowMove:
    case kWindowPos: {
      // WINDOW_MOVE follows WINDOW_POS of the same area, whose conditions
      // are its own. PW_C_PWLOCK = 1 makes every area UNAVAILABLE (AW9).
      int32_t side = 1;
      const bool rightHand = steeringSide(&side) && side == 2;
      const bool voiceGated = areaId == kRow2Left || areaId == kRow2Right || areaId == kRoofTop1;
      return fail || parked || in[kPwLock] == 1 || areaRemoved(u, areaId, rightHand) ||
             (areaId != kRoofTop1 && outside(windowState(u, areaId, rightHand), 12)) ||
             (voiceGated && silent && areaMoving(u, areaId, rightHand));
    }
    default: {  // kWindowAntiPinch, kWindowConflict
      int32_t side = 1;
      const bool rightHand = steeringSide(&side) && side == 2;
      return fail || (areaId != kRoofTop1 && outside(windowState(u, areaId, rightHand), 12)) ||
             areaRemoved(u, areaId, rightHand) || windowUnavailable(kWindowPos, areaId);
    }
  }
}

void HondaWindowModule::publishWindow() {
  std::lock_guard<std::mutex> lock(mWindowMutex);
  WindowUnit &u = *mUnit;
  const int32_t *in = u.in;
  int32_t side = 1;
  const bool rightHand = steeringSide(&side) && side == 2;
  for (int t = 0; t < kTargetCount; ++t) {
    const int32_t propId = kTargets[t].propId;
    const int32_t areaId = kTargets[t].areaId;
    int32_t next = INT_MIN;  // INT_MIN: keep the last value
    switch (propId) {
      case kSunshadeAct:
        if (known(in[kSsOpen]) && known(in[kSsClose]) && in[kSsOpen] + in[kSsClose] <= 1) {
          next = in[kSsOpen] == 1 ? 1 : (in[kSsClose] == 1 ? -1 : 0);
        }
        break;
      case kSunshadeLoc:
        if (in[kSsState] >= 0 && in[kSsState] <= 20) next = in[kSsState];
        break;
      case kTiltMove:
        if (in[kSrTiltUp] == 0 && in[kSrClose] == 1 && in[kSrSlide] == 15) {
          next = -1;
        } else if (in[kSrTiltUp] == 1 && in[kSrClose] == 0) {
          next = 1;
        } else if (in[kSrTiltUp] == 0 && in[kSrClose] == 0) {
          next = 0;
        }
        break;
      case kTiltPos:
        if (known(in[kSrSlide]) && in[kSrSlide] != 11 && in[kSrSlide] != 12) {
          next = in[kSrSlide] == 13 || in[kSrSlide] == 15 ? 1 : 0;
        }
        break;
      case kRoofMove: {
        const int32_t s[4] = {in[kSsOpen], in[kSsClose], in[kSrOpen], in[kSrClose]};
        if (s[0] == 0 && s[1] == 1 && s[2] == 0 && s[3] == 1) {
          next = -1;
        } else if (s[0] == 1 && s[1] == 0 && s[2] == 1 && s[3] == 0) {
          next = 1;
        } else if (s[0] == 0 && s[1] == 0 && s[2] == 0 && s[3] == 0) {
          next = 0;
        }
        break;
      }
      case kSunshadeAntiPinch:
        if (in[kSsState] >= 0 && in[kSsState] <= 22) next = in[kSsState] == 21 ? 1 : 0;
        break;
      case kSunshadeConflict:
        if (in[kSsState] >= 0 && in[kSsState] <= 22) next = in[kSsState] == 22 ? 1 : 0;
        break;
      case kVoiceAction:
        if (in[kVoice] == 0 || in[kVoice] == 1) next = in[kVoice];
        break;
      case kPwTimer:
        if (in[kTimer] == 0 || in[kTimer] == 1) next = in[kTimer];
        break;
      case kWindowLock:
        if (in[kPwLock] == 0 || in[kPwLock] == 1) next = in[kPwLock];
        break;
      case kWindowMove: {
        int32_t opening = kUnknown;
        int32_t closing = kUnknown;
        directionOf(u, areaId, rightHand, &opening, &closing);
        if ((opening == 0 || opening == 1) && (closing == 0 || closing == 1) &&
            opening + closing <= 1) {
          next = opening == 1 ? 1 : (closing == 1 ? -1 : 0);
        }
        break;
      }
      case kWindowPos:
        if (areaId == kRoofTop1) {
          next = roofPosition(u);
        } else {
          // 11 (stopped by pinch reversal) and 12 (stopped by a conflict)
          // keep the last value.
          const int32_t state = windowState(u, areaId, rightHand);
          if (state >= 0 && state <= 10) next = state;
        }
        break;
      default: {  // kWindowAntiPinch, kWindowConflict
        const int32_t state = windowState(u, areaId, rightHand);
        if (state >= 0 && (areaId == kRoofTop1 || state <= 12)) {
          next = state == (propId == kWindowAntiPinch ? 11 : 12) ? 1 : 0;
        }
        break;
      }
    }
    if (next != INT_MIN) {
      u.lastReceived[t] = next;
    }
    if (!u.holding[t]) {
      u.value[t] = u.lastReceived[t];
    }
    const PropStatus status =
        windowUnavailable(propId, areaId) ? PropStatus::UNAVAILABLE : PropStatus::AVAILABLE;
    if (u.shown[t] == u.value[t] && u.shownStatus[t] == static_cast<int>(status)) {
      continue;
    }
    u.shown[t] = u.value[t];
    u.shownStatus[t] = static_cast<int>(status);
    setStatus(propId, areaId, status);
    VehiclePropValue v{};
    v.prop = propId;
    v.areaId = areaId;
    v.value.int32Values = {u.value[t]};
    v.status = statusFor(status);
    (void)writeAndNotify(v);
  }
}

bool HondaWindowModule::windowWrite(const VehiclePropValue &value, StatusCode *result) {
  if (value.prop == kWindowLock) {
    *result = StatusCode::ACCESS_DENIED;
    return true;
  }
  if (value.prop == kWindowMove || value.prop == kWindowPos) {
    *result = aospWindowWrite(value);
    return true;
  }
  const int t = targetOf(value.prop);
  const int32_t propId = value.prop;
  if (t < 0 || (propId != kSunshadeAct && propId != kSunshadeLoc && propId != kTiltMove &&
                propId != kTiltPos && propId != kRoofMove)) {
    return false;
  }
  if (value.areaId != vendorArea(propId)) {
    *result = StatusCode::INVALID_ARG;
    return true;
  }
  const int32_t want = value.value.int32Values.empty() ? INT_MIN : value.value.int32Values[0];
  const int32_t lo = propId == kSunshadeLoc || propId == kTiltPos ? 0 : -1;
  const int32_t hi = propId == kSunshadeLoc ? 20 : 1;
  if (want < lo || want > hi) {
    *result = StatusCode::INVALID_ARG;
    return true;
  }
  const HondaBinding *b = binding(propId);
  if (b != nullptr && !gateByPower(*b)) {
    *result = StatusCode::NOT_AVAILABLE;
    return true;
  }
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    WindowUnit &u = *mUnit;
    const int32_t current = u.lastReceived[targetOf(kSunshadeLoc)];
    const bool sunshadeClose = (propId == kSunshadeAct && want == -1) ||
                               (propId == kSunshadeLoc && want < current);
    if (mWindowStopped || !u.received[0] || !u.received[1] || u.lost[0] || u.lost[1] ||
        windowUnavailable(propId, vendorArea(propId)) ||
        (sunshadeClose && u.in[kPosLimit] == 1)) {
      *result = StatusCode::NOT_AVAILABLE;
      return true;
    }
    switch (propId) {
      case kSunshadeAct:
        u.ssTov = want == -1 ? 0 : (want == 1 ? 20 : kSsTovIdle);
        u.ssAct = want == -1 ? 1 : (want == 1 ? 2 : 3);
        break;
      case kSunshadeLoc:
        u.ssTov = want;
        u.ssAct = want == current ? 0 : (want < current ? 1 : 2);
        break;
      case kTiltMove:
        u.srAct = want == -1 ? 5 : (want == 1 ? 4 : 6);
        break;
      case kTiltPos:
        u.srAct = want == 0 ? 5 : 4;
        break;
      default:  // kRoofMove
        u.ssTov = want == -1 ? 0 : (want == 1 ? 20 : kSsTovIdle);
        u.ssAct = want == -1 ? 1 : (want == 1 ? 2 : 3);
        u.srTov = want == -1 ? 0 : (want == 1 ? 10 : kSrTovIdle);
        u.srAct = want == -1 ? 1 : (want == 1 ? 2 : 3);
        break;
    }
    u.unit = 1;
    *result = sendPwActReq();
    u.srTov = kSrTovIdle;
    u.srAct = 0;
    u.ssTov = kSsTovIdle;
    u.ssAct = 0;
    u.unit = 0;
    if (*result != StatusCode::OK) {
      return true;
    }
    u.value[t] = want;
    u.holding[t] = true;
    const uint32_t gen = ++u.holdGen[t];
    scheduleKeyed(holdKey(t), kHoldMs, [this, t, gen] { windowHoldEnded(t, gen); });
  }
  publishWindow();
  return true;
}

StatusCode HondaWindowModule::aospWindowWrite(const VehiclePropValue &value) {
  const int32_t propId = value.prop;
  const int32_t areaId = value.areaId;
  const int t = targetAt(propId, areaId);
  if (t < 0 || value.value.int32Values.empty()) {
    return StatusCode::INVALID_ARG;
  }
  const int32_t want = value.value.int32Values[0];
  const bool roof = areaId == kRoofTop1;
  const int32_t lo = propId == kWindowMove || roof ? -1 : 0;
  const int32_t hi = propId == kWindowMove ? 1 : 10;
  if (want < lo || want > hi) {
    return StatusCode::INVALID_ARG;
  }
  StatusCode sent = StatusCode::OK;
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    WindowUnit &u = *mUnit;
    if (mWindowStopped || !u.received[0] || !u.received[1] || u.lost[0] || u.lost[1] ||
        windowUnavailable(propId, areaId)) {
      return StatusCode::NOT_AVAILABLE;
    }
    int32_t side = 1;
    const bool rightHand = steeringSide(&side) && side == 2;
    // WINDOW_POS: the direction against the current value; an unchanged
    // target is still sent, closing for 0 and opening otherwise (AW9).
    const int32_t current = u.lastReceived[targetAt(kWindowPos, areaId)];
    const int32_t toward = want < current ? 1 : (want > current ? 2 : (want == 0 ? 1 : 2));
    if (roof) {
      if (propId == kWindowMove) {
        if (want == 0) {
          u.srAct = 3;
        } else if (want == -1) {
          u.srTov = 0;
          u.srAct = 1;
        } else {
          // Open stops at the comfort position while the sunroof is below it.
          const int32_t comfort = 5 + u.in[kComfortPos];
          const bool toComfort = u.in[kComfortFeature] == 1 && u.in[kComfortPos] >= 0 &&
                                 u.in[kComfortPos] <= 3 && known(u.in[kSrSlide]) &&
                                 comfort > u.in[kSrSlide];
          u.srTov = toComfort ? kSrTovComfort : 10;
          u.srAct = 2;
        }
      } else if (want == -1) {
        u.srAct = 4;  // tilt open
      } else if (want == 0 && current == -1) {
        u.srAct = 5;  // tilt down
      } else {
        u.srTov = want;
        u.srAct = toward;
      }
      u.unit = 1;
      sent = sendPwActReq();
      u.srTov = kSrTovIdle;
      u.srAct = 0;
      u.unit = 0;
    } else {
      const PwWindow w = pwWindowOf(areaId, rightHand);
      if (propId == kWindowMove) {
        if (want == 0) {
          u.pwAct[w] = 3;
        } else {
          u.pwTov[w] = want == -1 ? 0 : 10;
          u.pwAct[w] = want == -1 ? 1 : 2;
        }
      } else {
        u.pwTov[w] = want;
        u.pwAct[w] = toward;
      }
      u.unit1 = 1;
      sent = sendPwActReq1();
      u.pwTov[w] = kPwTovIdle;
      u.pwAct[w] = 0;
      u.unit1 = 0;
    }
    if (sent != StatusCode::OK) {
      return sent;
    }
    u.value[t] = want;
    u.holding[t] = true;
    const uint32_t gen = ++u.holdGen[t];
    scheduleKeyed(holdKey(t), kHoldMs, [this, t, gen] { windowHoldEnded(t, gen); });
  }
  publishWindow();
  return sent;
}

bool HondaWindowModule::windowGet(const VehiclePropValue &request, VehiclePropValue *out,
                                  StatusCode *status) {
  if (!isAospWindowProp(request.prop)) {
    return false;
  }
  const int t = targetAt(request.prop, request.areaId);
  if (t < 0) {
    *status = StatusCode::INVALID_ARG;
    return true;
  }
  std::lock_guard<std::mutex> lock(mWindowMutex);
  const WindowUnit &u = *mUnit;
  out->prop = request.prop;
  out->areaId = request.areaId;
  out->value.int32Values = {u.value[t]};
  out->status = statusFor(u.shownStatus[t] < 0 ? PropStatus::NOT_INITIALIZED
                                                : static_cast<PropStatus>(u.shownStatus[t]));
  *status = StatusCode::OK;
  return true;
}

void HondaWindowModule::windowHoldEnded(int target, uint32_t gen) {
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    if (mUnit->holdGen[target] != gen) {
      return;  // GCOVR_EXCL_LINE: written again since; that write's hold is armed
    }
    mUnit->holding[target] = false;
  }
  publishWindow();
}

void HondaWindowModule::resetAllProperties() {
  // Every property and area is published again from the inputs held; the
  // base would seed area 0, which the window-area properties do not have.
  {
    std::lock_guard<std::mutex> lock(mWindowMutex);
    WindowUnit &u = *mUnit;
    for (int t = 0; t < kTargetCount; ++t) {
      u.shown[t] = INT_MIN;
      u.shownStatus[t] = -1;
      u.holding[t] = false;
    }
  }
  publishWindow();
}

}  // namespace modules
}  // namespace oem
}  // namespace honda

