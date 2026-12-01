/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospMeterModule.cpp — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-METER) r2.08, as 26M has them.
 *
 * On 26M the Meter sends most of the values over CDC internal
 * communication; they arrive through receiveMeter() as the 23M raw signal.
 * Two come over CAN, as this module's own input signals
 * (module_input_signals.csv): MG_341.MG_ZAN_MID for FUEL_LEVEL_LOW on a
 * BEV, and CORE_11F85142.CORE_C_PBRAKE, the CAN copy of the Meter's
 * parking brake signal. The IG1 of those two is CENTER_C_IG1_11F81018,
 * also an input of this module.
 *
 * Each property's value and status are computed from the inputs held
 * whenever one changes, and published when either differs from what was
 * last published:
 *   - source not received yet -> UNAVAILABLE, InitialValue;
 *   - source interrupted      -> ERROR: 5 cycles of its 23M frame and at
 *                                least 2000 ms (HAPPI Common
 *                                CANMsgInterruptionDef); none for
 *                                TRICOM_PHEV and MET_TCU2, whose cycle the
 *                                sheet does not give;
 *   - IG1 OFF                 -> UNAVAILABLE, InitialValue, for
 *                                FUEL_LEVEL_LOW and PARKING_BRAKE_ON
 *                                only; after IG1 ON they stay so until
 *                                their source is received again;
 *   - otherwise the sheet's conversion and its invalid codes.
 * A change to ERROR also raises onPropertySetError. Leaving full power, or
 * a SysCmm reset, makes every source not received yet.
 *
 * Engine type (FCP_H_CAR_ENGTYPE_E): a BEV has no FUEL_LEVEL (AOSP),
 * takes FUEL_LEVEL_LOW from MG_ZAN_MID and RANGE_REMAINING from
 * MET_TCU2; a PHEV takes RANGE_REMAINING from TRICOM_PHEV; the rest from
 * TRICOM3. HEAD_UP_DISPLAY_ENABLED is not registered: the sheet names
 * neither its channel nor how a fitted HUD is detected.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaAospMeterModule"

#include "HondaAospMeterModule.h"

#include <cstdio>
#include <initializer_list>
#include <memory>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kOdometer = 0x11600204;      // PERF_ODOMETER
constexpr int32_t kFuelLevel = 0x11600307;     // FUEL_LEVEL
constexpr int32_t kFuelLow = 0x11200405;       // FUEL_LEVEL_LOW
constexpr int32_t kRange = 0x11600308;         // RANGE_REMAINING
constexpr int32_t kOutsideTemp = 0x11600703;   // ENV_OUTSIDE_TEMPERATURE
constexpr int32_t kParkingBrake = 0x11200402;  // PARKING_BRAKE_ON
constexpr int32_t kSpeedDisplay = 0x11600208;  // PERF_VEHICLE_SPEED_DISPLAY
constexpr int32_t kDistanceUnits = 0x11400600; // DISTANCE_DISPLAY_UNITS
constexpr int32_t kFuelUnits = 0x11400601;     // FUEL_VOLUME_DISPLAY_UNITS
constexpr int32_t kSpeedUnits = 0x11400605;    // VEHICLE_SPEED_DISPLAY_UNITS
constexpr int32_t kConsumption = 0x11200604;   // FUEL_CONSUMPTION_UNITS_DISTANCE_OVER_VOLUME

// Input signal ids (configs/module_input_signals.csv).
constexpr int32_t kMgZanMid = 0x2140F340;   // MG_341.MG_ZAN_MID
constexpr int32_t kCorePbrake = 0x2140F341; // CORE_11F85142.CORE_C_PBRAKE
constexpr int32_t kCenterIg1 = 0x2140F342;  // CENTER_11F81040.CENTER_C_IG1_11F81018

// VehicleUnit.
constexpr int32_t kKilometer = 0x23, kMile = 0x24, kLiter = 0x41, kUsGallon = 0x42;
constexpr int32_t kFahrenheit = 0x31, kMph = 0x90, kKph = 0x91;

constexpr int32_t kInvalidRangeFrom = 0x7FE;
constexpr int32_t kInvalidFuel = 0x3FF;
constexpr int32_t kMaxOutsideTempRaw = 0xAB;
constexpr float kMetersPerKm = 1000.0f;
constexpr float kMetersPerMile = 1610.0f;  // the sheet's 1 mile = 1610 m

// Loss time of each source, Source order; 0 = no interruption judgment.
constexpr int32_t kLossMs[] = {
    5000,    // ENGTEMP, 1000 ms
    25000,   // TRICOM6, 5000 ms
    150000,  // TRICOM3, 30000 ms
    0,       // TRICOM_PHEV, cycle not given
    0,       // MET_TCU2, cycle not given
    2000,    // AT, 300 ms
    2000,    // METER_309, 100 ms
    2500,    // ODO_TRIP, 500 ms
    2000,    // MG_341, 100 ms
    2000,    // CORE_11F85142, 300 ms
};

struct MeterInput {
  const char *name;
  int source;
};
// MeterSignal order.
constexpr MeterInput kMeterInputs[] = {
    {"C_ODO", 0},           {"C_FUEL_VOLUME", 1},       {"C_FUEL_MODE", 1},
    {"C_LOW_FUEL_WARN", 1}, {"C_TRICOM6_UNIT", 1},      {"C_TRICOM_RANGE", 2},
    {"C_TRICOM_RANGE_UNIT", 2}, {"C_TRICOM_OUTTEMP", 2}, {"C_TRICOM_OUTTEMP_UNIT", 2},
    {"C_RANGE_TOTAL", 3},   {"C_RANGE_TOTAL_UNIT", 3},  {"C_EVRANGE", 4},
    {"C_EVRANGE_UNIT", 4},  {"C_PBRAKE", 5},            {"METER_DISPLAY_SPEED", 6},
    {"METER_SPEED_UNIT", 6}, {"C_DISPLAY_UNIT", 7},
};
static_assert(sizeof(kMeterInputs) / sizeof(kMeterInputs[0]) ==
                  static_cast<std::size_t>(HondaAospMeterModule::MeterSignal::kCount),
              "one row per Meter signal");

bool sameValue(const RawPropValues &a, const RawPropValues &b) {
  return a.int32Values == b.int32Values && a.floatValues == b.floatValues;
}

RawPropValues floats(float v) {
  RawPropValues r{};
  r.floatValues = {v};
  return r;
}  // GCOVR_EXCL_LINE: the vector's cleanup landing pad

RawPropValues ints(int32_t v) {
  RawPropValues r{};
  r.int32Values = {v};
  return r;
}  // GCOVR_EXCL_LINE: the vector's cleanup landing pad

ConfigDeclaration declare(int32_t prop, VehiclePropertyChangeMode mode, const RawPropValues &init,
                          float minRate = 0.0f, float maxRate = 0.0f,
                          std::vector<int32_t> configArray = {}) {
  ConfigDeclaration d{};
  d.config.prop = prop;
  d.config.access = VehiclePropertyAccess::READ;
  d.config.changeMode = mode;
  d.config.minSampleRate = minRate;
  d.config.maxSampleRate = maxRate;
  d.config.configArray = std::move(configArray);
  d.initialValue = init;
  return d;
}  // GCOVR_EXCL_LINE: the vector's cleanup landing pad

}  // namespace

HondaAospMeterModule::HondaAospMeterModule(::honda::oem::VehiclePropertyStore *propStore,
                                           ::honda::oem::IVehicleHardware *vehicleHal,
                                           EngineType engine)
    : HondaModuleBase(propStore, vehicleHal), mEngine(engine) {}

HondaAospMeterModule::~HondaAospMeterModule() {
  // The timers outlive this class's members; stop them first.
  mRequestTimer.reset();
}

bool HondaAospMeterModule::registers(int32_t propId) const {
  switch (propId) {
    case kFuelLevel:
      return mEngine != EngineType::BEV;
    case kOdometer:
    case kFuelLow:
    case kRange:
    case kOutsideTemp:
    case kParkingBrake:
    case kSpeedDisplay:
    case kDistanceUnits:
    case kFuelUnits:
    case kSpeedUnits:
    case kConsumption:
      return true;
    default:
      return false;
  }
}

bool HondaAospMeterModule::isManagedProperty(int32_t propId) {
  return registers(propId) || propId == kCorePbrake || propId == kCenterIg1 ||
         (propId == kMgZanMid && mEngine == EngineType::BEV);
}

void HondaAospMeterModule::onCreate() {
  using M = VehiclePropertyChangeMode;
  const ConfigDeclaration all[] = {
      declare(kOdometer, M::CONTINUOUS, floats(0.0f), 1.0f, 10.0f),
      declare(kFuelLevel, M::CONTINUOUS, floats(15000.0f), 1.0f, 100.0f),
      declare(kFuelLow, M::ON_CHANGE, ints(0)),
      declare(kRange, M::CONTINUOUS, floats(100.0f), 0.015f, 0.03f),
      declare(kOutsideTemp, M::CONTINUOUS, floats(25.0f), 0.015f, 0.03f),
      declare(kParkingBrake, M::ON_CHANGE, ints(1)),
      declare(kSpeedDisplay, M::CONTINUOUS, floats(0.0f), 4.5f, 9.0f),
      declare(kDistanceUnits, M::ON_CHANGE, ints(kMile), 0.0f, 0.0f, {kKilometer, kMile}),
      declare(kFuelUnits, M::ON_CHANGE, ints(kUsGallon), 0.0f, 0.0f, {kLiter, kUsGallon}),
      declare(kSpeedUnits, M::ON_CHANGE, ints(kMph), 0.0f, 0.0f, {kMph, kKph}),
      declare(kConsumption, M::ON_CHANGE, ints(1)),
  };
  std::vector<ConfigDeclaration> configs;
  for (const ConfigDeclaration &d : all) {
    if (registers(d.config.prop)) {
      configs.push_back(d);
    }
  }
  initStaticConfig(configs.data(), configs.size());
  seedBindings(nullptr, 0U);

  std::lock_guard<std::recursive_mutex> lock(mMutex);
  for (const ConfigDeclaration &d : configs) {
    mSlots[d.config.prop].value = d.initialValue;
    mInitial[d.config.prop] = d.initialValue;
  }
  evaluate();
}

// ---- inputs ----------------------------------------------------------------

void HondaAospMeterModule::receiveMeter(MeterSignal signal, int32_t raw) {
  const int index = static_cast<int>(signal);
  if (index < 0 || index >= static_cast<int>(MeterSignal::kCount)) {
    return;
  }
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  logValue(kMeterInputs[index].name, raw);
  mMeter[index] = raw;
  received(static_cast<Source>(kMeterInputs[index].source));
}

bool HondaAospMeterModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  if (!isManagedProperty(value.prop) || registers(value.prop) ||
      value.value.int32Values.empty()) {
    return false;
  }
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  const int32_t raw = value.value.int32Values[0];
  if (value.prop == kCenterIg1) {
    logValue("CENTER_C_IG1_11F81018", raw);
    const bool wasOff = ig1IsOff();
    mCanIg1 = raw == 1 ? 1 : 0;
    if (wasOff != ig1IsOff()) {
      ig1Changed(!ig1IsOff());
    }
    return true;
  }
  mCan[value.prop] = raw;
  logValue(value.prop == kMgZanMid ? "MG_ZAN_MID" : "CORE_C_PBRAKE", raw);
  received(value.prop == kMgZanMid ? kCanMg341 : kCanCore11F85142);
  return true;
}

void HondaAospMeterModule::received(Source s) {
  mSource[s] = SourceState::RECEIVED;
  mSourceEpoch[s] = mIg1Epoch;
  const uint32_t gen = ++mSourceGen[s];
  if (kLossMs[s] > 0) {
    scheduleKeyed(static_cast<int64_t>(s), kLossMs[s], [this, s, gen] { sourceLost(s, gen); });
  }
  evaluate();
}

void HondaAospMeterModule::sourceLost(Source s, uint32_t gen) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (mSourceGen[s] != gen) {
    return;  // GCOVR_EXCL_LINE: received again as the timer fired
  }
  mSource[s] = SourceState::LOST;
  evaluate();
}

void HondaAospMeterModule::onIg1Changed(bool on) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (mCanIg1 < 0) {
    ig1Changed(on);
  }
}

bool HondaAospMeterModule::ig1IsOff() const {
  return mCanIg1 >= 0 ? mCanIg1 == 0 : ig1Off();
}

void HondaAospMeterModule::ig1Changed(bool on) {
  if (on) {
    ++mIg1Epoch;  // what was received before is not reflected
  }
  evaluate();
}

void HondaAospMeterModule::forgetSources() {
  for (int s = 0; s < kSourceCount; ++s) {
    mSource[s] = SourceState::NEVER;
    ++mSourceGen[s];  // a loss timer already armed is stale
  }
}

void HondaAospMeterModule::onPowerStateChanged(bool fullPower) {
  HondaModuleBase::onPowerStateChanged(fullPower);
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (!fullPower) {
    forgetSources();
    evaluate();
  }
}

void HondaAospMeterModule::resetAllProperties() {
  HondaModuleBase::resetAllProperties();
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  forgetSources();
  mMeter.clear();
  mCan.clear();
  mOdometerSeen = false;
  mOdometerReset = false;
  for (const auto &entry : mInitial) {
    mSlots[entry.first].value = entry.second;
  }
  evaluate();
}

bool HondaAospMeterModule::have(MeterSignal s) const {
  return mMeter.count(static_cast<int>(s)) != 0U;
}

int32_t HondaAospMeterModule::meter(MeterSignal s) const {
  const auto it = mMeter.find(static_cast<int>(s));
  return it == mMeter.end() ? 0 : it->second;
}

// ---- requests --------------------------------------------------------------

VehiclePropValuePtr HondaAospMeterModule::get(const VehiclePropValue &request,
                                              StatusCode *outStatus) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  const auto it = mSlots.find(request.prop);
  if (it == mSlots.end() || request.areaId != 0) {
    if (outStatus) *outStatus = StatusCode::INVALID_ARG;
    return nullptr;
  }
  VehiclePropValue v{};
  v.prop = request.prop;
  v.value = it->second.value;
  v.status = statusFor(it->second.status);
  if (outStatus) *outStatus = StatusCode::OK;
  return getValuePool()->obtain(v);
}

StatusCode HondaAospMeterModule::set(const VehiclePropValue &value) {
  // Every property here is READ: the units "have no Write function".
  return registers(value.prop) ? StatusCode::ACCESS_DENIED : StatusCode::INVALID_ARG;
}

// ---- evaluation ------------------------------------------------------------

PropStatus HondaAospMeterModule::sourceStatus(Source s, bool ig1Gated) const {
  if (ig1Gated && (ig1IsOff() || mSourceEpoch[s] != mIg1Epoch)) {
    return PropStatus::UNAVAILABLE;
  }
  switch (mSource[s]) {
    case SourceState::NEVER:
      return PropStatus::UNAVAILABLE;
    case SourceState::LOST:
      return PropStatus::ERROR_COMM;
    case SourceState::RECEIVED:
      break;
  }
  return PropStatus::AVAILABLE;
}

void HondaAospMeterModule::evaluate() {
  using S = MeterSignal;
  auto kept = [this](int32_t prop) { return mSlots[prop].value; };

  // PERF_ODOMETER: 1 km per count; 0 after a value of 1 or more is invalid.
  {
    PropStatus s = sourceStatus(kEngtemp, false);
    RawPropValues v = kept(kOdometer);
    if (s == PropStatus::AVAILABLE) {  // ENGTEMP carries C_ODO only
      const int32_t odo = meter(S::C_ODO);
      if (odo >= 1) {
        mOdometerSeen = true;
        mOdometerReset = false;
        v = floats(static_cast<float>(odo));
      } else if (mOdometerSeen) {
        mOdometerReset = true;
      } else {
        v = floats(0.0f);
      }
      if (mOdometerReset) {
        s = PropStatus::UNAVAILABLE;
      }
    }
    publish(kOdometer, v, s);
  }

  // FUEL_LEVEL: 100 ml per count; 0x3FF and C_FUEL_MODE 0 / 4 invalid.
  if (registers(kFuelLevel)) {
    PropStatus s = sourceStatus(kTricom6, false);
    RawPropValues v = kept(kFuelLevel);
    if (s == PropStatus::AVAILABLE) {
      const int32_t vol = meter(S::C_FUEL_VOLUME);
      const int32_t mode = meter(S::C_FUEL_MODE);
      if (!have(S::C_FUEL_VOLUME)) {
        s = PropStatus::UNAVAILABLE;
      } else if (vol >= kInvalidFuel) {
        v = floats(15000.0f);
        s = PropStatus::UNAVAILABLE;
      } else {
        v = floats(static_cast<float>(vol) * 100.0f);
        if (have(S::C_FUEL_MODE) && (mode == 0 || mode == 4)) {
          s = PropStatus::UNAVAILABLE;
        }
      }
    }
    publish(kFuelLevel, v, s);
  }

  // FUEL_LEVEL_LOW: MG_ZAN_MID on a BEV, C_LOW_FUEL_WARN otherwise.
  {
    const bool bev = mEngine == EngineType::BEV;
    const PropStatus s = sourceStatus(bev ? kCanMg341 : kTricom6, true);
    int32_t low = 0;
    if (s == PropStatus::AVAILABLE) {
      low = (bev ? mCan[kMgZanMid] : meter(S::C_LOW_FUEL_WARN)) == 1 ? 1 : 0;
    }
    publishInt(kFuelLow, low, s);
  }

  // RANGE_REMAINING by engine type. The unit flag reads 0 = km on TRICOM3
  // and 0 = mile on TRICOM_PHEV and MET_TCU2.
  {
    Source src = kTricom3;
    S value = S::C_TRICOM_RANGE;
    S unit = S::C_TRICOM_RANGE_UNIT;
    bool zeroIsMile = false;
    if (mEngine == EngineType::BEV) {
      src = kMetTcu2;
      value = S::C_EVRANGE;
      unit = S::C_EVRANGE_UNIT;
      zeroIsMile = true;
    } else if (mEngine == EngineType::PHEV) {
      src = kTricomPhev;
      value = S::C_RANGE_TOTAL;
      unit = S::C_RANGE_TOTAL_UNIT;
      zeroIsMile = true;
    }
    PropStatus s = sourceStatus(src, false);
    RawPropValues v = kept(kRange);
    if (s == PropStatus::AVAILABLE) {
      const int32_t raw = meter(value);
      if (!have(value) || !have(unit)) {
        s = PropStatus::UNAVAILABLE;
      } else if (raw >= kInvalidRangeFrom) {
        v = floats(100.0f);
        s = PropStatus::UNAVAILABLE;
      } else {
        const bool mile = (meter(unit) == 0) == zeroIsMile;
        v = floats(static_cast<float>(raw) * (mile ? kMetersPerMile : kMetersPerKm));
      }
    }
    publish(kRange, v, s);
  }

  // ENV_OUTSIDE_TEMPERATURE: raw - 40 in the Meter's unit, in Celsius.
  {
    PropStatus s = sourceStatus(kTricom3, false);
    RawPropValues v = kept(kOutsideTemp);
    if (s == PropStatus::AVAILABLE) {
      const int32_t raw = meter(S::C_TRICOM_OUTTEMP);
      if (!have(S::C_TRICOM_OUTTEMP)) {
        s = PropStatus::UNAVAILABLE;
      } else if (raw > kMaxOutsideTempRaw) {
        v = floats(25.0f);
        s = PropStatus::UNAVAILABLE;
      } else {
        float t = static_cast<float>(raw - 40);
        if (meter(S::C_TRICOM_OUTTEMP_UNIT) == kFahrenheit) {
          t = (t - 32.0f) * 5.0f / 9.0f;
        }
        v = floats(t);
      }
    }
    publish(kOutsideTemp, v, s);
  }

  // PARKING_BRAKE_ON: the Meter's C_PBRAKE or the CAN CORE_C_PBRAKE,
  // whichever is received.
  {
    const PropStatus meterLink = sourceStatus(kAt, true);
    const PropStatus can = sourceStatus(kCanCore11F85142, true);
    PropStatus s = PropStatus::UNAVAILABLE;
    int32_t on = mSlots[kParkingBrake].value.int32Values.empty()
                     ? 1
                     : mSlots[kParkingBrake].value.int32Values[0];
    if (can == PropStatus::AVAILABLE) {
      s = can;
      on = mCan[kCorePbrake] == 1 ? 1 : 0;
    } else if (meterLink == PropStatus::AVAILABLE && have(S::C_PBRAKE)) {
      s = meterLink;
      on = meter(S::C_PBRAKE) == 1 ? 1 : 0;
    } else if (can == PropStatus::ERROR_COMM || meterLink == PropStatus::ERROR_COMM) {
      s = PropStatus::ERROR_COMM;
    } else {
      on = 1;  // InitialValue
    }
    publishInt(kParkingBrake, on, s);
  }

  // PERF_VEHICLE_SPEED_DISPLAY: 0.01 km/h per count, in m/s.
  {
    PropStatus s = sourceStatus(kMeter309, false);
    RawPropValues v = kept(kSpeedDisplay);
    if (s == PropStatus::AVAILABLE && have(S::METER_DISPLAY_SPEED)) {
      v = floats(static_cast<float>(meter(S::METER_DISPLAY_SPEED)) * 0.01f / 3.6f);
    } else if (s == PropStatus::AVAILABLE) {
      s = PropStatus::UNAVAILABLE;
    }
    publish(kSpeedDisplay, v, s);
  }

  // The display units; a code the table does not list keeps the last unit.
  auto unitOf = [&](int32_t prop, Source src, S sig, std::initializer_list<int32_t> table) {
    PropStatus s = sourceStatus(src, false);
    RawPropValues v = kept(prop);
    if (s == PropStatus::AVAILABLE && have(sig)) {
      const int32_t raw = meter(sig);
      if (raw >= 0 && static_cast<std::size_t>(raw) < table.size()) {
        v = ints(*(table.begin() + raw));
      }
    } else if (s == PropStatus::AVAILABLE) {
      s = PropStatus::UNAVAILABLE;
    }
    publish(prop, v, s);
  };
  unitOf(kDistanceUnits, kOdoTrip, S::C_DISPLAY_UNIT, {kKilometer, kMile});
  unitOf(kFuelUnits, kTricom6, S::C_TRICOM6_UNIT, {kLiter, kUsGallon, kUsGallon, kLiter});
  unitOf(kSpeedUnits, kMeter309, S::METER_SPEED_UNIT, {kKph, kMph});
  unitOf(kConsumption, kTricom6, S::C_TRICOM6_UNIT, {1, 1, 1, 0});
}

void HondaAospMeterModule::publish(int32_t propId, const RawPropValues &value, PropStatus status) {
  if (!registers(propId)) {
    return;
  }
  Slot &slot = mSlots[propId];
  if (slot.shown && slot.status == status && sameValue(slot.value, value)) {
    return;
  }
  const bool wasError = slot.shown && slot.status == PropStatus::ERROR_COMM;
  slot.value = value;
  slot.status = status;
  slot.shown = true;
  VehiclePropValue v{};
  v.prop = propId;
  v.value = value;
  v.status = statusFor(status);
  (void)writeAndNotify(v);
  if (status == PropStatus::ERROR_COMM && !wasError) {
    notifyPropertyError(propId, 0, StatusCode::NOT_AVAILABLE);
  }
}

void HondaAospMeterModule::publishInt(int32_t propId, int32_t value, PropStatus status) {
  publish(propId, ints(value), status);
}

void HondaAospMeterModule::logValue(const std::string &name, int32_t value) {
  // Each input is logged when its value changes.
  const auto it = mLogged.find(name);
  if (it != mLogged.end() && it->second == value) {
    return;
  }
  mLogged[name] = value;
  char line[96];
  (void)std::snprintf(line, sizeof(line), "%s = %d", name.c_str(), value);
  emitSpecLog(line);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
