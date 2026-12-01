/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaMvcModule — mvc domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-MVC_Vehicle_settings)_r1.05_JA_EN.xlsx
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
#define LOG_TAG "HondaMvcModule"

#include "HondaMvcModule.h"
#include "DefaultConfigHondaMvc.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21700E00), // HONDA_CUSTOMIZE_APS_AUTO_EPB
    static_cast<int32_t>(0x21700E01), // HONDA_CUSTOMIZE_APS_AUTO_EPB_SET
    static_cast<int32_t>(0x21700E02), // HONDA_CUSTOMIZE_APS_DETECT_SOUND
    static_cast<int32_t>(0x21700E03), // HONDA_CUSTOMIZE_APS_DETECT_SOUND_SET
    static_cast<int32_t>(0x21700E04), // HONDA_CUSTOMIZE_APS_MEMORY_DELE
    static_cast<int32_t>(0x21700E05), // HONDA_CUSTOMIZE_APS_MEMORY_DELE_SET
    static_cast<int32_t>(0x21700E06), // HONDA_CUSTOMIZE_APS_MEMORY_INVALID
    static_cast<int32_t>(0x21700E07), // HONDA_CUSTOMIZE_MVC_CUSTOMIZE_VALID
    static_cast<int32_t>(0x21700E09), // HONDA_CUSTOMIZE_MVC_TRAILER_CALIB_REQ
    static_cast<int32_t>(0x21700E0A), // HONDA_CUSTOMIZE_MVC_TRAILER_SETDISP
    static_cast<int32_t>(0x21700E0B), // HONDA_CUSTOMIZE_MVC_DISP_STATUS
    static_cast<int32_t>(0x21700E0C), // HONDA_CUSTOMIZE_MVC_LANGUAGE_SET
    static_cast<int32_t>(0x21700E0D), // HONDA_CUSTOMIZE_APS_RECOMMEND
    static_cast<int32_t>(0x21700E0E), // HONDA_CUSTOMIZE_APS_START_REQ
    static_cast<int32_t>(0x21700E0F), // HONDA_CUSTOMIZE_MVC_SCMS_FAILURE
    static_cast<int32_t>(0x21700E10), // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK_SET
    static_cast<int32_t>(0x21700E11), // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK
    static_cast<int32_t>(0x21700E12), // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE_SET
    static_cast<int32_t>(0x21700E13), // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE
    static_cast<int32_t>(
        0x21700E14), // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL_SET
    static_cast<int32_t>(
        0x21700E15), // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL
    static_cast<int32_t>(
        0x21700E16), // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK_SET
    static_cast<int32_t>(0x21700E17), // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK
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
      b.propId = static_cast<int32_t>(0x21700E00);
      b.name = "HONDA_CUSTOMIZE_APS_AUTO_EPB";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E01);
      b.name = "HONDA_CUSTOMIZE_APS_AUTO_EPB_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E02);
      b.name = "HONDA_CUSTOMIZE_APS_DETECT_SOUND";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E03);
      b.name = "HONDA_CUSTOMIZE_APS_DETECT_SOUND_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E04);
      b.name = "HONDA_CUSTOMIZE_APS_MEMORY_DELE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E05);
      b.name = "HONDA_CUSTOMIZE_APS_MEMORY_DELE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E06);
      b.name = "HONDA_CUSTOMIZE_APS_MEMORY_INVALID";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E07);
      b.name = "HONDA_CUSTOMIZE_MVC_CUSTOMIZE_VALID";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E09);
      b.name = "HONDA_CUSTOMIZE_MVC_TRAILER_CALIB_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E0A);
      b.name = "HONDA_CUSTOMIZE_MVC_TRAILER_SETDISP";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E0B);
      b.name = "HONDA_CUSTOMIZE_MVC_DISP_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E0C);
      b.name = "HONDA_CUSTOMIZE_MVC_LANGUAGE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::REINITIALIZE_BUS;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E0D);
      b.name = "HONDA_CUSTOMIZE_APS_RECOMMEND";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E0E);
      b.name = "HONDA_CUSTOMIZE_APS_START_REQ";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E0F);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_FAILURE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E10);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E11);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E12);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E13);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E14);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E15);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E16);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::REJECT_WITH_ERROR;
      b.onDeviceError = ErrorAction::REJECT_WITH_ERROR;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21700E17);
      b.name = "HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 255;
      b.initialByteValues = {255};
      b.expectedByteValueCount = 1U; // payload length per KHE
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

HondaMvcModule::HondaMvcModule(::honda::oem::VehiclePropertyStore *propStore,
                               ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaMvcModule::~HondaMvcModule() = default;

bool HondaMvcModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaMvcModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigMvc, kHondaConfigMvcCount);
  seedBindings(kBindings, kBindingCount);
}

VehiclePropValuePtr HondaMvcModule::get(const VehiclePropValue &request,
                                        StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaMvcModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaMvcModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda

