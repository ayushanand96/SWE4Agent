/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaModuleBase.h — shared base of every Honda domain module
 * (HONDA-DOMAIN-MODULES-LLD §3.1). Derives Panasonic's
 * OemVehicleHalCommon and factors the machinery every domain needs, so
 * each Honda<Domain>Module is just data (kManagedIds / kConfigs /
 * kBindings) plus its rule bodies (judge_* / pre-post write hooks).
 *
 * The modules own NO threads and pack NO bits:
 *   - setPropertyFromVehicle runs on Panasonic's rx_canDaemonThread
 *   - get/set run on the PendingRequestHandler worker
 *   - R03/R11 timers run on Panasonic's RecurrentTimer
 *   - CAN geometry lives in signalconf_honda.xml (DataParser)
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>  // Panasonic vehicle_m base types

#include <honda/oem/modules/HondaBinding.h>
#include <honda/oem/modules/HondaOneShotTimer.h>
#include <honda/oem/modules/HondaRuleRegistry.h>
#include <honda/oem/modules/HondaWriteSignals.h>

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class IHondaMeterSink;
class IHondaPersistentStore;

class HondaModuleBase : public ::honda::oem::OemVehicleHalCommon {
public:
    // A PropStatus as the VehiclePropValue.status field states it.
    static VehiclePropertyStatus statusFor(PropStatus s);

    // Which component answers for a property on the WRITE and READ
    // paths. OemVehicleHal dispatches setValue() and getValue() on
    // isOwnedProperty() ALONE; only setPropertyFromVehicle() falls back
    // to isManagedProperty().
    //
    // A property no component claims is served by OemVehicleHalBase,
    // which claims everything and whose set() stores the value, fires
    // doHalEvent and returns OK without going near CAN. So a module that
    // answers isManagedProperty() has to answer this too, or nothing it
    // manages can ever be written to the bus.
    //
    // handleGet() answers reads the way OemVehicleHalBase::get() does, so
    // claiming a property costs its readers nothing.
    //
    // A read signal decoded under an id of its own (prop= in
    // signalconf.xml) belongs to the module that manages that property,
    // so that module claims it and handleInbound() merges it in.
    bool isOwnedProperty(int32_t propId) override {
        return isManagedProperty(propId) || ownsReadSignal(propId);
    }

    // The property and element a decoded signal fills, as signalconf.xml
    // states them with prop= and index=. False for a signal that carries
    // the property its id names and nothing more.
    struct SignalTarget {
        int32_t propId;
        int32_t element;
    };
    virtual bool signalTarget(int32_t signalId, SignalTarget* out);
    bool ownsReadSignal(int32_t signalId);

    // ---- multi-signal writes ------------------------------------------
    // A property that drives several fields of one frame. signal_data is
    // keyed by signal id within a frame, so each field is addressed by
    // its own id and carries its own value; kHondaWriteSignals says which
    // id carries what.
    struct HondaWriteField {
        int32_t signalId;
        int32_t raw;
    };
    struct HondaWritePlan {
        int32_t frameId = 0;
        // Zero the frame before the fields are written, which is what
        // "the previous CAN transmission data is cleared to 0" asks for.
        bool clearFrame = false;
        std::vector<HondaWriteField> fields;
    };

    static bool isMultiSignalWrite(int32_t propId);

    // The fields one set() puts on the wire. False = nothing may be
    // transmitted: an element the value does not carry, or a selector
    // the sheet does not list. An empty field list with clearFrame is a
    // valid plan — it releases every field of the frame.
    static bool planMultiWrite(int32_t propId,
                               const std::vector<int32_t>& elements,
                               HondaWritePlan* out);

    // How long after a write the property's fields go back to 0, or 0
    // for a property that holds its value (kHondaWriteReverts).
    static int32_t revertAfterMs(int32_t propId);
    // The plan that puts the property's fields back to 0: a cleared frame
    // for a property that clears, otherwise each of its signals at raw 0.
    // False = the property drives no write signals.
    static bool planRevert(int32_t propId, HondaWritePlan* out);

    // Put one field's raw into the member the encoder reads for that
    // signal's type. False = the raw does not fit the member.
    static bool encoderValueFor(int32_t signalId, int32_t raw,
                                VehiclePropValue* v);

    // ctor/dtor register/unregister with HondaPowerDispatcher so a
    // platform power transition fans out to every module (defined in the
    // .cpp to avoid a header cycle with the dispatcher).
    // Real tree: the FunctionStore hands every module the shared
    // VehiclePropertyStore + IVehicleHardware, exactly as Panasonic's
    // own modules receive them (e.g. OemVehicleHalCAN's ctor).
    HondaModuleBase(::honda::oem::VehiclePropertyStore* propStore,
                    ::honda::oem::IVehicleHardware* vehicleHal);

    ~HondaModuleBase() override;

    // Still abstract — each domain module supplies:
    //   getName()              → "honda_<domain>"
    //   isManagedProperty()    → binary search over its kManagedIds slice
    //   onCreate()             → initStaticConfig(kConfigs) + seedBindings(kBindings)
    //   get / set / setPropertyFromVehicle → the domain rule bodies

    // Power / reset reactions shared by all domains. Called by the ipc
    // module's dispatch at integration (VHAL-FULL-LLD §A8, §C7/C8).
    virtual void onPowerStateChanged(bool fullPower);
    virtual void resetAllProperties();  // R04 — SysCmm reset re-seed
    // CarService reported SHUTDOWN_START: the Android SoC is going to stop,
    // not to suspend, and the shutdown can no longer be cancelled. It
    // follows the VIP's PowerModeChangeReq (SYS3: the VIP is master of
    // PowerMode). Nothing by default.
    virtual void onShutdownStart() {}

    // ---- the METER unit, for Transport::IPC_METER properties ----------
    // The sink every module sends its IPC_METER writes to. nullptr
    // detaches. Not owned here.
    static void setMeterSink(IHondaMeterSink* sink);
    static IHondaMeterSink* meterSink();
    // A value the Meter sent: taken in as a decoded inbound value by the
    // module that manages the property. False = no module binds it as
    // IPC_METER, or the module refused it.
    static bool deliverFromMeter(const VehiclePropValue& value);
    // Where a CAN frame the Meter forwards goes, to be decoded with the
    // frames received from the bus. Empty detaches.
    using MeterFrameSink =
            std::function<bool(uint32_t canId, const std::vector<uint8_t>& data)>;
    static void setMeterFrameSink(MeterFrameSink sink);
    // False = no sink, an empty payload or one longer than a CAN FD frame,
    // or the sink refused it.
    static bool deliverFrameFromMeter(uint32_t canId, const std::vector<uint8_t>& data);
    // Where persisted bindings are kept across +B off. nullptr = nothing
    // is kept. Not owned here.
    static void setPersistentStore(IHondaPersistentStore* store);
    static IHondaPersistentStore* persistentStore();
    // The Meter link is up: each persisted IPC_METER property goes to the
    // Meter again with the value the store holds.
    void resendPersistedToMeter();

    // ---- IG1 (HAPPI Common "IG1 judgment processing") ------------------
    // IG1 as last reported by the Meter (kHondaIg1MeterPropId). Until the
    // first report it is unknown and nothing is gated; after it, a report
    // missing for the loss time is IG1 OFF. Each change is dispatched to
    // every module's onIg1Changed().
    static void reportIg1(bool on);
    static bool ig1Off();
    // The loss time; kHondaIg1LossMs unless set otherwise.
    static void setIg1LossMs(int32_t ms);
    // Back to unknown, with no loss timer armed.
    static void forgetIg1();
    // IG1 OFF: every ig1Gated property returns to its initial value and
    // cold-start status, with its interruption judgment stopped.
    virtual void onIg1Changed(bool on);

protected:
    // Shared value cache owned by Panasonic's OemVehicleHal; the base
    // keeps its copy private, so (like OemVehicleHalCAN) we hold our own.
    ::honda::oem::VehiclePropertyStore* mPropStore = nullptr;

    // ---- per-property state -------------------------------------------
    // Seeded once in onCreate(); read-only afterwards (lock-free).
    std::unordered_map<int32_t, HondaBinding> mBindings;
    // The former mPropStatus_<ident> atomics, keyed (propId << 32) | areaId.
    std::unordered_map<int64_t, std::atomic<PropStatus>> mStatus;

    // On-change state of the spec log rows, keyed statusKey(propId, areaId).
    // Both vectors are parallel to the binding's logOutputs table:
    // `seen` marks rows observed at least once (so the FIRST observation
    // always logs, including a first value of 0), `last` holds the value
    // that was logged. Touched from both the RX thread and the request
    // worker, hence mLogMutex.
    struct LogRowState {
        std::vector<int32_t> last;
        std::vector<int32_t> status;  // status logged, for withStatus rows
        std::vector<char> seen;
    };
    mutable std::mutex mLogMutex;
    std::unordered_map<int64_t, LogRowState> mLogState;
    std::string mLogTag;

    void seedBindings(const HondaBinding* table, std::size_t count);
    // Publishes what the persistent store keeps for each persisted binding
    // (and sends an IPC_METER one to the Meter). Called from onCreate()
    // once the configs are registered. A kept value of the wrong size or
    // outside the binding's write checks is not used: the initial value
    // stands.
    void restorePersisted();
    const HondaBinding* binding(int32_t propId) const;

    // ---- generic pipelines --------------------------------------------
    // Default read / write / inbound flows driven purely by the binding
    // table. Generated modules delegate here; domain-specific rule
    // bodies (judge_* specials, R03 confirmation cookies) override the
    // module methods and call these for the common path.
    VehiclePropValuePtr handleGet(const VehiclePropValue& request,
                                  StatusCode* outStatus);
    StatusCode handleSet(const VehiclePropValue& value);
    // The multi-signal branch of handleSet.
    StatusCode setMultiSignal(const HondaBinding& b, const VehiclePropValue& value);
    bool handleInbound(const VehiclePropValue& value);
    // handleInbound() for a value on the property's own signal id.
    bool receiveOwn(const VehiclePropValue& value);

    // ---- semantics helpers (former daemon handler machinery) ----------
    // raw (wire enumerant) → meaning (VHAL enumerant). False = raw not in table.
    bool applyValueTable(const HondaBinding& b, int32_t raw, int32_t* meaning) const;
    // meaning → raw, for the outbound (set) direction.
    bool rawFromMeaning(const HondaBinding& b, int32_t meaning, int32_t* raw) const;
    // Gate on another property's current value. True = write allowed.
    bool checkDependency(const HondaBinding& b) const;
    // R08 variant-aware clamp. Returns true if value was clamped.
    bool clampToRange(const HondaBinding& b, int32_t* value) const;
    // Fill `value.value` with the binding's initial value in the
    // property's own shape: the whole BYTES payload, the whole INT32_VEC
    // vector, or the scalar. Clears the other containers first so a
    // copied VehiclePropValue cannot carry another type's data.
    static void applyInitialValue(const HondaBinding& b, VehiclePropValue& value);

    // ---- Panasonic platform seams (virtual: the bodies bind to the
    // vehicle_m base) ----------------------------------------------------
    // Encode the typed (raw-wire) value to a CAN frame and transmit it —
    // delegates to OemVehicleHalCommon::set (ConvertVehiclePropValueToCanFrame
    // → write_CanData → store → doHalEvent). The module never packs bits.
    // Used only for Transport::CAN_SIGNAL properties.
    virtual StatusCode transmit(const VehiclePropValue& rawValue);
    // Encode every field of a multi-signal write into ONE frame and
    // transmit it once. Each field is encoded on its own and handed back
    // to the DataParser's held frame, which is how the fields accumulate.
    virtual StatusCode transmitMulti(const HondaWritePlan& plan);
    // Transmit a frame whose payload the caller builds whole: `data` replaces
    // the payload of the DataParser's held frame, whose id and length are
    // kept, and must be exactly that length.
    virtual StatusCode transmitFrameBytes(int32_t frameId, const std::vector<uint8_t>& data);
    // Transport::SETTING_GCC — write a vehicle setting as a GccWriteReq
    // item {Item Number, value} over category 0x70.
    virtual StatusCode transmitGcc(const VehiclePropValue& value);
    // Transport::IPC_OTHER and IPC_SOMEIP — publish the value to the store
    // and raise the change event. The peer reads it through CarService:
    // HondaVehicleHalIpc for the power and boot/shutdown messages it sends
    // over the Domain Manager, VehicleCore for the SOME/IP relay.
    virtual StatusCode routeViaIpc(const VehiclePropValue& value);
    // Transport::IPC_METER — the same publish, then the value goes to the
    // Meter sink, because the METER unit is in another VM and cannot
    // subscribe here.
    virtual StatusCode routeToMeter(const VehiclePropValue& value);
    // Write a decoded inbound value into VehiclePropertyStore and raise
    // the value-change event (store → DefaultVehicleHal → subscribers).
    virtual StatusCode writeAndNotify(const VehiclePropValue& value);
    // The store write of writeAndNotify() without the event.
    virtual StatusCode storeOnly(const VehiclePropValue& value);
    // The status a value received from the vehicle is published and
    // logged with; AVAILABLE unless a module holds the property otherwise.
    virtual PropStatus inboundStatus(const VehiclePropValue& value) const;
    // CLOCK_BOOTTIME in milliseconds.
    virtual int64_t nowMs() const;
    // Read a property's current value from the store (get + dependency gate).
    virtual bool readPeer(int32_t propId, int32_t areaId, int32_t* outValue) const;
    // The property's stored int32 vector; false when the store holds none.
    virtual bool readStoredInt32(int32_t propId, int32_t areaId,
                                 std::vector<int32_t>* out) const;
    // One decoded read signal → its element of the property's vector,
    // merged into what the store holds so the other elements keep the
    // values their own signals last carried. The value table and the
    // out-of-range action apply to element 0, which is what they
    // describe; other elements are stored as decoded.
    bool mergeReadSignal(const SignalTarget& rs, const VehiclePropValue& value);
    // True for a raw the binding's ignoredRaws list names.
    static bool ignoresRaw(const HondaBinding& b, int32_t raw);
    // The linear conversion of the binding (scale, offset) applied to a
    // received value after its value table.
    static int32_t convertInbound(const HondaBinding& b, int32_t meaning);
    // A write with mirrorPropId: store it and publish it as the mirror.
    StatusCode mirrorWrite(const HondaBinding& b, const VehiclePropValue& value);
    // A read signal of an elementFrame property: its frame's loss timer
    // restarts and its bit clears, then the signal merges as usual with
    // element 0 carrying the error bits.
    bool mergeFramedSignal(const HondaBinding& b, const SignalTarget& rs,
                           const VehiclePropValue& value);
    void errorFrameLost(int32_t propId, int32_t bit, uint32_t gen);
    // The error bits of the property from its frames' loss state. The
    // caller holds mRequestMutex.
    int32_t errorBitsLocked(const HondaBinding& b) const;
    static int64_t frameKey(int32_t propId, int32_t bit);
    // A read signal of an areaRoutes property → the area its route names
    // for the steering side, stored there as a scalar.
    bool mergeAreaSignal(const HondaBinding& b, const SignalTarget& rs,
                         const VehiclePropValue& value);
    // The area a route names: leftHandArea when the driver sits on the
    // left, rightHandArea otherwise, including when the side is unknown.
    int32_t routeArea(const HondaAreaRoute& route) const;
    // Per-property availability from the platform power state (R12).
    virtual bool gateByPower(const HondaBinding& b) const;
    // Arm an R03 write-confirmation timer on Panasonic's RecurrentTimer.
    virtual void armConfirmationTimer(int32_t propId, int32_t areaId,
                                      int64_t timeoutMs,
                                      std::function<void()> onTimeout);
    // Run fn once afterMs have passed with no further call for the same
    // property; a call inside the window replaces the pending one. The
    // pulse-shaped writes (kHondaWriteReverts) transmit their zero plan
    // through this. Runs on the module's own timer thread.
    virtual void scheduleRevert(int32_t propId, int32_t afterMs,
                                std::function<void()> fn);
    // Created on the first scheduleRevert; destroyed before the module,
    // so a pending callback never outlives it.
    std::unique_ptr<HondaOneShotTimer> mRevertTimer;
    // A frame is written from the request worker and from the timer
    // thread, and some frames by more than one module (SEAT and
    // QuickControl on NAVI_05FA6F55 / 05FA7055 / 11FA6E55); transmitMulti
    // is several parser calls, so no two writes may interleave on one
    // frame. One for every module. Held across the write, the generation
    // bump and the arm, so two presses cannot arm out of order.
    static std::mutex mTxMutex;
    // Per property, bumped on every pulse write. A revert carries the
    // generation it was armed with and does nothing if the property has
    // been written since — the timer pops an entry before it runs it,
    // and a press can land in that gap. Keyed by property, not frame:
    // two properties pulsing one frame each zero their own fields.
    std::unordered_map<int32_t, uint32_t> mPulseGen;
    // CONTINUOUS / PULSE: the value of the pulse in progress, by property;
    // absent when none is. Under mTxMutex.
    std::unordered_map<int32_t, std::vector<int32_t>> mPulseValue;

    // ---- request sequences (HondaBinding::request) ---------------------
    // The rest of handleSet() once the gates have passed: the value goes
    // out as the binding's transport carries it. Start values go out
    // through it too, so a module that carries a property its own way
    // overrides this rather than set().
    virtual StatusCode sendValue(const HondaBinding& b, const VehiclePropValue& value);
    // SETTING / PUSH: operable signal, send, then wait for the response
    // property or the timeout.
    StatusCode startRequest(const HondaBinding& b, const VehiclePropValue& value);
    // TIMED_RETURN: send, then no operation after requestTimeoutMs.
    StatusCode startTimedReturn(const HondaBinding& b, const VehiclePropValue& value);
    // LR_SELECT: operable signal and send; operable drops requestTimeoutMs
    // later, or at once on an interruption.
    StatusCode startLrSelect(const HondaBinding& b, const VehiclePropValue& value);
    // HOLD_REPEAT: send, and while held resend to the Meter.
    StatusCode startHoldRepeat(const HondaBinding& b, const VehiclePropValue& value);
    void repeatHeld(int32_t propId, uint32_t gen);
    // A non-STRING value as the transport takes it: element 0 clamped and
    // mapped to its raw, in the member the property's type names.
    bool scalarOutbound(const HondaBinding& b, const VehiclePropValue& value,
                        VehiclePropValue* out, int32_t* raw);
    // The Meter half of routeToMeter(), without the store publish.
    void sendToMeter(const VehiclePropValue& value);
    // A CAN_SIGNAL write: its own signal, then extraSignalId, then the
    // METER for alsoToMeter; an orGroup signal carries the group's OR.
    StatusCode transmitCan(const HondaBinding& b, VehiclePropValue outbound, int32_t raw);
    // Records raw for propId in group and returns the OR of the group.
    static int32_t orGroupValue(int32_t group, int32_t propId, int32_t raw);
    void requestTimedOut(int32_t propId, uint32_t gen);
    // HondaBinding::noAnswerDefault, at a SETTING timeout with nothing
    // received: the response shows its initial value and the request
    // signal carries the write's. Caller holds mRequestMutex.
    void noAnswer(const HondaBinding& b);
    // Cold start: an LR_SELECT property sends the steering side, retried
    // until the bus takes it or the property is written. The send waits
    // for the module's first received frame, which shows the vehicle
    // link is up; a frame written before that is held by the platform.
    void sendStartValue(int32_t propId, uint32_t gen, bool logged);
    void sendStartValues();
    // INFO_DRIVER_SEAT as an LR select value: 1 left, 2 right.
    bool steeringSide(int32_t* side) const;
    // A received element against the binding's readRanges: true with *raw
    // to apply (limited to the range when it clamps), false when the
    // element keeps its last value. Out of range is logged as an error.
    bool takeReadRange(const HondaBinding& b, std::size_t element, int32_t* raw) const;
    // A write against the binding's writeChecks, each failure logged.
    bool passesWriteChecks(const HondaBinding& b, const VehiclePropValue& value);
    // A read property's reception restarts its interruption timer
    // (commLossMs, or the monitorTimeoutMs of a write that watches it);
    // receptionLost() runs when nothing arrived in time.
    void restartReception(int32_t propId);
    void receptionLost(int32_t propId, uint32_t gen);
    // The same per area of an areaRoutes property, keyed by the signal
    // that feeds the area: status ERROR, the value onCommunicationError
    // names, and onPropertySetError for that area.
    void restartAreaReception(const HondaBinding& b, int32_t signalId, int32_t areaId);
    void areaReceptionLost(int32_t propId, int32_t areaId, int32_t signalId, uint32_t gen);
    // The writes answered by an interrupted property: a request in flight
    // ends, and an interruptionDefault property sends its initial value.
    void endRequestsOn(int32_t responsePropId);
    // onPropertySetError for a property, through the platform's
    // set-error callback.
    virtual void notifyPropertyError(int32_t propId, int32_t areaId, StatusCode code);
    // Ends a running pulse now: its zero plan, then the operable signal.
    // Caller holds mTxMutex.
    void endPulse(const HondaBinding& b);
    // The property's no-operation value: its initial value, or every
    // field at 0 for a multi-signal write.
    StatusCode sendNoOperation(const HondaBinding& b, const VehiclePropValue& like);
    // Every decoded inbound value is published through this. A value of a
    // property that answers a request in flight is held or completes it;
    // one that answers an idle SETTING property is also sent back on the
    // request signal. A value and status equal to the last event is
    // stored without an event, unless it ends a request.
    StatusCode publishInbound(const VehiclePropValue& value);
    // Holders of a CID operable status signal: 1 goes out with the first,
    // 0 when the last lets go. txHeld: the caller already holds mTxMutex.
    void holdOperable(int32_t signalId, bool txHeld);
    void releaseOperable(int32_t signalId, bool txHeld);
    // Both operable signals of a binding, the first raised first.
    void holdOperables(const HondaBinding& b, bool txHeld);
    void releaseOperables(const HondaBinding& b, bool txHeld);
    void sendOperable(int32_t signalId, int32_t raw);
    // The frame a signal id is defined in.
    virtual bool frameOfSignal(int32_t signalId, int32_t* frameId);
    // Run fn once afterMs have passed, unless the property is armed again
    // first. Request timeouts use it; runs on the module's timer thread.
    virtual void scheduleRequest(int32_t propId, int32_t afterMs,
                                 std::function<void()> fn);
    // The same with a key that is not a property id (a frame of an
    // elementFrame property).
    virtual void scheduleKeyed(int64_t key, int32_t afterMs, std::function<void()> fn);

    struct RequestState {
        bool pending = false;
        int32_t requested = 0;
        // PUSH: the response's value before the request; a change ends it.
        bool haveBaseline = false;
        int32_t baseline = 0;
        // SETTING: the last response held back while the request runs.
        bool haveResponse = false;
        VehiclePropValue response{};
        // The value last sent, so an idle echo goes out only on a change.
        bool haveSent = false;
        int32_t sent = 0;
        // HOLD_REPEAT: the value written while held.
        VehiclePropValue held{};
        // operableByElement1: the operable signal the running request
        // raised.
        int32_t heldOperable = 0;
        uint32_t gen = 0;
    };
    // Lock order: mRequestMutex, then mTxMutex, then mOperableMutex.
    std::mutex mRequestMutex;
    std::unordered_map<int32_t, RequestState> mRequests;              // write propId
    std::unordered_map<int32_t, std::vector<int32_t>> mResponseOf;    // response -> writes
    std::unordered_map<int32_t, std::vector<int32_t>> mMonitorOf;     // monitored -> writes
    std::unordered_map<int32_t, uint32_t> mReceptionGen;              // read propId or signal
    // Per (property, frame bit): the loss timer generation, whether the
    // frame has ever arrived and whether it is lost now.
    struct FrameState {
        uint32_t gen = 0;
        bool received = false;
        bool lost = false;
    };
    std::unordered_map<int64_t, FrameState> mFrames;
    // Refresh limit (HondaBinding::refreshMs), by property.
    struct RefreshState {
        int64_t lastMs = -1;  // last event; -1 = none yet
        bool pending = false;
        VehiclePropValue latest;
        uint32_t gen = 0;
    };
    std::mutex mRefreshMutex;
    std::unordered_map<int32_t, RefreshState> mRefresh;
    // HondaBinding::altSignalId: takes signalId as the property's source if
    // it has none yet; false for a value on the other source. mSource holds
    // the source of each property.
    bool takeSource(const HondaBinding& b, int32_t signalId);
    std::mutex mSourceMutex;
    std::unordered_map<int32_t, int32_t> mSource;
    // HondaBinding::confirmCount: false while the value received has not
    // yet arrived confirmCount times in a row.
    bool confirmed(const HondaBinding& b, const VehiclePropValue& value);
    // HondaBinding::resetPropId: on a change of the read to resetOnRaw.
    void resetOnReception(const HondaBinding& b, const VehiclePropValue& value);
    struct ConfirmState {
        int32_t raw = 0;
        int32_t count = 0;
        bool recount = false;
    };
    std::mutex mConfirmMutex;
    std::unordered_map<int32_t, ConfirmState> mConfirm;
    std::unordered_map<int32_t, int32_t> mResetLast;
    // A signal of a BYTES property: one byte, placed at the signal's index
    // in the bytes received so far (mBytes), which a communication loss
    // clears.
    bool mergeByteSignal(const HondaBinding& b, const SignalTarget& rs,
                         const VehiclePropValue& value);
    // HondaBinding::anyOfSignals. mAnyOf holds each signal's last value,
    // -1 while it is not received or is interrupted. mByteMutex is never
    // held while mRequestMutex is taken.
    bool mergeAnyOf(const HondaBinding& b, const SignalTarget& rs,
                    const VehiclePropValue& value);
    void anyOfLost(int32_t propId, int32_t index, uint32_t gen);
    void publishAnyOf(const HondaBinding& b, bool lost);
    struct AnyOfSignal {
        int32_t raw = -1;
        uint32_t gen = 0;
    };
    std::mutex mByteMutex;
    std::unordered_map<int32_t, std::vector<uint8_t>> mBytes;
    std::unordered_map<int32_t, std::vector<AnyOfSignal>> mAnyOf;
    StatusCode publishRefreshed(const VehiclePropValue& value);
    bool refreshPending(int32_t propId);
    // The last event writeAndNotify() raised, per property and area. A
    // reception that repeats its value and status is stored without a
    // new event (publishInbound()).
    void rememberEvent(const VehiclePropValue& value);
    bool repeatsLastEvent(const VehiclePropValue& value);
    std::mutex mEventMutex;
    std::unordered_map<int64_t, VehiclePropValue> mLastEvent;
    void flushRefresh(int32_t propId, uint32_t gen);
    // Drops a waiting event, before a publish that must win over it.
    void dropRefresh(int32_t propId);
    static int64_t refreshKey(int32_t propId);
    // Holds per operable signal and module, process-wide: two modules
    // raising the same signal (CID on NAVI_SW_OPR_STATUS_0CD9ADCA:
    // QuickControl and DriveMode) see one count, so neither sends 0 while
    // the other still holds it. A module's holds go when it is destroyed.
    static std::mutex mOperableMutex;
    static std::unordered_map<int32_t, std::unordered_map<const HondaModuleBase*, int32_t>>
            mOperableHolds;
    static int32_t operableTotal(int32_t signalId);  // caller holds mOperableMutex
    // LR_SELECT properties whose start value waits for the first frame.
    std::vector<int32_t> mStartPending;
    std::atomic<bool> mStartHeld{false};
    // Last, so it is destroyed before the state its callbacks use.
    std::unique_ptr<HondaOneShotTimer> mRequestTimer;

    // ---- status bookkeeping -------------------------------------------
    void setStatus(int32_t propId, int32_t areaId, PropStatus status);
    PropStatus getStatus(int32_t propId, int32_t areaId) const;

    // ---- HAPPI "Expected Log Output" ----------------------------------
    // Emits this property's spec-declared log lines (b.logOutputs) with
    // the RAW wire values in `raw`, at Info priority through liblog
    // (__android_log_print), tagged with the module's getName().
    //
    // HAPPI Common, sheet "Log output":
    //   r12 — Info is the level for the logs the API specifications
    //         define, which is what these rows are.
    //   r14 — "duplicate log information must not be output".
    //   r26 — "suppress log output when a log with the same character
    //         string is output from the same TID", using TLS.
    // and the sheets' own "Frequency of refresh = only on Change".
    //
    // So the emission is gated twice: a per-(propId, areaId, row) last
    // raw value (the on-change rule — the first observation always
    // logs, an unchanged repeat never does), and a thread-local
    // last-message check that drops a byte-identical line repeated on
    // the same thread (r26). A received value passes both. An accepted
    // write passes only r26 (logWrittenOutputs()) and records its value
    // in the first, so the vehicle echoing it back does not log it again.
    // `onlyRow` restricts the output to the row whose valueIndex it is,
    // for a property whose rows each describe a different signal.
    // `status` is what a withStatus row prints (VehiclePropertyStatus);
    // kCurrentStatus prints the property's status as stored. A status
    // row also logs when only its status changed.
    static constexpr int32_t kCurrentStatus = -1;
    void logSpecOutputs(const HondaBinding& b, int32_t areaId,
                        const std::vector<int32_t>& raw, int32_t onlyRow = -1,
                        int32_t status = kCurrentStatus);
    // The rows of an accepted write, logged on every write.
    void logWrittenOutputs(const HondaBinding& b, int32_t areaId,
                           const std::vector<int32_t>& raw);
    // The withStatus rows alone, for a status change that carries no new
    // wire value (communication interrupted).
    void logStatusRows(const HondaBinding& b, int32_t areaId,
                       const std::vector<int32_t>& values, int32_t status);
    // The status a received raw value is published with: AVAILABLE when
    // the value table takes it (or the binding falls back to the initial
    // value), ERROR when the binding rejects it, and the stored status
    // when the value is ignored or the last good value stands.
    int32_t receivedStatus(const HondaBinding& b, int32_t areaId, int32_t raw) const;
    // Writes one spec log line (Info, logTag()).
    virtual void emitSpecLog(const char* message);
    void logRows(const HondaBinding& b, int32_t areaId, const std::vector<int32_t>& raw,
                 int32_t onlyRow, int32_t status, bool statusRowsOnly, bool written = false);
    // Log tag for this module — getName() ("honda_<domain>"), cached at
    // seedBindings() time so the RX path never allocates. Also what a
    // `setprop log.tag.honda_<domain> <LEVEL>` would filter on.
    const char* logTag() const;

    // ---- rule kill switches -------------------------------------------
    HondaRuleRegistry& rules() const { return HondaRuleRegistry::instance(); }

    static int64_t statusKey(int32_t propId, int32_t areaId) {
        return (static_cast<int64_t>(propId) << 32) |
               static_cast<uint32_t>(areaId);
    }
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
