/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospIcbModule.cpp — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-ICB) r2.12 this module serves:
 *
 *   VEHICLE_MAP_SERVICE        MIXED, READ_WRITE. A read returns
 *                              int32Values {0}; a write does nothing.
 *                              Each get and set is logged.
 *   LOCATION_CHARACTERIZATION  INT32, READ, STATIC: PRIOR_LOCATIONS |
 *                              GYROSCOPE_FUSION | ACCELEROMETER_FUSION |
 *                              WHEEL_SPEED_FUSION | DEAD_RECKONED.
 *   INFO_MAKE                  "Honda", AVAILABLE.
 *   INFO_DRIVER_SEAT, INFO_FUEL_CAPACITY, INFO_FUEL_DOOR_LOCATION,
 *   INFO_FUEL_TYPE, INFO_MODEL, INFO_MODEL_YEAR, INFO_EXTERIOR_DIMENSIONS
 *                              from the FCP items (IHondaFcpSource), read at
 *                              start and at resume; until an answer, and for
 *                              an item the answer lacks, the sheet's
 *                              fallback with ERROR.
 *
 * Conversions (sheet "Value for FCP"; the numeric codes of the _E items are
 * decision IC5 of aosp-icb-audit.md, Q-IC2 to Honda):
 *   FCP_H_CAR_HANDLE_E       0 -> ROW_1_LEFT, 1 -> ROW_1_RIGHT, else LEFT
 *   FCP_H_CAR_FUELCAPACITY_I ml, as a float
 *   FCP_H_CAR_ENGTYPE_E      0 GAS, 1 FHEV, 2 PHEV, 3 EV, 4 FCV, 5 CNGV,
 *                            6 DIESEL, 7 IMA; EV: INFO_FUEL_CAPACITY and
 *                            INFO_FUEL_DOOR_LOCATION are UNAVAILABLE (they
 *                            are registered before the FCP can answer)
 *   INFO_FUEL_DOOR_LOCATION  REAR_LEFT for every other engine type
 *   FCP_H_CAR_FUELTYPE_E     1-11 as FuelType, else FUEL_TYPE_UNKNOWN
 *   FCP_H_CAR_MODEL_S        as is
 *   INFO_MODEL_YEAR          keyed on the model code, which no FCP item
 *                            read here carries: ERROR (Q-IC2)
 *   INFO_EXTERIOR_DIMENSIONS the eight _I items in the sheet's order
 *
 * DISABLED_OPTIONAL_FEATURES and VEHICLE_CURB_WEIGHT are not registered.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaAospIcbModule"

#include "HondaAospIcbModule.h"

#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

// AOSP VehicleProperty ids.
constexpr int32_t kMapService = 0x11E00C00;          // VEHICLE_MAP_SERVICE
constexpr int32_t kLocationCharacter = 0x11400C10;   // LOCATION_CHARACTERIZATION
constexpr int32_t kMake = 0x11100101;                // INFO_MAKE
constexpr int32_t kModel = 0x11100102;               // INFO_MODEL
constexpr int32_t kModelYear = 0x11400103;           // INFO_MODEL_YEAR
constexpr int32_t kFuelCapacity = 0x11600104;        // INFO_FUEL_CAPACITY
constexpr int32_t kFuelType = 0x11410105;            // INFO_FUEL_TYPE
constexpr int32_t kFuelDoor = 0x11400108;            // INFO_FUEL_DOOR_LOCATION
constexpr int32_t kDriverSeat = 0x1540010A;          // INFO_DRIVER_SEAT
constexpr int32_t kDimensions = 0x1141010B;          // INFO_EXTERIOR_DIMENSIONS

// LocationCharacterization bits.
constexpr int32_t kPriorLocations = 0x1;
constexpr int32_t kGyroscopeFusion = 0x2;
constexpr int32_t kAccelerometerFusion = 0x4;
constexpr int32_t kWheelSpeedFusion = 0x10;
constexpr int32_t kDeadReckoned = 0x80;
constexpr int32_t kLocationValue = kPriorLocations | kGyroscopeFusion | kAccelerometerFusion |
                                   kWheelSpeedFusion | kDeadReckoned;

constexpr int32_t kSeatRow1Left = 0x1, kSeatRow1Right = 0x4;  // VehicleAreaSeat
constexpr int32_t kRearLeft = 4;                              // PortLocationType
constexpr int32_t kFuelTypeUnknown = 0, kFuelTypeLast = 11;   // FuelType
constexpr int32_t kEngTypeEv = 3;

const char *const kHandle = "FCP_H_CAR_HANDLE_E";
const char *const kCapacity = "FCP_H_CAR_FUELCAPACITY_I";
const char *const kEngType = "FCP_H_CAR_ENGTYPE_E";
const char *const kFuelTypeItem = "FCP_H_CAR_FUELTYPE_E";
const char *const kModelItem = "FCP_H_CAR_MODEL_S";
const char *const kDimensionItems[8] = {
    "FCP_H_CAR_HEIGHT_I",       "FCP_H_CAR_LENGTH_I",          "FCP_H_CAR_WIDTH_I",
    "FCP_H_CAR_WIDTH_WITH_MIRROR_I", "FCP_H_CAR_WHEEL_BASE_I", "FCP_H_CAR_FRONT_TRACK_WIDTH_I",
    "FCP_H_CAR_REAR_TRACK_WIDTH_I", "FCP_H_CAR_TURNING_RADIUS_I"};

bool isInfo(int32_t propId) {
  return propId == kMake || propId == kModel || propId == kModelYear ||
         propId == kFuelCapacity || propId == kFuelType || propId == kFuelDoor ||
         propId == kDriverSeat || propId == kDimensions;
}

ConfigDeclaration declare(int32_t prop, VehiclePropertyAccess access,
                          VehiclePropertyChangeMode mode, int32_t initial) {
  ConfigDeclaration d{};
  d.config.prop = prop;
  d.config.access = access;
  d.config.changeMode = mode;
  d.initialValue.int32Values = {initial};
  return d;
}  // GCOVR_EXCL_LINE: the vector's cleanup landing pad

ConfigDeclaration declareStatic(int32_t prop) {
  ConfigDeclaration d{};
  d.config.prop = prop;
  d.config.access = VehiclePropertyAccess::READ;
  d.config.changeMode = VehiclePropertyChangeMode::STATIC;
  return d;
}

// An integer item: true with *out when present and a whole number.
bool intItem(const std::map<std::string, std::string> &items, const char *name, int32_t *out) {
  const auto it = items.find(name);
  if (it == items.end() || it->second.empty()) {
    return false;
  }
  char *end = nullptr;
  errno = 0;
  const long v = std::strtol(it->second.c_str(), &end, 10);
  if (errno != 0 || end == nullptr || *end != '\0' || v < INT32_MIN || v > INT32_MAX) {
    return false;
  }
  *out = static_cast<int32_t>(v);
  return true;
}

VehiclePropValue intValue(int32_t prop, std::vector<int32_t> v) {
  VehiclePropValue out{};
  out.prop = prop;
  out.value.int32Values = std::move(v);
  return out;
}

}  // namespace

HondaAospIcbModule::HondaAospIcbModule(::honda::oem::VehiclePropertyStore *propStore,
                                       ::honda::oem::IVehicleHardware *vehicleHal,
                                       std::shared_ptr<IHondaFcpSource> fcp)
    : HondaModuleBase(propStore, vehicleHal), mFcp(std::move(fcp)) {}

bool HondaAospIcbModule::isManagedProperty(int32_t propId) {
  return propId == kMapService || propId == kLocationCharacter || isInfo(propId);
}

void HondaAospIcbModule::onCreate() {
  std::vector<ConfigDeclaration> configs;
  configs.push_back(declare(kMapService, VehiclePropertyAccess::READ_WRITE,
                            VehiclePropertyChangeMode::ON_CHANGE, 0));
  configs.push_back(declare(kLocationCharacter, VehiclePropertyAccess::READ,
                            VehiclePropertyChangeMode::STATIC, kLocationValue));
  for (int32_t prop : {kMake, kModel, kModelYear, kFuelCapacity, kFuelType, kFuelDoor,
                       kDriverSeat, kDimensions}) {
    configs.push_back(declareStatic(prop));
  }
  initStaticConfig(configs.data(), configs.size());
  seedBindings(nullptr, 0U);
  {
    std::lock_guard<std::mutex> lock(mMutex);
    publishInfo(-1, {});
  }
  readFcp();
}

void HondaAospIcbModule::onPowerStateChanged(bool fullPower) {
  HondaModuleBase::onPowerStateChanged(fullPower);
  if (fullPower) {
    readFcp();
  }
}

void HondaAospIcbModule::readFcp() {
  if (mFcp == nullptr) {
    return;  // the fallback published at start stands
  }
  uint32_t gen = 0U;
  {
    std::lock_guard<std::mutex> lock(mMutex);
    gen = ++mReadGen;
  }
  std::vector<std::string> items = {kHandle, kCapacity, kEngType, kFuelTypeItem, kModelItem};
  items.insert(items.end(), std::begin(kDimensionItems), std::end(kDimensionItems));
  mFcp->read(items, [this, gen](int32_t result, const std::map<std::string, std::string> &got) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (gen != mReadGen) {
      return;  // a later read is under way
    }
    publishInfo(result, got);
  });
}

void HondaAospIcbModule::show(const VehiclePropValue &value, PropStatus status) {
  Shown &s = mShown[value.prop];
  s.value = value;
  s.status = status;
  VehiclePropValue v = value;
  v.status = statusFor(status);
  (void)writeAndNotify(v);
}

void HondaAospIcbModule::publishInfo(int32_t result,
                                     const std::map<std::string, std::string> &items) {
  static const std::map<std::string, std::string> kNone;
  const std::map<std::string, std::string> &in = result == 0 ? items : kNone;
  const PropStatus ok = PropStatus::AVAILABLE;
  const PropStatus error = PropStatus::ERROR_DEVICE;
  char line[96];

  VehiclePropValue make{};
  make.prop = kMake;
  make.value.stringValue = "Honda";
  show(make, ok);
  emitSpecLog("INFO_MAKE = Honda");

  int32_t handle = 0;
  const bool handleRead = intItem(in, kHandle, &handle);
  const int32_t seat = handleRead && handle == 1 ? kSeatRow1Right : kSeatRow1Left;
  show(intValue(kDriverSeat, {seat}), handleRead ? ok : error);
  (void)std::snprintf(line, sizeof(line), "INFO_DRIVER_SEAT = %d", static_cast<int>(seat));
  emitSpecLog(line);

  int32_t engType = 0;
  const bool engRead = intItem(in, kEngType, &engType);
  const bool ev = engRead && engType == kEngTypeEv;

  int32_t capacity = 0;
  const bool capacityRead = intItem(in, kCapacity, &capacity);
  VehiclePropValue cap{};
  cap.prop = kFuelCapacity;
  cap.value.floatValues = {static_cast<float>(capacity)};
  show(cap, ev ? PropStatus::UNAVAILABLE : (capacityRead ? ok : error));
  (void)std::snprintf(line, sizeof(line), "INFO_FUEL_CAPACITY = %d", static_cast<int>(capacity));
  emitSpecLog(line);
  emitSpecLog("INFO_FUEL_CAPACITY.VehiclePropertyAccess = 1");

  show(intValue(kFuelDoor, {kRearLeft}), ev ? PropStatus::UNAVAILABLE : (engRead ? ok : error));
  (void)std::snprintf(line, sizeof(line), "INFO_FUEL_DOOR_LOCATION = %d", kRearLeft);
  emitSpecLog(line);

  int32_t fuel = kFuelTypeUnknown;
  const bool fuelRead = intItem(in, kFuelTypeItem, &fuel);
  if (!fuelRead || fuel < 1 || fuel > kFuelTypeLast) {
    fuel = kFuelTypeUnknown;
  }
  show(intValue(kFuelType, {fuel}), fuelRead ? ok : error);
  (void)std::snprintf(line, sizeof(line), "INFO_FUEL_TYPE = %d", static_cast<int>(fuel));
  emitSpecLog(line);

  const auto model = in.find(kModelItem);
  VehiclePropValue name{};
  name.prop = kModel;
  name.value.stringValue = model == in.end() ? "" : model->second;
  show(name, model == in.end() ? error : ok);
  (void)std::snprintf(line, sizeof(line), "INFO_MODEL = %s", name.value.stringValue.c_str());
  emitSpecLog(line);

  show(intValue(kModelYear, {0}), error);
  emitSpecLog("INFO_MODEL_YEAR = 0");

  std::vector<int32_t> dims(8U, 0);
  bool dimsRead = true;
  for (std::size_t i = 0; i < 8U; ++i) {
    dimsRead = intItem(in, kDimensionItems[i], &dims[i]) && dimsRead;
  }
  show(intValue(kDimensions, dims), dimsRead ? ok : error);
  for (std::size_t i = 0; i < 8U; ++i) {
    (void)std::snprintf(line, sizeof(line), "[%d] = %d", static_cast<int>(i),
                        static_cast<int>(dims[i]));
    emitSpecLog(line);
  }
}

VehiclePropValuePtr HondaAospIcbModule::get(const VehiclePropValue &request,
                                            StatusCode *outStatus) {
  if (!isManagedProperty(request.prop) || request.areaId != 0) {
    if (outStatus) *outStatus = StatusCode::INVALID_ARG;
    return nullptr;
  }
  VehiclePropValue v{};
  if (isInfo(request.prop)) {
    std::lock_guard<std::mutex> lock(mMutex);
    const Shown &s = mShown[request.prop];
    v = s.value;
    v.status = statusFor(s.status);
  } else {
    if (request.prop == kMapService) {
      emitSpecLog("get VEHICLE_MAP_SERVICE");
    }
    v.prop = request.prop;
    v.value.int32Values = {request.prop == kMapService ? 0 : kLocationValue};
    v.status = statusFor(PropStatus::AVAILABLE);
  }
  if (outStatus) *outStatus = StatusCode::OK;
  return getValuePool()->obtain(v);
}

StatusCode HondaAospIcbModule::set(const VehiclePropValue &value) {
  if (value.prop == kMapService) {
    emitSpecLog("set VEHICLE_MAP_SERVICE");
    return StatusCode::OK;
  }
  return value.prop == kLocationCharacter || isInfo(value.prop) ? StatusCode::ACCESS_DENIED
                                                                : StatusCode::INVALID_ARG;
}

bool HondaAospIcbModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  (void)value;
  return false;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
