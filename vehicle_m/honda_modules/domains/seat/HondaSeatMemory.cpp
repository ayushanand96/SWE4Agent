/*
 * HondaSeatMemory.cpp — the AOSP SEAT_MEMORY_SELECT and SEAT_MEMORY_SET of
 * HAPPIDesignSpecification(VehicleProperty-SEAT) r1.01 in HondaSeatModule
 * (decisions AS1-AS9 in aosp-seat-audit.md).
 *
 *   SELECT 0 / 1 -> NAVI_C_POS1_DA / NAVI_C_POS2_DA = 2 (play)
 *   SET    0 / 1 -> NAVI_C_POS1_DA / NAVI_C_POS2_DA = 1 (store)
 *
 * The value goes out at once and at 300 and 600 ms, the other position at 0,
 * then both at 0 at 900 ms. HONDA_SEAT_MEMORY and these share the two
 * signals: whichever wrote last owns them, through mPulseGen of
 * HONDA_SEAT_MEMORY.
 *
 * A write is refused (NOT_AVAILABLE) for the seat that is not the driver's
 * (INFO_DRIVER_SEAT, left when unknown), while MSC_11F8A895 or MSC_11FA7195
 * is not received or lost for 2000 ms, and when the values received already
 * show a failure: MSC_C_DPMS_MANUAL_STATE = 1, for SELECT the position's
 * MSC_C_POSn_DA_ST = 0 (no memory), for SET MSC_C_DRLGTE_AREA_CID = 1. A
 * failure received while the value is going out ends it with 0 and
 * onPropertySetError NOT_AVAILABLE.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaSeatModule"

#include "HondaSeatModule.h"

#include <cstdio>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kMemorySelect = 0x15400B80;  // SEAT_MEMORY_SELECT
constexpr int32_t kMemorySet = 0x15400B81;     // SEAT_MEMORY_SET
constexpr int32_t kSeatMemory = static_cast<int32_t>(0x2541B080);  // HONDA_SEAT_MEMORY
constexpr int32_t kRow1Left = 0x1;
constexpr int32_t kRow1Right = 0x4;

constexpr int32_t kFrame = 0x05FA6F55;  // NAVI_05FA6F55
constexpr int32_t kPosField[2] = {0x2141570F, 0x2141E00C};  // NAVI_C_POS1_DA, _POS2_DA

// Received, under the ids the seat module's reads decode, and the
// DRLGTE input of its own.
constexpr int32_t kPos1St = static_cast<int32_t>(0x2541B083);   // MSC_C_POS1_DA_ST
constexpr int32_t kPos2St = static_cast<int32_t>(0x2541E011);   // MSC_C_POS2_DA_ST
constexpr int32_t kManual = static_cast<int32_t>(0x2541B085);   // MSC_C_DPMS_MANUAL_STATE
constexpr int32_t kDrlgte = static_cast<int32_t>(0x2140F234);   // MSC_C_DRLGTE_AREA_CID

// The other signals of each frame, which also show it is received.
constexpr int32_t kFrameA[] = {kPos1St, kPos2St, static_cast<int32_t>(0x2541E012),
                               static_cast<int32_t>(0x2541E013),
                               static_cast<int32_t>(0x2541E015)};  // MSC_11F8A895
constexpr int32_t kFrameB[] = {kManual, kDrlgte, static_cast<int32_t>(0x2541B084),
                               static_cast<int32_t>(0x2541E014)};  // MSC_11FA7195

constexpr int32_t kStepMs = 300;
constexpr int kSends = 3;
constexpr int32_t kLossMs = 2000;

int frameOf(int32_t id) {
  for (int32_t s : kFrameA) {
    if (s == id) return 0;
  }
  for (int32_t s : kFrameB) {
    if (s == id) return 1;
  }
  return -1;
}

}  // namespace

bool HondaSeatModule::isAospSeatMemory(int32_t propId) {
  return propId == kMemorySelect || propId == kMemorySet;
}

bool HondaSeatModule::isSeatMemoryInput(int32_t propId) { return propId == kDrlgte; }

void HondaSeatModule::seatMemoryCreated() {
  ConfigDeclaration d[2]{};
  for (int p = 0; p < 2; ++p) {
    d[p].config.prop = p == 0 ? kMemorySelect : kMemorySet;
    d[p].config.access = VehiclePropertyAccess::WRITE;
    d[p].config.changeMode = VehiclePropertyChangeMode::ON_CHANGE;
    RawPropValues zero{};
    zero.int32Values = {0};
    for (int32_t areaId : {kRow1Left, kRow1Right}) {
      VehicleAreaConfig area{};
      area.areaId = areaId;
      area.minInt32Value = 0;
      area.maxInt32Value = 1;
      d[p].config.areaConfigs.push_back(area);
      d[p].initialAreaValues[areaId] = zero;
    }
  }
  initStaticConfig(d, 2U);
}

bool HondaSeatModule::memoryFailure(int32_t propId, int pos) const {
  if (mMemoryIn[2] == 1) {
    return true;  // DPMS manual operation
  }
  return propId == kMemorySelect ? mMemoryIn[pos] == 0 : mMemoryIn[3] == 1;
}

void HondaSeatModule::sendMemoryFields(int32_t pos1, int32_t pos2) {
  HondaWritePlan plan;
  plan.frameId = kFrame;
  plan.fields = {{kPosField[0], pos1}, {kPosField[1], pos2}};
  (void)transmitMulti(plan);
  char line[40];
  (void)std::snprintf(line, sizeof(line), "NAVI_C_POS1_DA = %d", static_cast<int>(pos1));
  emitSpecLog(line);
  (void)std::snprintf(line, sizeof(line), "NAVI_C_POS2_DA = %d", static_cast<int>(pos2));
  emitSpecLog(line);
}

void HondaSeatModule::takeSeatMemoryInput(const VehiclePropValue &value) {
  const int frame = frameOf(value.prop);
  if (frame < 0) {
    return;
  }
  int32_t failedProp = 0;
  int32_t failedArea = 0;
  {
    std::lock_guard<std::mutex> lock(mMoveMutex);
    const int32_t raw = value.value.int32Values.empty() ? -1 : value.value.int32Values[0];
    if (value.prop == kPos1St) mMemoryIn[0] = raw;
    if (value.prop == kPos2St) mMemoryIn[1] = raw;
    if (value.prop == kManual) mMemoryIn[2] = raw;
    if (value.prop == kDrlgte) mMemoryIn[3] = raw;
    mMemoryFrameSeen[frame] = true;
    mMemoryFrameLost[frame] = false;
    const uint32_t gen = ++mMemoryFrameGen[frame];
    scheduleKeyed(kMemoryLossKey + frame, kLossMs,
                  [this, frame, gen] { seatMemoryLost(frame, gen); });
    MemoryRequest &r = mMemory;
    if (r.active && memoryFailure(r.propId, r.pos)) {
      r.active = false;
      scheduleKeyed(kMemoryStepKey, 0, {});
      failedProp = r.propId;
      failedArea = r.areaId;
      std::lock_guard<std::mutex> tx(mTxMutex);
      if (mPulseGen[kSeatMemory] == r.gen) {
        sendMemoryFields(0, 0);
      }
    }
  }
  if (failedProp != 0) {
    notifyPropertyError(failedProp, failedArea, StatusCode::NOT_AVAILABLE);
  }
}

void HondaSeatModule::seatMemoryLost(int frame, uint32_t gen) {
  std::lock_guard<std::mutex> lock(mMoveMutex);
  if (mMemoryFrameGen[frame] == gen) {
    mMemoryFrameLost[frame] = true;
  }
}

StatusCode HondaSeatModule::seatMemoryWrite(const VehiclePropValue &value) {
  const bool areaOk = value.areaId == kRow1Left || value.areaId == kRow1Right;
  if (!areaOk || value.value.int32Values.empty() || value.value.int32Values[0] < 0 ||
      value.value.int32Values[0] > 1) {
    return StatusCode::INVALID_ARG;
  }
  int32_t side = 0;
  const int32_t driver = steeringSide(&side) && side == 2 ? kRow1Right : kRow1Left;
  if (value.areaId != driver) {
    return StatusCode::NOT_AVAILABLE;
  }
  const int pos = value.value.int32Values[0];
  const int32_t raw = value.prop == kMemorySelect ? 2 : 1;
  std::lock_guard<std::mutex> lock(mMoveMutex);
  for (int f = 0; f < 2; ++f) {
    if (!mMemoryFrameSeen[f] || mMemoryFrameLost[f]) {
      return StatusCode::NOT_AVAILABLE;
    }
  }
  if (memoryFailure(value.prop, pos)) {
    return StatusCode::NOT_AVAILABLE;
  }
  MemoryRequest &r = mMemory;
  {
    std::lock_guard<std::mutex> tx(mTxMutex);
    r.gen = ++mPulseGen[kSeatMemory];
    sendMemoryFields(pos == 0 ? raw : 0, pos == 1 ? raw : 0);
  }
  r.active = true;
  r.propId = value.prop;
  r.areaId = value.areaId;
  r.pos = pos;
  r.raw = raw;
  r.sent = 1;
  const uint32_t gen = r.gen;
  scheduleKeyed(kMemoryStepKey, kStepMs, [this, gen] { seatMemoryStep(gen); });
  return StatusCode::OK;
}

void HondaSeatModule::seatMemoryStep(uint32_t gen) {
  std::lock_guard<std::mutex> lock(mMoveMutex);
  MemoryRequest &r = mMemory;
  if (!r.active || r.gen != gen) {
    return;  // GCOVR_EXCL_LINE: ended as the timer fired
  }
  std::lock_guard<std::mutex> tx(mTxMutex);
  if (mPulseGen[kSeatMemory] != gen) {
    r.active = false;  // HONDA_SEAT_MEMORY wrote the signals since
    return;
  }
  if (r.sent < kSends) {
    sendMemoryFields(r.pos == 0 ? r.raw : 0, r.pos == 1 ? r.raw : 0);
    ++r.sent;
    scheduleKeyed(kMemoryStepKey, kStepMs, [this, gen] { seatMemoryStep(gen); });
    return;
  }
  sendMemoryFields(0, 0);
  r.active = false;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda

