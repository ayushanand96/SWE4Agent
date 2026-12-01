/*
 * Maintained by hand from the generator's output: it also carries
 * HONDA_BACKUP_INITIALIZE_FLAG (Backup r2.01), which the generator places
 * in the OtherECU module.
 *
 * HondaBootshutdownModule — bootshutdown domain module for the
 * Panasonic Honda VHAL.
 *
 * Source: HAPPI設計仕様書(Boot_Shutdown)_r4.08_JA_EN.xlsx
 * Generated: 2026-07-18T13:19:46.224085+00:00
 *
 * Data tables below are derived from the HAPPI spec:
 *   kManagedIds  — this module's disjoint vendor propId slice
 *   kBindings    — per-property semantics (value table, initial value,
 *                  power behaviour, error actions). No CAN geometry —
 *                  that is signalconf_honda.xml, owned by the Panasonic
 *                  DataParser.
 *   kLog_*       — the sheets' "Expected Log Output" rows. Emitted at
 *                  Info through standard Android logging (liblog) with
 *                  the RAW wire value, only when the value changes
 *                  (HondaModuleBase::logSpecOutputs).
 * Regenerate with the code generator after re-parsing specs; do not
 * hand-edit. Domain-specific rule bodies (judge_* specials, R03
 * confirmation) belong in a non-generated subclass (Generation Gap).
 */
// LOG_TAG must be defined BEFORE any include. Panasonic's
// function/system/ipc/utils/Logger.h builds its tag with
// std::string("<" LOG_TAG ">"), and liblog's <log/log.h> defines
// LOG_TAG as NULL (__null) when it is still unset — which turns that
// concatenation into a syntax error ("expected ')'"). Defining it here
// wins because liblog's definition is #ifndef-guarded.
#define LOG_TAG "HondaBootshutdownModule"

#include "HondaBootshutdownModule.h"
#include "DefaultConfigHondaBootshutdown.h"
#include <algorithm>
#include <honda/oem/modules/HondaPowerLogText.h>
#include "Logger.h"        // for APLOGI / APLOGW / APLOGE

// Pull Panasonic's APLOG* templates into our namespace scope
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGI;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGW;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGE;
using ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc::APLOGD;

namespace honda {
namespace oem {
namespace modules {
HondaBootshutdownModule* HondaBootshutdownModule::sInstance = nullptr;
namespace {

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21202100), // HONDA_BACKUP_INITIALIZE_FLAG
    static_cast<int32_t>(0x21414103), // HONDA_POWER_TIMER_EVENT
    static_cast<int32_t>(0x21414104), // HONDA_POWER_GUIDE_DISP
    static_cast<int32_t>(0x21414105), // HONDA_POWER_GUIDE_REQ
    static_cast<int32_t>(0x21414107), // HONDA_INTERNAL_STATE_REPORT
};
constexpr std::size_t kManagedIdCount =
    sizeof(kManagedIds) / sizeof(kManagedIds[0]);

const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21202100);
      b.name = "HONDA_BACKUP_INITIALIZE_FLAG";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 1;
      b.persisted = true;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21414103);
      b.name = "HONDA_POWER_TIMER_EVENT";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21414104);
      b.name = "HONDA_POWER_GUIDE_DISP";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 1;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21414105);
      b.name = "HONDA_POWER_GUIDE_REQ";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21414107);
      b.name = "HONDA_INTERNAL_STATE_REPORT";
      b.transport = Transport::IPC_OTHER;
      b.initialValue = -1;  // VehicleHondaInternalStateReport.UNKNOWN
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::IGNORE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
};
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace


HondaBootshutdownModule::HondaBootshutdownModule(
  ::honda::oem::VehiclePropertyStore* propStore,
  ::honda::oem::IVehicleHardware* vehicleHal)
: HondaModuleBase(propStore, vehicleHal) {
sInstance = this;
}

HondaBootshutdownModule::~HondaBootshutdownModule() {
backupFlagDestroyed();
if (sInstance == this) {
  sInstance = nullptr;
}
}

bool HondaBootshutdownModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaBootshutdownModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table.
  initStaticConfig(kHondaConfigBootshutdown, kHondaConfigBootshutdownCount);
  seedBindings(kBindings, kBindingCount);
  backupFlagCreated();
  
}


VehiclePropValuePtr HondaBootshutdownModule::get(const VehiclePropValue &request,
                                                 StatusCode *outStatus) {
  if (isBackupFlag(request.prop)) {
    return backupFlagGet(request, outStatus);
  }
  return handleGet(request, outStatus);
}

StatusCode HondaBootshutdownModule::set(const VehiclePropValue &value) {
  if (isBackupFlag(value.prop)) {
    return backupFlagSet(value);
  }
  if (value.prop == kLogPowerGuideReq) {
    // HAPPI "Expected Log Output", during property write.
    const std::string line = powerLogLine(value.prop, value.value.int32Values);
    if (!powerLogRepeated(line)) {
      emitSpecLog(line.c_str());
    }
  }
  return handleSet(value);
}

bool HondaBootshutdownModule::setPropertyFromVehicle(
    const VehiclePropValue &value) {
  const bool taken = handleInbound(value);
  if (taken && (value.prop == kLogInternalStateReport || value.prop == kLogPowerGuideDisp)) {
    // HAPPI "Expected Log Output", when the value changes.
    std::lock_guard<std::mutex> lock(mReportLogMutex);
    std::vector<int32_t>& logged =
        value.prop == kLogPowerGuideDisp ? mGuideDispLogged : mReportLogged;
    if (value.value.int32Values != logged) {
      logged = value.value.int32Values;
      emitSpecLog(powerLogLine(value.prop, logged).c_str());
    }
  }
  return taken;
}

bool HondaBootshutdownModule::publishPowerTimerEvent(const std::vector<int32_t>& slots)
{
    if (sInstance == nullptr) {
        ALOGE("HONDA_POWER_TIMER_EVENT: HondaBootshutdownModule is not registered");
        return false;
    }

    VehiclePropValue timerEv{};
    timerEv.prop = static_cast<int32_t>(0x21414103);
    timerEv.areaId = 0;
    timerEv.timestamp = android::elapsedRealtimeNano();
    timerEv.status =
            ::aidl::android::hardware::automotive::vehicle::
                    VehiclePropertyStatus::AVAILABLE;
    timerEv.value.int32Values = slots;

    sInstance->setStatus(timerEv.prop, timerEv.areaId, PropStatus::AVAILABLE);

    const StatusCode status = sInstance->writeAndNotify(timerEv);
    if (status != StatusCode::OK) {
        ALOGE("HONDA_POWER_TIMER_EVENT: store refused the value, status=%d",
              static_cast<int32_t>(status));
        return false;
    }
    return true;
}

} // namespace modules
} // namespace oem
} // namespace honda
