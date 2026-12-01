/*
 * HondaAdasAssistantModule.cpp — Vehicle_Property-ADAS_Assistant r1.00.
 *
 *   - HONDA_MVC_VIEW_SET TRUE sends NAVI_MVC_SW_STATUS 1 when MVC is not
 *     displayed (MVC_DISP_STATUS 0), and is refused otherwise; FALSE sends
 *     NAVI_MVC_DISP_CANCEL 1.
 *   - HONDA_MVC_VIEW_CHANGE_SET 1-4 (front, rear, side left, side right)
 *     sends NAVI_MVC_DISP_REQ with that value; 0 and anything else is
 *     refused.
 *   - each is one field of NAVI_0B45AA70 sent once, then sent back at 0 one
 *     cycle (40 ms) later; the frame's cycle, alive counter and checksum are
 *     not the module's.
 *   - status from MVC_0B45AA71: UNAVAILABLE until it is received, ERROR
 *     after 2000 ms without it; VIEW_CHANGE_SET also UNAVAILABLE while MVC
 *     is not displayed or view switching is disabled
 *     (MVC_DISP_CHANGE_VALID 0). A write is refused unless AVAILABLE.
 *   - one log row per signal, each when it changes.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaAdasAssistantModule"

#include "HondaAdasAssistantModule.h"
#include "DefaultConfigHondaAdasAssistant.h"

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kView = 0x2120F200;    // HONDA_MVC_VIEW_SET
constexpr int32_t kChange = 0x2140F201;  // HONDA_MVC_VIEW_CHANGE_SET

// Signal ids, module_input_signals.csv / module_output_signals.csv.
constexpr int32_t kDispStatusIn = 0x2140F202;  // MVC_DISP_STATUS
constexpr int32_t kChangeValidIn = 0x2140F203; // MVC_DISP_CHANGE_VALID
constexpr int32_t kSignalOf[] = {kDispStatusIn, kChangeValidIn, 0x2140F204, 0x2140F205,
                                 0x2140F206};
constexpr int32_t kFrame = 0x0B45AA70;  // NAVI_0B45AA70

constexpr int32_t kCycleMs = 40;
constexpr int32_t kLossMs = 2000;  // HAPPI Common: 5 cycles, at least 2000 ms

constexpr LogOutput kLogRows[] = {
    {"MVC_DISP_STATUS = %d", 0},      {"MVC_DISP_CHANGE_VALID = %d", 1},
    {"NAVI_MVC_SW_STATUS = %d", 2},   {"NAVI_MVC_DISP_CANCEL = %d", 3},
    {"NAVI_MVC_DISP_REQ = %d", 4},
};

const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = kView;
      b.name = "HONDA_MVC_VIEW_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.logOutputs = kLogRows;
      b.logOutputCount = sizeof(kLogRows) / sizeof(kLogRows[0]);
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = kChange;
      b.name = "HONDA_MVC_VIEW_CHANGE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      return b;
    }(),
};

}  // namespace

HondaAdasAssistantModule::HondaAdasAssistantModule(::honda::oem::VehiclePropertyStore *propStore,
                                                   ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}

HondaAdasAssistantModule::~HondaAdasAssistantModule() {
  // The timers outlive this class's members; cancel what is armed.
  for (int64_t key = 1; key < int64_t{2} + kRowCount; ++key) {
    scheduleKeyed(key, 0, {});
  }
}

bool HondaAdasAssistantModule::isManagedProperty(int32_t propId) {
  return propId == kView || propId == kChange || propId == kDispStatusIn ||
         propId == kChangeValidIn;
}

void HondaAdasAssistantModule::onCreate() {
  initStaticConfig(kHondaConfigAdasAssistant, kHondaConfigAdasAssistantCount);
  seedBindings(kBindings, sizeof(kBindings) / sizeof(kBindings[0]));
  publish();
}

VehiclePropValuePtr HondaAdasAssistantModule::get(const VehiclePropValue &request,
                                                  StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

PropStatus HondaAdasAssistantModule::viewStatus() const {
  if (!mReceived) return PropStatus::UNAVAILABLE;
  return mLost ? PropStatus::ERROR_COMM : PropStatus::AVAILABLE;
}

PropStatus HondaAdasAssistantModule::changeStatus() const {
  const PropStatus s = viewStatus();
  if (s != PropStatus::AVAILABLE) return s;
  const bool showing = mRows[kRowDispStatus] > 0;
  return showing && mRows[kRowChangeValid] == 1 ? PropStatus::AVAILABLE
                                                : PropStatus::UNAVAILABLE;
}

void HondaAdasAssistantModule::publish() {
  std::lock_guard<std::mutex> lock(mMutex);
  const int32_t props[2] = {kView, kChange};
  const PropStatus status[2] = {viewStatus(), changeStatus()};
  for (int i = 0; i < 2; ++i) {
    if (mShown[i] == static_cast<int>(status[i])) continue;
    mShown[i] = static_cast<int>(status[i]);
    setStatus(props[i], 0, status[i]);
    VehiclePropValue v{};
    v.prop = props[i];
    v.value.int32Values = {0};
    v.status = statusFor(status[i]);
    (void)writeAndNotify(v);
  }
}

bool HondaAdasAssistantModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  if (value.prop != kDispStatusIn && value.prop != kChangeValidIn) {
    return handleInbound(value);
  }
  uint32_t gen = 0U;
  {
    std::lock_guard<std::mutex> lock(mMutex);
    const Row row = value.prop == kDispStatusIn ? kRowDispStatus : kRowChangeValid;
    mRows[row] = value.value.int32Values.empty() ? -1 : value.value.int32Values[0];
    mReceived = true;
    mLost = false;
    gen = ++mLossGen;
    logSpecOutputs(kBindings[0], 0, std::vector<int32_t>(mRows, mRows + kRowCount), row);
  }
  scheduleKeyed(1, kLossMs, [this, gen] { lost(gen); });
  publish();
  return true;
}

void HondaAdasAssistantModule::lost(uint32_t gen) {
  {
    std::lock_guard<std::mutex> lock(mMutex);
    if (mLossGen != gen) {
      return;  // GCOVR_EXCL_LINE: received again as the timer fired
    }
    mLost = true;
  }
  publish();
}

StatusCode HondaAdasAssistantModule::set(const VehiclePropValue &value) {
  if (value.prop != kView && value.prop != kChange) {
    return handleSet(value);
  }
  if (value.value.int32Values.empty()) {
    return StatusCode::INVALID_ARG;
  }
  const int32_t want = value.value.int32Values[0];
  std::lock_guard<std::mutex> lock(mMutex);
  if (value.prop == kChange) {
    if (want < 1 || want > 4) {
      return StatusCode::INVALID_ARG;
    }
    if (changeStatus() != PropStatus::AVAILABLE) {
      return StatusCode::NOT_AVAILABLE;
    }
    return pulse(kRowReq, want);
  }
  if (viewStatus() != PropStatus::AVAILABLE) {
    return StatusCode::NOT_AVAILABLE;
  }
  if (want == 0) {
    return pulse(kRowCancel, 1);
  }
  // MVC on only from "not displayed"; otherwise unable to set.
  return mRows[kRowDispStatus] == 0 ? pulse(kRowSw, 1) : StatusCode::NOT_AVAILABLE;
}

StatusCode HondaAdasAssistantModule::pulse(Row row, int32_t raw) {
  HondaWritePlan plan;
  plan.frameId = kFrame;
  plan.fields = {{kSignalOf[row], raw}};
  const StatusCode sent = transmitMulti(plan);
  if (sent != StatusCode::OK) {
    return sent;
  }
  mRows[row] = raw;
  logSpecOutputs(kBindings[0], 0, std::vector<int32_t>(mRows, mRows + kRowCount), row);
  const uint32_t gen = ++mPulseGen[row];
  scheduleKeyed(int64_t{2} + row, kCycleMs, [this, row, gen] { endPulse(row, gen); });
  return StatusCode::OK;
}

void HondaAdasAssistantModule::endPulse(Row row, uint32_t gen) {
  std::lock_guard<std::mutex> lock(mMutex);
  if (mPulseGen[row] != gen) {
    return;  // GCOVR_EXCL_LINE: written again since; that write's end is armed
  }
  HondaWritePlan plan;
  plan.frameId = kFrame;
  plan.fields = {{kSignalOf[row], 0}};
  (void)transmitMulti(plan);
  mRows[row] = 0;
  logSpecOutputs(kBindings[0], 0, std::vector<int32_t>(mRows, mRows + kRowCount), row);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
