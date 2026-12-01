/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaQuickcontrolWiper.cpp — WINDSHIELD_WIPERS_SWITCH of
 * HAPPIDesignSpecification(VehicleProperty-WINDOW) r1.14 in the quickcontrol
 * module, on the wiper signals its HONDA_CUSTOMIZE_WIPER_* properties
 * already read (CENTER_0B45AA72) and write (NAVI_0B45BA58).
 *
 *   FRONT_WINDSHIELD  CENTER_WIP_MAINTENANCE_MODE 1 / 3 -> SERVICE;
 *                     otherwise CENTER_FRWIPSW_POS 0 -> OFF, 1 with
 *                     CENTER_FRWIP_INTVOL 244 / 180 / 120 / 60 / 0 ->
 *                     INTERMITTENT_LEVEL_1-5
 *   REAR_WINDSHIELD   CENTER_RRWIPSW_POS 0 / 1 / 2 -> OFF /
 *                     INTERMITTENT_LEVEL_1 / CONTINUOUS_LEVEL_1
 *
 * A received combination the sheet does not convert keeps the last value
 * and makes the area UNAVAILABLE; so does CENTER_WIP_MAINTENANCE_MODE 2 / 3
 * after a SERVICE request. CENTER_FRWIP / RRWIP_EQUIPMENT_CDC = 0 makes the
 * area UNAVAILABLE and refuses its writes (decision AW11).
 *
 * A write sets its NAVI_0B45BA58 fields in one frame and holds
 * NAVI_SW_OPR_STATUS_0CD9ADCA at 1 for 1000 ms. Front OFF also sends
 * NAVI_FRWIPSW_POS = 0, and front MIST is refused with NOT_AVAILABLE: 26M
 * has no transmit signal for it (decision AW10). Rear MIST holds
 * NAVI_RRWASHSW_POS at 1 for 2000 ms, then returns it to 0.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaQuickcontrolModule"

#include "HondaQuickcontrolModule.h"

#include <climits>
#include <cstdio>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kWipers = 0x13400BCC;  // WINDSHIELD_WIPERS_SWITCH
constexpr int32_t kFront = 0x1;          // VehicleAreaWindow FRONT_WINDSHIELD
constexpr int32_t kRear = 0x2;           // VehicleAreaWindow REAR_WINDSHIELD

// WindshieldWipersSwitch
constexpr int32_t kOff = 1, kMist = 2, kInterval1 = 3, kContinuous1 = 8, kService = 14;

// Read signals, under the ids the HONDA_CUSTOMIZE_WIPER_* bindings decode.
enum Raw { kFrSw, kFrIntvol, kMaint, kRrSw, kFrEquip, kRrEquip, kRawCount };
constexpr int32_t kRawSignal[kRawCount] = {
    0x21405707,  // CENTER_FRWIPSW_POS
    0x2140570B,  // CENTER_FRWIP_INTVOL
    0x2140572C,  // CENTER_WIP_MAINTENANCE_MODE
    0x21405709,  // CENTER_RRWIPSW_POS
    0x2141570D,  // CENTER_FRWIP_EQUIPMENT_CDC (element 0 of its property)
    0x2141E0B5,  // CENTER_RRWIP_EQUIPMENT_CDC
};
const char *const kRawName[kRawCount] = {"CENTER_FRWIPSW_POS", "CENTER_FRWIP_INTVOL",
                                         "CENTER_WIP_MAINTENANCE_MODE", "CENTER_RRWIPSW_POS",
                                         "CENTER_FRWIP_EQUIPMENT_CDC",
                                         "CENTER_RRWIP_EQUIPMENT_CDC"};

// Write signals on NAVI_0B45BA58, and the operation status on NAVI_0CD9ADCA.
constexpr int32_t kFrame = 0x0B45BA58;
constexpr int32_t kOutFrSw = 0x21405706;    // NAVI_FRWIPSW_POS
constexpr int32_t kOutIntvol = 0x2140570A;  // NAVI_FRWIP_INTVOL
constexpr int32_t kOutMaint = 0x2140572B;   // NAVI_FRWIP_MAINTENANCE_INFO
constexpr int32_t kOutRrSw = 0x21405708;    // NAVI_RRWIPSW_POS
constexpr int32_t kOutRrWash = 0x2140570C;  // NAVI_RRWASHSW_POS
constexpr int32_t kOperable = 0x21705900;   // NAVI_SW_OPR_STATUS_0CD9ADCA

const char *outName(int32_t signalId) {
  switch (signalId) {
    case kOutFrSw: return "NAVI_FRWIPSW_POS";
    case kOutIntvol: return "NAVI_FRWIP_INTVOL";
    case kOutMaint: return "NAVI_FRWIP_MAINTENANCE_INFO";
    case kOutRrSw: return "NAVI_RRWIPSW_POS";
    default: return "NAVI_RRWASHSW_POS";  // kOutRrWash
  }
}

constexpr int32_t kHoldMs = 1000;
constexpr int32_t kMistMs = 2000;
int64_t releaseKey(int area) { return (int64_t{9} << 40) | area; }

// CENTER_FRWIP_INTVOL to INTERMITTENT_LEVEL_1-5; 0 when not one of them.
int32_t intervalLevel(int32_t intvol) {
  switch (intvol) {
    case 244: return kInterval1;
    case 180: return kInterval1 + 1;
    case 120: return kInterval1 + 2;
    case 60: return kInterval1 + 3;
    case 0: return kInterval1 + 4;
    default: return 0;
  }
}

// NAVI_FRWIP_INTVOL for INTERMITTENT_LEVEL_1-5.
constexpr int32_t kIntvolFor[5] = {244, 180, 120, 60, 0};

int areaIndex(int32_t areaId) { return areaId == kFront ? 0 : (areaId == kRear ? 1 : -1); }

}  // namespace

bool HondaQuickcontrolModule::isWiperProp(int32_t propId) { return propId == kWipers; }

void HondaQuickcontrolModule::wiperCreated() {
  ConfigDeclaration d{};
  d.config.prop = kWipers;
  d.config.access = VehiclePropertyAccess::READ_WRITE;
  d.config.changeMode = VehiclePropertyChangeMode::ON_CHANGE;
  VehicleAreaConfig front{};
  front.areaId = kFront;
  front.minInt32Value = kOff;
  front.maxInt32Value = kService;
  front.supportedEnumValues = std::vector<int64_t>{kOff, kMist, 3, 4, 5, 6, 7, kService};
  VehicleAreaConfig rear{};
  rear.areaId = kRear;
  rear.minInt32Value = kOff;
  rear.maxInt32Value = kContinuous1;
  rear.supportedEnumValues = std::vector<int64_t>{kOff, kMist, kInterval1, kContinuous1};
  d.config.areaConfigs = {front, rear};
  RawPropValues off{};
  off.int32Values = {kOff};
  d.initialAreaValues[kFront] = off;
  d.initialAreaValues[kRear] = off;
  initStaticConfig(&d, 1U);
}

void HondaQuickcontrolModule::wiperObserve(const VehiclePropValue &value) {
  if (value.value.int32Values.empty()) {
    return;
  }
  for (int i = 0; i < kRawCount; ++i) {
    if (kRawSignal[i] != value.prop) {
      continue;
    }
    std::lock_guard<std::mutex> lock(mWiperMutex);
    const int32_t raw = value.value.int32Values[0];
    mWiperRaw[i] = raw;
    if (mWiperLogged[i] != raw) {
      mWiperLogged[i] = raw;
      char line[64];
      (void)std::snprintf(line, sizeof(line), "%s = %d", kRawName[i], raw);
      emitSpecLog(line);
    }
    publishWipers();
    return;
  }
}

void HondaQuickcontrolModule::publishWipers() {
  const int32_t *r = mWiperRaw;
  for (int area = 0; area < 2; ++area) {
    int32_t next = INT_MIN;  // INT_MIN: keep the last value
    bool outside = false;
    if (area == 0) {
      if (r[kMaint] == 1 || r[kMaint] == 3) {
        next = kService;
      } else if (r[kMaint] > 3) {
        outside = true;
      } else if (r[kFrSw] == 0) {
        next = kOff;
      } else if (r[kFrSw] == 1 && intervalLevel(r[kFrIntvol]) != 0) {
        next = intervalLevel(r[kFrIntvol]);
      } else if (r[kFrSw] >= 0 && (r[kFrSw] != 1 || r[kFrIntvol] >= 0)) {
        outside = true;  // LO / HI, or an interval the sheet does not list
      }
    } else if (r[kRrSw] == 0 || r[kRrSw] == 1 || r[kRrSw] == 2) {
      static constexpr int32_t kRearValue[3] = {kOff, kInterval1, kContinuous1};
      next = kRearValue[r[kRrSw]];
    } else if (r[kRrSw] >= 0) {
      outside = true;  // the wash positions
    }
    if (next != INT_MIN) {
      mWiperValue[area] = next;
    }
    const bool removed = r[area == 0 ? kFrEquip : kRrEquip] == 0;
    const bool refused = area == 0 && mServiceRequested && (r[kMaint] == 2 || r[kMaint] == 3);
    const PropStatus status =
        removed || outside || refused ? PropStatus::UNAVAILABLE : PropStatus::AVAILABLE;
    if (mWiperShown[area] == static_cast<int>(status) && mWiperShownValue[area] == mWiperValue[area]) {
      continue;
    }
    const bool wasAvailable = mWiperShown[area] == static_cast<int>(PropStatus::AVAILABLE);
    mWiperShown[area] = static_cast<int>(status);
    mWiperShownValue[area] = mWiperValue[area];
    const int32_t areaId = area == 0 ? kFront : kRear;
    setStatus(kWipers, areaId, status);
    VehiclePropValue v{};
    v.prop = kWipers;
    v.areaId = areaId;
    v.value.int32Values = {mWiperValue[area]};
    v.status = statusFor(status);
    (void)writeAndNotify(v);
    if (wasAvailable && status != PropStatus::AVAILABLE) {
      notifyPropertyError(kWipers, areaId, StatusCode::NOT_AVAILABLE);
    }
  }
}

bool HondaQuickcontrolModule::wiperGet(const VehiclePropValue &request, VehiclePropValue *out,
                                       StatusCode *status) {
  if (request.prop != kWipers) {
    return false;
  }
  const int area = areaIndex(request.areaId);
  if (area < 0) {
    *status = StatusCode::INVALID_ARG;
    return true;
  }
  std::lock_guard<std::mutex> lock(mWiperMutex);
  out->prop = kWipers;
  out->areaId = request.areaId;
  out->value.int32Values = {mWiperValue[area]};
  out->status = statusFor(mWiperShown[area] < 0 ? PropStatus::NOT_INITIALIZED
                                                 : static_cast<PropStatus>(mWiperShown[area]));
  *status = StatusCode::OK;
  return true;
}

StatusCode HondaQuickcontrolModule::wiperWrite(const VehiclePropValue &value) {
  const int area = areaIndex(value.areaId);
  if (area < 0 || value.value.int32Values.empty()) {
    return StatusCode::INVALID_ARG;
  }
  const int32_t want = value.value.int32Values[0];
  HondaWritePlan plan;
  plan.frameId = kFrame;
  bool mist = false;
  if (area == 0) {
    if (want == kOff) {
      plan.fields = {{kOutFrSw, 0}, {kOutMaint, 0}};
    } else if (want == kMist) {
      return StatusCode::NOT_AVAILABLE;
    } else if (want >= kInterval1 && want < kInterval1 + 5) {
      plan.fields = {{kOutFrSw, 1}, {kOutIntvol, kIntvolFor[want - kInterval1]}};
    } else if (want == kService) {
      plan.fields = {{kOutMaint, 1}};
    } else {
      return StatusCode::INVALID_ARG;
    }
  } else if (want == kOff) {
    plan.fields = {{kOutRrWash, 0}, {kOutRrSw, 0}};
  } else if (want == kMist) {
    plan.fields = {{kOutRrWash, 1}};
    mist = true;
  } else if (want == kInterval1 || want == kContinuous1) {
    plan.fields = {{kOutRrSw, want == kInterval1 ? 1 : 2}};
  } else {
    return StatusCode::INVALID_ARG;
  }
  std::lock_guard<std::mutex> lock(mWiperMutex);
  if (mWiperShown[area] == static_cast<int>(PropStatus::UNAVAILABLE)) {
    return StatusCode::NOT_AVAILABLE;
  }
  {
    std::lock_guard<std::mutex> tx(mTxMutex);
    const bool hold = !mWiperHeld[area];
    if (hold) {
      holdOperable(kOperable, true);
    }
    const StatusCode sent = transmitMulti(plan);
    if (sent != StatusCode::OK) {
      if (hold) {
        releaseOperable(kOperable, true);
      }
      return sent;
    }
    mWiperHeld[area] = true;
  }
  for (const HondaWriteField &f : plan.fields) {
    char line[64];
    (void)std::snprintf(line, sizeof(line), "%s = %d", outName(f.signalId), f.raw);
    emitSpecLog(line);
  }
  emitSpecLog("NAVI_SW_OPR_STATUS_0CD9ADCA = 1");
  if (area == 0) {
    mServiceRequested = want == kService;
    publishWipers();
  }
  const uint32_t gen = ++mWiperGen[area];
  scheduleKeyed(releaseKey(area), mist ? kMistMs : kHoldMs,
                [this, area, gen] { wiperRelease(area, gen); });
  return StatusCode::OK;
}

void HondaQuickcontrolModule::wiperRelease(int area, uint32_t gen) {
  std::lock_guard<std::mutex> lock(mWiperMutex);
  if (mWiperGen[area] != gen) {
    return;  // written again since; that write's release is armed
  }
  std::lock_guard<std::mutex> tx(mTxMutex);
  if (area == 1) {
    // A rear MIST ends; any other rear field is left as written.
    HondaWritePlan plan;
    plan.frameId = kFrame;
    plan.fields = {{kOutRrWash, 0}};
    (void)transmitMulti(plan);
  }
  releaseOperable(kOperable, true);
  mWiperHeld[area] = false;
  emitSpecLog("NAVI_SW_OPR_STATUS_0CD9ADCA = 0");
}

}  // namespace modules
}  // namespace oem
}  // namespace honda

