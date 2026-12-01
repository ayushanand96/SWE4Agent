/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospOtherEcuModule.cpp — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-OthereECU) r2.26, as 26M has
 * them. PERF_REAR_STEERING_ANGLE, CURRENT_GEAR and HIGH_BEAM_LIGHTS_STATE
 * are not registered on 26M and are not here.
 *
 * Each property's value and status are computed from the inputs held
 * (the last raw of every signal, the state of every frame, IG1) whenever
 * one of them changes, and published when either differs from what was
 * last published:
 *   - IG1 OFF (the sheets' [IG1-RULE]) -> UNAVAILABLE, value kept;
 *   - frame not received yet           -> UNAVAILABLE, InitialValue;
 *   - frame interrupted, 2000 ms       -> ERROR (HAPPI Common
 *                                         CANMsgInterruptionDef);
 *   - otherwise the sheet's value table and its out-of-range rule.
 * A change to UNAVAILABLE or ERROR also raises onPropertySetError.
 *
 * The signals are this module's own copies (module_input_signals.csv,
 * 0x2140F300..), so another module decoding the same field is unaffected.
 *
 * Inputs the sheet names but does not define for 26M come in through
 * receiveSpeedPulses(), receiveTpmsUnit() and receiveRegenMeter(); the
 * properties they feed stay UNAVAILABLE until they are called.
 * EV_CHARGE_CURRENT_DRAW_LIMIT is not registered: its configArray[0], the
 * maximum current, has no source (audit Q7).
 *
 * Which EV properties exist depends on the engine type (FCP_H_CAR_ENGTYPE_E):
 *   BEV only            EV_BATTERY_INSTANTANEOUS_CHARGE_RATE, EV_BATTERY_LEVEL,
 *                       EV_BATTERY_DISPLAY_UNITS
 *   BEV, PHEV           EV_CHARGE_PORT_CONNECTED, EV_CHARGE_STATE, EV_CHARGE_SWITCH,
 *                       EV_CHARGE_TIME_REMAINING, EV_CHARGE_PERCENT_LIMIT
 *   BEV, PHEV, FHEV     EV_REGENERATIVE_BRAKING_STATE
 * The areas SEAT_BELT_BUCKLED and SEAT_OCCUPANCY register are fixed at
 * start; a seat the SRS reports as not equipped is UNAVAILABLE.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaAospOtherEcuModule"

#include "HondaAospOtherEcuModule.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>

#if defined(__ANDROID__)
#include <log/log.h>
#define HONDA_SPEC_LOG(tag, msg) \
  ((void)__android_log_print(ANDROID_LOG_INFO, (tag), "%s", (msg)))
#define HONDA_ERROR_LOG(tag, msg) \
  ((void)__android_log_print(ANDROID_LOG_ERROR, (tag), "%s", (msg)))
#else
#define HONDA_SPEC_LOG(tag, msg) ((void)std::fprintf(stderr, "I/%s: %s\n", (tag), (msg)))
#define HONDA_ERROR_LOG(tag, msg) ((void)std::fprintf(stderr, "E/%s: %s\n", (tag), (msg)))
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {

// AOSP VehicleProperty ids.
constexpr int32_t kChargeRate = 0x1160030C;   // EV_BATTERY_INSTANTANEOUS_CHARGE_RATE
constexpr int32_t kBatteryLevel = 0x11600309; // EV_BATTERY_LEVEL
constexpr int32_t kSteering = 0x11600209;     // PERF_STEERING_ANGLE
constexpr int32_t kGear = 0x11400400;         // GEAR_SELECTION
constexpr int32_t kBelt = 0x15200B82;         // SEAT_BELT_BUCKLED
constexpr int32_t kOccupancy = 0x15400BB0;    // SEAT_OCCUPANCY
constexpr int32_t kWheelTick = 0x11510306;    // WHEEL_TICK
constexpr int32_t kSpeed = 0x11600207;        // PERF_VEHICLE_SPEED
constexpr int32_t kPortConnected = 0x1120030B;// EV_CHARGE_PORT_CONNECTED
constexpr int32_t kPortOpen = 0x1120030A;     // EV_CHARGE_PORT_OPEN
constexpr int32_t kBatteryUnits = 0x11400603; // EV_BATTERY_DISPLAY_UNITS
constexpr int32_t kChargeState = 0x11400F41;  // EV_CHARGE_STATE
constexpr int32_t kChargeSwitch = 0x11200F42; // EV_CHARGE_SWITCH
constexpr int32_t kChargeTime = 0x11400F43;   // EV_CHARGE_TIME_REMAINING
constexpr int32_t kRegen = 0x11400F44;        // EV_REGENERATIVE_BRAKING_STATE
constexpr int32_t kPercentLimit = 0x11600F40; // EV_CHARGE_PERCENT_LIMIT
constexpr int32_t kTire = 0x17600309;         // TIRE_PRESSURE
constexpr int32_t kTireUnits = 0x11400602;    // TIRE_PRESSURE_DISPLAY_UNITS
constexpr int32_t kInfoCapacity = 0x11600106; // INFO_EV_BATTERY_CAPACITY

// The vendor pair EV_CHARGE_PERCENT_LIMIT is relayed through (VehicleCore,
// SOME/IP): RES carries {limit, communication status}, REQ the written limit.
constexpr int32_t kLimitReq = 0x21605211;  // HONDA_CHG_CHARGE_LIMIT_AOSP_REQ
constexpr int32_t kLimitRes = 0x21615212;  // HONDA_CHG_CHARGE_LIMIT_AOSP_RES

// AOSP enumerants.
constexpr int32_t kGearNeutral = 0x1, kGearReverse = 0x2, kGearPark = 0x4, kGearDrive = 0x8;
constexpr int32_t kUnitKwh = 0x65, kUnitKpa = 0x70, kUnitPsi = 0x71, kUnitBar = 0x72;
constexpr int32_t kVacant = 1, kOccupied = 2;  // VehicleSeatOccupancyState
constexpr int32_t kRow1Left = 0x1, kRow1Right = 0x4;
constexpr int32_t kRow2Left = 0x10, kRow2Center = 0x20, kRow2Right = 0x40;
constexpr int32_t kRow3Left = 0x100, kRow3Center = 0x200, kRow3Right = 0x400;
constexpr int32_t kWheelLf = 0x1, kWheelRf = 0x2, kWheelLr = 0x4, kWheelRr = 0x8;
constexpr int32_t kChargeUnknown = 0, kCharging = 1, kFullyCharged = 2, kNotCharging = 3;
constexpr int32_t kRegenUnknown = 0, kRegenDisabled = 1, kRegenPartial = 2, kRegenFull = 3;

constexpr int32_t kLossMs = 2000;          // HAPPI Common CANMsgInterruptionDef
constexpr int32_t kGearHoldMs = 1000;      // GEAR_SELECTION rules 7-11
constexpr int32_t kSpeedTickMs = 100;      // PERF_VEHICLE_SPEED / WHEEL_TICK refresh
constexpr int32_t kVspCheckMs = 500;       // VSP abnormality judgment cycle
constexpr int32_t kPulseWindowMs = 2000;   // speed from the pulses of the last 2 s
constexpr float kMetersPerPulse = 0.392f;  // WHEEL_TICK configArray: 392000 um per tick
constexpr float kZeroBelowKmh = 1.0f;      // 0 to 1 km/h is reported as 0
constexpr float kMaxSteeringDeg = 756.0f;
constexpr int32_t kTpmsMaxValid = 0xC8;    // 0x00..0xC8 valid, 2 kPa per LSB
constexpr float kKpaPerLsb = 2.0f;

// Timer keys: one per frame for its interruption, then the module's own.
constexpr int64_t kKeyGearHold = 100;
constexpr int64_t kKeySpeedTick = 101;
constexpr int64_t kKeyVspCheck = 102;

// Input signal ids (configs/module_input_signals.csv).
enum : int32_t {
  kEpsAngle = 0x2140F300, kEpsCal,
  kSrsDrBelt, kSrsPsBelt, kSrs2LBelt, kSrs2CBelt, kSrs2RBelt, kSrs3LBelt, kSrs3CBelt, kSrs3RBelt,
  kSrsPsBeltEq, kSrs2LBeltEq, kSrs2CBeltEq, kSrs2RBeltEq, kSrs3LBeltEq, kSrs3CBeltEq,
  kSrs3RBeltEq, kSrsFrBeltMon, kSrsRrBeltMon,
  kSrsPsSit, kSrs2LSit, kSrs2CSit, kSrs2RSit, kSrs3LSit, kSrs3CSit, kSrs3RSit,
  kSrsPsPssEq, kSrs2LPssEq, kSrs2CPssEq, kSrs2RPssEq, kSrs3LPssEq, kSrs3CPssEq, kSrs3RPssEq,
  kSrsFrSitMon, kSrsRrSitMon,
  kTpmsFl, kTpmsFr, kTpmsRl, kTpmsRr, kWarnFl, kWarnFr, kWarnRl, kWarnRr,
  kPlugStatus, kPortAc, kPortDc, kPortCmb, kChgProgress, kChgTime, kSocSeg, kBattPower,
  kVsp, kAtP, kAtR, kAtN, kAtD, kAt3, kAt2, kAt1, kTransmission,
  kInputEnd
};

struct Input {
  int32_t id;
  const char *name;
  int frame;
};

// Frame indices as HondaAospOtherEcuModule::Frame numbers them.
enum { fEps, fSrs, fTpms, fTpmsWarn, fPlug, fPort, fIcm468, fEng388, fBatt215, fVsp, fAt };

constexpr Input kInputs[] = {
    {kEpsAngle, "EPS_STR_ANGLE", fEps},
    {kEpsCal, "EPS_STR_CAL", fEps},
    {kSrsDrBelt, "SRS_DR_BELT_STATUS_FD", fSrs},
    {kSrsPsBelt, "SRS_PS_BELT_STATUS_FD", fSrs},
    {kSrs2LBelt, "SRS_2ND_ROW_L_BELT_STATUS_FD", fSrs},
    {kSrs2CBelt, "SRS_2ND_ROW_C_BELT_STATUS_FD", fSrs},
    {kSrs2RBelt, "SRS_2ND_ROW_R_BELT_STATUS_FD", fSrs},
    {kSrs3LBelt, "SRS_3RD_ROW_L_BELT_STATUS_FD", fSrs},
    {kSrs3CBelt, "SRS_3RD_ROW_C_BELT_STATUS_FD", fSrs},
    {kSrs3RBelt, "SRS_3RD_ROW_R_BELT_STATUS_FD", fSrs},
    {kSrsPsBeltEq, "SRS_PS_BELT_EQUIPMENT_FD", fSrs},
    {kSrs2LBeltEq, "SRS_2ND_ROW_L_BELT_EQUIPMENT_FD", fSrs},
    {kSrs2CBeltEq, "SRS_2ND_ROW_C_BELT_EQUIPMENT_FD", fSrs},
    {kSrs2RBeltEq, "SRS_2ND_ROW_R_BELT_EQUIPMENT_FD", fSrs},
    {kSrs3LBeltEq, "SRS_3RD_ROW_L_BELT_EQUIPMENT_FD", fSrs},
    {kSrs3CBeltEq, "SRS_3RD_ROW_C_BELT_EQUIPMENT_FD", fSrs},
    {kSrs3RBeltEq, "SRS_3RD_ROW_R_BELT_EQUIPMENT_FD", fSrs},
    {kSrsFrBeltMon, "SRS_FR_BELT_MONITOR_STATUS_FD", fSrs},
    {kSrsRrBeltMon, "SRS_RR_BELT_MONITOR_STATUS_FD", fSrs},
    {kSrsPsSit, "SRS_PS_SITTING_FD", fSrs},
    {kSrs2LSit, "SRS_2ND_ROW_L_SITTING_FD", fSrs},
    {kSrs2CSit, "SRS_2ND_ROW_C_SITTING_FD", fSrs},
    {kSrs2RSit, "SRS_2ND_ROW_R_SITTING_FD", fSrs},
    {kSrs3LSit, "SRS_3RD_ROW_L_SITTING_FD", fSrs},
    {kSrs3CSit, "SRS_3RD_ROW_C_SITTING_FD", fSrs},
    {kSrs3RSit, "SRS_3RD_ROW_R_SITTING_FD", fSrs},
    {kSrsPsPssEq, "SRS_PS_PSS_EQUIPMENT_FD", fSrs},
    {kSrs2LPssEq, "SRS_2ND_ROW_L_PSS_EQUIPMENT_FD", fSrs},
    {kSrs2CPssEq, "SRS_2ND_ROW_C_PSS_EQUIPMENT_FD", fSrs},
    {kSrs2RPssEq, "SRS_2ND_ROW_R_PSS_EQUIPMENT_FD", fSrs},
    {kSrs3LPssEq, "SRS_3RD_ROW_L_PSS_EQUIPMENT_FD", fSrs},
    {kSrs3CPssEq, "SRS_3RD_ROW_C_PSS_EQUIPMENT_FD", fSrs},
    {kSrs3RPssEq, "SRS_3RD_ROW_R_PSS_EQUIPMENT_FD", fSrs},
    {kSrsFrSitMon, "SRS_FR_SITTING_MONITOR_STATUS_FD", fSrs},
    {kSrsRrSitMon, "SRS_RR_SITTING_MONITOR_STATUS_FD", fSrs},
    {kTpmsFl, "TPMS_FL_TIRE_PRESSURE", fTpms},
    {kTpmsFr, "TPMS_FR_TIRE_PRESSURE", fTpms},
    {kTpmsRl, "TPMS_RL_TIRE_PRESSURE", fTpms},
    {kTpmsRr, "TPMS_RR_TIRE_PRESSURE", fTpms},
    {kWarnFl, "TPMS_WARN_STATUS_FL", fTpmsWarn},
    {kWarnFr, "TPMS_WARN_STATUS_FR", fTpmsWarn},
    {kWarnRl, "TPMS_WARN_STATUS_RL", fTpmsWarn},
    {kWarnRr, "TPMS_WARN_STATUS_RR", fTpmsWarn},
    {kPlugStatus, "ICM_PLUG_STATUS", fPlug},
    {kPortAc, "CORE_AC_ECLID_OPCL_SW_MODE", fPort},
    {kPortDc, "CORE_DC_ECLID_OPCL_SW_MODE", fPort},
    {kPortCmb, "CORE_CMB_ECLID_OPCL_SW_MODE", fPort},
    {kChgProgress, "CHG_CHRG_PROGRESS", fIcm468},
    {kChgTime, "ICM_CHRG_TIME", fIcm468},
    {kSocSeg, "ENG_DISP_SOC_SEG", fEng388},
    {kBattPower, "BATT_BAT_POWER_RE", fBatt215},
    {kVsp, "CORE_C_VSP", fVsp},
    {kAtP, "C_ATP", fAt},
    {kAtR, "C_ATR", fAt},
    {kAtN, "C_ATN", fAt},
    {kAtD, "C_ATD", fAt},
    {kAt3, "C_AT3", fAt},
    {kAt2, "C_AT2", fAt},
    {kAt1, "C_AT1", fAt},
    {kTransmission, "C_TRANSMISSION", fAt},
};
constexpr std::size_t kInputCount = sizeof(kInputs) / sizeof(kInputs[0]);
static_assert(kInputCount == kInputEnd - kEpsAngle, "one row per input id");

const Input *inputOf(int32_t id) {
  if (id < kEpsAngle || id >= kInputEnd) {
    return nullptr;
  }
  return &kInputs[id - kEpsAngle];
}

// The seat areas both seat properties register; ROW_1_CENTER never is.
constexpr int32_t kSeatAreas[] = {kRow1Left,   kRow1Right,  kRow2Left,  kRow2Center,
                                  kRow2Right,  kRow3Left,   kRow3Center, kRow3Right};
constexpr int32_t kWheels[] = {kWheelLf, kWheelRf, kWheelLr, kWheelRr};

int32_t signExtend(int32_t raw, int bits) {
  const uint32_t sign = 1U << (bits - 1);
  const uint32_t mask = (bits >= 32) ? 0xFFFFFFFFU : ((1U << bits) - 1U);
  const uint32_t v = static_cast<uint32_t>(raw) & mask;
  return static_cast<int32_t>((v ^ sign) - sign);
}

bool sameValue(const RawPropValues &a, const RawPropValues &b) {
  return a.int32Values == b.int32Values && a.floatValues == b.floatValues &&
         a.int64Values == b.int64Values;
}

VehiclePropConfig makeConfig(int32_t prop, VehiclePropertyAccess access,
                             VehiclePropertyChangeMode mode) {
  VehiclePropConfig c{};
  c.prop = prop;
  c.access = access;
  c.changeMode = mode;
  return c;
}

VehicleAreaConfig area(int32_t id) {
  VehicleAreaConfig a{};
  a.areaId = id;
  return a;
}

ConfigDeclaration declare(const VehiclePropConfig &config, const RawPropValues &initial) {
  ConfigDeclaration d{};
  d.config = config;
  d.initialValue = initial;
  return d;
}  // GCOVR_EXCL_LINE: the vector's cleanup landing pad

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

int32_t beltInitial(int32_t areaId) {
  return (areaId == kRow1Left || areaId == kRow1Right) ? 1 : 0;
}

int32_t occupancyInitial(int32_t areaId) {
  return (areaId == kRow1Left || areaId == kRow1Right) ? kOccupied : kVacant;
}

}  // namespace

HondaAospOtherEcuModule::HondaAospOtherEcuModule(::honda::oem::VehiclePropertyStore *propStore,
                                                 ::honda::oem::IVehicleHardware *vehicleHal,
                                                 EngineType engine)
    : HondaModuleBase(propStore, vehicleHal), mEngine(engine) {}

HondaAospOtherEcuModule::~HondaAospOtherEcuModule() {
  // The timers outlive this class's members; stop them first.
  mRequestTimer.reset();
}

bool HondaAospOtherEcuModule::registers(int32_t propId) const {
  const bool bev = mEngine == EngineType::BEV;
  const bool plugIn = bev || mEngine == EngineType::PHEV;
  switch (propId) {
    case kChargeRate:
    case kBatteryLevel:
    case kBatteryUnits:
      return bev;
    case kPortConnected:
    case kChargeState:
    case kChargeSwitch:
    case kChargeTime:
    case kPercentLimit:
      return plugIn;
    case kRegen:
      return plugIn || mEngine == EngineType::FHEV;
    case kSteering:
    case kGear:
    case kBelt:
    case kOccupancy:
    case kWheelTick:
    case kSpeed:
    case kPortOpen:
    case kTire:
    case kTireUnits:
      return true;
    default:
      return false;
  }
}

bool HondaAospOtherEcuModule::isInput(int32_t propId) const {
  return inputOf(propId) != nullptr;
}

bool HondaAospOtherEcuModule::isManagedProperty(int32_t propId) {
  if (propId == kLimitRes) {
    return registers(kPercentLimit);
  }
  return registers(propId) || isInput(propId);
}

void HondaAospOtherEcuModule::onCreate() {
  using A = VehiclePropertyAccess;
  using M = VehiclePropertyChangeMode;
  std::vector<ConfigDeclaration> configs;
  auto add = [&](ConfigDeclaration d) {
    if (registers(d.config.prop)) {
      configs.push_back(std::move(d));
    }
  };
  auto continuous = [](VehiclePropConfig c, float minRate, float maxRate) {
    c.minSampleRate = minRate;
    c.maxSampleRate = maxRate;
    return c;
  };

  add(declare(continuous(makeConfig(kChargeRate, A::READ, M::CONTINUOUS), 1.0f, 10.0f),
              floats(0.0f)));
  add(declare(continuous(makeConfig(kBatteryLevel, A::READ, M::CONTINUOUS), 1.0f, 100.0f),
              floats(0.0f)));
  {
    VehiclePropConfig c = continuous(makeConfig(kSteering, A::READ, M::CONTINUOUS), 1.0f, 10.0f);
    VehicleAreaConfig a = area(0);
    a.minFloatValue = -kMaxSteeringDeg;
    a.maxFloatValue = kMaxSteeringDeg;
    c.areaConfigs = {a};
    add(declare(c, floats(0.0f)));
  }
  {
    VehiclePropConfig c = makeConfig(kGear, A::READ, M::ON_CHANGE);
    c.configArray = {kGearPark, kGearNeutral, kGearReverse, kGearDrive};
    add(declare(c, ints(kGearPark)));
  }
  for (int32_t prop : {kBelt, kOccupancy}) {
    VehiclePropConfig c = makeConfig(prop, A::READ, M::ON_CHANGE);
    ConfigDeclaration d{};
    for (int32_t a : kSeatAreas) {
      c.areaConfigs.push_back(area(a));
      d.initialAreaValues[a] = ints(prop == kBelt ? beltInitial(a) : occupancyInitial(a));
    }
    d.config = c;
    add(std::move(d));
  }
  {
    VehiclePropConfig c = continuous(makeConfig(kWheelTick, A::READ, M::CONTINUOUS), 4.5f, 9.0f);
    const int32_t um = static_cast<int32_t>(kMetersPerPulse * 1000000.0f + 0.5f);
    c.configArray = {kWheelLf | kWheelRf | kWheelLr | kWheelRr, um, um, um, um};
    RawPropValues init{};
    init.int64Values = {0, 0, 0, 0, 0};
    add(declare(c, init));
  }
  add(declare(continuous(makeConfig(kSpeed, A::READ, M::CONTINUOUS), 1.0f, 10.0f),
              floats(0.0f)));
  add(declare(makeConfig(kPortConnected, A::READ, M::ON_CHANGE), ints(0)));
  add(declare(makeConfig(kPortOpen, A::READ, M::ON_CHANGE), ints(0)));
  {
    VehiclePropConfig c = makeConfig(kBatteryUnits, A::READ, M::ON_CHANGE);
    c.configArray = {kUnitKwh};
    add(declare(c, ints(kUnitKwh)));
  }
  add(declare(makeConfig(kChargeState, A::READ, M::ON_CHANGE), ints(kChargeUnknown)));
  add(declare(makeConfig(kChargeSwitch, A::READ, M::ON_CHANGE), ints(0)));
  {
    VehiclePropConfig c = continuous(makeConfig(kChargeTime, A::READ, M::CONTINUOUS), 1.0f, 10.0f);
    VehicleAreaConfig a = area(0);
    a.minInt32Value = 0;
    a.maxInt32Value = 2047 * 60;
    c.areaConfigs = {a};
    add(declare(c, ints(0)));
  }
  add(declare(makeConfig(kRegen, A::READ, M::ON_CHANGE), ints(kRegenUnknown)));
  {
    VehiclePropConfig c = makeConfig(kPercentLimit, A::READ_WRITE, M::ON_CHANGE);
    c.configArray = {60, 65, 70, 75, 80, 85, 90, 95, 100};
    VehicleAreaConfig a = area(0);
    a.minFloatValue = 0.0f;
    a.maxFloatValue = 100.0f;
    c.areaConfigs = {a};
    add(declare(c, floats(100.0f)));
  }
  {
    VehiclePropConfig c = continuous(makeConfig(kTire, A::READ, M::CONTINUOUS), 1.0f, 2.0f);
    ConfigDeclaration d{};
    for (int32_t w : kWheels) {
      VehicleAreaConfig a = area(w);
      a.minFloatValue = 0.0f;
      a.maxFloatValue = 400.0f;
      c.areaConfigs.push_back(a);
      d.initialAreaValues[w] = floats(0.0f);
    }
    d.config = c;
    add(std::move(d));
  }
  {
    VehiclePropConfig c = makeConfig(kTireUnits, A::READ, M::ON_CHANGE);
    c.configArray = {kUnitKpa, kUnitPsi, kUnitBar};
    add(declare(c, ints(kUnitKpa)));
  }

  initStaticConfig(configs.data(), configs.size());
  seedBindings(nullptr, 0U);

  std::lock_guard<std::recursive_mutex> lock(mMutex);
  for (const ConfigDeclaration &d : configs) {
    if (d.initialAreaValues.empty()) {
      Slot &s = mSlots[{d.config.prop, 0}];
      s.value = d.initialValue;
    } else {
      for (const auto &entry : d.initialAreaValues) {
        mSlots[{d.config.prop, entry.first}].value = entry.second;
      }
    }
  }
  char line[64];
  (void)std::snprintf(line, sizeof(line), "FCP_H_CAR_ENGTYPE_E = %d", static_cast<int>(mEngine));
  emitSpecLog(line);
  evaluateAll();
}

// ---- inputs ----------------------------------------------------------------

int32_t HondaAospOtherEcuModule::raw(int32_t signalId) const {
  const auto it = mRaw.find(signalId);
  return it == mRaw.end() ? 0 : it->second;
}

bool HondaAospOtherEcuModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  const Input *in = inputOf(value.prop);
  if (in == nullptr || value.value.int32Values.empty()) {
    return false;
  }
  const Frame f = static_cast<Frame>(in->frame);
  uint32_t gen = 0U;
  {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    logRaw(in->id, in->name, value.value.int32Values[0]);
    mRaw[in->id] = value.value.int32Values[0];
    mFrame[f] = FrameState::RECEIVED;
    gen = ++mFrameGen[f];
    evaluateAll();
  }
  scheduleKeyed(static_cast<int64_t>(f), kLossMs, [this, f, gen] { frameLost(f, gen); });
  return true;
}

void HondaAospOtherEcuModule::frameLost(Frame f, uint32_t gen) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (mFrameGen[f] != gen) {
    return;  // received, or forgotten, since it was armed
  }
  mFrame[f] = FrameState::LOST;
  evaluateAll();
}

void HondaAospOtherEcuModule::forgetFrames(bool ig1GatedOnly) {
  for (int f = 0; f < kFrameCount; ++f) {
    if (!ig1GatedOnly || (f != kFrameTpms && f != kFrameTpmsWarn && f != kFrameVsp)) {
      mFrame[f] = FrameState::NEVER;
      ++mFrameGen[f];  // a loss timer already armed is stale
    }
  }
}

void HondaAospOtherEcuModule::onIg1Changed(bool on) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (!on) {
    forgetFrames(true);
  }
  evaluateAll();
}

void HondaAospOtherEcuModule::onPowerStateChanged(bool fullPower) {
  HondaModuleBase::onPowerStateChanged(fullPower);
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (!fullPower) {
    forgetFrames(false);
    evaluateAll();
  }
  if (fullPower && mLowPower) {
    // Resume: elements [1]..[4] start again from 0 and [0] counts the reset.
    mTicks = 0;
    ++mTickResets;
    evaluateSpeed();
  }
  mLowPower = !fullPower;
}

void HondaAospOtherEcuModule::receiveSpeedPulses(uint32_t pulses) {
  bool first = false;
  {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    first = !mPulseInput;
    mPulseInput = true;
    mPulses.emplace_back(nowMs(), pulses);
    mTicks += reversing() ? -static_cast<int64_t>(pulses) : static_cast<int64_t>(pulses);
  }
  if (first) {
    speedTick();
    vspCheck();
  }
}

bool HondaAospOtherEcuModule::receiveTpmsUnit(int32_t vehicleUnit) {
  if (vehicleUnit != kUnitKpa && vehicleUnit != kUnitPsi && vehicleUnit != kUnitBar) {
    char line[64];
    (void)std::snprintf(line, sizeof(line), "TPMS display unit %d refused", vehicleUnit);
    HONDA_ERROR_LOG(logTag(), line);
    return false;
  }
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  mHaveTpmsUnit = true;
  mTpmsUnit = vehicleUnit;
  evaluateAll();
  return true;
}

void HondaAospOtherEcuModule::receiveRegenMeter(float value) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  char line[64];
  (void)std::snprintf(line, sizeof(line), "ICM_POWER_METER_CHARGE=%.2f", value);
  logLine("ICM_POWER_METER_CHARGE", line);
  mHaveRegen = true;
  mRegen = value;
  evaluateAll();
}

bool HondaAospOtherEcuModule::readCapacityWh(float *out) const {
  VehiclePropValue request{};
  request.prop = kInfoCapacity;
  auto result = mPropStore->readValue(request);
  if (!result.ok() || result.value() == nullptr ||
      result.value()->value.floatValues.empty()) {
    return false;
  }
  *out = result.value()->value.floatValues[0];
  return true;
}

// ---- requests --------------------------------------------------------------

VehiclePropValuePtr HondaAospOtherEcuModule::get(const VehiclePropValue &request,
                                                 StatusCode *outStatus) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (request.prop == kChargeSwitch && registers(kChargeSwitch)) {
    // NOT_AVAILABLE while no connector is plugged in (Google issue 304336998).
    const auto port = mSlots.find({kPortConnected, 0});
    if (port == mSlots.end() || port->second.value.int32Values.empty() ||
        port->second.value.int32Values[0] == 0) {
      if (outStatus) *outStatus = StatusCode::NOT_AVAILABLE;
      return nullptr;
    }
  }
  const auto it = mSlots.find({request.prop, request.areaId});
  if (it == mSlots.end()) {
    if (request.prop == kLimitRes) {
      auto result = mPropStore->readValue(request);
      if (result.ok() && result.value() != nullptr) {
        if (outStatus) *outStatus = StatusCode::OK;
        return std::move(result.value());
      }
      if (outStatus) *outStatus = StatusCode::NOT_AVAILABLE;
      return nullptr;
    }
    if (outStatus) *outStatus = StatusCode::INVALID_ARG;
    return nullptr;
  }
  VehiclePropValue v{};
  v.prop = request.prop;
  v.areaId = request.areaId;
  v.value = it->second.value;
  v.status = statusFor(it->second.status);
  if (outStatus) *outStatus = StatusCode::OK;
  return getValuePool()->obtain(v);
}

StatusCode HondaAospOtherEcuModule::set(const VehiclePropValue &value) {
  if (value.prop == kLimitRes && registers(kPercentLimit)) {
    // VehicleCore reports the limit the ECU holds: {limit, 0 normal / 1 abnormal}.
    if (value.value.floatValues.empty()) {
      return StatusCode::INVALID_ARG;
    }
    const StatusCode stored = writeAndNotify(value);
    if (stored != StatusCode::OK) {
      return stored;
    }
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    mHaveLimit = true;
    mLimit = value.value.floatValues[0];
    mLimitError = value.value.floatValues.size() > 1U && value.value.floatValues[1] == 1.0f;
    evaluateAll();
    return StatusCode::OK;
  }
  if (value.prop == kPercentLimit && registers(kPercentLimit)) {
    if (value.value.floatValues.empty()) {
      return StatusCode::INVALID_ARG;
    }
    float limit = value.value.floatValues[0];
    if (!(limit >= 0.0f && limit <= 100.0f)) {
      limit = 100.0f;  // out of range: the default value is assumed
    }
    // Every write goes to VehicleCore as the request, changed or not.
    VehiclePropValue req{};
    req.prop = kLimitReq;
    req.value.floatValues = {limit};
    const StatusCode sent = writeAndNotify(req);
    if (sent != StatusCode::OK) {
      return sent;
    }
    // The value shown changes only when HONDA_CHG_CHARGE_LIMIT_AOSP_RES
    // reports what the ECU holds.
    return StatusCode::OK;
  }
  if (registers(value.prop)) {
    return StatusCode::ACCESS_DENIED;
  }
  return StatusCode::INVALID_ARG;
}

// ---- evaluation ------------------------------------------------------------

PropStatus HondaAospOtherEcuModule::frameStatus(Frame f, bool ig1Gated) const {
  if (ig1Gated && ig1Off()) {
    return PropStatus::UNAVAILABLE;
  }
  switch (mFrame[f]) {
    case FrameState::NEVER:
      return PropStatus::UNAVAILABLE;
    case FrameState::LOST:
      return PropStatus::ERROR_COMM;
    case FrameState::RECEIVED:
      break;
  }
  return PropStatus::AVAILABLE;
}

int32_t HondaAospOtherEcuModule::driverArea() const {
  // FCP_H_CAR_HANDLE_E through INFO_DRIVER_SEAT; the right side when unknown.
  int32_t side = 0;
  return steeringSide(&side) && side == 1 ? kRow1Left : kRow1Right;
}

void HondaAospOtherEcuModule::evaluateAll() {
  evaluateEv();
  evaluateSteering();
  evaluateGear();
  evaluateSeats();
  evaluatePortOpen();
  evaluateTires();
  evaluateSpeed();
}

void HondaAospOtherEcuModule::evaluateEv() {
  if (registers(kChargeRate)) {
    // Signed 17 bits of 10 W, positive = charge; AOSP has mW with
    // discharge positive.
    const PropStatus s = frameStatus(kFrameBatt215, true);
    const float mw = static_cast<float>(signExtend(raw(kBattPower), 17)) * -10000.0f;
    publishFloat(kChargeRate, 0, s == PropStatus::AVAILABLE ? mw : 0.0f, s);
  }
  if (registers(kBatteryLevel)) {
    PropStatus s = frameStatus(kFrameEng388, true);
    float capacity = 0.0f;
    float level = 0.0f;
    if (s == PropStatus::AVAILABLE) {
      if (readCapacityWh(&capacity)) {
        const int32_t percent = std::min(raw(kSocSeg), 100);
        level = capacity * static_cast<float>(percent) / 100.0f;
      } else {
        s = PropStatus::UNAVAILABLE;
      }
    }
    publishFloat(kBatteryLevel, 0, level, s);
  }
  if (registers(kBatteryUnits)) {
    publishInt(kBatteryUnits, 0, kUnitKwh, PropStatus::AVAILABLE);
  }
  if (registers(kPortConnected)) {
    PropStatus s = frameStatus(kFramePlug, true);
    int32_t connected = 0;
    if (s == PropStatus::AVAILABLE) {
      const int32_t plug = raw(kPlugStatus);
      if (plug == 1 || plug == 2) {
        connected = 1;
      } else if (plug != 0) {
        s = PropStatus::UNAVAILABLE;
      }
    }
    publishInt(kPortConnected, 0, connected, s);
  }
  if (registers(kChargeState)) {
    // CHG_CHRG_PROGRESS 0..6.
    static constexpr int32_t kState[] = {kChargeUnknown, kCharging,     kChargeUnknown, kCharging,
                                         kCharging,      kFullyCharged, kNotCharging};
    static constexpr int32_t kSwitch[] = {0, 1, 0, 1, 1, 0, 0};
    const PropStatus frame = frameStatus(kFrameIcm468, true);
    const int32_t progress = raw(kChgProgress);
    const bool known = progress >= 0 && progress <= 6;
    PropStatus s = frame;
    int32_t state = kChargeUnknown;
    int32_t sw = 0;
    if (frame == PropStatus::AVAILABLE) {
      if (known) {
        state = kState[progress];
        sw = kSwitch[progress];
      } else {
        s = PropStatus::UNAVAILABLE;
      }
    }
    publishInt(kChargeState, 0, state, s);
    publishInt(kChargeSwitch, 0, sw, s);
    const int32_t seconds = (frame == PropStatus::AVAILABLE && sw == 1) ? raw(kChgTime) * 60 : 0;
    publishInt(kChargeTime, 0, seconds, frame);
  }
  if (registers(kRegen)) {
    PropStatus s = (ig1Off() || !mHaveRegen) ? PropStatus::UNAVAILABLE : PropStatus::AVAILABLE;
    int32_t state = kRegenUnknown;
    if (s == PropStatus::AVAILABLE) {
      const long v = std::lround(mRegen);
      if (v == -100) {
        state = kRegenFull;
      } else if (v >= -99 && v <= -1) {
        state = kRegenPartial;
      } else if (v >= 0 && v <= 100) {
        state = kRegenDisabled;
      } else {
        s = PropStatus::UNAVAILABLE;
      }
    }
    publishInt(kRegen, 0, state, s);
  }
  if (registers(kPercentLimit)) {
    PropStatus s = PropStatus::UNAVAILABLE;
    if (mHaveLimit) {
      s = mLimitError ? PropStatus::ERROR_COMM : PropStatus::AVAILABLE;
    }
    publishFloat(kPercentLimit, 0, mLimit, s);
  }
}

void HondaAospOtherEcuModule::evaluateSteering() {
  PropStatus s = frameStatus(kFrameEps, true);
  const auto slot = mSlots.find({kSteering, 0});
  float angle = slot->second.value.floatValues.empty() ? 0.0f
                                                       : slot->second.value.floatValues[0];
  if (s == PropStatus::AVAILABLE) {
    const float deg = static_cast<float>(signExtend(raw(kEpsAngle), 16)) / 10.0f;
    if (raw(kEpsCal) == 0) {
      s = PropStatus::UNAVAILABLE;  // midpoint not calibrated
    } else if (deg < -kMaxSteeringDeg || deg > kMaxSteeringDeg) {
      s = PropStatus::ERROR_DEVICE;
    } else {
      angle = deg;
    }
  }
  publishFloat(kSteering, 0, angle, s);
}

void HondaAospOtherEcuModule::evaluateGear() {
  const PropStatus frame = frameStatus(kFrameAt, true);
  const auto &shown = mSlots[{kGear, 0}];
  if (frame != PropStatus::AVAILABLE) {
    mGearAnomaly = GearAnomaly::NONE;
    publish(kGear, 0, shown.value, frame);
    return;
  }
  // C_TRANSMISSION 0 MT, 1 AMT: the AT configArray does not apply.
  if (mRaw.count(kTransmission) != 0U && raw(kTransmission) <= 1) {
    mGearAnomaly = GearAnomaly::NONE;
    publish(kGear, 0, shown.value, PropStatus::UNAVAILABLE);
    return;
  }
  static constexpr int32_t kSignals[] = {kAtP, kAtR, kAtN, kAtD, kAt3, kAt2, kAt1};
  static constexpr int32_t kMeaning[] = {kGearPark,  kGearReverse, kGearNeutral, kGearDrive,
                                         kGearDrive, kGearDrive,   kGearDrive};
  int on = 0;
  bool failure = false;
  int32_t gear = 0;
  for (std::size_t i = 0; i < sizeof(kSignals) / sizeof(kSignals[0]); ++i) {
    const int32_t v = raw(kSignals[i]);  // 2 (reserved) counts as 0
    if (v == 3) {
      failure = true;
    } else if (v == 1) {
      ++on;
      gear = kMeaning[i];
    }
  }
  GearAnomaly anomaly = GearAnomaly::NONE;
  if (failure) {
    anomaly = GearAnomaly::FAILURE;
  } else if (on == 0) {
    anomaly = GearAnomaly::NO_POSITION;
  } else if (on > 1) {
    anomaly = GearAnomaly::SEVERAL;
  }
  if (anomaly == GearAnomaly::NONE) {
    mGearAnomaly = GearAnomaly::NONE;
    publishInt(kGear, 0, gear, PropStatus::AVAILABLE);
    return;
  }
  if (anomaly != mGearAnomaly) {
    // The previous value and status hold for 1 s.
    mGearAnomaly = anomaly;
    mGearHoldExpired = false;
    const uint32_t gen = ++mGearGen;
    scheduleKeyed(kKeyGearHold, kGearHoldMs, [this, gen] { gearHoldExpired(gen); });
    if (!shown.shown || shown.status != PropStatus::AVAILABLE) {
      // Nothing valid to hold: the status the anomaly leads to stands now.
      // GEAR_SELECTION is UNAVAILABLE from cold start until a position is
      // received.
      publish(kGear, 0, shown.value, PropStatus::UNAVAILABLE);
    }
    return;
  }
  if (mGearHoldExpired) {
    publish(kGear, 0, shown.value,
            anomaly == GearAnomaly::FAILURE ? PropStatus::ERROR_DEVICE : PropStatus::UNAVAILABLE);
  }
}

void HondaAospOtherEcuModule::gearHoldExpired(uint32_t gen) {
  std::lock_guard<std::recursive_mutex> lock(mMutex);
  if (gen != mGearGen || mGearAnomaly == GearAnomaly::NONE) {
    return;
  }
  mGearHoldExpired = true;
  evaluateGear();
}

void HondaAospOtherEcuModule::evaluateSeats() {
  struct SeatRow {
    int32_t area;          // as fitted for a right-hand-drive car
    int32_t belt, beltEq, beltMon;
    int32_t sit, sitEq, sitMon;
  };
  // 0 for "no signal": the driver's belt has no equipment signal and the
  // driver's seat has no sensor.
  static constexpr SeatRow kRows[] = {
      {kRow1Right, kSrsDrBelt, 0, kSrsFrBeltMon, 0, 0, 0},
      {kRow1Left, kSrsPsBelt, kSrsPsBeltEq, kSrsFrBeltMon, kSrsPsSit, kSrsPsPssEq, kSrsFrSitMon},
      {kRow2Left, kSrs2LBelt, kSrs2LBeltEq, kSrsRrBeltMon, kSrs2LSit, kSrs2LPssEq, kSrsRrSitMon},
      {kRow2Center, kSrs2CBelt, kSrs2CBeltEq, kSrsRrBeltMon, kSrs2CSit, kSrs2CPssEq, kSrsRrSitMon},
      {kRow2Right, kSrs2RBelt, kSrs2RBeltEq, kSrsRrBeltMon, kSrs2RSit, kSrs2RPssEq, kSrsRrSitMon},
      {kRow3Left, kSrs3LBelt, kSrs3LBeltEq, kSrsRrBeltMon, kSrs3LSit, kSrs3LPssEq, kSrsRrSitMon},
      {kRow3Center, kSrs3CBelt, kSrs3CBeltEq, kSrsRrBeltMon, kSrs3CSit, kSrs3CPssEq, kSrsRrSitMon},
      {kRow3Right, kSrs3RBelt, kSrs3RBeltEq, kSrsRrBeltMon, kSrs3RSit, kSrs3RPssEq, kSrsRrSitMon},
  };
  const PropStatus frame = frameStatus(kFrameSrs, true);
  const int32_t driver = driverArea();
  for (const SeatRow &row : kRows) {
    int32_t a = row.area;
    if (a == kRow1Right || a == kRow1Left) {
      // Driver and passenger change sides with the steering position.
      const bool isDriverRow = row.belt == kSrsDrBelt;
      a = isDriverRow ? driver : (driver == kRow1Right ? kRow1Left : kRow1Right);
    }
    // SEAT_BELT_BUCKLED: TRUE only for 2 (wearing).
    PropStatus s = frame;
    int32_t belt = beltInitial(a);
    if (s == PropStatus::AVAILABLE) {
      if (row.beltEq != 0 && raw(row.beltEq) == 0) {
        s = PropStatus::UNAVAILABLE;  // seat belt not equipped
      } else if (raw(row.beltMon) != 0) {
        belt = raw(row.belt) == 2 ? 1 : 0;
      }
    }
    publishInt(kBelt, a, belt, s);
    // SEAT_OCCUPANCY: 1 seated, 0 not; the driver's seat stays OCCUPIED.
    s = frame;
    int32_t occupied = occupancyInitial(a);
    if (s == PropStatus::AVAILABLE && row.sit != 0) {
      if (raw(row.sitEq) == 0) {
        s = PropStatus::UNAVAILABLE;  // no seating sensor
      } else if (raw(row.sitMon) != 0) {
        occupied = raw(row.sit) == 1 ? kOccupied : kVacant;
      }
    }
    publishInt(kOccupancy, a, occupied, s);
  }
}

void HondaAospOtherEcuModule::evaluatePortOpen() {
  // Single non-zero port: 1 CLOSE, 2 OPEN, 3/5 CLOSE and 4/6 OPEN
  // UNAVAILABLE, 7 out of range. Several: OPEN when any is 2/4/6,
  // AVAILABLE only when all are 1 or 2 ((Appendix)ChargePortOpenComb).
  PropStatus s = frameStatus(kFramePort, true);
  int32_t open = 0;
  if (s == PropStatus::AVAILABLE) {
    int nonZero = 0;
    bool allValid = true;
    for (int32_t sig : {kPortAc, kPortDc, kPortCmb}) {
      const int32_t v = raw(sig);
      if (v == 0) {
        continue;
      }
      ++nonZero;
      if (v == 2 || v == 4 || v == 6) {
        open = 1;
      }
      if (v != 1 && v != 2) {
        allValid = false;
      }
    }
    if (nonZero == 0 || !allValid) {
      // All 0: no charging door (PartsConfiguration).
      s = PropStatus::UNAVAILABLE;
    }
  }
  publishInt(kPortOpen, 0, open, s);
}

void HondaAospOtherEcuModule::evaluateTires() {
  static constexpr int32_t kPressure[] = {kTpmsFl, kTpmsFr, kTpmsRl, kTpmsRr};
  static constexpr int32_t kWarn[] = {kWarnFl, kWarnFr, kWarnRl, kWarnRr};
  for (std::size_t i = 0; i < 4U; ++i) {
    PropStatus s = frameStatus(kFrameTpms, false);
    float kpa = 0.0f;
    if (fresh(kFrameTpmsWarn) && raw(kWarn[i]) == 1) {
      s = PropStatus::ERROR_DEVICE;  // tire warning lamp lit
    } else if (s == PropStatus::AVAILABLE) {
      const int32_t p = raw(kPressure[i]);
      if (p <= kTpmsMaxValid) {
        kpa = static_cast<float>(p) * kKpaPerLsb;
      } else {
        s = PropStatus::UNAVAILABLE;
      }
    }
    publishFloat(kTire, kWheels[i], kpa, s);
  }
  publishInt(kTireUnits, 0, mHaveTpmsUnit ? mTpmsUnit : kUnitKpa,
             mHaveTpmsUnit ? PropStatus::AVAILABLE : PropStatus::UNAVAILABLE);
}

bool HondaAospOtherEcuModule::reversing() const {
  return fresh(kFrameAt) && raw(kAtR) == 1;
}

uint32_t HondaAospOtherEcuModule::pulsesWithin(int64_t now, int64_t windowMs) const {
  uint32_t total = 0U;
  for (const auto &p : mPulses) {
    if (p.first > now - windowMs) {
      total += p.second;
    }
  }
  return total;
}

void HondaAospOtherEcuModule::evaluateSpeed() {
  RawPropValues ticks{};
  ticks.int64Values = {mTickResets, mTicks, mTicks, mTicks, mTicks};
  publish(kWheelTick, 0, ticks, mPulseInput ? PropStatus::AVAILABLE : PropStatus::UNAVAILABLE);

  PropStatus s = PropStatus::AVAILABLE;
  float mps = 0.0f;
  if (ig1Off() || !mPulseInput) {
    s = PropStatus::UNAVAILABLE;
  } else {
    const float distance =
        static_cast<float>(pulsesWithin(nowMs(), kPulseWindowMs)) * kMetersPerPulse;
    mps = distance / (static_cast<float>(kPulseWindowMs) / 1000.0f);
    if (mps * 3.6f <= kZeroBelowKmh) {
      mps = 0.0f;
    }
    if (mps != 0.0f && reversing()) {
      mps = -mps;
    }
    if (mVspAbnormal) {
      s = PropStatus::ERROR_DEVICE;
    }
  }
  const auto before = mSlots.find({kSpeed, 0});
  const bool changed = before == mSlots.end() || before->second.value.floatValues.empty() ||
                       before->second.value.floatValues[0] != mps ||
                       before->second.status != s;
  publishFloat(kSpeed, 0, mps, s);
  if (changed && s == PropStatus::AVAILABLE) {
    char line[64];
    (void)std::snprintf(line, sizeof(line), "PERF_VEHICLE_SPEED = %.2f", mps);
    emitSpecLog(line);
  }
}

void HondaAospOtherEcuModule::speedTick() {
  {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    const int64_t now = nowMs();
    while (!mPulses.empty() && mPulses.front().first <= now - kPulseWindowMs) {
      mPulses.pop_front();
    }
    evaluateSpeed();
  }
  scheduleKeyed(kKeySpeedTick, kSpeedTickMs, [this] { speedTick(); });
}

void HondaAospOtherEcuModule::vspCheck() {
  {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    // Hard wire against CORE_C_VSP: "not received" is normal; interruption
    // after reception and 0xFF are a CAN failure, abnormal whatever the
    // pulse says; a CAN speed above 0 with no pulse for 2 s is abnormal.
    const bool pulse = pulsesWithin(nowMs(), kPulseWindowMs) > 0U;
    bool abnormal = false;
    if (mFrame[kFrameVsp] == FrameState::LOST || (fresh(kFrameVsp) && raw(kVsp) == 0xFF)) {
      abnormal = true;
    } else if (fresh(kFrameVsp) && raw(kVsp) > 0 && !pulse) {
      abnormal = true;
    }
    if (abnormal != mVspAbnormal) {
      char line[64];
      (void)std::snprintf(line, sizeof(line), "VSP %s (CORE_C_VSP = %d)",
                          abnormal ? "abnormal" : "normal", raw(kVsp));
      if (abnormal) {
        HONDA_ERROR_LOG(logTag(), line);
      } else {
        HONDA_SPEC_LOG(logTag(), line);
      }
    }
    mVspAbnormal = abnormal;
    evaluateSpeed();
  }
  scheduleKeyed(kKeyVspCheck, kVspCheckMs, [this] { vspCheck(); });
}

// ---- publication -----------------------------------------------------------

void HondaAospOtherEcuModule::publish(int32_t propId, int32_t areaId, const RawPropValues &value,
                                      PropStatus status) {
  if (!registers(propId)) {
    return;
  }
  Slot &slot = mSlots[{propId, areaId}];
  if (slot.shown && slot.status == status && sameValue(slot.value, value)) {
    return;
  }
  const bool wasAvailable = slot.shown && slot.status == PropStatus::AVAILABLE;
  slot.value = value;
  slot.status = status;
  slot.shown = true;
  VehiclePropValue v{};
  v.prop = propId;
  v.areaId = areaId;
  v.value = value;
  v.status = statusFor(status);
  (void)writeAndNotify(v);
  if (wasAvailable && status != PropStatus::AVAILABLE) {
    notifyPropertyError(propId, areaId, StatusCode::NOT_AVAILABLE);
  }
}

void HondaAospOtherEcuModule::publishFloat(int32_t propId, int32_t areaId, float value,
                                           PropStatus status) {
  publish(propId, areaId, floats(value), status);
}

void HondaAospOtherEcuModule::publishInt(int32_t propId, int32_t areaId, int32_t value,
                                         PropStatus status) {
  publish(propId, areaId, ints(value), status);
}

void HondaAospOtherEcuModule::logRaw(int32_t signalId, const char *name, int32_t value) {
  (void)signalId;
  char line[96];
  (void)std::snprintf(line, sizeof(line), "%s = %d", name, value);
  logLine(name, line);
}

void HondaAospOtherEcuModule::logLine(const std::string &key, const std::string &line) {
  // Each input is logged when its value changes.
  auto &last = mLogged[key];
  if (last == line) {
    return;
  }
  last = line;
  emitSpecLog(line.c_str());
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
