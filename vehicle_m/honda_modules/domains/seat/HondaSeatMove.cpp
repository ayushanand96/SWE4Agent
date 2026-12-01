/*
 * HondaSeatMove.cpp — the seat requests on NAVI_05FB2D55 (driver's seat,
 * MSC) and NAVI_05FB2E55 (the other seat, MSCAS), and their answers on
 * MSC_05FB2B95 / MSCAS_05FB2CA3, in HondaSeatModule.
 *
 * Requests:
 *   HONDA_SEAT_BACKREST_ANGLE_1_POS_SET, _FORE_AFT_POS_SET, _HEIGHT_POS_SET
 *       a relative move; SEAT_ROW_1_LEFT / ROW_1_RIGHT is the driver's seat
 *       or the other by INFO_DRIVER_SEAT, and the value converts as its
 *       sheet says
 *   HONDA_DR_SEAT_POS_SET, HONDA_AS_SEAT_POS_SET
 *       the ten request fields as written (<-Sequence_07)
 *
 *   - both request frames are kept here whole and sent every 300 ms, with
 *     "no request" (all 0) when idle
 *   - a request goes out at once and stays in the frame until its seat's
 *     SEAT_STATUS changes to 2 or 3, or to 0 after 1, until holdMs() from
 *     the request, or until a stop; then the frame returns to "no
 *     request". None of these ends is reported to the app.
 *   - a stop (relative move 0, or POS_SET with SEAT_OPE 0) is always
 *     sent, and ends the running request of its seat
 *   - a relative move while its seat's SEAT_ACCEPT is 0 is not sent and
 *     is reported with onPropertySetError; a relative move while a request
 *     runs replaces it; a POS_SET while a request runs is not sent
 *     (<-Sequence_07 "the request is ignored")
 *   - a request other than a stop is refused out of range, while the
 *     driver's side is unknown (relative moves), and while its seat's
 *     answer frame is not received; 2000 ms without that frame, or leaving
 *     full power, ends a running request. Back at full power, requests
 *     wait for the answer frame.
 *   - each request field is logged when it changes, in the rows of the
 *     sheet whose request is in the frame
 *
 * Answers: each signal of the answer frames is an element of
 * HONDA_DR_SEAT_STATUS / HONDA_AS_SEAT_STATUS, or HONDA_DR_SEAT_ENABLE /
 * HONDA_AS_SEAT_ENABLE, through signalTarget(); the base merges, logs and
 * judges their loss.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaSeatModule"

#include "HondaSeatModule.h"

#include <cstdlib>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kBackrest = 0x2540A838;  // HONDA_SEAT_BACKREST_ANGLE_1_POS_SET
constexpr int32_t kForeAft = 0x2540D34D;   // HONDA_SEAT_FORE_AFT_POS_SET
constexpr int32_t kHeight = 0x254010E1;    // HONDA_SEAT_HEIGHT_POS_SET
// Provisional ids (configs/provisional_property_ids.csv); index is the seat.
constexpr int32_t kStatusProp[2] = {0x2141F240, 0x2141F241};  // HONDA_DR/AS_SEAT_STATUS
constexpr int32_t kPosSet[2] = {0x2141F242, 0x2141F243};      // HONDA_DR/AS_SEAT_POS_SET
constexpr int32_t kEnableProp[2] = {0x2140F244, 0x2140F245};  // HONDA_DR/AS_SEAT_ENABLE

constexpr int32_t kRow1Left = 0x0001;
constexpr int32_t kRow1Right = 0x0004;

// 0 the driver's seat (DR), 1 the other (AS).
constexpr int32_t kRequestFrame[2] = {0x05FB2D55, 0x05FB2E55};

// Request fields in the order of HONDA_DR/AS_SEAT_POS_SET; the signal ids
// are module_output_signals.csv.
enum Field { kOpe, kSlideIncre, kSlideDirec, kSlideTravel, kRecDirec, kRecTravel,
             kTiltDirec, kTiltTravel, kHeightDirec, kHeightTravel, kFieldCount };
constexpr int32_t kFieldSignal[2][kFieldCount] = {
    {0x2140F20B, 0x2140F20C, 0x2140F20D, 0x2140F20E, 0x2140F20F, 0x2140F210,
     0x2140F22F, 0x2140F230, 0x2140F211, 0x2140F212},
    {0x2140F213, 0x2140F214, 0x2140F215, 0x2140F216, 0x2140F217, 0x2140F218,
     0x2140F231, 0x2140F232, 0x2140F219, 0x2140F21A},
};

// Answer signals (module_input_signals.csv): SEAT_ACCEPT and SEAT_STATUS
// are STATUS[0] and [1], the next nine STATUS[2..10], then VALIDITY.
constexpr int32_t kAcceptIn[2] = {0x2140F207, 0x2140F209};
constexpr int32_t kStatusIn[2] = {0x2140F208, 0x2140F20A};
constexpr int32_t kFirstFieldIn[2] = {0x2140F21B, 0x2140F225};
constexpr int32_t kAnswerFieldCount = 9;

constexpr int32_t kCycleMs = 300;
constexpr int32_t kLossMs = 2000;

constexpr int32_t kStatusStopped = 0;
constexpr int32_t kStatusMoving = 1;
constexpr int32_t kStatusDone = 2;
constexpr int32_t kStatusAborted = 3;

// The relative-move sheets name the signals; " = %d" is added.
constexpr LogOutput kMoveRows[2 * kFieldCount] = {
    {"NAVI_C_SR_DRREQ_SEAT_OPE = %d", 0},      {"NAVI_C_SR_DRREQ_SLIDE_INCRE = %d", 1},
    {"NAVI_C_SR_DRREQ_SLIDE_DIREC = %d", 2},   {"NAVI_C_SR_DRREQ_SLIDE_TRAVEL = %d", 3},
    {"NAVI_C_SR_DRREQ_REC_DIREC = %d", 4},     {"NAVI_C_SR_DRREQ_REC_TRAVEL = %d", 5},
    {"NAVI_C_SR_DRREQ_TILT_DIREC = %d", 6},    {"NAVI_C_SR_DRREQ_TILT_TRAVEL = %d", 7},
    {"NAVI_C_SR_DRREQ_HEIGHT_DIREC = %d", 8},  {"NAVI_C_SR_DRREQ_HEIGHT_TRAVEL = %d", 9},
    {"NAVI_C_SR_ASREQ_SEAT_OPE = %d", 10},     {"NAVI_C_SR_ASREQ_SLIDE_INCRE = %d", 11},
    {"NAVI_C_SR_ASREQ_SLIDE_DIREC = %d", 12},  {"NAVI_C_SR_ASREQ_SLIDE_TRAVEL = %d", 13},
    {"NAVI_C_SR_ASREQ_REC_DIREC = %d", 14},    {"NAVI_C_SR_ASREQ_REC_TRAVEL = %d", 15},
    {"NAVI_C_SR_ASREQ_TILT_DIREC = %d", 16},   {"NAVI_C_SR_ASREQ_TILT_TRAVEL = %d", 17},
    {"NAVI_C_SR_ASREQ_HEIGHT_DIREC = %d", 18}, {"NAVI_C_SR_ASREQ_HEIGHT_TRAVEL = %d", 19},
};

const HondaBinding &moveLogBinding() {
  static const HondaBinding b = [] {
    HondaBinding r;
    r.propId = kFieldSignal[0][0];
    r.name = "HONDA_SEAT_MOVE";
    r.logOutputs = kMoveRows;
    r.logOutputCount = sizeof(kMoveRows) / sizeof(kMoveRows[0]);
    return r;
  }();
  return b;
}

// The request fields a relative move becomes.
void convert(int32_t propId, int32_t v, int32_t *f) {
  for (int i = 0; i < kFieldCount; ++i) f[i] = 0;
  if (v == 0) return;
  const int32_t a = std::abs(v);
  f[kOpe] = 1;
  if (propId == kBackrest) {
    f[kRecDirec] = v < 0 ? 1 : 0;  // 1 backward
    f[kRecTravel] = a;
  } else if (propId == kHeight) {
    f[kHeightDirec] = v > 0 ? 1 : 0;  // 1 up
    f[kHeightTravel] = a;
  } else {
    f[kSlideDirec] = v < 0 ? 1 : 0;  // 1 backward
    f[kSlideIncre] = a / 128;
    f[kSlideTravel] = a % 128;
  }
}

// The seat an answer signal belongs to, or -1.
int answerSeat(int32_t signalId) {
  for (int seat = 0; seat < 2; ++seat) {
    if (signalId == kAcceptIn[seat] || signalId == kStatusIn[seat] ||
        (signalId >= kFirstFieldIn[seat] && signalId <= kFirstFieldIn[seat] + kAnswerFieldCount)) {
      return seat;
    }
  }
  return -1;
}

}  // namespace

bool HondaSeatModule::isSeatMove(int32_t propId) {
  return propId == kBackrest || propId == kForeAft || propId == kHeight;
}

bool HondaSeatModule::isSeatRequest(int32_t propId) {
  return isSeatMove(propId) || propId == kPosSet[0] || propId == kPosSet[1];
}

bool HondaSeatModule::isSeatMoveInput(int32_t propId) { return answerSeat(propId) >= 0; }

bool HondaSeatModule::signalTarget(int32_t signalId, SignalTarget *out) {
  const int seat = answerSeat(signalId);
  if (seat < 0) {
    return HondaModuleBase::signalTarget(signalId, out);
  }
  if (signalId == kAcceptIn[seat] || signalId == kStatusIn[seat]) {
    *out = {kStatusProp[seat], signalId == kAcceptIn[seat] ? 0 : 1};
  } else if (signalId == kFirstFieldIn[seat] + kAnswerFieldCount) {
    *out = {kEnableProp[seat], 0};
  } else {
    *out = {kStatusProp[seat], 2 + (signalId - kFirstFieldIn[seat])};
  }
  return true;
}

void HondaSeatModule::seatMoveCreated() { seatMoveCycle(); }

void HondaSeatModule::seatMoveCycle() {
  {
    std::lock_guard<std::mutex> lock(mMoveMutex);
    sendMoveFrame(0);
    sendMoveFrame(1);
  }
  scheduleKeyed(kMoveKeyCycle, kCycleMs, [this] { seatMoveCycle(); });
}

StatusCode HondaSeatModule::sendMoveFrame(int seat) {
  const MoveRequest &r = mMove[seat];
  int32_t f[kFieldCount] = {};
  if (r.active) {
    for (int i = 0; i < kFieldCount; ++i) f[i] = r.fields[i];
  }
  HondaWritePlan plan;
  plan.frameId = kRequestFrame[seat];
  plan.clearFrame = true;
  for (int i = 0; i < kFieldCount; ++i) {
    plan.fields.push_back({kFieldSignal[seat][i], f[i]});
  }
  StatusCode sent = StatusCode::OK;
  {
    std::lock_guard<std::mutex> tx(mTxMutex);
    sent = transmitMulti(plan);
  }
  if (sent != StatusCode::OK) {
    return sent;
  }
  // The rows of the sheet whose request the frame carries, or carried last.
  const HondaBinding *posSet = binding(kPosSet[seat]);
  if (mLastPosSet[seat] && posSet != nullptr) {
    const std::vector<int32_t> row(f, f + kFieldCount);
    logSpecOutputs(*posSet, 0, row);
  } else {
    std::vector<int32_t> rows(2 * kFieldCount, 0);
    for (int i = 0; i < kFieldCount; ++i) rows[seat * kFieldCount + i] = f[i];
    for (int i = 0; i < kFieldCount; ++i) {
      logSpecOutputs(moveLogBinding(), 0, rows, seat * kFieldCount + i);
    }
  }
  return sent;
}

int HondaSeatModule::seatOf(int32_t areaId) const {
  int32_t side = 0;
  if (!steeringSide(&side)) {
    return -1;
  }
  const bool leftSeat = areaId == kRow1Left;
  return leftSeat != (side == 2) ? 0 : 1;
}

void HondaSeatModule::endMove(int seat) {
  MoveRequest &r = mMove[seat];
  r.active = false;
  ++r.gen;
  scheduleKeyed(kMoveKeyAnswer + seat, 0, {});
  (void)sendMoveFrame(seat);
}

bool HondaSeatModule::seatMoveWrite(const VehiclePropValue &value, StatusCode *result) {
  if (!isSeatRequest(value.prop)) {
    return false;
  }
  const bool posSet = !isSeatMove(value.prop);
  const HondaBinding *b = binding(value.prop);
  const bool areaOk = posSet ? value.areaId == 0
                             : value.areaId == kRow1Left || value.areaId == kRow1Right;
  const std::vector<int32_t> &in = value.value.int32Values;
  // A POS_SET with SEAT_OPE 0 is a stop whatever its other elements hold.
  const bool posSetStop = posSet && !in.empty() && in[0] == 0;
  if ((b != nullptr && !posSetStop && !passesWriteChecks(*b, value)) || !areaOk) {
    *result = StatusCode::INVALID_ARG;
    return true;
  }
  const bool stop = in[0] == 0;  // a relative move of 0, or SEAT_OPE 0
  const int seat = posSet ? (value.prop == kPosSet[0] ? 0 : 1) : seatOf(value.areaId);
  if (seat < 0) {
    *result = StatusCode::NOT_AVAILABLE;  // which frame is the driver's is unknown
    return true;
  }
  std::lock_guard<std::mutex> lock(mMoveMutex);
  MoveRequest &r = mMove[seat];
  *result = StatusCode::OK;
  if (!stop && (!mAnswerReceived[seat] || mAnswerLost[seat])) {
    *result = StatusCode::NOT_AVAILABLE;
    return true;
  }
  if (!stop && !posSet && mAnswer[seat][0] == 0) {
    // SEAT_ACCEPT 0 at the request: nothing is sent.
    notifyPropertyError(value.prop, value.areaId, StatusCode::NOT_AVAILABLE);
    return true;
  }
  if (!stop && posSet && r.active) {
    return true;  // the seat is answering an earlier request
  }
  if (stop) {
    mLastPosSet[seat] = posSet;
    if (r.active) {
      r.active = false;
      ++r.gen;
      scheduleKeyed(kMoveKeyAnswer + seat, 0, {});
    }
    *result = sendMoveFrame(seat);  // "no request"
    return true;
  }
  r.active = true;
  // A seat already moving is in SeatTimeoutControl S1: its 0 ends the request.
  r.started = mAnswer[seat][1] == kStatusMoving;
  r.status = mAnswer[seat][1];
  mLastPosSet[seat] = posSet;
  if (posSet) {
    for (int i = 0; i < kFieldCount; ++i) r.fields[i] = in[static_cast<std::size_t>(i)];
  } else {
    convert(value.prop, in[0], r.fields);
  }
  *result = sendMoveFrame(seat);
  if (*result != StatusCode::OK) {
    r.active = false;
    ++r.gen;
    (void)sendMoveFrame(seat);
    return true;
  }
  const uint32_t gen = ++r.gen;
  // Armed under mMoveMutex, so a later request's timer cannot be replaced
  // by this one's.
  scheduleKeyed(kMoveKeyAnswer + seat, holdMs(), [this, seat, gen] { seatMoveTimeout(seat, gen); });
  return true;
}

void HondaSeatModule::seatMoveTimeout(int seat, uint32_t gen) {
  std::lock_guard<std::mutex> lock(mMoveMutex);
  if (!mMove[seat].active || mMove[seat].gen != gen) {
    return;  // GCOVR_EXCL_LINE: ended by another thread as the timer fired
  }
  endMove(seat);
}

void HondaSeatModule::takeSeatAnswer(const VehiclePropValue &value) {
  const int seat = answerSeat(value.prop);
  if (seat < 0) {
    return;
  }
  const bool accept = value.prop == kAcceptIn[seat];
  const bool status = value.prop == kStatusIn[seat];
  const int32_t raw = value.value.int32Values.empty() ? -1 : value.value.int32Values[0];
  std::lock_guard<std::mutex> lock(mMoveMutex);
  mAnswerReceived[seat] = true;
  mAnswerLost[seat] = false;
  const uint32_t gen = ++mAnswerGen[seat];
  scheduleKeyed(kMoveKeyLoss + seat, kLossMs, [this, seat, gen] { seatAnswerLost(seat, gen); });
  if (accept) {
    mAnswer[seat][0] = raw;
  }
  if (!status) {
    return;
  }
  mAnswer[seat][1] = raw;
  MoveRequest &r = mMove[seat];
  if (!r.active || raw == r.status) {
    return;
  }
  r.status = raw;
  if (raw == kStatusMoving) {
    r.started = true;
  } else if (raw == kStatusDone || raw == kStatusAborted ||
             (raw == kStatusStopped && r.started)) {
    endMove(seat);
  }
}

void HondaSeatModule::seatAnswerLost(int seat, uint32_t gen) {
  std::lock_guard<std::mutex> lock(mMoveMutex);
  if (mAnswerGen[seat] != gen) {
    return;  // GCOVR_EXCL_LINE: received again as the timer fired
  }
  mAnswerLost[seat] = true;
  if (mMove[seat].active) {
    endMove(seat);
  }
}

void HondaSeatModule::seatMovePower(bool fullPower) {
  std::lock_guard<std::mutex> lock(mMoveMutex);
  for (int seat = 0; seat < 2; ++seat) {
    if (!fullPower && mMove[seat].active) {
      endMove(seat);
    }
    if (fullPower) {
      mAnswerReceived[seat] = false;
      mAnswerLost[seat] = false;
    }
  }
}

}  // namespace modules
}  // namespace oem
}  // namespace honda

