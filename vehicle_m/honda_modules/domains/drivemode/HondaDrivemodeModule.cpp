/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaDrivemodeModule.cpp — HAPPIDesignSpecifications(DriveMode) r1.10
 * for 26M: single pedal, creep, brake hold, HDC, VSA and the ADAS
 * customizations (integration/reports/drivemode-audit.md, D1-D4, R1-R7).
 * The binding tables are generated (HondaDrivemodeTables.inc).
 *
 * Sequences, by the base's request sequences:
 *   toggle switch       SETTING: the default from start, the received value
 *                       sent back while idle, a write held until the read
 *                       equals it or 1000 ms pass, the CID operable signal
 *                       NAVI_SW_OPR_STATUS_0CD9ADCA 1 meanwhile; the default
 *                       sent while the read is lost
 *   resident switch     the same with NAVI_SW_OPR_STATUS_RESIDENT_SW
 *   VSA switch          the same; element 1 of the write picks CID (0) or
 *                       the resident status (1). A write while one is
 *                       answered, or of the value already sent, is ignored.
 *   customizing         SETTING; the previous value sent while the read is
 *                       lost
 *   reduction step      TIMED_RETURN: the UP / DOWN request held 200 ms with
 *                       CID, then 0
 *   batch OFF           PUSH: back to 0 on the answer or after 1000 ms
 *   PS_BHOLD            a plain write, sent with NAVI_ABH_SETTING_REQ 1 in one
 *                       frame; the request back to 0 after one cycle
 *   SNP PS setting,     plain writes
 *   customizing flag
 * A request that times out with nothing received shows its read's
 * InitialValue and sends the write's (R3). A write is refused while its
 * read is interrupted (R5). Reads: 2000 ms without the signal is ERROR with
 * the InitialValue, or the last value where the sheet says so (R1).
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaDrivemodeModule"

#include "HondaDrivemodeModule.h"
#include "DefaultConfigHondaDrivemode.h"

#include <algorithm>
#include <mutex>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kRequestTimeoutMs = 1000;
constexpr int32_t kReductionHoldMs = 200;
constexpr int32_t kLossMs = 2000;
constexpr int32_t kCid = 0x21705900;       // NAVI_SW_OPR_STATUS_0CD9ADCA
constexpr int32_t kResident = 0x2141E09A;  // NAVI_SW_OPR_STATUS_RESIDENT_SW

constexpr int32_t kEsbSet = 0x21415109;     // HONDA_CORE_HPA_ESB_SET
constexpr int32_t kPreigSet = 0x2141510A;   // HONDA_CORE_HPA_SNP_PREIG_STATE_SET
constexpr int32_t kVsaSet = 0x21415117;     // HONDA_CORE_DA_VSA_CONFIG_SET
constexpr int32_t kPsBholdSet = 0x21405112; // HONDA_CORE_PS_BHOLD_SET
constexpr int32_t kAbhRequest = 0x214051A8; // HONDA_CORE_PS_ABH_SETTING_REQ
constexpr int32_t kStatusSet = 0x2140511E;  // HONDA_CUSTOM_STATUS_SET
constexpr int32_t kCdcReset = 0x2140518D;   // HONDA_CUSTOM_CDC_RESET
constexpr int32_t kStatusAda = 0x2140518C;  // HONDA_CUSTOM_STATUS_ADA_SET
constexpr int32_t kEpbSet = 0x2140F247;     // HONDA_CUSTOM_EPB_ONLYMODE_STATUS_SET
constexpr int32_t kEpbOut = 0x2140F357;     // IVI_EPB_ONLYMODE_STATUS

// NAVI_0B45BA58: the vector writes' frame, and its cycle.
constexpr int32_t kNaviFrame = 0x0B45BA58;
constexpr int32_t kNaviCycleMs = 40;
constexpr int64_t kAbhPulseKey = 1;

// Set while set() hands a PS_BHOLD_SET write to the base, so the write and
// NAVI_ABH_SETTING_REQ = 1 go out in one frame (<-Seq PS_BHOLD@O34). Per
// thread: a start value sent from another thread is a plain write.
thread_local bool tAbhWithRequest = false;
thread_local bool tAbhRequestSent = false;

// The fields of the vector writes, 0 for an element with no 26M signal.
constexpr int32_t kEsbSignals[] = {0x21415109, 0x2141E097};
constexpr int32_t kPreigSignals[] = {0x2141510A, 0x2141E098, 0x2141E099, 0};

// This module's input signals (module_input_signals.csv) and the element
// each fills.
struct InputTarget {
  int32_t signal;
  int32_t propId;
  int32_t element;
};
constexpr InputTarget kInputs[] = {
    {0x2140F350, 0x21415111, 1},  // BRK_MID_REQ_BHOLD_EPB_OP_INFO -> POPUP_STATUS_BHOLD
    {0x2140F351, 0x21415111, 2},  // BRK_MID_REQ_BHOLD_APPLY_BRAKE
    {0x2140F352, 0x21415111, 3},  // BRK_WARN_STATUS_BHOLD
    {0x2140F353, 0x21415111, 4},  // BRK_MID_REQ_BHOLD_MISOP_GUIDE2
    {0x2140F354, 0x214051AC, 0},  // VSA_MID_REQUEST_IDS
    {0x2140F355, 0x214051AD, 0},  // PARKSR_LSAEB_STATUS_TRAILINH
    {0x2140F356, 0x2140F246, 0},  // EPB_PKB_ONLYMODE_STATUS -> EPB_ONLYMODE_STATUS
    {0x2140F358, 0x21405139, 0},  // E_BSI_FAIL_LAMP_ON -> ADAS_BSI_FAIL (EADAS)
    {0x2140F359, 0x214051AA, 0},  // E_BSI_SYSTEM_FAIL -> ADAS_BSI_SYSTEM_FAIL (EADAS)
};

const InputTarget *inputOf(int32_t signal) {
  for (const InputTarget &t : kInputs) {
    if (t.signal == signal) {
      return &t;
    }
  }
  return nullptr;
}

#include "HondaDrivemodeTables.inc"

}  // namespace

HondaDrivemodeModule::HondaDrivemodeModule(::honda::oem::VehiclePropertyStore *propStore,
                                           ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}

HondaDrivemodeModule::~HondaDrivemodeModule() {
  // Stop the timer threads while this class is alive: the PS_BHOLD pulse
  // runs on one.
  mRequestTimer.reset();
  mRevertTimer.reset();
}

bool HondaDrivemodeModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         inputOf(propId) != nullptr;
}

void HondaDrivemodeModule::onCreate() {
  initStaticConfig(kHondaConfigDrivemode, kHondaConfigDrivemodeCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaDrivemodeModule::get(const VehiclePropValue &request,
                                              StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaDrivemodeModule::set(const VehiclePropValue &value) {
  const HondaBinding *b = binding(value.prop);
  if (b == nullptr) {
    return StatusCode::INVALID_ARG;
  }
  if (b->requestResponsePropId != 0 &&
      getStatus(b->requestResponsePropId, 0) == PropStatus::ERROR_COMM) {
    return StatusCode::NOT_AVAILABLE;  // its read is interrupted
  }
  if (value.prop == kVsaSet) {
    if (!passesWriteChecks(*b, value)) {
      return StatusCode::INVALID_ARG;
    }
    // A write while the last one is answered, or of the value being sent,
    // is ignored (DA_VSA_CONFIG_SET!C24, <-Seq VSA switch@A62).
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const RequestState &st = mRequests[kVsaSet];
    if (st.pending || (st.haveSent && st.sent == value.value.int32Values[0])) {
      return StatusCode::OK;
    }
  }
  tAbhWithRequest = value.prop == kPsBholdSet;
  tAbhRequestSent = false;
  const StatusCode result = handleSet(value);
  tAbhWithRequest = false;
  if (tAbhRequestSent) {  // the 1 is on the wire, whatever else failed
    endSettingRequestAfterOneCycle();
  }
  return result;
}

bool HondaDrivemodeModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

bool HondaDrivemodeModule::signalTarget(int32_t signalId, SignalTarget *out) {
  const InputTarget *t = inputOf(signalId);
  if (t == nullptr) {
    return HondaModuleBase::signalTarget(signalId, out);
  }
  *out = {t->propId, t->element};
  return true;
}

void HondaDrivemodeModule::endSettingRequestAfterOneCycle() {
  const HondaBinding *b = binding(kAbhRequest);
  scheduleKeyed(kAbhPulseKey, kNaviCycleMs, [this, b] {
    VehiclePropValue none{};
    none.prop = kAbhRequest;
    none.value.int32Values = {0};
    (void)sendValue(*b, none);
  });
}

void HondaDrivemodeModule::sendInitialFlags() {
  for (int32_t propId : {kStatusSet, kCdcReset}) {
    const HondaBinding *b = binding(propId);
    VehiclePropValue initial{};
    initial.prop = propId;
    initial.value.int32Values = {b->initialValue};
    if (sendValue(*b, initial) == StatusCode::OK) {
      (void)writeAndNotify(initial);
    }
  }
}

void HondaDrivemodeModule::onShutdownStart() { sendInitialFlags(); }

void HondaDrivemodeModule::resetAllProperties() {
  HondaModuleBase::resetAllProperties();
  sendInitialFlags();
}

StatusCode HondaDrivemodeModule::sendStatusAda(const HondaBinding &b,
                                               const VehiclePropValue &value) {
  VehiclePropValue outbound;
  int32_t raw = 0;
  if (!scalarOutbound(b, value, &outbound, &raw)) {
    return StatusCode::INVALID_ARG;
  }
  {
    std::lock_guard<std::mutex> lock(mStatusAdaMutex);
    const bool hold = raw == 1;
    if (hold != mStatusAdaHeld) {
      if (hold) {
        holdOperable(kStatusAda, false);
      } else {
        releaseOperable(kStatusAda, false);
      }
      mStatusAdaHeld = hold;
    }
  }
  logWrittenOutputs(b, value.areaId, {raw});
  return StatusCode::OK;
}

StatusCode HondaDrivemodeModule::sendValue(const HondaBinding &b,
                                           const VehiclePropValue &value) {
  if (b.propId == kPsBholdSet && tAbhWithRequest && !value.value.int32Values.empty()) {
    HondaWritePlan plan;
    plan.frameId = kNaviFrame;
    plan.fields = {{kPsBholdSet, value.value.int32Values[0]}, {kAbhRequest, 1}};
    {
      std::lock_guard<std::mutex> tx(mTxMutex);
      const StatusCode sent = transmitMulti(plan);
      if (sent != StatusCode::OK) {
        return sent;
      }
    }
    tAbhRequestSent = true;
    logWrittenOutputs(b, value.areaId, value.value.int32Values);
    return StatusCode::OK;
  }
  if (b.propId == kStatusAda) {
    return sendStatusAda(b, value);
  }
  if (b.propId == kEpbSet) {
    VehiclePropValue out = value;
    out.prop = kEpbOut;
    return HondaModuleBase::sendValue(b, out);
  }
  const int32_t *signals = nullptr;
  std::size_t count = 0U;
  if (b.propId == kEsbSet) {
    signals = kEsbSignals;
    count = sizeof(kEsbSignals) / sizeof(kEsbSignals[0]);
  } else if (b.propId == kPreigSet) {
    signals = kPreigSignals;
    count = sizeof(kPreigSignals) / sizeof(kPreigSignals[0]);
  } else {
    return HondaModuleBase::sendValue(b, value);
  }
  const std::vector<int32_t> &v = value.value.int32Values;
  HondaWritePlan plan;
  plan.frameId = kNaviFrame;
  std::size_t sentCount = 0U;  // the elements up to the last one sent
  for (std::size_t i = 0; i < count && i < v.size(); ++i) {
    if (signals[i] != 0) {
      plan.fields.push_back({signals[i], v[i]});
      sentCount = i + 1U;
    }
  }
  {
    std::lock_guard<std::mutex> tx(mTxMutex);
    const StatusCode sent = transmitMulti(plan);
    if (sent != StatusCode::OK) {
      return sent;
    }
  }
  logWrittenOutputs(b, value.areaId,
                 std::vector<int32_t>(v.begin(), v.begin() + static_cast<std::ptrdiff_t>(sentCount)));
  return StatusCode::OK;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
