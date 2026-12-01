/*
 * HondaHvacAosp.cpp — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-HVAC) r3.25 in HondaHvacModule
 * (aosp-hvac-audit.md, fix 3). The HVAC platform decodes their signals
 * (signalconf_hvac_platform.xml, already converted to the property's value)
 * and hands them to this module, the properties' owner; it encodes their
 * writes.
 *
 *   status    UNAVAILABLE while C_ACTIVE_AC / C_ACTIVE_HCS / C_ACTIVE_HSW or
 *             the property's *_AVAIL_INFO reads 0 (an input not received
 *             yet counts as 1); ERROR while the frame carrying the value is
 *             lost, the last value kept; a write is refused (NOT_AVAILABLE)
 *             unless AVAILABLE
 *   side      TEMPERATURE_SET 49 / 68 and SEAT_TEMPERATURE / _VENTILATION
 *             1 / 4 arrive and are sent for the left-hand-drive layout; on a
 *             right-hand-drive car (INFO_DRIVER_SEAT) they are swapped both
 *             ways, and TEMPERATURE_SET's driver area takes
 *             C_SETTEMP_DR_AVAIL_INFO
 *   commands  each write's frames go out 30 ms apart and at least 30 ms
 *             after the previous AOSP command (the sheet's 20 ms between
 *             commands, 25 ms from the periodic frame); up to eight wait;
 *             the command fields return to 0 300 ms after the write unless
 *             another command on the same frame was sent since
 *   variation C_TEMPVARIATION_AC, C_FEATURE_HSW, C_ACVARIATION and C_VAR_HCS,
 *             and the driver side, are kept in the persistent store as
 *             received; the configs registered at start follow the values
 *             kept before it (the sheet's "fixed at the factory"), the
 *             KC/KE, 3-level, dual-zone, heater-and-ventilation configs
 *             while none is kept. A value outside a range the variation
 *             narrows keeps the previous one.
 *
 * HVAC_FAN_DIRECTION_AVAILABLE (a fixed value) and HVAC_MAX_AC_ON (no 26M
 * signal) stay Panasonic Hvac's.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaHvacModule"

#include "HondaHvacModule.h"

#include <honda/oem/modules/HondaPersistentStore.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kPower = 0x15200510;          // HVAC_POWER_ON
constexpr int32_t kAc = 0x15200505;             // HVAC_AC_ON
constexpr int32_t kAuto = 0x1520050A;           // HVAC_AUTO_ON
constexpr int32_t kDual = 0x15200509;           // HVAC_DUAL_ON
constexpr int32_t kRecirc = 0x15200508;         // HVAC_RECIRC_ON
constexpr int32_t kDefroster = 0x13200504;      // HVAC_DEFROSTER
constexpr int32_t kFanSpeed = 0x15400500;       // HVAC_FAN_SPEED
constexpr int32_t kFanDirection = 0x15400501;   // HVAC_FAN_DIRECTION
constexpr int32_t kTempSet = 0x15600503;        // HVAC_TEMPERATURE_SET
constexpr int32_t kTempCurrent = 0x15600502;    // HVAC_TEMPERATURE_CURRENT
constexpr int32_t kSteering = 0x1140050D;       // HVAC_STEERING_WHEEL_HEAT
constexpr int32_t kSeatTemp = 0x1540050B;       // HVAC_SEAT_TEMPERATURE
constexpr int32_t kSeatVent = 0x15400513;       // HVAC_SEAT_VENTILATION
constexpr int32_t kElecDefroster = 0x13200514;  // HVAC_ELECTRIC_DEFROSTER_ON
constexpr int32_t kDisplayUnits = 0x1140050E;   // HVAC_TEMPERATURE_DISPLAY_UNITS

// Gate inputs the vendor HVAC properties already receive.
constexpr int32_t kActiveAc = 0x2140B04C;
constexpr int32_t kActiveHcs = 0x2140B04D;
constexpr int32_t kActiveHsw = 0x2140B04E;
constexpr int32_t kHcsAvail = 0x2140F0A2;
// Inputs of this unit (hvac_platform_wiring.csv), no property has these ids.
enum : int32_t {
  kPowerAvail = 0x2140F370,
  kAcAvail,
  kAutoAvail,
  kDualAvail,
  kRecircAvail,
  kFrDefAvail,
  kRrDefAvail,
  kFanAvail,
  kModeAvail,
  kSetTempDrAvail,
  kSetTempAsAvail,
  kInCarTempAvail,
  kHswAvail,
  kAvailEnd,
  kTempVariation = kAvailEnd,  // 0x2140F37D CENTER_C_TEMPVARIATION_AC
  kFeatureHsw,                 // 0x2140F37E CENTER_C_FEATURE_HSW
  kAcVariation,                // 0x2140F37F CENTER_C_ACVARIATION
  kVarHcs,                     // 0x2140F380 CENTER_C_VAR_HCS
  kInputEnd,
  // Kept with the variation: INFO_DRIVER_SEAT's side (1 left, 2 right),
  // which decides the single-zone passenger area. Not a signal.
  kKeptSide = kInputEnd
};
// TEMPERATURE_SET's *_AVAIL_INFO by the side its area is on.
constexpr int32_t kSetTempSide = -1;

constexpr uint32_t kAcState = 0x0DF97B51U;   // CENTER_0DF97B51
constexpr uint32_t kInCar = 0x11F85351U;     // CENTER_11F85351
constexpr uint32_t kHsw = 0x0DF99E51U;       // CENTER_0DF99E51
constexpr uint32_t kHcs = 0x11F8B0A2U;       // CENTER_11F8B0A2
constexpr uint32_t kAvail = 0x11F99D51U;     // CENTER_11F99D51
constexpr uint32_t kAccom = 0x05F95055U;     // NAVI_05F95055
constexpr uint32_t kHcsCom = 0x05F8FD55U;    // NAVI_05F8FD55
constexpr uint32_t kHswCom = 0x05F99F55U;    // NAVI_05F99F55

constexpr int32_t kCommandGapMs = 30;
constexpr int32_t kCommandMs = 300;
constexpr int kQueueMax = 8;

struct AospArea {
  int32_t id;
  float min;
  float max;
  float initial;
  int32_t gates[3];  // 0 = none
};
struct AospProp {
  int32_t id;
  bool isFloat;
  bool readOnly;
  bool swapsSide;
  uint32_t valueFrame;
  uint32_t commandFrame;  // 0: read only
  std::vector<AospArea> areas;
  std::vector<int32_t> configArray;
};

// The configs while no variation value is kept.
const std::vector<AospProp> &baseProps() {
  static const std::vector<AospProp> p = {
      {kPower, false, false, false, kAcState, kAccom, {{117, 0, 1, 0, {kActiveAc, kPowerAvail, 0}}}, {}},
      {kAc, false, false, false, kAcState, kAccom, {{117, 0, 1, 1, {kActiveAc, kAcAvail, 0}}}, {}},
      {kAuto, false, false, false, kAcState, kAccom, {{117, 0, 1, 0, {kActiveAc, kAutoAvail, 0}}}, {}},
      {kDual, false, false, false, kAcState, kAccom, {{117, 0, 1, 1, {kActiveAc, kDualAvail, 0}}}, {}},
      {kRecirc, false, false, false, kAcState, kAccom, {{117, 0, 1, 1, {kActiveAc, kRecircAvail, 0}}}, {}},
      {kDefroster, false, false, false, kAcState, kAccom,
       {{1, 0, 1, 0, {kActiveAc, kFrDefAvail, 0}}, {2, 0, 1, 0, {kActiveAc, kRrDefAvail, 0}}}, {}},
      {kFanSpeed, false, false, false, kAcState, kAccom, {{117, 1, 7, 7, {kActiveAc, kFanAvail, 0}}}, {}},
      {kFanDirection, false, false, false, kAcState, kAccom,
       {{117, 0, 7, 1, {kActiveAc, kModeAvail, 0}}}, {}},
      {kTempSet, true, false, true, kAcState, kAccom,
       {{49, 15.0F, 29.0F, 15.0F, {kActiveAc, kSetTempSide, 0}},
        {68, 15.0F, 29.0F, 15.0F, {kActiveAc, kSetTempSide, 0}}},
       {150, 290, 5, 590, 842, 9}},
      {kTempCurrent, true, true, false, kInCar, 0U,
       {{117, -30.0F, 85.0F, 25.0F, {kActiveAc, kInCarTempAvail, 0}}}, {}},
      {kSteering, false, false, false, kHsw, kHswCom,
       {{0, 0, 3, 0, {kActiveAc, kActiveHsw, kHswAvail}}}, {}},
      {kSeatTemp, false, false, true, kHcs, kHcsCom,
       {{1, -3, 3, 0, {kActiveHcs, kHcsAvail, 0}}, {4, -3, 3, 0, {kActiveHcs, kHcsAvail, 0}}}, {}},
      {kSeatVent, false, false, true, kHcs, kHcsCom,
       {{1, 0, 3, 0, {kActiveHcs, kHcsAvail, 0}}, {4, 0, 3, 0, {kActiveHcs, kHcsAvail, 0}}}, {}},
      {kElecDefroster, false, false, false, kAcState, kAccom,
       {{2, 0, 1, 0, {kActiveAc, kRrDefAvail, 0}}}, {}},
      {kDisplayUnits, false, true, false, kAcState, 0U, {{0, 0, 7, 49, {0, 0, 0}}}, {49}},
  };
  return p;
}

bool keptValid(int32_t id, int32_t v) {
  switch (id) {
    case kTempVariation: return v >= 0 && v <= 5;
    case kFeatureHsw: return v == 1 || v == 2 || v == 3;  // 0 unconfirmed
    case kAcVariation: return v >= 1 && v <= 3;           // 0 unconfirmed
    case kVarHcs: return v >= 0 && v <= 2;                // 3 undefined
    default: return v == 1 || v == 2;                     // kKeptSide
  }
}

void setRange(AospProp *p, float min, float max, float initial) {
  for (AospArea &a : p->areas) {
    a.min = min;
    a.max = max;
    a.initial = initial;
  }
}

// HAPPI VehicleProperty-HVAC r3.25 "Variation" and Data Definition.
void buildProps(const std::map<int32_t, int32_t> &kept, std::vector<AospProp> *out) {
  const auto value = [&kept](int32_t id) {
    const auto it = kept.find(id);
    return it == kept.end() ? -1 : it->second;
  };
  const int32_t temp = value(kTempVariation);
  const int32_t hsw = value(kFeatureHsw);
  const int32_t ac = value(kAcVariation);
  const int32_t hcs = value(kVarHcs);
  const bool rhd = value(kKeptSide) == 2;
  for (AospProp p : baseProps()) {
    bool registered = true;
    switch (p.id) {
      case kTempSet:
        if (temp == 5) registered = false;  // MANUAL A/C position
        if (temp == 0) {          // China, 25 degC centre
          setRange(&p, 18.0F, 32.0F, 18.0F);
          p.configArray = {180, 320, 5, 644, 896, 9};
        } else if (temp == 1 || temp == 2) {  // AUTO COOLER / HEATER
          setRange(&p, 18.0F, 28.0F, 18.0F);
          p.configArray = {180, 280, 5, 644, 824, 9};
        } else if (temp == 4) {  // KA, 72 degF centre (Android 15 and later)
          setRange(&p, 14.5F, 29.5F, 14.5F);
          p.configArray = {145, 295, 5, 570, 870, 10};
        }
        if (ac == 1) {  // single A/C: no passenger side
          const int32_t passenger = rhd ? 49 : 68;
          p.areas.erase(std::remove_if(p.areas.begin(), p.areas.end(),
                                       [passenger](const AospArea &a) { return a.id == passenger; }),
                        p.areas.end());
        }
        break;
      case kDisplayUnits:
        if (temp == 5) registered = false;
        if (temp >= 0 && temp <= 3) {
          setRange(&p, 0.0F, 7.0F, 48.0F);  // CELSIUS
          p.configArray = {48};
        }
        break;
      case kSteering:
        if (hsw == 2) registered = false;  // not equipped
        if (hsw == 1) setRange(&p, 0.0F, 1.0F, 0.0F);  // ON/OFF type
        break;
      case kDual:
        if (ac == 1) registered = false;
        break;
      case kSeatTemp:
        if (hcs == 0) setRange(&p, 0.0F, 3.0F, 0.0F);   // heater only
        if (hcs == 1) setRange(&p, -3.0F, 0.0F, 0.0F);  // ventilation only
        break;
      case kSeatVent:
        if (hcs == 0) registered = false;
        break;
      default:
        break;
    }
    if (registered) {
      out->push_back(p);
    }
  }
}

// The properties whose range the variation narrows: a value received
// outside it keeps the previous one.
bool keepsRange(int32_t id) { return id == kTempSet || id == kSeatTemp || id == kSteering; }

const AospArea *areaOf(const AospProp &p, int32_t areaId) {
  for (const AospArea &a : p.areas) {
    if (a.id == areaId) return &a;
  }
  return nullptr;
}

// The frames each loss timer watches: the value frames, and the frames of
// the inputs (their values are forgotten when the frame is lost).
struct AospFrame {
  uint32_t id;
  int32_t lossMs;
};
constexpr AospFrame kAospFrames[] = {
    {kAcState, 2000}, {kInCar, 2000}, {kHsw, 2000}, {kHcs, 5000}, {kAvail, 2000}};

const AospFrame *aospFrameOf(uint32_t id) {
  for (const AospFrame &f : kAospFrames) {
    if (f.id == id) return &f;
  }
  return nullptr;
}

uint32_t inputFrame(int32_t input) { return input == kHswAvail ? kHsw : kAvail; }

const char *keptName(int32_t id) {
  switch (id) {
    case kTempVariation: return "C_TEMPVARIATION_AC";
    case kFeatureHsw: return "C_FEATURE_HSW";
    case kAcVariation: return "C_ACVARIATION";
    case kVarHcs: return "C_VAR_HCS";
    default: return "INFO_DRIVER_SEAT side";
  }
}

// The area on the other side for a right-hand-drive car.
int32_t mirrored(int32_t areaId) {
  switch (areaId) {
    case 49: return 68;
    case 68: return 49;
    case 1: return 4;
    case 4: return 1;
    default: return areaId;
  }
}

// Every value of these properties is an int32 or a float.
bool sameValue(const RawPropValues &a, const RawPropValues &b) {
  return a.int32Values == b.int32Values && a.floatValues == b.floatValues;
}

int64_t aospLossKey(uint32_t frame) { return (int64_t{3} << 40) | frame; }
int64_t aospSendKey(uint32_t seq) { return (int64_t{4} << 40) | seq; }
int64_t aospZeroKey(uint32_t frame) { return (int64_t{5} << 40) | frame; }
int64_t aospTxKey(uint32_t frame, std::size_t index) {
  return (int64_t{6} << 40) | (static_cast<int64_t>(index) << 32) | frame;
}

}  // namespace

struct HondaHvacModule::AospTable {
  std::map<int32_t, int32_t> kept;
  std::vector<AospProp> props;
  const AospProp *find(int32_t id) const {
    for (const AospProp &p : props) {
      if (p.id == id) return &p;
    }
    return nullptr;
  }
};

const HondaHvacModule::AospTable &HondaHvacModule::aospTable() const {
  std::call_once(mAospTableOnce, [this] {
    auto table = std::make_shared<AospTable>();
    IHondaPersistentStore *store = persistentStore();
    for (int32_t id = kTempVariation; id <= kKeptSide; ++id) {
      std::vector<int32_t> values;
      if (store != nullptr && store->load(id, &values) && values.size() == 1U &&
          keptValid(id, values[0])) {
        table->kept[id] = values[0];
      }
    }
    buildProps(table->kept, &table->props);
    mAospTable = table;
  });
  return *mAospTable;
}

bool HondaHvacModule::isAospHvac(int32_t propId) {
  for (const AospProp &p : baseProps()) {
    if (p.id == propId) return true;
  }
  return false;
}

bool HondaHvacModule::aospRegistered(int32_t propId) const {
  return aospTable().find(propId) != nullptr;
}

bool HondaHvacModule::isAospHvacInput(int32_t propId) {
  return propId >= kPowerAvail && propId < kInputEnd;
}

bool HondaHvacModule::rightHandDrive() const {
  int32_t side = 0;
  return steeringSide(&side) && side == 2;
}

void HondaHvacModule::aospCreated() {
  const AospTable &table = aospTable();
  std::vector<ConfigDeclaration> configs;
  for (const AospProp &p : table.props) {
    ConfigDeclaration d{};
    d.config.prop = p.id;
    d.config.access = p.readOnly ? VehiclePropertyAccess::READ : VehiclePropertyAccess::READ_WRITE;
    d.config.changeMode = VehiclePropertyChangeMode::ON_CHANGE;
    d.config.configArray = p.configArray;
    for (const AospArea &a : p.areas) {
      VehicleAreaConfig area{};
      area.areaId = a.id;
      RawPropValues initial{};
      if (p.isFloat) {
        area.minFloatValue = a.min;
        area.maxFloatValue = a.max;
        initial.floatValues = {a.initial};
      } else {
        area.minInt32Value = static_cast<int32_t>(a.min);
        area.maxInt32Value = static_cast<int32_t>(a.max);
        initial.int32Values = {static_cast<int32_t>(a.initial)};
      }
      d.config.areaConfigs.push_back(area);
      d.initialAreaValues[a.id] = initial;
    }
    configs.push_back(d);
  }
  registerAospConfigs(configs.data(), configs.size());
  std::lock_guard<std::mutex> lock(mAospMutex);
  mAospKept = table.kept;
  for (const AospProp &p : table.props) {
    for (const AospArea &a : p.areas) {
      AospShown &s = mAosp[statusKey(p.id, a.id)];
      s.value.prop = p.id;
      s.value.areaId = a.id;
      if (p.isFloat) {
        s.value.value.floatValues = {a.initial};
      } else {
        s.value.value.int32Values = {static_cast<int32_t>(a.initial)};
      }
    }
  }
  aospPublish();
}

void HondaHvacModule::registerAospConfigs(const ConfigDeclaration *configs, std::size_t count) {
  initStaticConfig(configs, count);
}

int32_t HondaHvacModule::aospGate(int32_t input) const {
  if (isAospHvacInput(input)) {
    const auto it = mAospRaw.find(input);
    return it == mAospRaw.end() ? -1 : it->second;
  }
  std::lock_guard<std::mutex> lock(mInputMutex);
  const auto it = mGateRaw.find(input);
  return it == mGateRaw.end() ? -1 : it->second;
}

void HondaHvacModule::aospPublish() {
  const bool rhd = rightHandDrive();
  for (const AospProp &p : aospTable().props) {
    const bool lost = mAospLost.count(p.valueFrame) != 0U;
    for (const AospArea &a : p.areas) {
      AospShown &s = mAosp[statusKey(p.id, a.id)];
      PropStatus status = PropStatus::AVAILABLE;
      if (lost) {
        status = PropStatus::ERROR_COMM;
      } else {
        for (int32_t input : a.gates) {
          if (input == kSetTempSide) {
            const bool driverArea = (a.id == 49) != rhd;
            input = driverArea ? kSetTempDrAvail : kSetTempAsAvail;
          }
          if (input != 0 && aospGate(input) == 0) {
            status = PropStatus::UNAVAILABLE;
          }
        }
      }
      if (s.shown == static_cast<int>(status) && sameValue(s.shownValue, s.value.value)) {
        continue;
      }
      const bool wasAvailable = s.shown == static_cast<int>(PropStatus::AVAILABLE);
      s.shown = static_cast<int>(status);
      s.shownValue = s.value.value;
      setStatus(p.id, a.id, status);
      VehiclePropValue v = s.value;
      v.status = statusFor(status);
      (void)writeAndNotify(v);
      if (wasAvailable && status != PropStatus::AVAILABLE) {
        notifyPropertyError(p.id, a.id, StatusCode::NOT_AVAILABLE);
      }
    }
  }
}

void HondaHvacModule::aospInbound(const VehiclePropValue &value) {
  const AospTable &table = aospTable();
  const AospProp *p = table.find(value.prop);
  if (p == nullptr) {
    return;  // not registered for this car's variation
  }
  int32_t side = 0;
  const bool known = steeringSide(&side);
  if (known) {
    aospKeep(kKeptSide, side);
  }
  VehiclePropValue routed = value;
  if (p->swapsSide) {
    {
      std::lock_guard<std::mutex> lock(mInputMutex);
      mRoutedSide = known ? side : 0;
    }
    if (known && side == 2) {
      routed.areaId = mirrored(routed.areaId);
    }
  }
  const AospArea *a = areaOf(*p, routed.areaId);
  if (a == nullptr) {
    return;  // an area this property does not have on this car
  }
  const auto it = table.kept.find(kFeatureHsw);
  if (routed.prop == kSteering && it != table.kept.end() && it->second == 1 &&
      !routed.value.int32Values.empty()) {
    // ON/OFF type: Manual / Auto HIGH, MID, LOW are all ON.
    routed.value.int32Values[0] = routed.value.int32Values[0] > 0 ? 1 : 0;
  }
  if (keepsRange(routed.prop)) {
    const float v = p->isFloat ? (routed.value.floatValues.empty() ? NAN : routed.value.floatValues[0])
                               : (routed.value.int32Values.empty()
                                      ? NAN
                                      : static_cast<float>(routed.value.int32Values[0]));
    if (!(v >= a->min && v <= a->max)) {
      return;  // outside this car's range: the previous value stands
    }
  }
  std::lock_guard<std::mutex> lock(mAospMutex);
  AospShown &s = mAosp[statusKey(routed.prop, routed.areaId)];
  s.value.value = routed.value;
  aospPublish();
}

void HondaHvacModule::aospInput(const VehiclePropValue &value) {
  if (value.prop >= kTempVariation) {
    if (!value.value.int32Values.empty()) {
      aospKeep(value.prop, value.value.int32Values[0]);
    }
    return;
  }
  std::lock_guard<std::mutex> lock(mAospMutex);
  mAospRaw[value.prop] = value.value.int32Values.empty() ? -1 : value.value.int32Values[0];
  aospPublish();
}

void HondaHvacModule::aospKeep(int32_t id, int32_t value) {
  if (!keptValid(id, value)) {
    return;
  }
  {
    std::lock_guard<std::mutex> lock(mAospMutex);
    const auto it = mAospKept.find(id);
    if (it != mAospKept.end() && it->second == value) {
      return;
    }
    mAospKept[id] = value;
  }
  IHondaPersistentStore *store = persistentStore();
  if (store == nullptr || !store->save(id, {value})) {
    std::string line = std::string("HVAC variation ") + keptName(id) + " = " +
                       std::to_string(value) + " not kept: no persistent store";
    emitSpecLog(line.c_str());
    return;
  }
  std::string line = std::string("HVAC variation ") + keptName(id) + " = " +
                     std::to_string(value) + " kept; the configs follow at the next start";
  emitSpecLog(line.c_str());
}

void HondaHvacModule::aospGatesChanged() {
  std::lock_guard<std::mutex> lock(mAospMutex);
  aospPublish();
}

void HondaHvacModule::aospFrame(uint32_t frameId) {
  const AospFrame *f = aospFrameOf(frameId);
  if (f == nullptr) {
    return;
  }
  std::lock_guard<std::mutex> lock(mAospMutex);
  const uint32_t gen = ++mAospFrameGen[frameId];
  scheduleKeyed(aospLossKey(frameId), f->lossMs, [this, frameId, gen] { aospFrameLost(frameId, gen); });
  if (mAospLost.erase(frameId) != 0U) {
    aospPublish();
  }
}

void HondaHvacModule::aospFrameLost(uint32_t frameId, uint32_t gen) {
  std::lock_guard<std::mutex> lock(mAospMutex);
  if (mAospFrameGen[frameId] != gen) {
    return;  // GCOVR_EXCL_LINE: received again as the timer fired
  }
  mAospLost.insert(frameId);
  for (int32_t input = kPowerAvail; input < kAvailEnd; ++input) {
    if (inputFrame(input) == frameId) {
      mAospRaw.erase(input);
    }
  }
  aospPublish();
}

bool HondaHvacModule::aospGet(const VehiclePropValue &request, VehiclePropValue *out,
                              StatusCode *status) {
  const AospProp *p = aospTable().find(request.prop);
  if (p == nullptr) {
    return false;
  }
  if (areaOf(*p, request.areaId) == nullptr) {
    *status = StatusCode::INVALID_ARG;
    return true;
  }
  std::lock_guard<std::mutex> lock(mAospMutex);
  const AospShown &s = mAosp[statusKey(request.prop, request.areaId)];
  *out = s.value;
  out->status = statusFor(static_cast<PropStatus>(s.shown));
  *status = StatusCode::OK;
  return true;
}

StatusCode HondaHvacModule::aospSet(const VehiclePropValue &value) {
  const AospProp *p = aospTable().find(value.prop);
  if (p == nullptr) {
    return StatusCode::NOT_AVAILABLE;  // not registered for this car's variation
  }
  if (p->readOnly) {
    return StatusCode::ACCESS_DENIED;
  }
  const AospArea *a = areaOf(*p, value.areaId);
  if (a == nullptr) {
    return StatusCode::INVALID_ARG;
  }
  float v = 0.0F;
  if (p->isFloat) {
    if (value.value.floatValues.empty()) return StatusCode::INVALID_ARG;
    v = value.value.floatValues[0];
  } else {
    if (value.value.int32Values.empty()) return StatusCode::INVALID_ARG;
    v = static_cast<float>(value.value.int32Values[0]);
  }
  if (!(v >= a->min && v <= a->max)) {
    return StatusCode::INVALID_ARG;
  }
  const HondaHvacPlatformLink link = hvacLink();
  const std::size_t frames = link.txFrames ? link.txFrames(value.prop) : 0U;
  if (frames == 0U || !link.transmit) {
    return StatusCode::NOT_AVAILABLE;
  }
  VehiclePropValue command = value;
  if (p->swapsSide && rightHandDrive()) {
    command.areaId = mirrored(command.areaId);
  }
  std::lock_guard<std::mutex> lock(mAospMutex);
  if (mAosp[statusKey(value.prop, value.areaId)].shown != static_cast<int>(PropStatus::AVAILABLE)) {
    return StatusCode::NOT_AVAILABLE;
  }
  if (mAospQueued >= kQueueMax) {
    return StatusCode::TRY_AGAIN;
  }
  const int64_t now = nowMs();
  const int64_t start = std::max(now, mAospNextSendMs);
  mAospNextSendMs = start + kCommandGapMs * static_cast<int64_t>(frames);
  ++mAospQueued;
  const uint32_t seq = ++mAospSendSeq;
  const uint32_t frame = p->commandFrame;
  scheduleKeyed(aospSendKey(seq), static_cast<int32_t>(start - now),
                [this, command, frames, frame] { aospSend(command, frames, frame); });
  return StatusCode::OK;
}

void HondaHvacModule::aospSend(const VehiclePropValue &command, std::size_t frames,
                               uint32_t frame) {
  uint32_t gen = 0U;
  {
    std::lock_guard<std::mutex> lock(mAospMutex);
    --mAospQueued;
    // A vendor ACCOM write shares the frame: its return to 0 must not cut
    // this command short, nor this one cut a vendor command short.
    gen = frame == kAccom ? ++mAccomGen : ++mAospZeroGen[frame];
  }
  const HondaHvacPlatformLink link = hvacLink();
  if (!link.transmit) {
    return;  // GCOVR_EXCL_LINE: detached as the timer fired
  }
  (void)link.transmit(command, false, 0U);
  for (std::size_t i = 1U; i < frames; ++i) {
    scheduleKeyed(aospTxKey(frame, i), kCommandGapMs * static_cast<int32_t>(i), [command, i] {
      const HondaHvacPlatformLink later = hvacLink();
      if (later.transmit) {
        (void)later.transmit(command, false, i);
      }
    });
  }
  scheduleKeyed(aospZeroKey(frame), kCommandMs, [this, command, frame, gen] {
    const uint32_t current =
        frame == kAccom ? mAccomGen.load() : [this, frame] {
          std::lock_guard<std::mutex> lock(mAospMutex);
          return mAospZeroGen[frame];
        }();
    const HondaHvacPlatformLink later = hvacLink();
    if (current == gen && later.transmit) {
      (void)later.transmit(command, true, 0U);
    }
  });
}

}  // namespace modules
}  // namespace oem
}  // namespace honda

