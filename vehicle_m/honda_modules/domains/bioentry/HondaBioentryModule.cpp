/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaBioentryModule — bioentry domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source: HAPPIDesignSpecification(BioEntry)_r1.02_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
 *
 * In this tree: only the properties of integration/reports/
 * sheet-audit-20261121.md and sheet-audit-20261121b.md that no other module
 * serves (honda_all_porp registered them with no behaviour); the rest of
 * the generated module is left out.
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
#define LOG_TAG "HondaBioentryModule"

#include "HondaBioentryModule.h"
#include "DefaultConfigHondaBioentry.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2140B200), // HONDA_BIOENT_WACL_AUTH_STATUS
    static_cast<int32_t>(0x2140B201), // HONDA_BIOENT_WACL_SW_DISP_REQ
    static_cast<int32_t>(0x2140B202), // HONDA_BIOENT_DISPLAY_STATUS
    static_cast<int32_t>(0x2140B203), // HONDA_BIOENT_NAVI_REG_MODE
    static_cast<int32_t>(0x2140B206), // HONDA_BIOENT_NAVI_PIN_ENABLE
    static_cast<int32_t>(0x2140B209), // HONDA_NAVI_DISPLAY_STATUS_RES
    static_cast<int32_t>(0x2140B20A), // HONDA_NAVI_DR_WACL_SW
    static_cast<int32_t>(0x2140B20B), // HONDA_NAVI_DR_WACL_CANCEL_SW
    static_cast<int32_t>(0x2141B204), // HONDA_BIOENT_NAVI_INTERFACE
    static_cast<int32_t>(0x2141B205), // HONDA_BIOENT_NAVI_CONTROLLER
    static_cast<int32_t>(0x2141B207), // HONDA_BIOENT_NAVI_PIN_INTERFACE
    static_cast<int32_t>(0x2141B208), // HONDA_NAVI_BIOENT_INTERFACE
    static_cast<int32_t>(0x2141B20C), // HONDA_NAVI_BIOENT_AUTH_MANAGER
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
      b.propId = static_cast<int32_t>(0x2140B200);
      b.name = "HONDA_BIOENT_WACL_AUTH_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B201);
      b.name = "HONDA_BIOENT_WACL_SW_DISP_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B202);
      b.name = "HONDA_BIOENT_DISPLAY_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B203);
      b.name = "HONDA_BIOENT_NAVI_REG_MODE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B206);
      b.name = "HONDA_BIOENT_NAVI_PIN_ENABLE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B209);
      b.name = "HONDA_NAVI_DISPLAY_STATUS_RES";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B20A);
      b.name = "HONDA_NAVI_DR_WACL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B20B);
      b.name = "HONDA_NAVI_DR_WACL_CANCEL_SW";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B204);
      b.name = "HONDA_BIOENT_NAVI_INTERFACE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B205);
      b.name = "HONDA_BIOENT_NAVI_CONTROLLER";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B207);
      b.name = "HONDA_BIOENT_NAVI_PIN_INTERFACE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B208);
      b.name = "HONDA_NAVI_BIOENT_INTERFACE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B20C);
      b.name = "HONDA_NAVI_BIOENT_AUTH_MANAGER";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaBioentryModule::HondaBioentryModule(
    ::honda::oem::VehiclePropertyStore *propStore,
    ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaBioentryModule::~HondaBioentryModule() = default;

bool HondaBioentryModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaBioentryModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigBioentry, kHondaConfigBioentryCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaBioentryModule::get(const VehiclePropValue &request,
                                             StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaBioentryModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaBioentryModule::setPropertyFromVehicle(
    const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda

