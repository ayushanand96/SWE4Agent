/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospBcmModule.cpp — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-BCM) r1.06 that 26M has:
 *
 *   HEADLIGHTS_STATE   CENTER_0D781140: CENTER_C_HLLORLY = 1 -> ON; else
 *                      CENTER_C_DRLKC = 1 or CENTER_C_EUDRL = 1 ->
 *                      DAYTIME_RUNNING; else OFF.
 *   FOG_LIGHTS_STATE   CENTER_0D781140: CENTER_C_FRFOGRLY 0 -> OFF, 1 -> ON.
 *   TURN_SIGNAL_STATE  CENTER_0D787040: CENTER_C_TURNR = 1 -> RIGHT,
 *                      CENTER_C_TURNL = 1 -> LEFT, both or neither -> NONE.
 *   IGNITION_STATE     CENTER_11F81040: CENTER_C_IG1_11F81018 /
 *                      CENTER_C_ACCESSORY 1/0 -> START, 1/1 -> ON,
 *                      0/1 -> ACC, 0/0 -> OFF, once both are received;
 *                      InitialValue ON. The sheet's ACC hard-wired line has
 *                      no 26M input; CENTER_C_ACCESSORY stands for it.
 *
 * The sheet's other properties (HAZARD_LIGHTS_STATE, the four *_SWITCH,
 * DOOR_POS) are not supported on 26M; none of them is registered here.
 *
 * Status, from the sheets' availability and communication-error rows:
 *   - frame not received yet (cold start, resume) -> UNAVAILABLE,
 *     InitialValue;
 *   - CENTER_0D781140 interrupted, 2000 ms        -> ERROR, last value
 *     (HEADLIGHTS_STATE says so; FOG_LIGHTS_STATE gives no status, so
 *     HAPPI Common CANMsgInterruptionDef's ERROR applies);
 *   - TURN_SIGNAL_STATE: UNAVAILABLE while IG1 is OFF or CENTER_0D787040
 *     is not being received, which the sheet states for this property in
 *     place of ERROR;
 *   - IGNITION_STATE: UNAVAILABLE while CENTER_11F81040 is not being
 *     received, the last value kept.
 *
 * The inputs are this module's own copies of the signals
 * (module_input_signals.csv, 0x2140F360..), so the modules decoding the
 * same fields for vendor properties are unaffected. Each is logged under
 * its 26M name when its value changes.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaAospBcmModule"

#include "HondaAospBcmModule.h"

#include <cstdio>
#include <memory>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

// AOSP VehicleProperty ids.
constexpr int32_t kHeadlights = 0x11400E00;  // HEADLIGHTS_STATE
constexpr int32_t kFogLights = 0x11400E02;   // FOG_LIGHTS_STATE
constexpr int32_t kTurnSignal = 0x11400408;  // TURN_SIGNAL_STATE
constexpr int32_t kIgnition = 0x11400409;    // IGNITION_STATE

// VehicleLightState / VehicleTurnSignal.
constexpr int32_t kLightOff = 0, kLightOn = 1, kDaytimeRunning = 2;
constexpr int32_t kTurnNone = 0, kTurnRight = 1, kTurnLeft = 2;
// VehicleIgnitionState.
constexpr int32_t kIgnOff = 2, kIgnAcc = 3, kIgnOn = 4, kIgnStart = 5;

constexpr int32_t kLossMs = 2000;  // HAPPI Common CANMsgInterruptionDef

// Input signal ids (configs/module_input_signals.csv).
enum : int32_t {
  kHlLo = 0x2140F360,
  kDrlKc,
  kEuDrl,
  kFrFog,
  kTurnL,
  kTurnR,
  kIg1,
  kAccessory,
  kInputEnd
};

struct Input {
  int32_t id;
  const char *name;
  int frame;
};

enum { fLamp, fTurn, fMicu };

constexpr Input kInputs[] = {
    {kHlLo, "CENTER_C_HLLORLY", fLamp},  {kDrlKc, "CENTER_C_DRLKC", fLamp},
    {kEuDrl, "CENTER_C_EUDRL", fLamp},   {kFrFog, "CENTER_C_FRFOGRLY", fLamp},
    {kTurnL, "CENTER_C_TURNL", fTurn},   {kTurnR, "CENTER_C_TURNR", fTurn},
    {kIg1, "CENTER_C_IG1_11F81018", fMicu}, {kAccessory, "CENTER_C_ACCESSORY", fMicu},
};
constexpr std::size_t kInputCount = sizeof(kInputs) / sizeof(kInputs[0]);
static_assert(kInputCount == kInputEnd - kHlLo, "one row per input id");

const Input *inputOf(int32_t id) {
  if (id < kHlLo || id >= kInputEnd) {
    return nullptr;
  }
  return &kInputs[id - kHlLo];
}

bool registers(int32_t propId) {
  return propId == kHeadlights || propId == kFogLights || propId == kTurnSignal ||
         propId == kIgnition;
}

ConfigDeclaration declare(int32_t prop, std::vector<int64_t> enums, int32_t initial) {
  ConfigDeclaration d{};
  d.config.prop = prop;
  d.config.access = VehiclePropertyAccess::READ;
  d.config.changeMode = VehiclePropertyChangeMode::ON_CHANGE;
  VehicleAreaConfig a{};
  a.areaId = 0;
  a.supportedEnumValues = std::move(enums);
  d.config.areaConfigs = {a};
  d.initialValue.int32Values = {initial};
  return d;
}  // GCOVR_EXCL_LINE: the vector's cleanup landing pad

}  // namespace

HondaAospBcmModule::HondaAospBcmModule(::honda::oem::VehiclePropertyStore *propStore,
                                       ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}

HondaAospBcmModule::~HondaAospBcmModule() {
  // The timers outlive this class's members; stop them first.
  mRequestTimer.reset();
}

bool HondaAospBcmModule::isManagedProperty(int32_t propId) {
  return registers(propId) || inputOf(propId) != nullptr;
}

void HondaAospBcmModule::onCreate() {
  std::vector<ConfigDeclaration> configs;
  configs.push_back(declare(kHeadlights, {kLightOff, kLightOn, kDaytimeRunning}, kLightOff));
  configs.push_back(declare(kFogLights, {kLightOff, kLightOn}, kLightOff));
  configs.push_back(declare(kTurnSignal, {kTurnNone, kTurnRight, kTurnLeft}, kTurnNone));
  configs.push_back(declare(kIgnition, {kIgnOff, kIgnAcc, kIgnOn, kIgnStart}, kIgnOn));
  initStaticConfig(configs.data(), configs.size());
  seedBindings(nullptr, 0U);

  std::lock_guard<std::recursive_mutex> lock(mMutex);
  evaluateAll();
}

// ---- inputs ----------------------------------------------------------------

int32_t HondaAospBcmModule::raw(int32_t signalId) const {
  const auto it = mRaw.find(signalId);
  return it == mRaw.end() ? 0 : it->second;
}

bool HondaAospBcmModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  const Input *in = inputOf(value.prop);
  if (in == nullptr || value.value.int32Values.empty()) {
    return false;
  }
  const Frame f = static_cast<Frame>(in->frame);
  uint32_t gen = 0U;
  {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    logRaw(in->name, value.value.int32Values[0]);
    mRaw[in->id] = value.value.int32Values[0];
    mFrame[f] = FrameState::RECEIVED;
    gen = ++mFrameGen[f];
    evaluateAll();
  }
  scheduleKeyed(static_cast<int64_t>(f), kLossMs, [this, f, gen] { frameLost(f, gen); });
  return true;
}

void HondaAospBcmModule::frameLost(Frame f, uint32_t gen) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (mFrameGen[f] != gen) {
    return;  // received, or forgotten, since it was armed
  }
  mFrame[f] = FrameState::LOST;
  evaluateAll();
}

void HondaAospBcmModule::forgetFrames(bool turnOnly) {
  for (int f = 0; f < kFrameCount; ++f) {
    if (turnOnly && f != kFrameTurn) {
      continue;
    }
    mFrame[f] = FrameState::NEVER;
    ++mFrameGen[f];  // a loss timer already armed is stale
    if (f == kFrameMicu) {
      mIgnition = kIgnOn;
    }
    for (const Input &in : kInputs) {
      if (in.frame == f) {
        mRaw.erase(in.id);  // InitialValue until the frame arrives again
      }
    }
  }
}

void HondaAospBcmModule::onIg1Changed(bool on) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (!on) {
    forgetFrames(true);
  }
  evaluateAll();
}

void HondaAospBcmModule::onPowerStateChanged(bool fullPower) {
  HondaModuleBase::onPowerStateChanged(fullPower);
  if (!fullPower) {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    forgetFrames(false);
    evaluateAll();
  }
}

// ---- requests --------------------------------------------------------------

VehiclePropValuePtr HondaAospBcmModule::get(const VehiclePropValue &request,
                                            StatusCode *outStatus) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  const auto it = mSlots.find(request.prop);
  if (it == mSlots.end() || request.areaId != 0) {
    if (outStatus) *outStatus = StatusCode::INVALID_ARG;
    return nullptr;
  }
  VehiclePropValue v{};
  v.prop = request.prop;
  v.value.int32Values = {it->second.value};
  v.status = statusFor(it->second.status);
  if (outStatus) *outStatus = StatusCode::OK;
  return getValuePool()->obtain(v);
}

StatusCode HondaAospBcmModule::set(const VehiclePropValue &value) {
  return registers(value.prop) ? StatusCode::ACCESS_DENIED : StatusCode::INVALID_ARG;
}

// ---- evaluation ------------------------------------------------------------

PropStatus HondaAospBcmModule::frameStatus(Frame f, bool ig1Gated) const {
  if (ig1Gated && ig1Off()) {
    return PropStatus::UNAVAILABLE;
  }
  switch (mFrame[f]) {
    case FrameState::NEVER:
      return PropStatus::UNAVAILABLE;
    case FrameState::LOST:
      return ig1Gated ? PropStatus::UNAVAILABLE : PropStatus::ERROR_COMM;
    case FrameState::RECEIVED:
      break;
  }
  return PropStatus::AVAILABLE;
}

void HondaAospBcmModule::evaluateAll() {
  const PropStatus lamp = frameStatus(kFrameLamp, false);
  int32_t head = kLightOff;
  if (raw(kHlLo) == 1) {
    head = kLightOn;
  } else if (raw(kDrlKc) == 1 || raw(kEuDrl) == 1) {
    head = kDaytimeRunning;
  }
  publish(kHeadlights, head, lamp);
  publish(kFogLights, raw(kFrFog) == 1 ? kLightOn : kLightOff, lamp);

  const bool left = raw(kTurnL) == 1;
  const bool right = raw(kTurnR) == 1;
  int32_t turn = kTurnNone;
  if (right && !left) {
    turn = kTurnRight;
  } else if (left && !right) {
    turn = kTurnLeft;
  }
  publish(kTurnSignal, turn, frameStatus(kFrameTurn, true));

  // Both signals held: the table; otherwise the value of the last time
  // they were (InitialValue ON when forgotten).
  const auto ig1 = mRaw.find(kIg1);
  const auto acc = mRaw.find(kAccessory);
  if (ig1 != mRaw.end() && acc != mRaw.end()) {
    if (ig1->second == 1) {
      mIgnition = acc->second == 1 ? kIgnOn : kIgnStart;
    } else {
      mIgnition = acc->second == 1 ? kIgnAcc : kIgnOff;
    }
  }
  publish(kIgnition, mIgnition,
          mFrame[kFrameMicu] == FrameState::RECEIVED ? PropStatus::AVAILABLE
                                                     : PropStatus::UNAVAILABLE);
}

void HondaAospBcmModule::publish(int32_t propId, int32_t value, PropStatus status) {
  Slot &slot = mSlots[propId];
  if (slot.shown && slot.status == status && slot.value == value) {
    return;
  }
  const bool wasAvailable = slot.shown && slot.status == PropStatus::AVAILABLE;
  slot.value = value;
  slot.status = status;
  slot.shown = true;
  VehiclePropValue v{};
  v.prop = propId;
  v.value.int32Values = {value};
  v.status = statusFor(status);
  (void)writeAndNotify(v);
  if (wasAvailable && status != PropStatus::AVAILABLE) {
    notifyPropertyError(propId, 0, StatusCode::NOT_AVAILABLE);
  }
}

void HondaAospBcmModule::logRaw(const char *name, int32_t value) {
  const auto it = mLogged.find(name);
  if (it != mLogged.end() && it->second == value) {
    return;
  }
  mLogged[name] = value;
  char line[64];
  (void)std::snprintf(line, sizeof(line), "%s = %d", name, value);
  emitSpecLog(line);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
