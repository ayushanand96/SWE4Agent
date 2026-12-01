/*
 * HondaHvacPlatformLink.cpp — HondaHvacModule's VendorVehicleProperty-HVAC
 * rules (r4.07) over the HVAC platform, which decodes and encodes their
 * frames from signalconf_hvac_platform.xml.
 *
 *   - transmit: a VendorVehicleProperty-HVAC write the platform wires for
 *     transmit is sent through it, one frame after another 30 ms apart (the
 *     sheet's 25-75 ms); the ACCOM commands return to 0 after 300 ms unless
 *     another ACCOM write has been sent since
 *   - every other write keeps HondaModuleBase's plan (value tables, write
 *     shapes, pulses, request sequences) and is sent by signal id; the
 *     platform encodes each signal signalconf_hvac_platform.xml defines
 *   - areas: DR / AS values arrive on areas 1 / 4 and are swapped on a
 *     right-hand-drive car (INFO_DRIVER_SEAT). A value routed before the
 *     side was known, or for another side, is routed again: the frames
 *     carrying them are decoded in full on their next copy.
 *   - gates: a property is UNAVAILABLE while C_ACTIVE_AC / C_ACTIVE_HCS /
 *     C_ACTIVE_HSW or its *_AVAIL_INFO reads 0, published so from the first
 *     event; a command is refused then
 *   - interruption: a frame missing for its loss time sets its properties
 *     ERROR, and its next copy is decoded in full; a command whose gate a
 *     lost frame carries is refused, nothing sent
 *   - HONDA_HCS_STATE_NOTIMER from C_*HCS and C_*HCS_NOTIMER
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaHvacModule"

#include "HondaHvacModule.h"

#include <honda/oem/modules/HondaWriteSignals.h>

#include <algorithm>
#include <cstdio>
#include <vector>

#if defined(__ANDROID__)
#include <log/log.h>
#define HONDA_HVAC_ERROR(tag, msg) \
    ((void)__android_log_print(ANDROID_LOG_ERROR, (tag), "%s", (msg)))
#else
#define HONDA_HVAC_ERROR(tag, msg) ((void)std::fprintf(stderr, "E/%s: %s\n", (tag), (msg)))
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kLastInput = 0x2140B040;
constexpr int32_t kHcsLastInput = 0x2140B041;
constexpr int32_t kHswLastInput = 0x2140B042;
constexpr int32_t kRapidHot = 0x2120B044;
constexpr int32_t kRecommend = 0x2120B045;
constexpr int32_t kFrFanAuto = 0x2540B046;
constexpr int32_t kModeAuto = 0x2540B047;
constexpr int32_t kRecFrsAuto = 0x2540B048;
constexpr int32_t kHcsAuto = 0x2540B049;
constexpr int32_t kDrAsAc = 0x2541B04A;
constexpr int32_t kHcsCooperation = 0x2540B04B;
constexpr int32_t kActiveAc = 0x2140B04C;
constexpr int32_t kActiveHcs = 0x2140B04D;
constexpr int32_t kActiveHsw = 0x2140B04E;
constexpr int32_t kHcsFeature = 0x2141B04F;
constexpr int32_t kHswFeature = 0x2141B050;
constexpr int32_t kRapidCool = 0x2120B051;
constexpr int32_t kMaxCoolFeature = 0x2141B052;
constexpr int32_t kNoTimer = 0x2540B053;
constexpr int32_t kWithRr = 0x2141B057;
constexpr int32_t kAsiaMode = 0x2140B059;
constexpr int32_t kAsiaModeFeature = 0x2140B05A;

// Inputs signalconf_hvac_platform.xml delivers under ids no property has.
constexpr int32_t kInHcs = 0x2140F0A0;         // C_DRHCS (area 1) / C_ASHCS (area 4)
constexpr int32_t kInNoTimer = 0x2140F0A1;     // C_DRHCS_NOTIMER / C_ASHCS_NOTIMER
constexpr int32_t kInHcsAvail = 0x2140F0A2;    // C_HCS_AVAIL_INFO
constexpr int32_t kInRapidHotAvail = 0x2140F0A3;
constexpr int32_t kInRecommendAvail = 0x2140F0A4;
constexpr int32_t kInRapidCoolAvail = 0x2140F0A5;

constexpr int32_t kAreaLeft = 1;   // SEAT_ROW_1_LEFT
constexpr int32_t kAreaRight = 4;  // SEAT_ROW_1_RIGHT

// Between the frames of one write, within the sheet's 25-75 ms.
constexpr int32_t kFrameGapMs = 30;
// The ACCOM command fields return to 0 after one 300 ms window.
constexpr int32_t kCommandMs = 300;
// HONDA_HVAC_PERSONAL_ACSET_WITH_RR, 26M layout.
constexpr std::size_t kWithRrElements = 30U;
// NAVI_05F95055: the ACCOM command fields every ACCOM writer shares.
constexpr uint32_t kAccomFrame = 0x05F95055U;
// The frames carrying values swapDriverSide() routes.
constexpr uint32_t kDriverSideFrames[] = {0x0DF97B51U, 0x11F8B0A2U, 0x11F8B151U};

struct Gate {
  int32_t propId;
  int32_t gates[2];  // 0 = none
};
constexpr Gate kGates[] = {
    {kLastInput, {kActiveAc, 0}},
    {kHcsLastInput, {kActiveHcs, 0}},
    {kHswLastInput, {kActiveAc, kActiveHsw}},
    {kFrFanAuto, {kActiveAc, 0}},
    {kModeAuto, {kActiveAc, 0}},
    {kRecFrsAuto, {kActiveAc, 0}},
    {kHcsAuto, {kActiveHcs, 0}},
    {kDrAsAc, {kActiveAc, 0}},
    {kHcsCooperation, {kActiveAc, 0}},
    {kNoTimer, {kActiveHcs, kInHcsAvail}},
    {kRapidHot, {kActiveAc, kInRapidHotAvail}},
    {kRecommend, {kActiveAc, kInRecommendAvail}},
    {kRapidCool, {kActiveAc, kInRapidCoolAvail}},
};

const Gate *gateOf(int32_t propId) {
  for (const Gate &g : kGates) {
    if (g.propId == propId) {
      return &g;
    }
  }
  return nullptr;
}

bool isGateInput(int32_t propId) {
  for (const Gate &g : kGates) {
    if (g.gates[0] == propId || g.gates[1] == propId) {
      return true;
    }
  }
  return false;
}

bool isWrite(int32_t propId) {
  return propId == kRapidHot || propId == kRecommend || propId == kRapidCool ||
         propId == kWithRr;
}

bool isCommand(int32_t propId) {
  return propId == kRapidHot || propId == kRecommend || propId == kRapidCool;
}

std::vector<int32_t> areasOf(int32_t propId) {
  switch (propId) {
    case kFrFanAuto:
    case kRecFrsAuto:
      return {117};
    case kModeAuto:
      return {kAreaLeft, kAreaRight, 112};
    case kDrAsAc:
      return {49, 68};
    case kHcsAuto:
    case kHcsCooperation:
    case kNoTimer:
      return {kAreaLeft, kAreaRight};
    default:
      return {0};
  }
}

bool swapsWithDriver(int32_t propId) {
  return propId == kModeAuto || propId == kHcsAuto || propId == kHcsCooperation ||
         propId == kInHcs || propId == kInNoTimer;
}

struct Frame {
  uint32_t frameId;
  int32_t lossMs;  // HAPPI Common: 5 x cycle, at least 2000 ms
  int32_t props[8];
};
constexpr Frame kFrames[] = {
    {0x0DF97B51U, 2000,
     {kLastInput, kFrFanAuto, kModeAuto, kRecFrsAuto, kActiveAc, kAsiaMode,
      kAsiaModeFeature, 0}},
    {0x0DF98351U, 2000, {kModeAuto, 0, 0, 0, 0, 0, 0, 0}},
    {0x0DF99E51U, 2000, {kHswLastInput, kActiveHsw, kHswFeature, 0, 0, 0, 0, 0}},
    {0x11F8B0A2U, 5000,
     {kHcsLastInput, kHcsAuto, kActiveHcs, kHcsFeature, kNoTimer, kInHcsAvail, 0, 0}},
    {0x11F8B151U, 2000, {kHcsCooperation, 0, 0, 0, 0, 0, 0, 0}},
    {0x11F99D51U, 2000,
     {kMaxCoolFeature, kInRapidHotAvail, kInRecommendAvail, kInRapidCoolAvail, 0, 0, 0,
      0}},
};

const Frame *frameOf(uint32_t frameId) {
  for (const Frame &f : kFrames) {
    if (f.frameId == frameId) {
      return &f;
    }
  }
  return nullptr;
}

// The raw scalarOutbound() put in the member the property's type names.
bool wireRaw(const VehiclePropValue &value, int32_t *raw) {
  if (!value.value.int32Values.empty()) {
    *raw = value.value.int32Values[0];
  } else if (!value.value.byteValues.empty()) {
    *raw = value.value.byteValues[0];
  } else if (!value.value.int64Values.empty()) {
    *raw = static_cast<int32_t>(value.value.int64Values[0]);
  } else {
    return false;
  }
  return true;
}

int64_t frameTimerKey(uint32_t frameId) {
  return (int64_t{1} << 40) | static_cast<int64_t>(frameId);
}

int64_t txTimerKey(int32_t propId, std::size_t index) {
  return (int64_t{2} << 40) | (static_cast<int64_t>(index) << 32) |
         static_cast<uint32_t>(propId);
}

std::mutex gLinkMutex;
HondaHvacPlatformLink gLink;
// The module hvacFrameReceived() reaches; held across onFrame(), so the
// destructor waits for a frame in progress.
std::mutex gModuleMutex;
HondaHvacModule *gModule = nullptr;

HondaHvacPlatformLink currentLink() {
  std::lock_guard<std::mutex> lock(gLinkMutex);
  return gLink;
}

} // namespace

HondaHvacPlatformLink HondaHvacModule::hvacLink() { return currentLink(); }

void attachHvacPlatform(const HondaHvacPlatformLink &link) {
  std::lock_guard<std::mutex> lock(gLinkMutex);
  gLink = link;
}

void HondaHvacModule::linkCreated() {
  // Every (property, area) status exists before the RX and timer threads
  // run, so setStatus() only ever assigns.
  for (const Frame &f : kFrames) {
    for (int32_t propId : f.props) {
      if (binding(propId) == nullptr) {
        continue;
      }
      for (int32_t areaId : areasOf(propId)) {
        if (areaId != 0) {
          setStatus(propId, areaId, getStatus(propId, areaId));
        }
      }
    }
  }
  for (const Gate &g : kGates) {
    for (int32_t areaId : areasOf(g.propId)) {
      if (areaId != 0 && binding(g.propId) != nullptr) {
        setStatus(g.propId, areaId, getStatus(g.propId, areaId));
      }
    }
  }
  std::lock_guard<std::mutex> lock(gModuleMutex);
  gModule = this;
}

void HondaHvacModule::linkDestroyed() {
  {
    std::lock_guard<std::mutex> lock(gModuleMutex);
    if (gModule == this) {
      gModule = nullptr;
    }
  }
  // Waits for a running callback and drops the armed ones (frame loss, the
  // frames of a write, the ACCOM return to 0): none runs after this.
  mRequestTimer.reset();
  mRevertTimer.reset();
}

void hvacFrameReceived(uint32_t frameId) {
  std::lock_guard<std::mutex> lock(gModuleMutex);
  if (gModule != nullptr) {
    gModule->onFrame(frameId);
  }
}

void HondaHvacModule::onFrame(uint32_t frameId) {
  const Frame *f = frameOf(frameId);
  if (f == nullptr) {
    aospFrame(frameId);
    return;
  }
  int32_t side = 0;
  const int32_t now = steeringSide(&side) ? side : 0;
  uint32_t gen = 0U;
  bool reroute = false;
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    gen = ++mFrameGen[frameId];
    mLostFrames.erase(frameId);
    reroute = mRoutedSide >= 0 && now != 0 && now != mRoutedSide;
    if (reroute) {
      mRoutedSide = now;
    }
  }
  scheduleKeyed(frameTimerKey(frameId), f->lossMs,
                [this, frameId, gen] { frameLost(frameId, gen); });
  aospFrame(frameId);
  const HondaHvacPlatformLink link = currentLink();
  if (reroute && link.forgetFrame) {
    for (uint32_t frame : kDriverSideFrames) {
      link.forgetFrame(frame);
    }
  }
}

void HondaHvacModule::frameLost(uint32_t frameId, uint32_t gen) {
  const Frame *f = frameOf(frameId);
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    if (f == nullptr || mFrameGen[frameId] != gen) {
      return;  // GCOVR_EXCL_LINE: re-arming replaces the callback; this is one popped just before
    }
    for (int32_t propId : f->props) {
      mGateRaw.erase(propId);
    }
    mLostFrames.insert(frameId);
    if (frameId == 0x11F8B0A2U) {
      mHcsInputs.clear();
    }
  }
  char line[96];
  (void)std::snprintf(line, sizeof(line), "frame 0x%08X not received: communication interrupted",
                      static_cast<unsigned>(frameId));
  HONDA_HVAC_ERROR(logTag(), line);
  for (int32_t propId : f->props) {
    if (propId == 0 || binding(propId) == nullptr) {
      continue;
    }
    for (int32_t areaId : areasOf(propId)) {
      if (frameId == 0x0DF98351U && propId == kModeAuto && areaId != 112) {
        continue;  // the front areas come with CENTER_0DF97B51
      }
      if (frameId == 0x0DF97B51U && propId == kModeAuto && areaId == 112) {
        continue;
      }
      const HondaBinding &b = *binding(propId);
      publishWithStatus(b, areaId, PropStatus::ERROR_COMM,
                        b.onCommunicationError == ErrorAction::USE_INITIAL_VALUE);
      notifyPropertyError(propId, areaId, StatusCode::NOT_AVAILABLE);
    }
  }
  const HondaHvacPlatformLink link = currentLink();
  if (link.forgetFrame) {
    link.forgetFrame(frameId);
  }
}

void HondaHvacModule::publishWithStatus(const HondaBinding &b, int32_t areaId,
                                        PropStatus status, bool initial) {
  const int32_t propId = b.propId;
  bool received = false;
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    received = mReceived.count(statusKey(propId, areaId)) != 0U;
  }
  VehiclePropValue value{};
  value.prop = propId;
  value.areaId = areaId;
  if (initial || !received || !readStoredInt32(propId, areaId, &value.value.int32Values)) {
    applyInitialValue(b, value);
  }
  setStatus(propId, areaId, status);
  value.status = statusFor(status);
  (void)writeAndNotify(value);
}

bool HondaHvacModule::gateOpen(int32_t propId) const {
  const Gate *g = gateOf(propId);
  std::lock_guard<std::mutex> lock(mInputMutex);
  for (int i = 0; g != nullptr && i < 2; ++i) {
    const auto it = mGateRaw.find(g->gates[i]);
    if (g->gates[i] != 0 && it != mGateRaw.end() && it->second == 0) {
      return false;
    }
  }
  return true;
}

void HondaHvacModule::applyGate(int32_t propId) {
  if (isWrite(propId) || binding(propId) == nullptr) {
    return;  // a write is refused in checkWrite()
  }
  const bool open = gateOpen(propId);
  for (int32_t areaId : areasOf(propId)) {
    const int64_t key = statusKey(propId, areaId);
    bool received = false;
    bool wasGated = false;
    {
      std::lock_guard<std::mutex> lock(mInputMutex);
      received = mReceived.count(key) != 0U;
      wasGated = mGated.count(key) != 0U;
      if (open) {
        mGated.erase(key);
      } else {
        mGated.insert(key);
      }
    }
    if (!open) {
      if (getStatus(propId, areaId) == PropStatus::UNAVAILABLE) {
        continue;  // published UNAVAILABLE already (inboundStatus())
      }
      if (received) {
        publishWithStatus(*binding(propId), areaId, PropStatus::UNAVAILABLE, false);
      } else {
        setStatus(propId, areaId, PropStatus::UNAVAILABLE);
      }
    } else if (wasGated) {
      if (received) {
        publishWithStatus(*binding(propId), areaId, PropStatus::AVAILABLE, false);
      } else {
        setStatus(propId, areaId, PropStatus::NOT_INITIALIZED);
      }
    }
  }
}

void HondaHvacModule::swapDriverSide(VehiclePropValue *value) {
  if (!swapsWithDriver(value->prop)) {
    return;
  }
  int32_t side = 0;
  const bool known = steeringSide(&side);
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    mRoutedSide = known ? side : 0;
  }
  if (!known || side != 2) {
    return;
  }
  if (value->areaId == kAreaLeft) {
    value->areaId = kAreaRight;
  } else if (value->areaId == kAreaRight) {
    value->areaId = kAreaLeft;
  }
}

PropStatus HondaHvacModule::inboundStatus(const VehiclePropValue &value) const {
  return gateOf(value.prop) != nullptr && !isWrite(value.prop) && !gateOpen(value.prop)
             ? PropStatus::UNAVAILABLE
             : PropStatus::AVAILABLE;
}

bool HondaHvacModule::gateFrameLost(int32_t propId) const {
  const Gate *g = gateOf(propId);
  if (g == nullptr) {
    return false;
  }
  std::lock_guard<std::mutex> lock(mInputMutex);
  for (const Frame &f : kFrames) {
    if (mLostFrames.count(f.frameId) == 0U) {
      continue;
    }
    for (int32_t p : f.props) {
      if (p != 0 && (p == g->gates[0] || p == g->gates[1])) {
        return true;
      }
    }
  }
  return false;
}

bool HondaHvacModule::takeInput(const VehiclePropValue &value) {
  if (value.prop < kInHcs || value.prop > kInRapidCoolAvail) {
    return false;
  }
  const int32_t raw = value.value.int32Values.empty() ? -1 : value.value.int32Values[0];
  if (value.prop == kInHcs || value.prop == kInNoTimer) {
    std::pair<int32_t, int32_t> inputs;
    {
      std::lock_guard<std::mutex> lock(mInputMutex);
      auto it = mHcsInputs.emplace(value.areaId, std::make_pair(-1, -1)).first;
      (value.prop == kInHcs ? it->second.first : it->second.second) = raw;
      inputs = it->second;
    }
    publishNoTimer(value.areaId, inputs.first, inputs.second);
    return true;
  }
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    mGateRaw[value.prop] = raw;
  }
  for (const Gate &g : kGates) {
    if (g.gates[0] == value.prop || g.gates[1] == value.prop) {
      applyGate(g.propId);
    }
  }
  return true;
}

void HondaHvacModule::publishNoTimer(int32_t areaId, int32_t withTimer, int32_t noTimer) {
  // 4-7 (fan cooling) as received; 0-3 (heating) from the state without
  // timer, 0 High / 1 Medium / 2 Low / 3 OFF -> 1 / 2 / 3 / 0.
  int32_t state = -1;
  if (withTimer >= 4 && withTimer <= 7) {
    state = withTimer;
  } else if (withTimer >= 0 && withTimer <= 3 && noTimer >= 0 && noTimer <= 3) {
    state = (noTimer + 1) % 4;
  } else {
    return;  // not received yet, or out of range: the last value stands
  }
  VehiclePropValue value{};
  value.prop = kNoTimer;
  value.areaId = areaId;
  value.value.int32Values = {state};
  (void)handleInbound(value);
  afterInbound(value);
}

void HondaHvacModule::afterInbound(const VehiclePropValue &value) {
  {
    std::lock_guard<std::mutex> lock(mInputMutex);
    mReceived.insert(statusKey(value.prop, value.areaId));
    if (isGateInput(value.prop) && !value.value.int32Values.empty()) {
      mGateRaw[value.prop] = value.value.int32Values[0];
    }
  }
  if (isGateInput(value.prop)) {
    for (const Gate &g : kGates) {
      if (g.gates[0] == value.prop || g.gates[1] == value.prop) {
        applyGate(g.propId);
      }
    }
  }
  if (gateOf(value.prop) != nullptr) {
    applyGate(value.prop);
  }
}

StatusCode HondaHvacModule::checkWrite(const VehiclePropValue &value) const {
  if (!isWrite(value.prop)) {
    return StatusCode::OK;
  }
  // The sheets' communication error: DISCARD, nothing sent to the unit.
  if (!gateOpen(value.prop) || (isCommand(value.prop) && gateFrameLost(value.prop))) {
    return StatusCode::NOT_AVAILABLE;
  }
  // The sheets support TRUE only: OFF is not a request the unit takes.
  if (isCommand(value.prop) &&
      (value.value.int32Values.empty() || value.value.int32Values[0] == 0)) {
    return StatusCode::NOT_AVAILABLE;
  }
  if (value.prop == kWithRr && value.value.int32Values.size() != kWithRrElements) {
    return StatusCode::INVALID_ARG;
  }
  return StatusCode::OK;
}

StatusCode HondaHvacModule::sendValue(const HondaBinding &b, const VehiclePropValue &value) {
  const HondaHvacPlatformLink link = currentLink();
  const std::size_t frames = (isWrite(b.propId) && link.txFrames) ? link.txFrames(b.propId) : 0U;
  if (frames == 0U || !link.transmit) {
    return HondaModuleBase::sendValue(b, value);
  }
  logWrittenOutputs(b, value.areaId, value.value.int32Values);
  const StatusCode sent = link.transmit(value, false, 0U);
  if (sent != StatusCode::OK) {
    return sent;
  }
  // The link is looked up when each callback runs: a detached one sends
  // nothing.
  for (std::size_t i = 1U; i < frames; ++i) {
    scheduleKeyed(txTimerKey(b.propId, i), kFrameGapMs * static_cast<int32_t>(i), [value, i] {
      const HondaHvacPlatformLink later = currentLink();
      if (later.transmit) {
        (void)later.transmit(value, false, i);
      }
    });
  }
  if (isCommand(b.propId)) {
    const uint32_t gen = ++mAccomGen;
    scheduleKeyed(txTimerKey(b.propId, 0U), kCommandMs, [this, value, gen] {
      const HondaHvacPlatformLink later = currentLink();
      if (mAccomGen.load() == gen && later.transmit) {
        (void)later.transmit(value, true, 0U);
      }
    });
  }
  return writeAndNotify(value);
}

StatusCode HondaHvacModule::transmit(const VehiclePropValue &rawValue) {
  const HondaHvacPlatformLink link = currentLink();
  const uint32_t frame = link.frameOfSignal ? link.frameOfSignal(rawValue.prop) : 0U;
  int32_t raw = 0;
  if (frame == 0U || !link.transmitSignals || !wireRaw(rawValue, &raw)) {
    return HondaModuleBase::transmit(rawValue);
  }
  const StatusCode sent = link.transmitSignals(frame, {{rawValue.prop, raw}});
  if (sent != StatusCode::OK) {
    return sent;
  }
  return writeAndNotify(rawValue);
}

StatusCode HondaHvacModule::transmitMulti(const HondaWritePlan &plan) {
  const HondaHvacPlatformLink link = currentLink();
  if (!link.frameOfSignal || !link.transmitSignals) {
    return HondaModuleBase::transmitMulti(plan);
  }
  std::vector<std::pair<int32_t, int32_t>> fields;
  if (plan.clearFrame) {
    // The platform frame also carries signals of other writes, so the clear
    // zeroes the fields kHondaWriteSignals puts on it rather than the frame.
    for (std::size_t i = 0U; i < kHondaWriteSignalCount; ++i) {
      if (kHondaWriteSignals[i].frameId == plan.frameId) {
        fields.emplace_back(kHondaWriteSignals[i].signalId, 0);
      }
    }
  }
  for (const HondaWriteField &f : plan.fields) {
    fields.emplace_back(f.signalId, f.raw);
  }
  if (fields.empty()) {
    return StatusCode::OK;
  }
  if (link.frameOfSignal(fields.front().first) != static_cast<uint32_t>(plan.frameId)) {
    return HondaModuleBase::transmitMulti(plan);
  }
  if (static_cast<uint32_t>(plan.frameId) == kAccomFrame) {
    ++mAccomGen;  // a pending return to 0 would cut this write's window short
  }
  return link.transmitSignals(static_cast<uint32_t>(plan.frameId), fields);
}

} // namespace modules
} // namespace oem
} // namespace honda
