/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaMscModule — msc domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-MSC_Vehicle_settings)_r1.03_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
 *
 * In this tree: only the properties of integration/reports/
 * sheet-audit-20261121.md that no other module serves (honda_all_porp
 * registered them with no behaviour); the rest of the generated module is
 * left out.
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
#define LOG_TAG "HondaMscModule"

#include "HondaMscModule.h"
#include "DefaultConfigHondaMsc.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21405800), // HONDA_CUSTOMIZE_MSC_MEMORY
    static_cast<int32_t>(0x21405801), // HONDA_CUSTOMIZE_MSC_MEMORY_SET
    static_cast<int32_t>(0x21405802), // HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING
    static_cast<int32_t>(0x21405803), // HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING_SET
    static_cast<int32_t>(
        0x21405804), // HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP
    static_cast<int32_t>(
        0x21405805), // HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP_SET
    static_cast<int32_t>(
        0x21405806), // HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA
    static_cast<int32_t>(
        0x21405807), // HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA_SET
    static_cast<int32_t>(0x21405810), // HONDA_CUSTOMIZE_MSC_MASG_SPEED
    static_cast<int32_t>(0x21405811), // HONDA_CUSTOMIZE_MSC_MASG_SPEED_SET
    static_cast<int32_t>(0x21405812), // HONDA_CUSTOMIZE_MSC_MASG_TIME
    static_cast<int32_t>(0x21405813), // HONDA_CUSTOMIZE_MSC_MASG_TIME_SET
    static_cast<int32_t>(0x21405814), // HONDA_CUSTOMIZE_MSC_MASG_INT
    static_cast<int32_t>(0x21405815), // HONDA_CUSTOMIZE_MSC_MASG_INT_SET
    static_cast<int32_t>(0x21405816), // HONDA_CUSTOMIZE_SEAT_DIRECTION
    static_cast<int32_t>(0x21405817), // HONDA_CUSTOMIZE_SEAT_DIRECTION_SET
    static_cast<int32_t>(0x21405818), // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION
    static_cast<int32_t>(
        0x21405819), // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION_SET
    static_cast<int32_t>(0x21415808), // HONDA_CUSTOMIZE_MSC_ALL_SETING
    static_cast<int32_t>(0x21415809), // HONDA_CUSTOMIZE_MSC_ALL_SETING_SET
    static_cast<int32_t>(0x2141580A), // HONDA_MSC_C_DPMSENTRY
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
      b.propId = static_cast<int32_t>(0x21405800);
      b.name = "HONDA_CUSTOMIZE_MSC_MEMORY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405801);
      b.name = "HONDA_CUSTOMIZE_MSC_MEMORY_SET";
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
      b.propId = static_cast<int32_t>(0x21405802);
      b.name = "HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405803);
      b.name = "HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING_SET";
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
      b.propId = static_cast<int32_t>(0x21405804);
      b.name = "HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405805);
      b.name = "HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP_SET";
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
      b.propId = static_cast<int32_t>(0x21405806);
      b.name = "HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405807);
      b.name = "HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA_SET";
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
      b.propId = static_cast<int32_t>(0x21405810);
      b.name = "HONDA_CUSTOMIZE_MSC_MASG_SPEED";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405811);
      b.name = "HONDA_CUSTOMIZE_MSC_MASG_SPEED_SET";
      b.transport = Transport::SETTING_GCC;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405812);
      b.name = "HONDA_CUSTOMIZE_MSC_MASG_TIME";
      b.transport = Transport::SETTING_GCC;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405813);
      b.name = "HONDA_CUSTOMIZE_MSC_MASG_TIME_SET";
      b.transport = Transport::SETTING_GCC;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405814);
      b.name = "HONDA_CUSTOMIZE_MSC_MASG_INT";
      b.transport = Transport::SETTING_GCC;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405815);
      b.name = "HONDA_CUSTOMIZE_MSC_MASG_INT_SET";
      b.transport = Transport::SETTING_GCC;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405816);
      b.name = "HONDA_CUSTOMIZE_SEAT_DIRECTION";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405817);
      b.name = "HONDA_CUSTOMIZE_SEAT_DIRECTION_SET";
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
      b.propId = static_cast<int32_t>(0x21405818);
      b.name = "HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405819);
      b.name = "HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION_SET";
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
      b.propId = static_cast<int32_t>(0x21415808);
      b.name = "HONDA_CUSTOMIZE_MSC_ALL_SETING";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21415809);
      b.name = "HONDA_CUSTOMIZE_MSC_ALL_SETING_SET";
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
      b.propId = static_cast<int32_t>(0x2141580A);
      b.name = "HONDA_MSC_C_DPMSENTRY";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = -1;
      // Element count from Honda's reference VHAL (KHE); apps index into it.
      b.initialInt32Values = {-1, -1};
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaMscModule::HondaMscModule(::honda::oem::VehiclePropertyStore *propStore,
                               ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaMscModule::~HondaMscModule() = default;

bool HondaMscModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaMscModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigMsc, kHondaConfigMscCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaMscModule::get(const VehiclePropValue &request,
                                        StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaMscModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaMscModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda

