/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaTelematicsModule — telematics domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source: HAPPIDesignSpecification(VehicleProperty)_r2.03_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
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
// wins because liblog's definition is #ifndef-guarded. The #undef keeps
// a build that pre-defines LOG_TAG on the command line from tripping
// -Werror on the redefinition (Panasonic's vehicle_m build does).
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaTelematicsModule"

#include "HondaTelematicsModule.h"
#include "DefaultConfigHondaTelematics.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kSrsLossMs = 2000;  // HAPPI Common CANMsgInterruptionDef

// HONDA_SRS_COLLISION: BYTES[0..4] from the 1-bit SRS_039 signals
// SRS_CDS_FRONT, _SIDE, _REAR, _ROLLOVER and SRS_AIRBAG_DEPLOY, received
// under these input ids (module_input_signals.csv). Each byte is the bit
// as received, and 0x04 in every byte while SRS_039 is interrupted.
constexpr int32_t kCollision = 0x21703200;
constexpr int32_t kCollisionInputs[] = {0x2140F390, 0x2140F391, 0x2140F392,
                                        0x2140F393, 0x2140F394};
constexpr std::size_t kCollisionCount =
    sizeof(kCollisionInputs) / sizeof(kCollisionInputs[0]);
constexpr uint8_t kCollisionLost = 0x04;

int collisionIndex(int32_t signalId) {
  for (std::size_t i = 0; i < kCollisionCount; ++i) {
    if (kCollisionInputs[i] == signalId) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21203202), // HONDA_SRS_FAILURE
    static_cast<int32_t>(0x21413201), // HONDA_EDR_VMAX
    static_cast<int32_t>(0x21703200), // HONDA_SRS_COLLISION
    static_cast<int32_t>(0x21703203), // HONDA_BELT_STATUS
    static_cast<int32_t>(0x21703204), // HONDA_SRS_PS_OCCUPIED
};
constexpr std::size_t kManagedIdCount =
    sizeof(kManagedIds) / sizeof(kManagedIds[0]);

// Constant table, built once at static initialisation — every lambda
// below runs before main(). Excluded from the line gate because the
// std::vector initialisers give gcov an exception-cleanup landing pad
// on each lambda's closing line that no test can execute.
// GCOVR_EXCL_START
const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21203202);
      b.name = "HONDA_SRS_FAILURE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      // SRS_039 SRS_FAILURE; TRUE while SRS_039 is interrupted.
      b.commLossMs = kSrsLossMs;
      b.hasLossValue = true;
      b.lossValue = 1;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21413201);
      b.name = "HONDA_EDR_VMAX";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {0, 0, 0, 0};
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703200);
      b.name = "HONDA_SRS_COLLISION";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0, 0, 0, 0, 0};
      b.expectedByteValueCount = 5U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703203);
      b.name = "HONDA_BELT_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0, 0};
      b.expectedByteValueCount = 2U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::RETAIN_PREVIOUS;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703204);
      b.name = "HONDA_SRS_PS_OCCUPIED";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaTelematicsModule::HondaTelematicsModule(
    ::honda::oem::VehiclePropertyStore *propStore,
    ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaTelematicsModule::~HondaTelematicsModule() = default;

bool HondaTelematicsModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         collisionIndex(propId) >= 0;
}

void HondaTelematicsModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigTelematics, kHondaConfigTelematicsCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaTelematicsModule::get(const VehiclePropValue &request,
                                               StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaTelematicsModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaTelematicsModule::setPropertyFromVehicle(
    const VehiclePropValue &value) {
  const int index = collisionIndex(value.prop);
  if (index < 0) {
    return handleInbound(value);
  }
  if (value.value.int32Values.empty()) {
    return false;
  }
  VehiclePropValue update{};
  update.prop = kCollision;
  update.timestamp = value.timestamp;
  {
    std::lock_guard<std::mutex> lock(mCollisionMutex);
    if (mCollision.empty()) {
      mCollision.assign(kCollisionCount, 0);
    }
    mCollision[static_cast<std::size_t>(index)] =
        static_cast<uint8_t>(value.value.int32Values[0] != 0 ? 1 : 0);
    update.value.byteValues = mCollision;
    const uint32_t gen = ++mCollisionGen;
    scheduleKeyed(kCollision, kSrsLossMs, [this, gen] { collisionLost(gen); });
  }
  setStatus(kCollision, 0, PropStatus::AVAILABLE);
  return publishInbound(update) == StatusCode::OK;
}

void HondaTelematicsModule::collisionLost(uint32_t gen) {
  VehiclePropValue lost{};
  lost.prop = kCollision;
  {
    std::lock_guard<std::mutex> lock(mCollisionMutex);
    if (gen != mCollisionGen) {
      return;  // received since
    }
    mCollision.assign(kCollisionCount, kCollisionLost);
    lost.value.byteValues = mCollision;
  }
  emitSpecLog("HONDA_SRS_COLLISION: SRS_039 not received: communication interrupted");
  lost.status = ::honda::oem::VehiclePropertyStatus::ERROR;
  setStatus(kCollision, 0, PropStatus::ERROR_COMM);
  (void)writeAndNotify(lost);
  notifyPropertyError(kCollision, 0, StatusCode::NOT_AVAILABLE);
}

} // namespace modules
} // namespace oem
} // namespace honda

