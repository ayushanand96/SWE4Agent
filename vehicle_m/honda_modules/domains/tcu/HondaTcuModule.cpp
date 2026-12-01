/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaTcuModule — tcu domain module for the
 * Panasonic Honda VHAL.
 *
 * Source: HAPPIDesignSpecification(TCU)_r4.00_JA_EN.xlsx
 * Generated: 2026-09-10T15:36:36.603721+00:00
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
#define LOG_TAG "HondaTcuModule"

#include "HondaTcuModule.h"
#include "DefaultConfigHondaTcu.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {
// HONDA_ECL_CANCELDISP_REQ value table (2 wire enumerants)
constexpr ValueTableEntry kVt_HONDA_ECL_CANCELDISP_REQ[] = {
    {0, 0}, // No display request
    {1, 1}, // Display requested
};
// HONDA_ECL_CANCELDISP_REQ — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_ECL_CANCELDISP_REQ[] = {
    {"HONDA_ECL_CANCELDISP_REQ = %02X", 0, true},
};
// HONDA_TCU_TEL_MUTE — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_TCU_TEL_MUTE[] = {
    {"HONDA_TCU_TEL_MUTE = %02X", 0, true},
};

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21403012), // HONDA_ECL_CANCELDISP_REQ
    static_cast<int32_t>(0x21703011), // HONDA_TCU_TEL_MUTE
};
constexpr std::size_t kManagedIdCount =
    sizeof(kManagedIds) / sizeof(kManagedIds[0]);

const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21403012);
      b.name = "HONDA_ECL_CANCELDISP_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_ECL_CANCELDISP_REQ;
      b.valueTableCount = sizeof(kVt_HONDA_ECL_CANCELDISP_REQ) /
                          sizeof(kVt_HONDA_ECL_CANCELDISP_REQ[0]);
      b.logOutputs = kLog_HONDA_ECL_CANCELDISP_REQ;
      b.logOutputCount = sizeof(kLog_HONDA_ECL_CANCELDISP_REQ) /
                         sizeof(kLog_HONDA_ECL_CANCELDISP_REQ[0]);
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21703011);
      b.name = "HONDA_TCU_TEL_MUTE";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_TCU_TEL_MUTE;
      b.logOutputCount =
          sizeof(kLog_HONDA_TCU_TEL_MUTE) / sizeof(kLog_HONDA_TCU_TEL_MUTE[0]);
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaTcuModule::HondaTcuModule(::honda::oem::VehiclePropertyStore *propStore,
                               ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaTcuModule::~HondaTcuModule() = default;

bool HondaTcuModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaTcuModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigTcu, kHondaConfigTcuCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaTcuModule::get(const VehiclePropValue &request,
                                        StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaTcuModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaTcuModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda
