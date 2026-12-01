/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaBinding.h — the per-property SEMANTICS record carried by each
 * Honda domain module (HONDA-DOMAIN-MODULES-LLD §3.1, §7).
 *
 * The old daemon's SignalBinding carried both wire geometry and
 * semantics. On the Panasonic base it splits:
 *   - canId / byte / bit layout  → signalconf_honda.xml (Panasonic
 *     OemVehicleDataParser owns all bit packing)
 *   - propId / areaId / changeMode / min / max / initial value
 *     → ConfigDeclaration, registered in the module's onCreate()
 *   - value table / scale / dependency / power behaviour / error
 *     actions → THIS record (the module's mBindings)
 *
 * No CAN geometry belongs here.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

// Property availability, evaluated by the judge_* status logic and the
// power gate. Mirrors the daemon's PropStatus semantics.
enum class PropStatus : int32_t {
    AVAILABLE = 0,        // readable, value within range
    NOT_INITIALIZED = 1,  // no value seen since boot / reset
    UNAVAILABLE = 2,      // gated off (power / dependency / variant)
    ERROR_COMM = 3,       // communication error class fired
    ERROR_DEVICE = 4,     // device error class fired
};

// What happens to the value across power transitions (R12 default map).
// Vocabulary mirrors the HAPPI daemon.powerBehavior.behaviorAfterColdStart
// actions verbatim so generated bindings carry the spec value unmapped.
enum class PowerBehavior : int32_t {
    NO_ACTION = 0,          // keep the running value across the transition
    USE_INITIAL_VALUE = 1,  // re-seed initialValue on cold start
    AVAILABLE_IMMEDIATELY = 2,  // usable before BOOT_COMPLETED
    SEND_INITIAL_ON_BUS = 3,    // TX the initial value once the bus is up
    REINITIALIZE_BUS = 4,       // bus-level re-init sequence
    RETAIN_PREVIOUS = 5,        // restore the last persisted value
    SET_UNAVAILABLE = 6,        // report UNAVAILABLE until full power
};

// What the module does when a per-property error class fires.
// Vocabulary mirrors HAPPI daemon.errorBehavior.behaviorOn* actions
// verbatim (same enum names the generated daemon used).
enum class ErrorAction : int32_t {
    UNKNOWN = 0,            // spec ambiguous — treated as RETAIN_PREVIOUS
    RETAIN_PREVIOUS = 1,    // keep last good value
    USE_INITIAL_VALUE = 2,  // seed initialValue again
    REJECT_WITH_ERROR = 3,  // flip PropStatus and reject
    SET_UNAVAILABLE = 4,    // flip PropStatus UNAVAILABLE
    DISCARD = 5,            // drop the offending input
    IGNORE = 6,             // spec says not applicable
    NO_ACTION = 7,          // explicit no-op
};

// Which Tier-1 transport carries this property to/from the vehicle. Set
// by the generator from the HAPPI transport classification — drives how
// set() routes. None of the IPC kinds is CAN-encoded.
enum class Transport : int32_t {
    CAN_SIGNAL = 0,   // DBC frame/signal → DataParser + vehiclehald + libCan
    SETTING_GCC = 1,  // vehicle setting → GCC Item Number, category 0x70
    IPC_OTHER = 2,    // power / lifecycle and no-binding properties → store
                      // publish + change event; HondaVehicleHalIpc sends
                      // the power messages over the Domain Manager
    IPC_SOMEIP = 3,   // store publish + change event; VehicleCore relays
                      // it over SOME/IP (the generic 0xF000-0xFFFF STRING
                      // properties and the sheets that name a ServiceID)
    IPC_METER = 4,    // internal communication with the METER unit → store
                      // publish + change event, and the value is sent over
                      // the inter-VM link (HondaMeterSink.h)
};

// One raw ⇄ meaning pair of a property's value table.
struct ValueTableEntry {
    int32_t raw;      // wire-side enumerant (decoded by the DataParser)
    int32_t meaning;  // VHAL-side enumerant exposed to CarService
};

// One "Expected Log Output" line of the HAPPI sheet, e.g. the HVAC
// sheet's `C_FRFAN_AC = %u` or the QuickControl sheet's
// `ELM_LIGHT_CHANGE_MODE(s=%d, v=%x)`.
//
// `format` is the whole line with the signal name already baked in. It
// is generated from the spec and is guaranteed by the generator to
// carry EXACTLY ONE integer conversion for the value (%d %i %u %x %X %o,
// optional flags/width, no length modifier), preceded by a `%d` for the
// status when `withStatus` is set, and no other '%'. Rows of any other
// shape (%s prose rows, %f, free text) are dropped at generation time.
//
// Values logged are RAW wire values (pre value-table), per the spec
// sheets. Emission is on-change only; see HondaModuleBase::logSpecOutputs.
struct LogOutput {
    const char* format = nullptr;
    // Which int32Values[] element supplies the value. Defaults to the
    // row's position in the sheet; overridden when the sheet spells out
    // "(VEC[n])". Out-of-range indices are skipped at runtime.
    uint8_t valueIndex = 0;
    // Conversion is u/x/X/o → the argument must be passed as unsigned.
    bool isUnsigned = false;
    // The line starts with the property's published status
    // (VehiclePropertyStatus: 0 AVAILABLE, 1 UNAVAILABLE, 2 ERROR).
    bool withStatus = false;
};

// One read signal of a property with areas, where the area follows the
// steering side. The signal's index= in signalconf.xml picks the row.
struct HondaAreaRoute {
    int32_t index;
    int32_t rightHandArea;  // driver on the right, or the side unknown
    int32_t leftHandArea;
};

// Gate this property on another property's current value
// (former checkDependency of the <Domain>PropertyHandler).
struct Dependency {
    bool active = false;
    int32_t propId = 0;
    int32_t areaId = 0;
    int32_t requiredValue = 0;
};

// The per-property semantics record. Seeded from a static generated
// table in onCreate(); read-only afterwards (lock-free access).
// What a write does beyond sending its value, from the sequence the HAPPI
// Communication specifications sheet names for the property.
enum class RequestSequence : uint8_t {
    NONE = 0,
    SETTING,       // hold requestResponsePropId until it equals the request
                   // or requestTimeoutMs passes; send its value back while idle
    PUSH,          // wait for requestResponsePropId to change, or
                   // requestTimeoutMs, then send no operation
    TIMED_RETURN,  // send no operation requestTimeoutMs after the request
    CONTINUOUS,    // a pulse (kHondaWriteReverts); a repeat restarts it, a
                   // different value inside it is ignored, 0 ends it
    PULSE,         // a pulse (kHondaWriteReverts); any write restarts it
    LR_SELECT,     // operable up for requestTimeoutMs after each write; at
                   // start the steering side (1: L, 2: R) is sent, and the
                   // value is kept across resume
    HOLD_REPEAT,   // IPC_METER operation vector: while element 0 is 2 (held)
                   // the value goes to the Meter again every
                   // requestTimeoutMs, until a write with another element 0
};

// The valid range of one element of a received value. Outside it the
// value is limited to the range when clamp is set; otherwise the element
// keeps its last value. Either way an error is logged.
struct HondaReadRange {
    int32_t min = 0;
    int32_t max = 0;
    bool clamp = false;
};

// One element of a written vector: its range, and the log row (the text
// before ": <value>") for a value outside it.
struct HondaWriteCheck {
    int32_t min = 0;
    int32_t max = 0;
    const char* outOfRangeLog = nullptr;
};

struct HondaBinding {
    int32_t propId = 0;
    const char* name = nullptr;  // HAPPI property name (logging / dump)

    // Linear conversion applied after the value table (physical = raw *
    // scale + offset). Identity by default.
    float scale = 1.0f;
    float offset = 0.0f;

    // Optional enum mapping (nullptr = pass-through).
    const ValueTableEntry* valueTable = nullptr;
    std::size_t valueTableCount = 0;

    // HAPPI "Expected Log Output" rows for this property (nullptr = the
    // sheet declares none, or every row was prose).
    const LogOutput* logOutputs = nullptr;
    std::size_t logOutputCount = 0;

    // Optional range for writes: a value outside it is refused when
    // onInputOutOfRange is DISCARD, clamped (R08) otherwise.
    bool hasRange = false;
    int32_t minValue = 0;
    int32_t maxValue = 0;
    // Received values: one range per element, from element 0 (nullptr =
    // none; an element past the end has none).
    const HondaReadRange* readRanges = nullptr;
    std::size_t readRangeCount = 0U;
    // A write must carry writeCheckCount int32 values (else writeSizeLog
    // with the count it carried), each within its check (else that
    // check's log with the value); otherwise it is refused (INVALID_ARG),
    // neither stored nor sent. nullptr = no checks.
    const HondaWriteCheck* writeChecks = nullptr;
    std::size_t writeCheckCount = 0U;
    const char* writeSizeLog = nullptr;
    // Kept across +B off: an accepted write is saved to the persistent
    // store, restorePersisted() publishes what is kept at start, and an
    // IPC_METER property is sent to the Meter again when its link comes up.
    bool persisted = false;

    // Scalar initial value — INT32 / BOOLEAN, and element [0] of a
    // vector when the vector fields below are empty.
    int32_t initialValue = 0;

    // INT32_VEC: the WHOLE initial vector, sized from Honda's reference
    // VHAL (KHE) by the generator. Honda's apps read these by index
    // (HONDA_HVAC_MODE[3], HONDA_HCS_HIP_STATE[6]); a one-element seed is
    // an ArrayIndexOutOfBounds in the app. Empty = scalar property, use
    // initialValue. An inbound update shorter than this vector is widened
    // to it (handleInbound), so the published length never shrinks.
    std::vector<int32_t> initialInt32Values{};
    // BYTES: the whole initial payload. Empty = not a BYTES property.
    std::vector<uint8_t> initialByteValues{};
    // BYTES: an inbound value must carry exactly this many bytes or it is
    // dropped. 0 = binding is not on the BYTES path.
    std::size_t expectedByteValueCount = 0U;
    // INT32 / INT32_VEC: when non-zero an inbound value must carry exactly
    // this many elements or it is dropped. 0 = no size validation
    // (CAN-decoded values arrive one signal at a time, so most bindings
    // leave this 0 and rely on widening instead).
    std::size_t expectedInt32ValueCount = 0U;

    Transport transport = Transport::CAN_SIGNAL;
    Dependency dependency{};
    PowerBehavior powerBehavior = PowerBehavior::NO_ACTION;
    ErrorAction onInputOutOfRange = ErrorAction::UNKNOWN;
    ErrorAction onCommunicationError = ErrorAction::UNKNOWN;
    ErrorAction onDeviceError = ErrorAction::UNKNOWN;

    RequestSequence request = RequestSequence::NONE;
    // SETTING, PUSH: the read property whose element responseElement
    // answers the request. 0 = none; PUSH then waits out requestTimeoutMs.
    int32_t requestResponsePropId = 0;
    int32_t responseElement = 0;
    int32_t requestTimeoutMs = 0;
    // A write property whose initial value is sent at cold start and again
    // at resume, once the module's first received frame shows the vehicle
    // link is up, and retried until it is sent. A persisted property sends
    // the value the store holds instead, which is the kept one.
    bool sendInitialAtStart = false;
    // CID operable status signal: 1 while a request runs, sent before it.
    // 0 = the property has none.
    int32_t operableSignalId = 0;
    // A second CID operable status signal, raised and dropped with the
    // first. 0 = none.
    int32_t operableSignalId2 = 0;
    // SETTING, a two-element write: element 1 picks the one operable
    // signal its request raises, 0 operableSignalId and 1
    // operableSignalId2, instead of raising both.
    bool operableByElement1 = false;
    // The read property whose reception shows the opposite ECU is there.
    // Nothing received for monitorTimeoutMs is an interruption: the
    // operable signal drops and a running pulse ends. 0 = not monitored.
    int32_t monitorPropId = 0;
    int32_t monitorTimeoutMs = 0;
    // SETTING: while requestResponsePropId is interrupted, send the
    // initial value on the request signal.
    bool interruptionDefault = false;
    // SETTING: while requestResponsePropId is interrupted, send again the
    // value last sent on the request signal. PUSH: a push pending when the
    // interruption starts stays on the request signal until its timeout
    // returns it to no-operation; with no push pending nothing is sent.
    // A pending TIMED_RETURN always runs to its timer.
    bool interruptionPrevious = false;
    // SETTING: a request that times out with nothing received from
    // requestResponsePropId shows the response's initial value and sends
    // the initial value on the request signal. Without it the value shown
    // last stays and nothing is sent.
    bool noAnswerDefault = false;
    // A read property not received for commLossMs is interrupted: status
    // ERROR, the value onCommunicationError names, and onPropertySetError.
    // The next reception makes it AVAILABLE again. 0 = not monitored.
    int32_t commLossMs = 0;
    // A property read per area: each read signal's index picks its row
    // and the steering side picks the area, where the value is stored as
    // a scalar. Each area has its own status, UNAVAILABLE until its
    // signal arrives, and its own commLossMs timer.
    const HondaAreaRoute* areaRoutes = nullptr;
    std::size_t areaRouteCount = 0U;
    // Raw values a reception carries that are not a change of the
    // property: the last value stands, and the reception still counts for
    // the communication-loss timer.
    const int32_t* ignoredRaws = nullptr;
    std::size_t ignoredRawCount = 0U;
    // Status UNAVAILABLE until the first frame of the property arrives.
    bool unavailableUntilReceived = false;
    // Reflected only while IG1 is ON (HAPPI Common "IG1 judgment
    // processing"). At IG1 OFF the property takes its initial value and
    // its cold-start status, interruption is no longer judged, and what
    // arrives is dropped until IG1 is ON again. A write to such a property
    // is not reflected while IG1 is OFF.
    bool ig1Gated = false;
    // A write property the HAL does not transmit: the written vector is
    // stored and published again as this read property, AVAILABLE.
    int32_t mirrorPropId = 0;
    // At most one property event per refreshMs for a received value,
    // carrying the latest one (VEEAP: "refresh this Vehicle Property every
    // 100 ms, and enter the latest information at that time"). A change
    // after a quiet period is published at once; the ones that follow
    // within refreshMs are stored as they arrive and published together
    // when it ends. A communication loss or IG1 OFF publishes at once and
    // drops what was waiting. 0 = every change.
    int32_t refreshMs = 0;
    // A second signal carrying this property's value from another ECU
    // (VEEAP BIM/BIS: PADAS or EADAS). The first of the two received after
    // start feeds the property until the next start; frames of the other
    // are dropped and do not restart communication-loss judgment. 0 = one
    // source.
    int32_t altSignalId = 0;
    // CAN_SIGNAL: a second signal that carries the same value, in another
    // frame (HONDA_CUSTOMIZE_DEFAULT_REQ on BCAN and FCAN). 0 = none.
    int32_t extraSignalId = 0;
    // CAN_SIGNAL: the value also goes to the METER unit over the Meter link.
    bool alsoToMeter = false;
    // CAN_SIGNAL: properties of one group write the same signal, which
    // carries the OR of their values, whichever module owns them
    // (METER_CUSTOM_STATUS_C2: IN_CUSTOM_MODE_F and HVAC_IN_CUSTOM_MODE).
    // 0 = none.
    int32_t orGroup = 0;
    // A BYTES property of one byte made of this many 0/1 signals, at
    // signal indexes 0 to anyOfSignals - 1 (HONDA_DOOR_OPEN_STATE): 0 while
    // every signal reads 0, 1 when any reads 1, and the initial byte while
    // any signal is not received or is interrupted ("if even one CAN signal
    // is interrupted, it is regarded as interrupted"). Each signal has its
    // own communication-loss judgment. 0 = not such a property.
    int32_t anyOfSignals = 0;
    // The value shown on communication loss when it is not the initial
    // value (HONDA_IGNITION_STATE: ON before any data, OFF on loss).
    bool hasLossValue = false;
    int32_t lossValue = 0;
    // A received value is taken only once it has arrived this many times
    // in a row; until then the value taken last stands. After a
    // communication loss the count starts again. 0 = every reception.
    int32_t confirmCount = 0;
    // A change of this read to resetOnRaw sets the write property
    // resetPropId back to its initial value and sends it. 0 = none.
    int32_t resetPropId = 0;
    int32_t resetOnRaw = 0;
    // Element 0 is a bit-OR of the frames that are interrupted:
    // elementFrame[i] is the bit of the frame that feeds element i, or -1
    // for element 0 and for an element no frame feeds. Each frame has its
    // own commLossMs timer; on its loss its bit is set and only its
    // elements take their initial value. The property is ERROR when every
    // frame it has received is lost.
    const int8_t* elementFrame = nullptr;
    std::size_t elementFrameCount = 0U;
    int32_t errorFrameCount = 0;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
