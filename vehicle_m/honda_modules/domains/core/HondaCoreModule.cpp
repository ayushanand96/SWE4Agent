/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaCoreModule — core domain module for the
 * Panasonic vehicle_m VHAL.
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-CORE_Common)_r1.01_JA_EN.xlsx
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
#define LOG_TAG "HondaCoreModule"

#include "HondaCoreModule.h"
#include "DefaultConfigHondaCore.h"

#include <algorithm>
#include <cstdio>

// HAPPI Common "Log output": the Error level when an error occurs.
#if defined(__ANDROID__)
#include <log/log.h>
#define HONDA_CORE_ERROR(tag, msg) \
    ((void)__android_log_print(ANDROID_LOG_ERROR, (tag), "%s", (msg)))
#else
#define HONDA_CORE_ERROR(tag, msg) ((void)std::fprintf(stderr, "E/%s: %s\n", (tag), (msg)))
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {

// HAPPI "Expected Log Output" rows: the RAW value on a change; the reads
// lead with the property's status.
constexpr LogOutput kLog_HONDA_CORE_TM_DISPLAYED_GEAR[] = {
    {"HONDA_CORE_TM_DISPLAYED_GEAR(s=%d, v=%x)", 0, true, true},
};
constexpr LogOutput kLog_HONDA_CORE_EAT_TRANS_SPEED[] = {
    {"HONDA_CORE_EAT_TRANS_SPEED(s=%d, v=%x)", 0, true, true},
};
constexpr LogOutput kLog_HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION[] = {
    {"HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION(s=%d, v=%x)", 0, true, true},
};
constexpr LogOutput kLog_HONDA_CORE_NAVI_SW_OPR_STATUS[] = {
    {"HONDA_CORE_NAVI_SW_OPR_STATUS(v=%d)", 0, false},
};
constexpr LogOutput kLog_HONDA_CORE_NAVI_STATUS[] = {
    {"HONDA_CORE_NAVI_STATUS(v=%d)", 0, false},
};
constexpr LogOutput kLog_HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS[] = {
    {"HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS(v=%d)", 0, false},
};
constexpr LogOutput kLog_HONDA_CORE_NAVI_SW_OPR_MIR_STATUS[] = {
    {"HONDA_CORE_NAVI_SW_OPR_MIR_STATUS(v=%d)", 0, false},
};
constexpr LogOutput kLog_HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS[] = {
    {"HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS(v=%d)", 0, false},
};
constexpr LogOutput kLog_HONDA_CORE_NAVI_SW_OPR_PTG_STATUS[] = {
    {"HONDA_CORE_NAVI_SW_OPR_PTG_STATUS(v=%d)", 0, false},
};
// TM_DISPLAYED_GEAR 0 (all lights off) does not update the action-window
// copy of the shift position (CORE_Common r1.01).
constexpr int32_t kIgnoredExitActionGear[] = {0};

// CID operable states the sheet sends on NAVI_0CD9ADAA / 0CD9ADAB /
// 0CD9ADC8, frames no CAN master has: a write is stored, not sent.
constexpr int32_t kNoFrameWrites[] = {
    static_cast<int32_t>(0x21705904), // HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS
    static_cast<int32_t>(0x21705905), // HONDA_CORE_NAVI_SW_OPR_MIR_STATUS
    static_cast<int32_t>(0x21705906), // HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS
};

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x21405902), // HONDA_CORE_TM_DISPLAYED_GEAR
    static_cast<int32_t>(0x21405903), // HONDA_CORE_EAT_TRANS_SPEED
    static_cast<int32_t>(0x21405908), // HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION
    static_cast<int32_t>(0x21705900), // HONDA_CORE_NAVI_SW_OPR_STATUS
    static_cast<int32_t>(0x21705901), // HONDA_CORE_NAVI_STATUS
    static_cast<int32_t>(0x21705904), // HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS
    static_cast<int32_t>(0x21705905), // HONDA_CORE_NAVI_SW_OPR_MIR_STATUS
    static_cast<int32_t>(0x21705906), // HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS
    static_cast<int32_t>(0x21705907), // HONDA_CORE_NAVI_SW_OPR_PTG_STATUS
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
      b.propId = static_cast<int32_t>(0x21405902);
      b.name = "HONDA_CORE_TM_DISPLAYED_GEAR";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CORE_TM_DISPLAYED_GEAR;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_TM_DISPLAYED_GEAR) / sizeof(kLog_HONDA_CORE_TM_DISPLAYED_GEAR[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      // HAPPI Common CANMsgInterruptionDef: 2000 ms without the frame.
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405903);
      b.name = "HONDA_CORE_EAT_TRANS_SPEED";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CORE_EAT_TRANS_SPEED;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_EAT_TRANS_SPEED) / sizeof(kLog_HONDA_CORE_EAT_TRANS_SPEED[0]);
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      // HAPPI Common CANMsgInterruptionDef: 2000 ms without the frame.
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21405908);
      b.name = "HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION";
      b.transport = Transport::CAN_SIGNAL;
      b.logOutputs = kLog_HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION) /
          sizeof(kLog_HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION[0]);
      b.ignoredRaws = kIgnoredExitActionGear;
      b.ignoredRawCount = 1U;
      b.initialValue = -1;
      b.powerBehavior = PowerBehavior::RETAIN_PREVIOUS;
      b.onInputOutOfRange = ErrorAction::IGNORE;
      b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
      b.onDeviceError = ErrorAction::DISCARD;
      // HAPPI Common CANMsgInterruptionDef: 2000 ms without the frame.
      b.commLossMs = 2000;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x21705900);
      b.name = "HONDA_CORE_NAVI_SW_OPR_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_HONDA_CORE_NAVI_SW_OPR_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_STATUS) /
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_STATUS[0]);
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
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
      b.propId = static_cast<int32_t>(0x21705901);
      b.name = "HONDA_CORE_NAVI_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_HONDA_CORE_NAVI_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_NAVI_STATUS) / sizeof(kLog_HONDA_CORE_NAVI_STATUS[0]);
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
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
      b.propId = static_cast<int32_t>(0x21705904);
      b.name = "HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS) /
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS[0]);
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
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
      b.propId = static_cast<int32_t>(0x21705905);
      b.name = "HONDA_CORE_NAVI_SW_OPR_MIR_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CORE_NAVI_SW_OPR_MIR_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_MIR_STATUS) /
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_MIR_STATUS[0]);
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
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
      b.propId = static_cast<int32_t>(0x21705906);
      b.name = "HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS";
      b.transport = Transport::IPC_OTHER;
      b.logOutputs = kLog_HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS) /
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS[0]);
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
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
      b.propId = static_cast<int32_t>(0x21705907);
      b.name = "HONDA_CORE_NAVI_SW_OPR_PTG_STATUS";
      b.transport = Transport::CAN_SIGNAL;
      b.sendInitialAtStart = true;
      b.logOutputs = kLog_HONDA_CORE_NAVI_SW_OPR_PTG_STATUS;
      b.logOutputCount =
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_PTG_STATUS) /
          sizeof(kLog_HONDA_CORE_NAVI_SW_OPR_PTG_STATUS[0]);
      b.hasRange = true;
      b.minValue = 0;
      b.maxValue = 1;
      b.initialValue = 0;
      b.initialByteValues = {0};
      b.expectedByteValueCount = 1U; // payload length per KHE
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

HondaCoreModule::HondaCoreModule(::honda::oem::VehiclePropertyStore *propStore,
                                 ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaCoreModule::~HondaCoreModule() = default;

bool HondaCoreModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId);
}

void HondaCoreModule::onCreate() {
  // Register this domain's property configs + initial values with the
  // VehiclePropertyStore (base initStaticConfig), then seed the Honda
  // semantics table. Registration is first-writer-wins — the base
  // skips a prop the store already holds — so domain modules must be
  // registered ahead of the honda_all_porp stopgap for this to own
  // its slice.
  initStaticConfig(kHondaConfigCore, kHondaConfigCoreCount);
  seedBindings(kBindings, kBindingCount);
  for (int32_t propId : kNoFrameWrites) {
    char line[112];
    (void)std::snprintf(line, sizeof(line),
                        "%s: no 26M frame carries it; writes are stored, not sent",
                        binding(propId)->name);
    HONDA_CORE_ERROR(logTag(), line);
  }
}

VehiclePropValuePtr HondaCoreModule::get(const VehiclePropValue &request,
                                         StatusCode *outStatus) {
  return handleGet(request, outStatus);
}

StatusCode HondaCoreModule::set(const VehiclePropValue &value) {
  return handleSet(value);
}

bool HondaCoreModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  return handleInbound(value);
}

} // namespace modules
} // namespace oem
} // namespace honda
