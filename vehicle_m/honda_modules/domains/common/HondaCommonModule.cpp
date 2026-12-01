/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaCommonModule — common domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source:
 * HAPPIDesignSpecification(VendorVehicleProperty-Common(HPA))_r2.04_JA_EN.xlsx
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
#define LOG_TAG "HondaCommonModule"

#include "HondaCommonModule.h"
#include "DefaultConfigHondaCommon.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {
// HONDA_C_RAIN value table (3 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_C_RAIN[] = {
    {0, 0},     // OFF (No raindrop detection)
    {1, 1},     // ON (Raindrop detection is enabled)
    {255, 255}, // Invalid value
};
// HONDA_C_FRWIPMTR_2 value table (2 wire enumerants)
// { raw wire value, property value } — NOT always identity; see
// configs/honda_value_conversions.csv. rawFromMeaning() returns the FIRST
// row matching a property value, so where the sheet maps two raw values
// onto one property value the first row listed is the one transmitted.
constexpr ValueTableEntry kVt_HONDA_C_FRWIPMTR_2[] = {
    {0, 0},     // OFF
    {1, 1},     // LO operation
    {2, 2},     // HI operation
    {255, 255}, // Invalid value
};
// HONDA_C_RAIN — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_C_RAIN[] = {
    {"C_RAIN = %d", 0, false},
};
// HONDA_C_FRWIPMTR_2 — HAPPI "Expected Log Output" (1 row),
// RAW wire value from int32Values[valueIndex], logged on change only.
constexpr LogOutput kLog_HONDA_C_FRWIPMTR_2[] = {
    {"C_FRWIPMTR = %d", 0, false},
};

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2140B020), // HONDA_C_RAIN
    static_cast<int32_t>(0x2140B021), // HONDA_C_FRWIPMTR_2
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
      b.propId = static_cast<int32_t>(0x2140B020);
      b.name = "HONDA_C_RAIN";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_C_RAIN;
      b.valueTableCount =
          sizeof(kVt_HONDA_C_RAIN) / sizeof(kVt_HONDA_C_RAIN[0]);
      b.logOutputs = kLog_HONDA_C_RAIN;
      b.logOutputCount =
          sizeof(kLog_HONDA_C_RAIN) / sizeof(kLog_HONDA_C_RAIN[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B021);
      b.name = "HONDA_C_FRWIPMTR_2";
      b.transport = Transport::CAN_SIGNAL;
      b.valueTable = kVt_HONDA_C_FRWIPMTR_2;
      b.valueTableCount =
          sizeof(kVt_HONDA_C_FRWIPMTR_2) / sizeof(kVt_HONDA_C_FRWIPMTR_2[0]);
      b.logOutputs = kLog_HONDA_C_FRWIPMTR_2;
      b.logOutputCount =
          sizeof(kLog_HONDA_C_FRWIPMTR_2) / sizeof(kLog_HONDA_C_FRWIPMTR_2[0]);
      b.initialValue = 255;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.commLossMs = 2000;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaCommonModule::HondaCommonModule(
    ::honda::oem::VehiclePropertyStore *propStore,
    ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaCommonModule::~HondaCommonModule() = default;

bool HondaCommonModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaCommonModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigCommon, kHondaConfigCommonCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaCommonModule::get(const VehiclePropValue &request,
                                           StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaCommonModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaCommonModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda

