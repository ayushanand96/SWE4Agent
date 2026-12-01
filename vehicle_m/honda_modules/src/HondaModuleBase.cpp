/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaModuleBase.cpp — shared machinery of the Honda domain modules.
 *
 * The semantics helpers (value table, dependency, clamp, status) are
 * concrete. The platform seams bind to the Panasonic base:
 *   transmit()       → OemVehicleHalCommon::set (encode + write_CanData)
 *   writeAndNotify() → mPropStore->writeValue + doHalEvent
 *   readPeer()/get   → mPropStore->readValue
 * modelled verbatim on OemVehicleHalCAN in the vehicle_m tree
 * (pasa-cdc-unified-a16-rel1.0). Two seams still need handles the base
 * class doesn't carry — see gateByPower / armConfirmationTimer.
 */
#include <honda/oem/modules/HondaModuleBase.h>

#include <honda/oem/modules/HondaMeterMessage.h>
#include <honda/oem/modules/HondaMeterSink.h>
#include <honda/oem/modules/HondaPersistentStore.h>
#include <honda/oem/modules/HondaPowerDispatcher.h>

#include <algorithm>
#include <atomic>

#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>

// Standard Android logging. Honda's honda_log.h / HLOG* is NOT available
// inside Panasonic's vehicle_m tree, so the HAPPI "Expected Log Output"
// rows go out through liblog directly.
//
// __android_log_print takes the tag as an argument rather than reading a
// LOG_TAG macro, which is what this shared TU needs: one implementation
// serving 25 modules, each line tagged with the module that owns it
// (honda_hvac, honda_meter, …) instead of a single tag for all of them.
// That also keeps this file free of a LOG_TAG define, so it cannot
// collide with the one each generated module sets for Panasonic's
// Logger.h.
//
// Priority is INFO per HAPPI Common, sheet "Log output" r12. Unlike the
// HLOG path this needs no compile-time level flag — liblog filters at
// runtime, so the rows are always present in the binary and can be
// turned down per tag with `setprop log.tag.honda_hvac WARN` if they
// ever get noisy.
#if defined(__ANDROID__)
#include <log/log.h>
#define HONDA_SPEC_LOG(tag, msg) \
    ((void)__android_log_print(ANDROID_LOG_INFO, (tag), "%s", (msg)))
// HAPPI Common "Log output": the Error level when an error occurs
// (a communication interruption, a send that failed).
#define HONDA_ERROR_LOG(tag, msg) \
    ((void)__android_log_print(ANDROID_LOG_ERROR, (tag), "%s", (msg)))
#else
// Host sanity build (see README) — no liblog off-device.
#define HONDA_SPEC_LOG(tag, msg) \
    ((void)std::fprintf(stderr, "I/%s: %s\n", (tag), (msg)))
#define HONDA_ERROR_LOG(tag, msg) \
    ((void)std::fprintf(stderr, "E/%s: %s\n", (tag), (msg)))
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {
// Same clock AOSP's elapsedRealtimeNano() reads (CLOCK_BOOTTIME), so a
// value stamped here compares correctly with one Panasonic stamped.
int64_t nowBootNanos() {
    timespec ts{};
#if defined(CLOCK_BOOTTIME)
    (void)clock_gettime(CLOCK_BOOTTIME, &ts);
#else
    (void)clock_gettime(CLOCK_MONOTONIC, &ts);
#endif
    return static_cast<int64_t>(ts.tv_sec) * 1000000000LL + ts.tv_nsec;
}

bool isBytesBinding(const HondaBinding& b) {
    return !b.initialByteValues.empty() || b.expectedByteValueCount > 0U;
}

// Element 0 of a value, from int32Values or, for a BYTES value, byteValues.
bool firstElement(const VehiclePropValue& value, int32_t* out) {
    if (!value.value.int32Values.empty()) {
        *out = value.value.int32Values[0];
        return true;
    }
    if (!value.value.byteValues.empty()) {
        *out = static_cast<int32_t>(value.value.byteValues[0]);
        return true;
    }
    return false;
}

// Element `index` of a value, in whichever container its type fills.
bool elementAt(const VehiclePropValue& value, int32_t index, int32_t* out) {
    const std::size_t i = static_cast<std::size_t>(index);
    if (i < value.value.int32Values.size()) {
        *out = value.value.int32Values[i];
        return true;
    }
    if (value.value.int32Values.empty() && i < value.value.byteValues.size()) {
        *out = static_cast<int32_t>(value.value.byteValues[i]);
        return true;
    }
    return false;
}

std::vector<int32_t> elementsOf(const VehiclePropValue& value) {
    if (!value.value.int32Values.empty()) {
        return value.value.int32Values;
    }
    return std::vector<int32_t>(value.value.byteValues.begin(), value.value.byteValues.end());
}
}  // namespace

HondaModuleBase::HondaModuleBase(::honda::oem::VehiclePropertyStore* propStore,
                                 ::honda::oem::IVehicleHardware* vehicleHal)
    : ::honda::oem::OemVehicleHalCommon(propStore, vehicleHal),
      mPropStore(propStore) {
    HondaPowerDispatcher::instance().registerModule(this);
}

std::mutex HondaModuleBase::mTxMutex;
std::mutex HondaModuleBase::mOperableMutex;
std::unordered_map<int32_t, std::unordered_map<const HondaModuleBase*, int32_t>>
        HondaModuleBase::mOperableHolds;

HondaModuleBase::~HondaModuleBase() {
    mRequestTimer.reset();
    mRevertTimer.reset();
    HondaPowerDispatcher::instance().unregisterModule(this);
    std::lock_guard<std::mutex> lock(mOperableMutex);
    for (auto& signal : mOperableHolds) {
        signal.second.erase(this);
    }
}

int32_t HondaModuleBase::operableTotal(int32_t signalId) {
    int32_t total = 0;
    for (const auto& holder : mOperableHolds[signalId]) {
        total += holder.second;
    }
    return total;
}

void HondaModuleBase::seedBindings(const HondaBinding* table, std::size_t count) {
    if (mLogTag.empty()) {
        // Cached here, on the onCreate() thread, so logSpecOutputs() can
        // hand a stable const char* to liblog without allocating and
        // without racing the RX thread for first use.
        mLogTag = getName();
    }
    for (std::size_t i = 0; i < count; ++i) {
        mBindings.emplace(table[i].propId, table[i]);
        if (table[i].requestResponsePropId != 0) {
            mResponseOf[table[i].requestResponsePropId].push_back(table[i].propId);
        }
        if (table[i].monitorPropId != 0) {
            mMonitorOf[table[i].monitorPropId].push_back(table[i].propId);
        }
        // Every bound property starts NOT_INITIALIZED until the first
        // decoded frame (or the initial-value seed) arrives.
        mStatus[statusKey(table[i].propId, 0)] = table[i].unavailableUntilReceived
                                                          ? PropStatus::UNAVAILABLE
                                                          : PropStatus::NOT_INITIALIZED;
        // An area read per signal is UNAVAILABLE until that signal arrives.
        for (std::size_t r = 0; r < table[i].areaRouteCount; ++r) {
            const HondaAreaRoute& route = table[i].areaRoutes[r];
            mStatus[statusKey(table[i].propId, route.rightHandArea)] = PropStatus::UNAVAILABLE;
            mStatus[statusKey(table[i].propId, route.leftHandArea)] = PropStatus::UNAVAILABLE;
        }
    }
    for (std::size_t i = 0; i < count; ++i) {
        if (table[i].request == RequestSequence::LR_SELECT || table[i].sendInitialAtStart) {
            mStartPending.push_back(table[i].propId);
            mStartHeld = true;
        }
    }
}

void HondaModuleBase::sendStartValues() {
    std::vector<int32_t> pending;
    {
        std::lock_guard<std::mutex> lock(mRequestMutex);
        pending.swap(mStartPending);
        mStartHeld = false;
    }
    for (int32_t propId : pending) {
        sendStartValue(propId, 0U, false);
    }
}

const char* HondaModuleBase::logTag() const {
    return mLogTag.empty() ? "honda_vhal" : mLogTag.c_str();
}

void HondaModuleBase::logSpecOutputs(const HondaBinding& b, int32_t areaId,
                                     const std::vector<int32_t>& raw, int32_t onlyRow,
                                     int32_t status) {
    logRows(b, areaId, raw, onlyRow, status, false);
}

void HondaModuleBase::logWrittenOutputs(const HondaBinding& b, int32_t areaId,
                                        const std::vector<int32_t>& raw) {
    logRows(b, areaId, raw, -1, kCurrentStatus, false, true);
}

void HondaModuleBase::logStatusRows(const HondaBinding& b, int32_t areaId,
                                    const std::vector<int32_t>& values, int32_t status) {
    logRows(b, areaId, values, -1, status, true);
}

int32_t HondaModuleBase::receivedStatus(const HondaBinding& b, int32_t areaId,
                                        int32_t raw) const {
    using VPS = ::honda::oem::VehiclePropertyStatus;
    const int32_t stored = static_cast<int32_t>(statusFor(getStatus(b.propId, areaId)));
    if (ignoresRaw(b, raw)) {
        return stored;
    }
    int32_t meaning = 0;
    if (applyValueTable(b, raw, &meaning)) {
        return static_cast<int32_t>(VPS::AVAILABLE);
    }
    switch (b.onInputOutOfRange) {
        case ErrorAction::USE_INITIAL_VALUE:
            return static_cast<int32_t>(VPS::AVAILABLE);
        case ErrorAction::REJECT_WITH_ERROR:
        case ErrorAction::SET_UNAVAILABLE:
            return static_cast<int32_t>(VPS::ERROR);
        default:
            return stored;
    }
}

void HondaModuleBase::emitSpecLog(const char* message) {
    HONDA_SPEC_LOG(logTag(), message);
}

void HondaModuleBase::logRows(const HondaBinding& b, int32_t areaId,
                              const std::vector<int32_t>& raw, int32_t onlyRow,
                              int32_t status, bool statusRowsOnly, bool written) {
    if (b.logOutputs == nullptr || b.logOutputCount == 0) {
        return;
    }
    // HAPPI Common "Log output" r26 — same string from the same TID is
    // suppressed. thread_local IS the TLS the rule asks for.
    static thread_local std::string tlsLastMessage;
    if (status == kCurrentStatus) {
        status = static_cast<int32_t>(statusFor(getStatus(b.propId, areaId)));
    }

    for (std::size_t i = 0; i < b.logOutputCount; ++i) {
        const LogOutput& row = b.logOutputs[i];
        const std::size_t idx = row.valueIndex;
        if (onlyRow >= 0 && idx != static_cast<std::size_t>(onlyRow)) {
            continue;
        }
        if (statusRowsOnly && !row.withStatus) {
            continue;
        }
        if (row.format == nullptr || idx >= raw.size()) {
            // The sheet declares a row the payload does not carry (a
            // scalar property with several sheet rows, or a short
            // vector). Nothing to log — never a fabricated value.
            continue;
        }
        const int32_t value = raw[idx];

        // ---- on-change gate (sheets: "Frequency of refresh = only on
        // Change"; Common r14: no duplicate log information) ----------
        {
            std::lock_guard<std::mutex> lock(mLogMutex);
            LogRowState& state = mLogState[statusKey(b.propId, areaId)];
            if (state.last.size() < b.logOutputCount) {
                state.last.resize(b.logOutputCount, 0);
                state.status.resize(b.logOutputCount, 0);
                state.seen.resize(b.logOutputCount, 0);
            }
            if (!written && state.seen[i] != 0 && state.last[i] == value &&
                (!row.withStatus || state.status[i] == status)) {
                continue;  // unchanged — the spec asks for no output
            }
            state.seen[i] = 1;
            state.last[i] = value;
            state.status[i] = status;
        }

        // RAW wire value, exactly as the sheet's format asks for it.
        // The generator guarantees `format` holds the value conversion,
        // preceded by one %d for the status on a withStatus row, and
        // nothing else, so these are fixed-arity calls.
        char message[256];
        if (row.withStatus && row.isUnsigned) {
            (void)std::snprintf(message, sizeof(message), row.format, static_cast<int>(status),
                                static_cast<unsigned int>(value));
        } else if (row.withStatus) {
            (void)std::snprintf(message, sizeof(message), row.format, static_cast<int>(status),
                                static_cast<int>(value));
        } else if (row.isUnsigned) {
            (void)std::snprintf(message, sizeof(message), row.format,
                                static_cast<unsigned int>(value));
        } else {
            (void)std::snprintf(message, sizeof(message), row.format,
                                static_cast<int>(value));
        }

        if (tlsLastMessage == message) {
            continue;  // Common r26
        }
        tlsLastMessage = message;
        emitSpecLog(message);
    }
}

const HondaBinding* HondaModuleBase::binding(int32_t propId) const {
    auto it = mBindings.find(propId);
    return it == mBindings.end() ? nullptr : &it->second;
}

bool HondaModuleBase::applyValueTable(const HondaBinding& b, int32_t raw,
                                      int32_t* meaning) const {
    if (b.valueTable == nullptr) {  // pass-through property
        *meaning = raw;
        return true;
    }
    for (std::size_t i = 0; i < b.valueTableCount; ++i) {
        if (b.valueTable[i].raw == raw) {
            *meaning = b.valueTable[i].meaning;
            return true;
        }
    }
    return false;  // raw enumerant not in the table → caller judges status
}

bool HondaModuleBase::rawFromMeaning(const HondaBinding& b, int32_t meaning,
                                     int32_t* raw) const {
    if (b.valueTable == nullptr) {
        *raw = meaning;
        return true;
    }
    for (std::size_t i = 0; i < b.valueTableCount; ++i) {
        if (b.valueTable[i].meaning == meaning) {
            *raw = b.valueTable[i].raw;
            return true;
        }
    }
    return false;
}

bool HondaModuleBase::checkDependency(const HondaBinding& b) const {
    if (!b.dependency.active) {
        return true;
    }
    int32_t peer = 0;
    if (!readPeer(b.dependency.propId, b.dependency.areaId, &peer)) {
        // Peer not readable yet (store seam not wired host-side, or the
        // peer is NOT_INITIALIZED). Fail open so boot-time writes are not
        // spuriously rejected; the judge_* logic still gates status.
        return true;
    }
    return peer == b.dependency.requiredValue;
}

bool HondaModuleBase::gateByPower(const HondaBinding& b) const {
    // TODO(integration): read the platform power state from the ipc
    // module's AOSP AP_POWER_STATE machine (VHAL-FULL-LLD §A8) and apply
    // b.powerBehavior — e.g. UNAVAILABLE_UNTIL_ON rejects until full
    // power. Host-side there is no power source, so everything is on.
    (void)b;
    return true;
}

bool HondaModuleBase::clampToRange(const HondaBinding& b, int32_t* value) const {
    if (!b.hasRange) {
        return false;
    }
    if (*value < b.minValue) {
        *value = b.minValue;
        return true;
    }
    if (*value > b.maxValue) {
        *value = b.maxValue;
        return true;
    }
    return false;
}

StatusCode HondaModuleBase::transmit(const VehiclePropValue& rawValue) {
    // The Panasonic base does the whole outbound path: encode via the
    // DataParser (ConvertVehiclePropValueToCanFrame, geometry from
    // signalconf_honda.xml) → write_CanData to vehiclehald → store →
    // doHalEvent. Faithful to OemVehicleHalCommon::set() in
    // vehicle_m/default/impl/vhal_v1_0/common/OemVehicleHalCommon.cpp.
    return ::honda::oem::OemVehicleHalCommon::set(rawValue);
}

StatusCode HondaModuleBase::transmitGcc(const VehiclePropValue& value) {
    // TODO(integration): build a GccWriteReq item {Item Number, value}
    // (category 0x70) and send it on the setting/GCC channel. The GCC
    // Item-Number map is the pending external input for this transport
    // (analogous to the DBC for CAN). Until then the value is accepted.
    (void)value;
    return StatusCode::OK;
}

namespace {
std::atomic<IHondaMeterSink*> gMeterSink{nullptr};
}  // namespace

void HondaModuleBase::setMeterSink(IHondaMeterSink* sink) {
    gMeterSink.store(sink);
    if (sink != nullptr) {
        HondaPowerDispatcher::instance().dispatchMeterLinkUp();
    }
}

IHondaMeterSink* HondaModuleBase::meterSink() {
    return gMeterSink.load();
}

namespace {
std::mutex gFrameSinkMutex;
HondaModuleBase::MeterFrameSink gFrameSink;
}  // namespace

void HondaModuleBase::setMeterFrameSink(MeterFrameSink sink) {
    std::lock_guard<std::mutex> lock(gFrameSinkMutex);
    gFrameSink = std::move(sink);
}

bool HondaModuleBase::deliverFrameFromMeter(uint32_t canId, const std::vector<uint8_t>& data) {
    constexpr std::size_t kCanFdMaxData = 64U;
    MeterFrameSink sink;
    {
        std::lock_guard<std::mutex> lock(gFrameSinkMutex);
        sink = gFrameSink;
    }
    if (!sink || data.empty() || data.size() > kCanFdMaxData) {
        return false;
    }
    return sink(canId, data);
}

namespace {
std::atomic<IHondaPersistentStore*> gPersistentStore{nullptr};

// What the store kept has the binding's shape and passes its write checks.
bool keptValueFits(const HondaBinding& b, const std::vector<int32_t>& kept) {
    const std::size_t size = b.initialInt32Values.empty() ? 1U : b.initialInt32Values.size();
    if (kept.size() != size) {
        return false;
    }
    for (std::size_t i = 0; b.writeChecks != nullptr && i < b.writeCheckCount && i < size; ++i) {
        if (kept[i] < b.writeChecks[i].min || kept[i] > b.writeChecks[i].max) {
            return false;
        }
    }
    return true;
}
}  // namespace

void HondaModuleBase::setPersistentStore(IHondaPersistentStore* store) {
    gPersistentStore.store(store);
}

IHondaPersistentStore* HondaModuleBase::persistentStore() {
    return gPersistentStore.load();
}

void HondaModuleBase::restorePersisted() {
    IHondaPersistentStore* store = persistentStore();
    if (store == nullptr) {
        return;
    }
    for (const auto& entry : mBindings) {
        const HondaBinding& b = entry.second;
        std::vector<int32_t> kept;
        if (!b.persisted || !store->load(b.propId, &kept)) {
            continue;
        }
        if (!keptValueFits(b, kept)) {
            char line[96];
            (void)std::snprintf(line, sizeof(line), "0x%08X kept value not used: initial value",
                                static_cast<unsigned>(b.propId));
            HONDA_ERROR_LOG(logTag(), line);
            continue;
        }
        VehiclePropValue value{};
        value.prop = b.propId;
        value.value.int32Values = std::move(kept);
        if (writeAndNotify(value) == StatusCode::OK && b.transport == Transport::IPC_METER) {
            sendToMeter(value);
        }
    }
}

void HondaModuleBase::resendPersistedToMeter() {
    for (const auto& entry : mBindings) {
        const HondaBinding& b = entry.second;
        VehiclePropValue value{};
        value.prop = b.propId;
        if (b.persisted && b.transport == Transport::IPC_METER &&
            readStoredInt32(b.propId, 0, &value.value.int32Values)) {
            sendToMeter(value);
        }
    }
}

namespace {
enum : int { kIg1Unknown = 0, kIg1Off = 1, kIg1On = 2 };
std::atomic<int> gIg1{kIg1Unknown};
std::atomic<int32_t> gIg1LossMs{kHondaIg1LossMs};
// Serialises IG1 changes: a report and the loss of the previous one
// cannot dispatch out of order.
std::mutex gIg1Mutex;
uint32_t gIg1Gen = 0;

HondaOneShotTimer& ig1Timer() {
    // Never destroyed: a report may arrive from the link thread until exit.
    static HondaOneShotTimer* timer = new HondaOneShotTimer();
    return *timer;
}

// Called with gIg1Mutex held. `lost`: C_IG1METER interrupted, an error.
void setIg1Locked(int state, const char* why, bool lost) {
    if (gIg1.exchange(state) == state) {
        return;
    }
    char line[80];
    (void)std::snprintf(line, sizeof(line), "IG1 %s (%s)", state == kIg1On ? "ON" : "OFF",
                        why);
    if (lost) {
        HONDA_ERROR_LOG("honda_ig1", line);
    } else {
        HONDA_SPEC_LOG("honda_ig1", line);
    }
    HondaPowerDispatcher::instance().dispatchIg1(state == kIg1On);
}
}  // namespace

void HondaModuleBase::reportIg1(bool on) {
    std::lock_guard<std::mutex> lock(gIg1Mutex);
    const uint32_t gen = ++gIg1Gen;
    setIg1Locked(on ? kIg1On : kIg1Off, on ? "C_IG1METER = 1" : "C_IG1METER = 0", false);
    ig1Timer().arm(0, gIg1LossMs.load(), [gen] {
        std::lock_guard<std::mutex> expired(gIg1Mutex);
        if (gen == gIg1Gen) {
            setIg1Locked(kIg1Off, "C_IG1METER not received", true);
        }
    });
}

bool HondaModuleBase::ig1Off() {
    return gIg1.load() == kIg1Off;
}

void HondaModuleBase::setIg1LossMs(int32_t ms) {
    gIg1LossMs.store(ms);
}

void HondaModuleBase::forgetIg1() {
    std::lock_guard<std::mutex> lock(gIg1Mutex);
    ++gIg1Gen;
    ig1Timer().cancel(0);
    gIg1.store(kIg1Unknown);
}

void HondaModuleBase::onIg1Changed(bool on) {
    if (on) {
        return;  // values are reflected again from the next frame
    }
    for (const auto& entry : mBindings) {
        const HondaBinding& b = entry.second;
        if (!b.ig1Gated) {
            continue;
        }
        {
            // A pending loss callback finds its generation stale.
            std::lock_guard<std::mutex> lock(mRequestMutex);
            ++mReceptionGen[b.propId];
            for (int32_t bit = 0; bit < b.errorFrameCount; ++bit) {
                FrameState& st = mFrames[frameKey(b.propId, bit)];
                ++st.gen;
                st.received = false;
                st.lost = false;
            }
        }
        setStatus(b.propId, 0,
                  b.unavailableUntilReceived ? PropStatus::UNAVAILABLE
                                             : PropStatus::NOT_INITIALIZED);
        VehiclePropValue initial{};
        initial.prop = b.propId;
        applyInitialValue(b, initial);
        initial.status = statusFor(getStatus(b.propId, 0));
        logStatusRows(b, 0, initial.value.int32Values, static_cast<int32_t>(initial.status));
        dropRefresh(b.propId);
        (void)writeAndNotify(initial);
    }
}

bool HondaModuleBase::deliverFromMeter(const VehiclePropValue& value) {
    if (value.prop == kHondaIg1MeterPropId) {
        if (value.value.int32Values.empty()) {
            return false;
        }
        reportIg1(value.value.int32Values[0] == 1);
        return true;
    }
    HondaModuleBase* owner = HondaPowerDispatcher::instance().moduleFor(value.prop);
    if (owner == nullptr) {
        return false;
    }
    const HondaBinding* b = owner->binding(value.prop);
    if (b == nullptr || b->transport != Transport::IPC_METER) {
        return false;
    }
    return owner->setPropertyFromVehicle(value);
}

StatusCode HondaModuleBase::routeViaIpc(const VehiclePropValue& value) {
    // IPC_OTHER and IPC_SOMEIP properties — publish into the store, which
    // doHalEvent()s up to CarService, where a peer in this VM completes
    // the exchange: HondaVehicleHalIpc for power and boot/shutdown
    // reports, VehicleCore for the SOME/IP relay.
    //
    // NOTE: the power REQUEST (HONDA_POWER_STATE_REQ) is NOT handled here.
    // It is owned by HondaVehicleHalIpc (ipc/HondaVehicleHalIpc.*), which
    // sends it to the PVM as the SYS3 OemPowerModeChangeInd over the
    // DomainManagerClient IpcWrapper already owns. The generator excludes
    // that property from the Honda FunctionStore modules, so it never
    // reaches this path.
    return writeAndNotify(value);
}

StatusCode HondaModuleBase::routeToMeter(const VehiclePropValue& value) {
    // The METER unit is in another VM and cannot subscribe here, so the
    // sink carries the value across after the publish. The sheets ask for
    // no reaction to a send failure on this path ("communication error
    // cannot be detected"), so the publish stands and the failure is
    // logged.
    const StatusCode published = writeAndNotify(value);
    if (published != StatusCode::OK) {
        return published;
    }
    sendToMeter(value);
    return StatusCode::OK;
}

StatusCode HondaModuleBase::transmitCan(const HondaBinding& b, VehiclePropValue outbound,
                                        int32_t raw) {
    if (b.orGroup != 0) {
        const int32_t combined = orGroupValue(b.orGroup, b.propId, raw);
        outbound.value.int32Values.clear();
        outbound.value.byteValues.clear();
        (void)encoderValueFor(outbound.prop, combined, &outbound);
    }
    StatusCode sent = transmit(outbound);
    if (sent == StatusCode::OK && b.extraSignalId != 0) {
        VehiclePropValue extra = outbound;
        extra.prop = b.extraSignalId;
        extra.value.int32Values.clear();
        extra.value.byteValues.clear();
        (void)encoderValueFor(extra.prop, raw, &extra);
        sent = transmit(extra);
    }
    if (sent == StatusCode::OK && b.alsoToMeter) {
        sendToMeter(outbound);
    }
    return sent;
}

int32_t HondaModuleBase::orGroupValue(int32_t group, int32_t propId, int32_t raw) {
    static std::mutex lock;
    static std::unordered_map<int32_t, std::unordered_map<int32_t, int32_t>> values;
    std::lock_guard<std::mutex> guard(lock);
    std::unordered_map<int32_t, int32_t>& members = values[group];
    members[propId] = raw;
    int32_t combined = 0;
    for (const auto& member : members) {
        combined |= member.second;
    }
    return combined;
}

void HondaModuleBase::sendToMeter(const VehiclePropValue& value) {
    IHondaMeterSink* sink = meterSink();
    if (sink != nullptr && !sink->send(value)) {
        char line[96];
        (void)std::snprintf(line, sizeof(line),
                            "Meter send of 0x%08X not delivered",
                            static_cast<unsigned>(value.prop));
        HONDA_ERROR_LOG(logTag(), line);
    }
}

StatusCode HondaModuleBase::writeAndNotify(const VehiclePropValue& value) {
    // Inbound write-through, as OemVehicleHalCAN::setPropertyFromVehicle()
    // does it.
    //
    // Stamp a value that carries no timestamp. initStaticConfig() seeds
    // every property with elapsedRealtimeNano() at registration and
    // VehiclePropertyStore::writeValue() refuses anything older than what
    // it holds, so an unstamped value never replaces the seed.
    VehiclePropValue stamped = value;
    if (stamped.timestamp == 0) {
        stamped.timestamp = nowBootNanos();
    }
    const auto result = mPropStore->writeValue(
        getValuePool()->obtain(stamped), false,
        ::honda::oem::VehiclePropertyStore::EventMode::NEVER);
    if (!result.ok()) {
        return StatusCode::INTERNAL_ERROR;
    }
    doHalEvent(stamped);  // store → DefaultVehicleHal → subscribers
    rememberEvent(stamped);
    return StatusCode::OK;
}

namespace {
int64_t eventKey(const VehiclePropValue& value) {
    return static_cast<int64_t>((static_cast<uint64_t>(static_cast<uint32_t>(value.prop)) << 32) |
                                static_cast<uint32_t>(value.areaId));
}
}  // namespace

void HondaModuleBase::rememberEvent(const VehiclePropValue& value) {
    std::lock_guard<std::mutex> lock(mEventMutex);
    mLastEvent[eventKey(value)] = value;
}

bool HondaModuleBase::repeatsLastEvent(const VehiclePropValue& value) {
    std::lock_guard<std::mutex> lock(mEventMutex);
    const auto it = mLastEvent.find(eventKey(value));
    if (it == mLastEvent.end()) {
        return false;
    }
    const VehiclePropValue& last = it->second;
    return last.status == value.status &&
           last.value.int32Values == value.value.int32Values &&
           last.value.int64Values == value.value.int64Values &&
           last.value.floatValues == value.value.floatValues &&
           last.value.byteValues == value.value.byteValues &&
           last.value.stringValue == value.value.stringValue;
}

PropStatus HondaModuleBase::inboundStatus(const VehiclePropValue& /*value*/) const {
    return PropStatus::AVAILABLE;
}

StatusCode HondaModuleBase::storeOnly(const VehiclePropValue& value) {
    VehiclePropValue stamped = value;
    if (stamped.timestamp == 0) {
        stamped.timestamp = nowBootNanos();
    }
    const auto result = mPropStore->writeValue(
        getValuePool()->obtain(stamped), false,
        ::honda::oem::VehiclePropertyStore::EventMode::NEVER);
    return result.ok() ? StatusCode::OK : StatusCode::INTERNAL_ERROR;
}

int64_t HondaModuleBase::nowMs() const {
    return nowBootNanos() / 1000000;
}

int64_t HondaModuleBase::refreshKey(int32_t propId) {
    return frameKey(propId, 0xFF);  // above every error-frame bit
}

StatusCode HondaModuleBase::publishRefreshed(const VehiclePropValue& value) {
    const HondaBinding* b = binding(value.prop);
    if (b == nullptr || b->refreshMs <= 0) {
        return writeAndNotify(value);
    }
    const int64_t now = nowMs();
    std::unique_lock<std::mutex> lock(mRefreshMutex);
    RefreshState& st = mRefresh[value.prop];
    if (!st.pending && (st.lastMs < 0 || now - st.lastMs >= b->refreshMs)) {
        st.lastMs = now;
        lock.unlock();
        return writeAndNotify(value);
    }
    st.latest = value;
    const bool arm = !st.pending;
    st.pending = true;
    const uint32_t gen = st.gen;
    const int64_t wait = std::max<int64_t>(0, st.lastMs + b->refreshMs - now);
    lock.unlock();
    // Stored now, so the next signal of the property merges onto it.
    const StatusCode stored = storeOnly(value);
    if (arm) {
        const int32_t propId = value.prop;
        scheduleKeyed(refreshKey(propId), static_cast<int32_t>(wait),
                      [this, propId, gen] { flushRefresh(propId, gen); });
    }
    return stored;
}

bool HondaModuleBase::refreshPending(int32_t propId) {
    std::lock_guard<std::mutex> lock(mRefreshMutex);
    const auto it = mRefresh.find(propId);
    return it != mRefresh.end() && it->second.pending;
}

void HondaModuleBase::flushRefresh(int32_t propId, uint32_t gen) {
    VehiclePropValue latest;
    {
        std::lock_guard<std::mutex> lock(mRefreshMutex);
        RefreshState& st = mRefresh[propId];
        if (!st.pending || st.gen != gen) {
            return;  // dropped since
        }
        st.pending = false;
        st.lastMs = nowMs();
        latest = st.latest;
    }
    (void)writeAndNotify(latest);
}

void HondaModuleBase::dropRefresh(int32_t propId) {
    std::lock_guard<std::mutex> lock(mRefreshMutex);
    const auto it = mRefresh.find(propId);
    if (it == mRefresh.end()) {
        return;
    }
    ++it->second.gen;
    it->second.pending = false;
}

void HondaModuleBase::applyInitialValue(const HondaBinding& b, VehiclePropValue& value) {
    // Clear both containers so a copied VehiclePropValue does not keep
    // data of another type.
    value.value.int32Values.clear();
    value.value.byteValues.clear();
    if (!b.initialByteValues.empty()) {
        value.value.byteValues = b.initialByteValues;
        return;
    }
    if (!b.initialInt32Values.empty()) {
        value.value.int32Values = b.initialInt32Values;
        return;
    }
    value.value.int32Values = {b.initialValue};
}

bool HondaModuleBase::signalTarget(int32_t signalId, SignalTarget* out) {
    int32_t prop = 0;
    int32_t index = 0;
    if (getSignalTarget(signalId, prop, index) != StatusCode::OK) {
        return false;
    }
    out->propId = prop;
    out->element = index;
    return true;
}

bool HondaModuleBase::ownsReadSignal(int32_t signalId) {
    SignalTarget t{};
    return signalTarget(signalId, &t) && t.propId != signalId &&
           isManagedProperty(t.propId);
}

bool HondaModuleBase::readStoredInt32(int32_t propId, int32_t areaId,
                                      std::vector<int32_t>* out) const {
    VehiclePropValue request{};
    request.prop = propId;
    request.areaId = areaId;
    auto result = mPropStore->readValue(request);
    if (!result.ok() || result.value() == nullptr ||
        result.value()->value.int32Values.empty()) {
        return false;
    }
    *out = result.value()->value.int32Values;
    return true;
}

bool HondaModuleBase::ignoresRaw(const HondaBinding& b, int32_t raw) {
    for (std::size_t i = 0; i < b.ignoredRawCount; ++i) {
        if (b.ignoredRaws[i] == raw) {
            return true;
        }
    }
    return false;
}

int32_t HondaModuleBase::convertInbound(const HondaBinding& b, int32_t meaning) {
    if (b.scale == 1.0f && b.offset == 0.0f) {
        return meaning;
    }
    return static_cast<int32_t>(std::lround(static_cast<double>(meaning) * b.scale + b.offset));
}

int64_t HondaModuleBase::frameKey(int32_t propId, int32_t bit) {
    return (static_cast<int64_t>(static_cast<uint32_t>(propId)) << 8) |
           static_cast<int64_t>(bit);
}

int32_t HondaModuleBase::errorBitsLocked(const HondaBinding& b) const {
    int32_t bits = 0;
    for (int32_t bit = 0; bit < b.errorFrameCount; ++bit) {
        const auto st = mFrames.find(frameKey(b.propId, bit));
        if (st != mFrames.end() && st->second.lost) {
            bits |= (1 << bit);
        }
    }
    return bits;
}

bool HondaModuleBase::mergeFramedSignal(const HondaBinding& b, const SignalTarget& rs,
                                        const VehiclePropValue& value) {
    const std::size_t element = rs.element < 0 ? 0U : static_cast<std::size_t>(rs.element);
    const int32_t bit = element < b.elementFrameCount ? b.elementFrame[element] : -1;
    if (bit >= 0) {
        std::lock_guard<std::mutex> lock(mRequestMutex);
        FrameState& st = mFrames[frameKey(b.propId, bit)];
        st.received = true;
        st.lost = false;
        const uint32_t gen = ++st.gen;
        if (b.commLossMs > 0) {
            const int32_t propId = b.propId;
            scheduleKeyed(frameKey(propId, bit), b.commLossMs,
                          [this, propId, bit, gen] { errorFrameLost(propId, bit, gen); });
        }
    }
    return mergeReadSignal(rs, value);
}

void HondaModuleBase::errorFrameLost(int32_t propId, int32_t bit, uint32_t gen) {
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const HondaBinding* b = binding(propId);
    FrameState& st = mFrames[frameKey(propId, bit)];
    if (b == nullptr || st.gen != gen) {
        return;  // received since
    }
    st.lost = true;
    char line[112];
    (void)std::snprintf(line, sizeof(line),
                        "0x%08X frame %d not received: communication interrupted",
                        static_cast<unsigned>(propId), static_cast<int>(bit));
    HONDA_ERROR_LOG(logTag(), line);
    // The stored vector over the initial one, so an element the store
    // does not hold yet shows its initial value.
    std::vector<int32_t> merged = b->initialInt32Values;
    std::vector<int32_t> stored;
    if (readStoredInt32(propId, 0, &stored)) {
        for (std::size_t i = 0; i < stored.size() && i < merged.size(); ++i) {
            merged[i] = stored[i];
        }
    }
    if (merged.empty()) {
        merged.push_back(0);  // GCOVR_EXCL_LINE: a framed property is a vector
    }
    const int32_t bits = errorBitsLocked(*b);
    merged[0] = bits;
    for (std::size_t e = 1; e < b->elementFrameCount && e < merged.size(); ++e) {
        if (b->elementFrame[e] == bit && e < b->initialInt32Values.size()) {
            merged[e] = b->initialInt32Values[e];
        }
    }
    bool anyAlive = false;
    for (int32_t other = 0; other < b->errorFrameCount; ++other) {
        const auto it = mFrames.find(frameKey(propId, other));
        if (it != mFrames.end() && it->second.received && !it->second.lost) {
            anyAlive = true;
        }
    }
    VehiclePropValue lost{};
    lost.prop = propId;
    lost.value.int32Values = merged;
    lost.status = anyAlive ? ::honda::oem::VehiclePropertyStatus::AVAILABLE
                           : ::honda::oem::VehiclePropertyStatus::ERROR;
    if (!anyAlive) {
        setStatus(propId, 0, PropStatus::ERROR_COMM);
    }
    logSpecOutputs(*b, 0, {bits}, 0);
    dropRefresh(propId);
    (void)writeAndNotify(lost);
    if (!anyAlive) {
        notifyPropertyError(propId, 0, StatusCode::NOT_AVAILABLE);
    }
}

bool HondaModuleBase::mergeReadSignal(const SignalTarget& rs,
                                      const VehiclePropValue& value) {
    const HondaBinding* b = binding(rs.propId);
    if (b != nullptr && rs.element >= 0 && isBytesBinding(*b)) {
        return mergeByteSignal(*b, rs, value);
    }
    if (b == nullptr || value.value.int32Values.empty() || rs.element < 0) {
        return false;
    }
    const std::size_t element = static_cast<std::size_t>(rs.element);
    int32_t raw = value.value.int32Values[0];
    int32_t placed = raw;
    {
        std::vector<int32_t> row(element + 1U, 0);
        row.back() = raw;
        const int32_t status =
                element == 0U ? receivedStatus(*b, value.areaId, raw)
                              : static_cast<int32_t>(::honda::oem::VehiclePropertyStatus::AVAILABLE);
        logSpecOutputs(*b, value.areaId, row, rs.element, status);
    }
    if (!takeReadRange(*b, element, &raw)) {
        return true;  // the element keeps its last value
    }
    placed = raw;
    if (element == 0U) {
        if (ignoresRaw(*b, raw)) {
            return true;
        }
        if (!applyValueTable(*b, raw, &placed)) {
            switch (b->onInputOutOfRange) {
                case ErrorAction::USE_INITIAL_VALUE:
                    placed = b->initialInt32Values.empty() ? b->initialValue
                                                           : b->initialInt32Values[0];
                    break;
                case ErrorAction::REJECT_WITH_ERROR:
                case ErrorAction::SET_UNAVAILABLE:
                    setStatus(rs.propId, value.areaId, PropStatus::ERROR_COMM);
                    return false;
                case ErrorAction::RETAIN_PREVIOUS:
                case ErrorAction::DISCARD:
                case ErrorAction::IGNORE:
                case ErrorAction::NO_ACTION:
                case ErrorAction::UNKNOWN:
                default:
                    return false;  // the last good value stands
            }
        }
    }

    std::vector<int32_t> merged;
    if (!readStoredInt32(rs.propId, value.areaId, &merged)) {
        merged = b->initialInt32Values;
    }
    for (std::size_t i = merged.size(); i < b->initialInt32Values.size(); ++i) {
        merged.push_back(b->initialInt32Values[i]);
    }
    if (merged.size() <= element) {
        merged.resize(element + 1U, b->initialValue);
    }
    merged[element] = placed;
    if (b->elementFrame != nullptr && element != 0U) {
        std::lock_guard<std::mutex> lock(mRequestMutex);
        merged[0] = errorBitsLocked(*b);
        logSpecOutputs(*b, value.areaId, {merged[0]}, 0);
    }

    VehiclePropValue update = value;
    update.prop = rs.propId;
    update.value.int32Values = std::move(merged);
    setStatus(rs.propId, value.areaId, PropStatus::AVAILABLE);
    return publishInbound(update) == StatusCode::OK;
}

bool HondaModuleBase::mergeAreaSignal(const HondaBinding& b, const SignalTarget& rs,
                                      const VehiclePropValue& value) {
    const HondaAreaRoute* route = nullptr;
    for (std::size_t i = 0; i < b.areaRouteCount; ++i) {
        if (b.areaRoutes[i].index == rs.element) {
            route = &b.areaRoutes[i];
            break;
        }
    }
    if (route == nullptr || value.value.int32Values.empty()) {
        return false;
    }
    const int32_t areaId = routeArea(*route);
    restartAreaReception(b, value.prop, areaId);
    const int32_t raw = value.value.int32Values[0];
    std::vector<int32_t> row(static_cast<std::size_t>(rs.element) + 1U, 0);
    row.back() = raw;
    logSpecOutputs(b, 0, row, rs.element, receivedStatus(b, areaId, raw));
    int32_t meaning = 0;
    if (!applyValueTable(b, raw, &meaning)) {
        return false;  // the last good value stands
    }
    VehiclePropValue update = value;
    update.prop = b.propId;
    update.areaId = areaId;
    update.value.int32Values = {meaning};
    setStatus(b.propId, areaId, PropStatus::AVAILABLE);
    return publishInbound(update) == StatusCode::OK;
}

int32_t HondaModuleBase::routeArea(const HondaAreaRoute& route) const {
    constexpr int32_t kDriverLeft = 1;  // steeringSide()
    int32_t side = 0;
    return steeringSide(&side) && side == kDriverLeft ? route.leftHandArea
                                                      : route.rightHandArea;
}

bool HondaModuleBase::readPeer(int32_t propId, int32_t areaId,
                               int32_t* outValue) const {
    VehiclePropValue request{};
    request.prop = propId;
    request.areaId = areaId;
    auto result = mPropStore->readValue(request);
    if (!result.ok()) {
        return false;
    }
    const auto& value = result.value();
    if (value == nullptr || value->value.int32Values.empty()) {
        return false;
    }
    *outValue = value->value.int32Values[0];
    return true;
}

void HondaModuleBase::armConfirmationTimer(int32_t propId, int32_t areaId,
                                           int64_t timeoutMs,
                                           std::function<void()> onTimeout) {
    // TODO(integration): register a one-shot callback on Panasonic's
    // RecurrentTimer (HONDA-DOMAIN-MODULES-LLD §9, open item 4). The
    // callback runs the R03 postWriteConfirmation body: if the echoed
    // CAN value did not confirm the write in time, restore the pre-write
    // cookie and raise a property-set error.
    (void)propId;
    (void)areaId;
    (void)timeoutMs;
    (void)onTimeout;
}

void HondaModuleBase::scheduleRevert(int32_t propId, int32_t afterMs,
                                     std::function<void()> fn) {
    if (!mRevertTimer) {
        mRevertTimer = std::make_unique<HondaOneShotTimer>();
    }
    mRevertTimer->arm(static_cast<int64_t>(static_cast<uint32_t>(propId)),
                      afterMs, std::move(fn));
}

void HondaModuleBase::setStatus(int32_t propId, int32_t areaId, PropStatus status) {
    mStatus[statusKey(propId, areaId)] = status;
}

PropStatus HondaModuleBase::getStatus(int32_t propId, int32_t areaId) const {
    auto it = mStatus.find(statusKey(propId, areaId));
    return it == mStatus.end() ? PropStatus::NOT_INITIALIZED : it->second.load();
}

VehiclePropValuePtr HondaModuleBase::handleGet(const VehiclePropValue& request,
                                               StatusCode* outStatus) {
    const HondaBinding* b = binding(request.prop);
    if (b == nullptr) {
        if (outStatus) *outStatus = StatusCode::INVALID_ARG;
        return nullptr;
    }
    // Answer the way OemVehicleHalBase::get() answers: read the store,
    // and fail only when it holds nothing.
    //
    // A read must not fail because the property is unavailable. A failed
    // read reaches a subscriber as an EMPTY CarPropertyValue —
    // CarPropertyService logs "Get initial carPropertyValue for
    // registerCallback failed" and calls the listener anyway — and a
    // listener that indexes element [0] of it dies. Honda's
    // PowerStateManagerService does that on HONDA_INTERNAL_STATE_REPORT,
    // and the process it lives in hosts CarService's OEM plugins, so
    // CarService crashes with it.
    //
    // Availability travels in VehiclePropValue.status, which is the field
    // AOSP has for it, so the caller still learns the property is not
    // usable — from a value it can read.
    auto result = mPropStore->readValue(request);
    if (result.ok() && result.value() != nullptr) {
        result.value()->status = statusFor(getStatus(request.prop, request.areaId));
        if (outStatus) *outStatus = StatusCode::OK;
        return std::move(result.value());
    }
    if (outStatus) *outStatus = StatusCode::NOT_AVAILABLE;
    return nullptr;
}

VehiclePropertyStatus HondaModuleBase::statusFor(PropStatus s) {
    switch (s) {
        case PropStatus::AVAILABLE:
        case PropStatus::NOT_INITIALIZED:  // onCreate() seeded InitialValue
            return VehiclePropertyStatus::AVAILABLE;
        case PropStatus::UNAVAILABLE:
            return VehiclePropertyStatus::UNAVAILABLE;
        case PropStatus::ERROR_COMM:
        case PropStatus::ERROR_DEVICE:
            return VehiclePropertyStatus::ERROR;
    }
    return VehiclePropertyStatus::AVAILABLE;  // GCOVR_EXCL_LINE: exhaustive
}

namespace {

// AOSP's VehiclePropertyType field of a propId. A signal id keeps the
// high half of the property's id, so it carries the property's type and
// the encoder reads the same member for both.
constexpr uint32_t kPropTypeMask = 0x00ff0000U;
constexpr uint32_t kTypeString = 0x00100000U;
constexpr uint32_t kTypeInt32Vec = 0x00410000U;
constexpr uint32_t kTypeInt64 = 0x00500000U;
constexpr uint32_t kTypeInt64Vec = 0x00510000U;
constexpr uint32_t kTypeBytes = 0x00700000U;

// The elements of an outbound value, read from int32Values unless the
// property is BYTES and byteValues holds them.
//
// A client is not obliged to use the container the property's type
// implies: a BYTES property reaches the HAL with int32Values filled and
// byteValues empty when the caller passes a small-integer array, which
// is how the HVAC button properties are written. Both carry the same
// elements, so reading whichever one holds them loses nothing, and a
// caller that fills byteValues is unaffected — that container is read
// first.
bool outboundElements(const VehiclePropValue& value,
                      std::vector<int32_t>* out) {
    out->clear();
    if ((static_cast<uint32_t>(value.prop) & kPropTypeMask) == kTypeBytes) {
        for (uint8_t byte : value.value.byteValues) {
            out->push_back(static_cast<int32_t>(byte));
        }
    }
    if (out->empty()) {
        for (int32_t v : value.value.int32Values) {
            out->push_back(v);
        }
    }
    return !out->empty();
}

}  // namespace

StatusCode HondaModuleBase::mirrorWrite(const HondaBinding& b, const VehiclePropValue& value) {
    if (b.ig1Gated && ig1Off()) {
        return StatusCode::OK;  // not reflected while IG1 is OFF
    }
    std::vector<int32_t> elements;
    if (!outboundElements(value, &elements)) {
        return StatusCode::INVALID_ARG;
    }
    VehiclePropValue written = value;
    written.value.int32Values = elements;
    written.status = ::honda::oem::VehiclePropertyStatus::AVAILABLE;
    logWrittenOutputs(b, value.areaId, elements);
    const StatusCode stored = writeAndNotify(written);
    if (stored != StatusCode::OK) {
        return stored;
    }
    const HondaBinding* mirrored = binding(b.mirrorPropId);
    if (mirrored != nullptr) {
        logSpecOutputs(*mirrored, value.areaId, elements, -1,
                       static_cast<int32_t>(::honda::oem::VehiclePropertyStatus::AVAILABLE));
    }
    VehiclePropValue mirror = written;
    mirror.prop = b.mirrorPropId;
    setStatus(b.mirrorPropId, value.areaId, PropStatus::AVAILABLE);
    return writeAndNotify(mirror);
}

StatusCode HondaModuleBase::startRequest(const HondaBinding& b,
                                         const VehiclePropValue& value) {
    std::vector<int32_t> elements;
    if (!outboundElements(value, &elements)) {
        return StatusCode::INVALID_ARG;
    }
    std::lock_guard<std::mutex> lock(mRequestMutex);
    RequestState& st = mRequests[b.propId];
    const bool wasPending = st.pending;
    if (!wasPending && b.operableByElement1) {
        st.heldOperable = elements.size() > 1U && elements[1] == 1 ? b.operableSignalId2
                                                                   : b.operableSignalId;
        holdOperable(st.heldOperable, false);
    } else if (!wasPending) {
        holdOperables(b, false);
    }
    const StatusCode sent = sendValue(b, value);
    if (sent != StatusCode::OK) {
        if (!wasPending) {
            releaseOperables(b, false);
        }
        return sent;
    }
    st.pending = true;
    st.requested = elements[0];
    st.haveResponse = false;
    st.haveSent = true;
    st.sent = elements[0];
    if (!wasPending) {
        std::vector<int32_t> current;
        st.haveBaseline = b.requestResponsePropId != 0 &&
                          readStoredInt32(b.requestResponsePropId, value.areaId, &current);
        const std::size_t e = static_cast<std::size_t>(b.responseElement);
        st.haveBaseline = st.haveBaseline && e < current.size();
        st.baseline = st.haveBaseline ? current[e] : 0;
    }
    const uint32_t gen = ++st.gen;
    const int32_t key = b.propId;
    scheduleRequest(key, b.requestTimeoutMs, [this, key, gen] { requestTimedOut(key, gen); });
    return StatusCode::OK;
}

StatusCode HondaModuleBase::startTimedReturn(const HondaBinding& b,
                                             const VehiclePropValue& value) {
    std::vector<int32_t> elements;
    if (!outboundElements(value, &elements)) {
        return StatusCode::INVALID_ARG;
    }
    std::lock_guard<std::mutex> lock(mRequestMutex);
    RequestState& st = mRequests[b.propId];
    const bool wasPending = st.pending;
    const int32_t none = b.initialValue;
    const bool request = std::any_of(elements.begin(), elements.end(),
                                     [none](int32_t e) { return e != none; });
    if (request && !wasPending) {
        holdOperables(b, false);
    }
    const StatusCode sent = sendValue(b, value);
    if (sent != StatusCode::OK) {
        if (request && !wasPending) {
            releaseOperables(b, false);
        }
        return sent;
    }
    const uint32_t gen = ++st.gen;
    st.pending = request;
    if (!request && wasPending) {
        releaseOperables(b, false);  // a write of 0 ends the request
    }
    if (st.pending) {
        // A new request inside the window restarts it.
        const int32_t key = b.propId;
        scheduleRequest(key, b.requestTimeoutMs, [this, key, gen] { requestTimedOut(key, gen); });
    }
    return StatusCode::OK;
}

bool HondaModuleBase::scalarOutbound(const HondaBinding& b, const VehiclePropValue& value,
                                     VehiclePropValue* out, int32_t* raw) {
    // A scalar write carries its one element in whichever container the
    // caller filled, which is not always the one the property's type
    // names.
    std::vector<int32_t> elements;
    if (!outboundElements(value, &elements)) {
        return false;
    }
    int32_t meaning = elements[0];
    // A write outside a DISCARD binding's range is not executed.
    if (b.hasRange && b.onInputOutOfRange == ErrorAction::DISCARD &&
        (meaning < b.minValue || meaning > b.maxValue)) {
        return false;
    }
    HONDA_IF_RULE_ENABLED("R08") {
        clampToRange(b, &meaning);
    }
    if (!rawFromMeaning(b, meaning, raw)) {
        return false;
    }
    // Carry the raw in the member the CAN encoder reads for this
    // property's type, and in that one alone: the encoder selects the
    // member from the propId, so a raw left in any other container is
    // not the value that reaches the wire.
    *out = value;
    out->value.int32Values.clear();
    out->value.int64Values.clear();
    out->value.byteValues.clear();
    out->value.stringValue.clear();
    if (!encoderValueFor(value.prop, *raw, out)) {
        return false;
    }
    // The Meter message carries every element of an INT32_VEC; element 0
    // is mapped as above, the rest go as written.
    if (b.transport == Transport::IPC_METER &&
        (static_cast<uint32_t>(value.prop) & kPropTypeMask) == kTypeInt32Vec) {
        out->value.int32Values = elements;
        out->value.int32Values[0] = *raw;
    }
    // A BYTES write to the Meter likewise carries every byte
    // (HONDA_MAINT_RESET_REQ: item and request).
    if (b.transport == Transport::IPC_METER &&
        (static_cast<uint32_t>(value.prop) & kPropTypeMask) == kTypeBytes &&
        elements.size() > 1U) {
        out->value.byteValues.assign(elements.begin(), elements.end());
        out->value.byteValues[0] = static_cast<uint8_t>(*raw);
    }
    return true;
}

StatusCode HondaModuleBase::startHoldRepeat(const HondaBinding& b,
                                            const VehiclePropValue& value) {
    // HUD operation: element 0 is 0 no operation, 1 short press, 2 while
    // pressing.
    constexpr int32_t kHeld = 2;
    std::vector<int32_t> elements;
    if (!outboundElements(value, &elements)) {
        return StatusCode::INVALID_ARG;
    }
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const StatusCode sent = sendValue(b, value);
    if (sent != StatusCode::OK) {
        return sent;
    }
    // Any write ends the repeat it follows; a held one starts its own.
    RequestState& st = mRequests[b.propId];
    const uint32_t gen = ++st.gen;
    st.pending = elements[0] == kHeld;
    if (st.pending) {
        st.held = value;
        const int32_t key = b.propId;
        scheduleRequest(key, b.requestTimeoutMs, [this, key, gen] { repeatHeld(key, gen); });
    }
    return StatusCode::OK;
}

void HondaModuleBase::repeatHeld(int32_t propId, uint32_t gen) {
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const HondaBinding* b = binding(propId);
    RequestState& st = mRequests[propId];
    if (!st.pending || st.gen != gen) {
        return;  // released, or written again since
    }
    VehiclePropValue out;
    int32_t raw = 0;
    if (scalarOutbound(*b, st.held, &out, &raw)) {
        sendToMeter(out);
    }
    scheduleRequest(propId, b->requestTimeoutMs, [this, propId, gen] { repeatHeld(propId, gen); });
}

StatusCode HondaModuleBase::startLrSelect(const HondaBinding& b,
                                          const VehiclePropValue& value) {
    std::vector<int32_t> elements;
    if (!outboundElements(value, &elements)) {
        return StatusCode::INVALID_ARG;
    }
    std::lock_guard<std::mutex> lock(mRequestMutex);
    RequestState& st = mRequests[b.propId];
    const bool wasPending = st.pending;
    if (!wasPending) {
        holdOperables(b, false);
    }
    const StatusCode sent = sendValue(b, value);
    if (sent != StatusCode::OK) {
        if (!wasPending) {
            releaseOperables(b, false);
        }
        return sent;
    }
    // A change inside the window keeps operable up and restarts it.
    st.pending = true;
    const uint32_t gen = ++st.gen;
    const int32_t key = b.propId;
    scheduleRequest(key, b.requestTimeoutMs, [this, key, gen] { requestTimedOut(key, gen); });
    return StatusCode::OK;
}

void HondaModuleBase::sendStartValue(int32_t propId, uint32_t gen, bool logged) {
    // The interval the platform retries its vehiclehald connection at.
    constexpr int32_t kStartRetryMs = 200;
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const HondaBinding* b = binding(propId);
    if (mRequests[propId].gen != gen) {
        return;  // written since; that value stands
    }
    VehiclePropValue start{};
    start.prop = propId;
    int32_t side = 0;
    if (b->sendInitialAtStart) {
        if (!b->persisted || !readStoredInt32(propId, 0, &start.value.int32Values) ||
            start.value.int32Values.empty()) {
            applyInitialValue(*b, start);
        }
        side = start.value.int32Values.empty() ? b->initialValue : start.value.int32Values[0];
    } else if (!steeringSide(&side)) {
        char line[128];
        (void)std::snprintf(line, sizeof(line),
                            "%s: steering side unknown, initial value kept", b->name);
        HONDA_SPEC_LOG(logTag(), line);
        return;
    } else {
        start.value.int32Values = {side};
    }
    const StatusCode sent = sendValue(*b, start);
    if (sent == StatusCode::OK) {
        // The idle echo compares a reception with what the request signal
        // last carried, which is now the start value.
        RequestState& st = mRequests[propId];
        st.haveSent = true;
        st.sent = side;
        return;
    }
    if (!logged) {
        char line[128];
        (void)std::snprintf(line, sizeof(line), "%s: start value %d not sent (%d), retrying",
                            b->name, side, static_cast<int>(sent));
        HONDA_ERROR_LOG(logTag(), line);
    }
    scheduleRequest(propId, kStartRetryMs,
                    [this, propId, gen] { sendStartValue(propId, gen, true); });
}

bool HondaModuleBase::takeReadRange(const HondaBinding& b, std::size_t element,
                                    int32_t* raw) const {
    if (b.readRanges == nullptr || element >= b.readRangeCount) {
        return true;
    }
    const HondaReadRange& r = b.readRanges[element];
    if (*raw >= r.min && *raw <= r.max) {
        return true;
    }
    char line[128];
    (void)std::snprintf(line, sizeof(line), "%s[%u] Out of range value. value=%d, %s",
                        b.name != nullptr ? b.name : "?", static_cast<unsigned>(element),
                        static_cast<int>(*raw), r.clamp ? "limited" : "not updated");
    HONDA_ERROR_LOG(logTag(), line);
    if (!r.clamp) {
        return false;
    }
    *raw = *raw < r.min ? r.min : r.max;
    return true;
}

bool HondaModuleBase::passesWriteChecks(const HondaBinding& b, const VehiclePropValue& value) {
    if (b.writeChecks == nullptr) {
        return true;
    }
    std::vector<int32_t> values;
    (void)outboundElements(value, &values);
    char line[128];
    if (values.size() != b.writeCheckCount) {
        (void)std::snprintf(line, sizeof(line), "%s: %d",
                            b.writeSizeLog != nullptr ? b.writeSizeLog : "Wrong Data Size",
                            static_cast<int>(values.size()));
        emitSpecLog(line);
        return false;
    }
    bool passed = true;
    for (std::size_t i = 0; i < values.size(); ++i) {
        const HondaWriteCheck& c = b.writeChecks[i];
        if (values[i] < c.min || values[i] > c.max) {
            (void)std::snprintf(line, sizeof(line), "%s: %d",
                                c.outOfRangeLog != nullptr ? c.outOfRangeLog : "Out Of Range",
                                static_cast<int>(values[i]));
            emitSpecLog(line);
            passed = false;
        }
    }
    return passed;
}

bool HondaModuleBase::steeringSide(int32_t* side) const {
    // INFO_DRIVER_SEAT, which the platform takes from the FCP steering
    // position; VehicleAreaSeat ROW_1_LEFT / ROW_1_RIGHT.
    constexpr int32_t kInfoDriverSeat = 0x1540010A;
    constexpr int32_t kSeatRow1Left = 0x0001;
    constexpr int32_t kSeatRow1Right = 0x0004;
    int32_t seat = 0;
    if (!readPeer(kInfoDriverSeat, 0, &seat)) {
        return false;
    }
    if (seat == kSeatRow1Left) {
        *side = 1;
    } else if (seat == kSeatRow1Right) {
        *side = 2;
    } else {
        return false;
    }
    return true;
}

void HondaModuleBase::restartReception(int32_t propId) {
    const HondaBinding* read = binding(propId);
    int32_t afterMs = read != nullptr ? read->commLossMs : 0;
    const auto watched = mMonitorOf.find(propId);
    if (afterMs == 0 && watched != mMonitorOf.end()) {
        afterMs = binding(watched->second.front())->monitorTimeoutMs;
    }
    if (afterMs <= 0) {
        return;
    }
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const uint32_t gen = ++mReceptionGen[propId];
    scheduleRequest(propId, afterMs, [this, propId, gen] { receptionLost(propId, gen); });
}

void HondaModuleBase::restartAreaReception(const HondaBinding& b, int32_t signalId,
                                           int32_t areaId) {
    if (b.commLossMs <= 0) {
        return;
    }
    const int32_t propId = b.propId;
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const uint32_t gen = ++mReceptionGen[signalId];
    scheduleRequest(signalId, b.commLossMs, [this, propId, areaId, signalId, gen] {
        areaReceptionLost(propId, areaId, signalId, gen);
    });
}

void HondaModuleBase::areaReceptionLost(int32_t propId, int32_t areaId, int32_t signalId,
                                        uint32_t gen) {
    std::lock_guard<std::mutex> lock(mRequestMutex);
    if (mReceptionGen[signalId] != gen) {
        return;  // received since
    }
    char line[112];
    (void)std::snprintf(line, sizeof(line),
                        "0x%08X area 0x%08X not received: communication interrupted",
                        static_cast<unsigned>(propId), static_cast<unsigned>(areaId));
    HONDA_ERROR_LOG(logTag(), line);
    const HondaBinding* b = binding(propId);
    setStatus(propId, areaId, PropStatus::ERROR_COMM);
    VehiclePropValue lost{};
    lost.prop = propId;
    lost.areaId = areaId;
    std::vector<int32_t> stored;
    if (b->onCommunicationError != ErrorAction::USE_INITIAL_VALUE &&
        readStoredInt32(propId, areaId, &stored)) {
        lost.value.int32Values = stored;
    } else {
        applyInitialValue(*b, lost);
    }
    lost.status = ::honda::oem::VehiclePropertyStatus::ERROR;
    logStatusRows(*b, 0, lost.value.int32Values, static_cast<int32_t>(lost.status));
    (void)writeAndNotify(lost);
    notifyPropertyError(propId, areaId, StatusCode::NOT_AVAILABLE);
}

void HondaModuleBase::receptionLost(int32_t propId, uint32_t gen) {
    std::lock_guard<std::mutex> lock(mRequestMutex);
    if (mReceptionGen[propId] != gen) {
        return;  // received since
    }
    char line[96];
    (void)std::snprintf(line, sizeof(line), "0x%08X not received: communication interrupted",
                        static_cast<unsigned>(propId));
    HONDA_ERROR_LOG(logTag(), line);
    const HondaBinding* read = binding(propId);
    if (read != nullptr && read->commLossMs > 0) {
        setStatus(propId, 0, PropStatus::ERROR_COMM);
        VehiclePropValue lost{};
        lost.prop = propId;
        std::vector<int32_t> stored;
        if (read->hasLossValue) {
            lost.value.int32Values = {read->lossValue};
        } else if (read->onCommunicationError != ErrorAction::USE_INITIAL_VALUE &&
                   readStoredInt32(propId, 0, &stored)) {
            lost.value.int32Values = stored;
        } else {
            applyInitialValue(*read, lost);
        }
        if (isBytesBinding(*read)) {
            std::lock_guard<std::mutex> bytes(mByteMutex);
            mBytes.erase(propId);
        }
        lost.status = ::honda::oem::VehiclePropertyStatus::ERROR;
        logStatusRows(*read, 0, elementsOf(lost), static_cast<int32_t>(lost.status));
        dropRefresh(propId);
        (void)writeAndNotify(lost);
        notifyPropertyError(propId, 0, StatusCode::NOT_AVAILABLE);
        endRequestsOn(propId);
    }
    // A write watching this signal: the last value stays on the wire; the
    // operable signal drops and a running pulse ends.
    const auto watched = mMonitorOf.find(propId);
    if (watched == mMonitorOf.end()) {
        return;
    }
    for (int32_t writeProp : watched->second) {
        const HondaBinding* b = binding(writeProp);
        if (b->request == RequestSequence::LR_SELECT) {
            RequestState& st = mRequests[writeProp];
            if (st.pending) {
                st.pending = false;
                ++st.gen;
                releaseOperables(*b, false);
            }
        } else {
            std::lock_guard<std::mutex> tx(mTxMutex);
            endPulse(*b);
        }
    }
}

void HondaModuleBase::endRequestsOn(int32_t responsePropId) {
    const auto pairs = mResponseOf.find(responsePropId);
    if (pairs == mResponseOf.end()) {
        return;
    }
    for (int32_t writeProp : pairs->second) {
        const HondaBinding* b = binding(writeProp);
        RequestState& st = mRequests[writeProp];
        VehiclePropValue like{};
        like.prop = writeProp;
        if (st.pending && (b->request == RequestSequence::TIMED_RETURN ||
                           (b->request == RequestSequence::PUSH && b->interruptionPrevious))) {
            // The value sent stays on the wire until the request's own timer
            // returns it to no-operation and releases its operable signals.
            continue;
        }
        if (st.pending) {
            st.pending = false;
            st.haveResponse = false;
            ++st.gen;
            if (b->request == RequestSequence::PUSH) {
                (void)sendNoOperation(*b, like);
            }
            releaseOperables(*b, false);
        }
        if (b->interruptionDefault && sendNoOperation(*b, like) == StatusCode::OK) {
            st.haveSent = true;
            st.sent = b->initialValue;
        }
        if (b->interruptionPrevious && st.haveSent && b->request != RequestSequence::PUSH) {
            like.value.int32Values = {st.sent};
            (void)sendValue(*b, like);
        }
    }
}

void HondaModuleBase::notifyPropertyError(int32_t propId, int32_t areaId, StatusCode code) {
    doSetErrorEvent(propId, areaId, code);
}

void HondaModuleBase::endPulse(const HondaBinding& b) {
    if (mPulseValue.erase(b.propId) == 0U) {
        return;
    }
    ++mPulseGen[b.propId];
    HondaWritePlan zero;
    if (planRevert(b.propId, &zero)) {
        (void)transmitMulti(zero);
    }
    releaseOperables(b, true);
}

void HondaModuleBase::requestTimedOut(int32_t propId, uint32_t gen) {
    std::lock_guard<std::mutex> lock(mRequestMutex);
    const HondaBinding* b = binding(propId);
    RequestState& st = mRequests[propId];
    if (b == nullptr || !st.pending || st.gen != gen) {
        return;  // answered, or requested again since
    }
    st.pending = false;
    VehiclePropValue like{};
    like.prop = propId;
    if (b->request == RequestSequence::SETTING) {
        // Show what the ECU last reported and request that, so the
        // request signal and the reported value agree again.
        int32_t reported = 0;
        if (st.haveResponse && elementAt(st.response, b->responseElement, &reported)) {
            (void)writeAndNotify(st.response);
            like.areaId = st.response.areaId;
            like.value.int32Values = {reported};
            if (sendValue(*b, like) == StatusCode::OK) {
                st.sent = reported;
            }
        } else if (!st.haveResponse && b->noAnswerDefault) {
            noAnswer(*b);
        }
    } else if (b->request != RequestSequence::LR_SELECT) {
        (void)sendNoOperation(*b, like);  // PUSH, TIMED_RETURN
    }
    st.haveResponse = false;
    releaseOperables(*b, false);
}

void HondaModuleBase::noAnswer(const HondaBinding& b) {
    const HondaBinding* r = binding(b.requestResponsePropId);
    if (r != nullptr) {
        VehiclePropValue shown{};
        shown.prop = r->propId;
        applyInitialValue(*r, shown);
        shown.status = statusFor(getStatus(r->propId, 0));
        logStatusRows(*r, 0, elementsOf(shown), static_cast<int32_t>(shown.status));
        (void)writeAndNotify(shown);
    }
    VehiclePropValue like{};
    like.prop = b.propId;
    if (sendNoOperation(b, like) == StatusCode::OK) {
        RequestState& st = mRequests[b.propId];
        st.haveSent = true;
        st.sent = b.initialValue;
    }
}

StatusCode HondaModuleBase::sendNoOperation(const HondaBinding& b,
                                            const VehiclePropValue& like) {
    if (isMultiSignalWrite(b.propId)) {
        HondaWritePlan zero;
        if (!planRevert(b.propId, &zero)) {
            return StatusCode::INVALID_ARG;  // GCOVR_EXCL_LINE: in the table, so it plans
        }
        std::lock_guard<std::mutex> tx(mTxMutex);
        return transmitMulti(zero);
    }
    VehiclePropValue none = like;
    none.value.int32Values = {b.initialValue};
    none.value.int64Values.clear();
    none.value.byteValues.clear();
    return sendValue(b, none);
}

StatusCode HondaModuleBase::publishInbound(const VehiclePropValue& value) {
    const auto pairs = mResponseOf.find(value.prop);
    int32_t first = 0;
    if (pairs == mResponseOf.end() || !firstElement(value, &first)) {
        if (!refreshPending(value.prop) && repeatsLastEvent(value)) {
            return storeOnly(value);
        }
        return publishRefreshed(value);
    }
    std::lock_guard<std::mutex> lock(mRequestMutex);
    bool hold = false;
    bool answered = false;  // the reception ends a request: always an event
    for (int32_t writeProp : pairs->second) {
        const HondaBinding* b = binding(writeProp);
        RequestState& st = mRequests[writeProp];
        int32_t got = 0;
        if (b == nullptr || !st.pending || !elementAt(value, b->responseElement, &got)) {
            continue;
        }
        if (b->request == RequestSequence::SETTING) {
            if (got == st.requested) {
                st.pending = false;
                answered = true;
                st.haveResponse = false;
                ++st.gen;
                releaseOperables(*b, false);
            } else {
                // Held until the answer matches or the request times out.
                st.response = value;
                st.haveResponse = true;
                hold = true;
            }
        } else if (b->request == RequestSequence::PUSH &&
                   (!st.haveBaseline || got != st.baseline)) {
            st.pending = false;
            answered = true;
            ++st.gen;
            VehiclePropValue like{};
            like.prop = writeProp;
            (void)sendNoOperation(*b, like);
            releaseOperables(*b, false);
        }
    }
    if (hold) {
        return StatusCode::OK;
    }
    const StatusCode published = !answered && repeatsLastEvent(value)
                                         ? storeOnly(value)
                                         : writeAndNotify(value);
    // An idle SETTING property sends the reported value back on its
    // request signal, once per change. A value not received yet (-1), or
    // one its table cannot carry, leaves the last one on the wire.
    for (int32_t writeProp : pairs->second) {
        const HondaBinding* b = binding(writeProp);
        RequestState& st = mRequests[writeProp];
        int32_t got = 0;
        if (b == nullptr || st.pending || b->request != RequestSequence::SETTING ||
            !elementAt(value, b->responseElement, &got) || got < 0 ||
            (st.haveSent && st.sent == got)) {
            continue;
        }
        VehiclePropValue echo{};
        echo.prop = writeProp;
        echo.areaId = value.areaId;
        echo.value.int32Values = {got};
        if (sendValue(*b, echo) == StatusCode::OK) {
            st.haveSent = true;
            st.sent = got;
        }
    }
    return published;
}

void HondaModuleBase::holdOperable(int32_t signalId, bool txHeld) {
    if (signalId == 0) {
        return;
    }
    std::unique_lock<std::mutex> tx(mTxMutex, std::defer_lock);
    if (!txHeld) {
        tx.lock();
    }
    std::lock_guard<std::mutex> lock(mOperableMutex);
    const bool first = operableTotal(signalId) == 0;
    ++mOperableHolds[signalId][this];
    if (first) {
        sendOperable(signalId, 1);
    }
}

void HondaModuleBase::releaseOperable(int32_t signalId, bool txHeld) {
    if (signalId == 0) {
        return;
    }
    std::unique_lock<std::mutex> tx(mTxMutex, std::defer_lock);
    if (!txHeld) {
        tx.lock();
    }
    std::lock_guard<std::mutex> lock(mOperableMutex);
    int32_t& holds = mOperableHolds[signalId][this];
    if (holds > 0 && --holds == 0 && operableTotal(signalId) == 0) {
        sendOperable(signalId, 0);
    }
}

void HondaModuleBase::holdOperables(const HondaBinding& b, bool txHeld) {
    holdOperable(b.operableSignalId, txHeld);
    holdOperable(b.operableSignalId2, txHeld);
}

void HondaModuleBase::releaseOperables(const HondaBinding& b, bool txHeld) {
    if (b.operableByElement1) {
        // A SETTING binding: the caller holds mRequestMutex.
        int32_t& held = mRequests[b.propId].heldOperable;
        releaseOperable(held, txHeld);
        held = 0;
        return;
    }
    releaseOperable(b.operableSignalId2, txHeld);
    releaseOperable(b.operableSignalId, txHeld);
}

void HondaModuleBase::sendOperable(int32_t signalId, int32_t raw) {
    HondaWritePlan plan;
    plan.clearFrame = false;
    if (!frameOfSignal(signalId, &plan.frameId)) {
        char line[96];
        (void)std::snprintf(line, sizeof(line),
                            "CID operable signal 0x%08X is in no frame",
                            static_cast<unsigned>(signalId));
        HONDA_ERROR_LOG(logTag(), line);
        return;
    }
    plan.fields.push_back({signalId, raw});
    (void)transmitMulti(plan);
}

bool HondaModuleBase::frameOfSignal(int32_t signalId, int32_t* frameId) {
    uint32_t frame = 0U;
    uint8_t dlc = 0U;
    if (getCanFrameID(signalId, frame, dlc) != StatusCode::OK) {
        return false;
    }
    *frameId = static_cast<int32_t>(frame);
    return true;
}

void HondaModuleBase::scheduleRequest(int32_t propId, int32_t afterMs,
                                      std::function<void()> fn) {
    if (!mRequestTimer) {
        mRequestTimer = std::make_unique<HondaOneShotTimer>();
    }
    mRequestTimer->arm(static_cast<int64_t>(static_cast<uint32_t>(propId)),
                       afterMs, std::move(fn));
}

void HondaModuleBase::scheduleKeyed(int64_t key, int32_t afterMs, std::function<void()> fn) {
    if (!mRequestTimer) {
        mRequestTimer = std::make_unique<HondaOneShotTimer>();
    }
    mRequestTimer->arm(key, afterMs, std::move(fn));
}

bool HondaModuleBase::encoderValueFor(int32_t signalId, int32_t raw,
                                      VehiclePropValue* v) {
    switch (static_cast<uint32_t>(signalId) & kPropTypeMask) {
        case kTypeBytes:
            if (raw < 0 || raw > 0xFF) {
                return false;
            }
            v->value.byteValues = {static_cast<uint8_t>(raw)};
            return true;
        case kTypeInt64:
        case kTypeInt64Vec:
            v->value.int64Values = {static_cast<int64_t>(raw)};
            return true;
        case kTypeString:
            v->value.stringValue = std::to_string(raw);
            return true;
        default:
            v->value.int32Values = {raw};
            return true;
    }
}

bool HondaModuleBase::isMultiSignalWrite(int32_t propId) {
    for (std::size_t i = 0U; i < kHondaWriteSignalCount; ++i) {
        if (kHondaWriteSignals[i].propId == propId) {
            return true;
        }
    }
    return false;
}

bool HondaModuleBase::planMultiWrite(int32_t propId,
                                     const std::vector<int32_t>& elements,
                                     HondaWritePlan* out) {
    if (out == nullptr || elements.empty()) {
        return false;
    }
    out->frameId = 0;
    out->clearFrame = false;
    out->fields.clear();
    for (std::size_t i = 0U; i < kHondaClearFramePropCount; ++i) {
        if (kHondaClearFrameProps[i] == propId) {
            out->clearFrame = true;
            break;
        }
    }

    bool found = false;
    bool selectShaped = false;
    bool selected = false;
    for (std::size_t i = 0U; i < kHondaWriteSignalCount; ++i) {
        const HondaWriteSignal& s = kHondaWriteSignals[i];
        if (s.propId != propId) {
            continue;
        }
        // Every field of a plan goes into one frame: the ids past the
        // first are allocated per frame, so two frames would mean two
        // transmissions and the accumulation below would be wrong.
        if (found && out->frameId != s.frameId) {
            return false;
        }
        found = true;
        out->frameId = s.frameId;
        switch (s.role) {
            case HondaWriteRole::kElement: {
                if (s.arg < 0 ||
                    static_cast<std::size_t>(s.arg) >= elements.size()) {
                    return false;
                }
                out->fields.push_back(
                        {s.signalId, elements[static_cast<std::size_t>(s.arg)]});
                break;
            }
            case HondaWriteRole::kConst:
                out->fields.push_back({s.signalId, s.arg});
                break;
            case HondaWriteRole::kSelect:
                selectShaped = true;
                if (elements[0] != s.arg) {
                    break;
                }
                if (elements.size() < 2U) {
                    return false;
                }
                out->fields.push_back({s.signalId, elements[1]});
                selected = true;
                break;
            case HondaWriteRole::kConstIf:
                if (elements[0] == s.arg) {
                    out->fields.push_back({s.signalId, s.value});
                }
                break;
            case HondaWriteRole::kElementUnless: {
                if (s.arg < 0 ||
                    static_cast<std::size_t>(s.arg) >= elements.size()) {
                    return false;
                }
                const int32_t e = elements[static_cast<std::size_t>(s.arg)];
                if (e != s.value) {
                    out->fields.push_back({s.signalId, e});
                }
                break;
            }
        }
    }
    if (!found) {
        return false;
    }
    // A selector the sheet does not list reaches no signal, and
    // behaviorOnInputOutOfRange is DISCARD — nothing goes out. Selector 0
    // is "Unoperated", which IS the cleared frame and is transmitted.
    if (selectShaped && !selected && elements[0] != 0) {
        return false;
    }
    return true;
}

StatusCode HondaModuleBase::setMultiSignal(const HondaBinding& b,
                                           const VehiclePropValue& value) {
    std::vector<int32_t> elements;
    if (!outboundElements(value, &elements)) {
        return StatusCode::INVALID_ARG;
    }
    HondaWritePlan plan;
    if (!planMultiWrite(b.propId, elements, &plan)) {
        return StatusCode::INVALID_ARG;
    }
    std::vector<int32_t> raws;
    raws.reserve(plan.fields.size());
    for (const HondaWriteField& f : plan.fields) {
        raws.push_back(f.raw);
    }
    logWrittenOutputs(b, value.areaId, raws);

    const int32_t after = revertAfterMs(b.propId);
    {
        std::lock_guard<std::mutex> lock(mTxMutex);
        const auto running = mPulseValue.find(b.propId);
        const bool inPulse = after > 0 && running != mPulseValue.end();
        const bool released = std::all_of(elements.begin(), elements.end(),
                                          [](int32_t e) { return e == 0; });
        if (b.request == RequestSequence::CONTINUOUS && inPulse && !released) {
            if (running->second != elements) {
                return StatusCode::OK;  // another switch inside the pulse is ignored
            }
            // The same switch again only restarts the pulse.
        } else {
            if (after > 0 && !inPulse && !released) {
                holdOperables(b, true);
            }
            const StatusCode sent = transmitMulti(plan);
            if (sent != StatusCode::OK) {
                if (after > 0 && !inPulse && !released) {
                    releaseOperables(b, true);
                }
                return sent;
            }
        }
        if (after > 0 && released) {
            // Released: the zero is already out; the pulse ends here.
            ++mPulseGen[b.propId];
            if (inPulse) {
                mPulseValue.erase(b.propId);
                releaseOperables(b, true);
            }
        } else if (after > 0) {
            // A pulse-shaped write goes back to 0 on its own. The key is
            // the property, so a second press of it inside the window
            // restarts the pulse rather than leaving two pending, and
            // another property's press on the same frame leaves this
            // one's alone.
            HondaWritePlan revert;
            if (planRevert(b.propId, &revert)) {
                const int32_t key = b.propId;
                const int32_t operable = b.operableSignalId;
                const int32_t operable2 = b.operableSignalId2;
                const uint32_t gen = ++mPulseGen[key];
                mPulseValue[key] = elements;
                scheduleRevert(key, after, [this, revert, key, operable, operable2, gen] {
                    std::lock_guard<std::mutex> guard(mTxMutex);
                    if (mPulseGen[key] != gen) {
                        return;  // written again since; that write owns the pulse
                    }
                    const StatusCode r = transmitMulti(revert);
                    mPulseValue.erase(key);
                    releaseOperable(operable2, true);
                    releaseOperable(operable, true);
                    if (r != StatusCode::OK) {
                        char line[80];
                        (void)std::snprintf(line, sizeof(line),
                                            "revert of frame 0x%X failed: %d",
                                            static_cast<unsigned>(revert.frameId),
                                            static_cast<int>(r));
                        HONDA_ERROR_LOG(logTag(), line);
                    }
                });
            }
        }
    }
    // The store keeps what the client wrote, not the fields it became:
    // the property has one value and several raws.
    return writeAndNotify(value);
}

int32_t HondaModuleBase::revertAfterMs(int32_t propId) {
    for (std::size_t i = 0U; i < kHondaWriteRevertCount; ++i) {
        if (kHondaWriteReverts[i].propId == propId) {
            return kHondaWriteReverts[i].afterMs;
        }
    }
    return 0;
}

bool HondaModuleBase::planRevert(int32_t propId, HondaWritePlan* out) {
    if (out == nullptr) {
        return false;
    }
    out->frameId = 0;
    out->clearFrame = false;
    out->fields.clear();
    for (std::size_t i = 0U; i < kHondaClearFramePropCount; ++i) {
        if (kHondaClearFrameProps[i] == propId) {
            out->clearFrame = true;
            break;
        }
    }
    bool found = false;
    for (std::size_t i = 0U; i < kHondaWriteSignalCount; ++i) {
        const HondaWriteSignal& s = kHondaWriteSignals[i];
        if (s.propId != propId) {
            continue;
        }
        found = true;
        out->frameId = s.frameId;
        if (out->clearFrame) {
            continue;  // the cleared frame is the zero of every field
        }
        out->fields.push_back({s.signalId, 0});
    }
    return found;
}

StatusCode HondaModuleBase::transmitMulti(const HondaWritePlan& plan) {
    if (plan.fields.empty() && !plan.clearFrame) {
        return StatusCode::OK;
    }
    const uint32_t frameId = static_cast<uint32_t>(plan.frameId);
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame));
    if (plan.clearFrame) {
        // Take the held frame for its id and length, zero the payload and
        // put it back, so the fields below land in an empty frame.
        if (::honda::oem::pasa::DATA_NG ==
            getCanframeData(frameId, 0U, candata)) {
            char line[80];
            (void)std::snprintf(line, sizeof(line),
                                "multi-signal write: no held frame 0x%X",
                                frameId);
            HONDA_ERROR_LOG(logTag(), line);
            return StatusCode::INTERNAL_ERROR;
        }
        (void)memset(&candata.data[0], 0x00, sizeof(candata.data));
        const StatusCode cleared = setCanframeData(frameId, candata);
        if (StatusCode::OK != cleared) {
            return cleared;
        }
    }
    for (const HondaWriteField& f : plan.fields) {
        VehiclePropValue one;
        one.prop = f.signalId;
        one.areaId = 0;
        if (!encoderValueFor(f.signalId, f.raw, &one)) {
            return StatusCode::INVALID_ARG;
        }
        // The encoder reloads the held frame, writes this one field into
        // it and hands it back; handing it back to the parser is what
        // makes the next field accumulate rather than replace.
        const StatusCode encoded =
                ConvertVehiclePropValueToCanFrame(one, candata);
        if (StatusCode::OK != encoded) {
            return encoded;
        }
        const StatusCode held = setCanframeData(frameId, candata);
        if (StatusCode::OK != held) {
            return held;
        }
    }
    return write_CanData(candata);
}

StatusCode HondaModuleBase::transmitFrameBytes(int32_t frameId,
                                               const std::vector<uint8_t>& data) {
    const uint32_t frame = static_cast<uint32_t>(frameId);
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame));
    if (::honda::oem::pasa::DATA_NG == getCanframeData(frame, 0U, candata)) {
        char line[80];
        (void)std::snprintf(line, sizeof(line), "frame write: no held frame 0x%X", frame);
        HONDA_ERROR_LOG(logTag(), line);
        return StatusCode::INTERNAL_ERROR;
    }
    if (data.size() != candata.len) {
        char line[96];
        (void)std::snprintf(line, sizeof(line), "frame write: %zu bytes for frame 0x%X of %u",
                            data.size(), frame, static_cast<unsigned>(candata.len));
        HONDA_ERROR_LOG(logTag(), line);
        return StatusCode::INTERNAL_ERROR;
    }
    (void)memcpy(&candata.data[0], data.data(), data.size());
    const StatusCode held = setCanframeData(frame, candata);
    if (StatusCode::OK != held) {
        return held;
    }
    return write_CanData(candata);
}

StatusCode HondaModuleBase::handleSet(const VehiclePropValue& value) {
    const HondaBinding* b = binding(value.prop);
    if (b == nullptr) {
        return StatusCode::INVALID_ARG;
    }
    if (!gateByPower(*b)) {
        return StatusCode::NOT_AVAILABLE;
    }
    if (!checkDependency(*b)) {
        return StatusCode::NOT_AVAILABLE;
    }
    if (!passesWriteChecks(*b, value)) {
        return StatusCode::INVALID_ARG;
    }
    if (b->mirrorPropId != 0) {
        return mirrorWrite(*b, value);
    }
    switch (b->request) {
        case RequestSequence::SETTING:
        case RequestSequence::PUSH:
            return startRequest(*b, value);
        case RequestSequence::TIMED_RETURN:
            return startTimedReturn(*b, value);
        case RequestSequence::LR_SELECT:
            return startLrSelect(*b, value);
        case RequestSequence::HOLD_REPEAT:
            return startHoldRepeat(*b, value);
        case RequestSequence::NONE:
        case RequestSequence::CONTINUOUS:
        case RequestSequence::PULSE:
            break;
    }
    const StatusCode sent = sendValue(*b, value);
    IHondaPersistentStore* store = persistentStore();
    if (sent == StatusCode::OK && b->persisted && store != nullptr &&
        !store->save(b->propId, value.value.int32Values)) {
        char line[96];
        (void)std::snprintf(line, sizeof(line), "0x%08X not kept: the persistent store refused it",
                            static_cast<unsigned>(b->propId));
        HONDA_ERROR_LOG(logTag(), line);
    }
    return sent;
}

StatusCode HondaModuleBase::sendValue(const HondaBinding& binding,
                                      const VehiclePropValue& value) {
    const HondaBinding* b = &binding;
    // The branch sits ahead of the transport switch below because
    // kHondaWriteSignals is built from CAN write bindings alone: a
    // property in it rides CAN whatever its binding says.
    if (isMultiSignalWrite(value.prop)) {
        return setMultiSignal(*b, value);
    }
    VehiclePropValue outbound;
    int32_t raw = 0;
    if (!scalarOutbound(*b, value, &outbound, &raw)) {
        return StatusCode::INVALID_ARG;
    }
    // Every accepted write logs its rows; a value the vehicle echoes back
    // does not log again. Only row 0 is fed here — the TX path converts a
    // single scalar — except for a vector going to the Meter, which
    // carries every element and logs each.
    if (b->transport == Transport::IPC_METER && outbound.value.int32Values.size() > 1U) {
        logWrittenOutputs(*b, value.areaId, outbound.value.int32Values);
    } else {
        logWrittenOutputs(*b, value.areaId, {raw});
    }

    // Route by the property's Tier-1 transport. An IPC property never
    // reaches the CAN encoder, which would drop it silently as "not CAN
    // data".
    switch (b->transport) {
        case Transport::CAN_SIGNAL:
            return transmitCan(*b, outbound, raw);
        case Transport::SETTING_GCC:
            return transmitGcc(outbound);
        case Transport::IPC_OTHER:
        case Transport::IPC_SOMEIP:
            return routeViaIpc(outbound);
        case Transport::IPC_METER:
            return routeToMeter(outbound);
    }
    return StatusCode::INTERNAL_ERROR;  // GCOVR_EXCL_LINE: switch is exhaustive
}

bool HondaModuleBase::handleInbound(const VehiclePropValue& value) {
    if (mStartHeld.load()) {
        sendStartValues();
    }
    SignalTarget target{};
    const bool isSignal = signalTarget(value.prop, &target);
    const HondaBinding* owner = binding(isSignal ? target.propId : value.prop);
    if (owner != nullptr && owner->ig1Gated && ig1Off()) {
        return true;  // IG1 OFF: received, not reflected, interruption not judged
    }
    if (owner != nullptr && owner->altSignalId != 0) {
        if (!takeSource(*owner, value.prop)) {
            return true;  // the other source feeds this property
        }
        if (value.prop == owner->altSignalId) {
            VehiclePropValue own = value;
            own.prop = owner->propId;
            return receiveOwn(own);
        }
    }
    if (isSignal) {
        const HondaBinding* routed = binding(target.propId);
        if (routed != nullptr && routed->areaRoutes != nullptr) {
            return mergeAreaSignal(*routed, target, value);
        }
        if (routed != nullptr && routed->elementFrame != nullptr) {
            return mergeFramedSignal(*routed, target, value);
        }
        if (routed != nullptr && routed->anyOfSignals > 0) {
            return mergeAnyOf(*routed, target, value);
        }
        restartReception(target.propId);
        return mergeReadSignal(target, value);
    }
    if (owner != nullptr && owner->confirmCount > 0 && !confirmed(*owner, value)) {
        restartReception(value.prop);  // received, so not interrupted
        return true;
    }
    const bool taken = receiveOwn(value);
    if (taken && owner != nullptr && owner->resetPropId != 0) {
        resetOnReception(*owner, value);
    }
    return taken;
}

bool HondaModuleBase::confirmed(const HondaBinding& b, const VehiclePropValue& value) {
    int32_t raw = 0;
    if (!firstElement(value, &raw)) {
        return true;  // no value: receiveOwn() drops it
    }
    const bool lost = getStatus(b.propId, value.areaId) == PropStatus::ERROR_COMM;
    std::lock_guard<std::mutex> lock(mConfirmMutex);
    ConfirmState& c = mConfirm[b.propId];
    if (lost && !c.recount) {
        c.count = 0;  // once per loss
        c.recount = true;
    }
    c.count = c.count > 0 && c.raw == raw ? c.count + 1 : 1;
    c.raw = raw;
    if (c.count < b.confirmCount) {
        return false;
    }
    c.count = b.confirmCount;
    c.recount = false;
    return true;
}

void HondaModuleBase::resetOnReception(const HondaBinding& b, const VehiclePropValue& value) {
    int32_t raw = 0;
    const HondaBinding* target = binding(b.resetPropId);
    if (target == nullptr || !firstElement(value, &raw)) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(mConfirmMutex);
        const auto last = mResetLast.find(b.propId);
        const bool changed = last == mResetLast.end() || last->second != raw;
        mResetLast[b.propId] = raw;
        if (raw != b.resetOnRaw || !changed) {
            return;
        }
    }
    VehiclePropValue reset{};
    reset.prop = target->propId;
    reset.areaId = value.areaId;
    applyInitialValue(*target, reset);
    (void)writeAndNotify(reset);
    (void)sendNoOperation(*target, reset);
}

bool HondaModuleBase::takeSource(const HondaBinding& b, int32_t signalId) {
    std::lock_guard<std::mutex> lock(mSourceMutex);
    const auto it = mSource.find(b.propId);
    if (it != mSource.end()) {
        return it->second == signalId;
    }
    mSource[b.propId] = signalId;
    char line[112];
    (void)std::snprintf(line, sizeof(line), "0x%08X source 0x%08X selected, 0x%08X ignored",
                        static_cast<unsigned>(b.propId), static_cast<unsigned>(signalId),
                        static_cast<unsigned>(signalId == b.propId ? b.altSignalId : b.propId));
    emitSpecLog(line);
    return true;
}

bool HondaModuleBase::mergeByteSignal(const HondaBinding& b, const SignalTarget& rs,
                                      const VehiclePropValue& value) {
    int32_t raw = 0;
    const std::size_t element = static_cast<std::size_t>(rs.element);
    if (!firstElement(value, &raw) || raw < 0 || raw > 0xFF ||
        (b.expectedByteValueCount > 0U && element >= b.expectedByteValueCount)) {
        return false;
    }
    std::vector<int32_t> row(element + 1U, 0);
    row.back() = raw;
    logSpecOutputs(b, value.areaId, row, rs.element,
                   static_cast<int32_t>(::honda::oem::VehiclePropertyStatus::AVAILABLE));
    VehiclePropValue update = value;
    update.prop = rs.propId;
    update.value.int32Values.clear();
    {
        std::lock_guard<std::mutex> lock(mByteMutex);
        auto it = mBytes.find(rs.propId);
        if (it == mBytes.end()) {
            it = mBytes.emplace(rs.propId, b.initialByteValues).first;
        }
        std::vector<uint8_t>& bytes = it->second;
        if (bytes.size() <= element) {
            bytes.resize(element + 1U, 0);
        }
        bytes[element] = static_cast<uint8_t>(raw);
        update.value.byteValues = bytes;
    }
    setStatus(rs.propId, value.areaId, PropStatus::AVAILABLE);
    return publishInbound(update) == StatusCode::OK;
}

bool HondaModuleBase::mergeAnyOf(const HondaBinding& b, const SignalTarget& rs,
                                 const VehiclePropValue& value) {
    int32_t raw = 0;
    if (!firstElement(value, &raw) || rs.element >= b.anyOfSignals) {
        return false;
    }
    const std::size_t element = static_cast<std::size_t>(rs.element);
    std::vector<int32_t> row(element + 1U, 0);
    row.back() = raw;
    logSpecOutputs(b, value.areaId, row, rs.element,
                   static_cast<int32_t>(::honda::oem::VehiclePropertyStatus::AVAILABLE));
    {
        std::lock_guard<std::mutex> lock(mByteMutex);
        std::vector<AnyOfSignal>& signals = mAnyOf[b.propId];
        signals.resize(static_cast<std::size_t>(b.anyOfSignals));
        AnyOfSignal& signal = signals[element];
        signal.raw = raw;
        const uint32_t gen = ++signal.gen;
        if (b.commLossMs > 0) {
            const int32_t propId = b.propId;
            const int32_t index = rs.element;
            scheduleKeyed(frameKey(propId, index), b.commLossMs,
                          [this, propId, index, gen] { anyOfLost(propId, index, gen); });
        }
    }
    publishAnyOf(b, false);
    return true;
}

void HondaModuleBase::anyOfLost(int32_t propId, int32_t index, uint32_t gen) {
    const HondaBinding* b = binding(propId);
    {
        std::lock_guard<std::mutex> lock(mByteMutex);
        std::vector<AnyOfSignal>& signals = mAnyOf[propId];
        const std::size_t i = static_cast<std::size_t>(index);
        if (b == nullptr || i >= signals.size() || signals[i].gen != gen) {
            return;  // received since
        }
        signals[i].raw = -1;
    }
    char line[112];
    (void)std::snprintf(line, sizeof(line),
                        "0x%08X signal %d not received: communication interrupted",
                        static_cast<unsigned>(propId), static_cast<int>(index));
    HONDA_ERROR_LOG(logTag(), line);
    publishAnyOf(*b, true);
}

void HondaModuleBase::publishAnyOf(const HondaBinding& b, bool lost) {
    bool known = true;
    bool any = false;
    {
        std::lock_guard<std::mutex> lock(mByteMutex);
        for (const AnyOfSignal& signal : mAnyOf[b.propId]) {
            known = known && signal.raw >= 0;
            any = any || signal.raw > 0;
        }
    }
    VehiclePropValue v{};
    v.prop = b.propId;
    if (known) {
        v.value.byteValues = {static_cast<uint8_t>(any ? 1 : 0)};
        setStatus(b.propId, 0, PropStatus::AVAILABLE);
        (void)publishInbound(v);
        return;
    }
    if (!lost) {
        return;  // a signal not received yet: the initial value stands
    }
    applyInitialValue(b, v);
    v.status = ::honda::oem::VehiclePropertyStatus::ERROR;
    setStatus(b.propId, 0, PropStatus::ERROR_COMM);
    logStatusRows(b, 0, elementsOf(v), static_cast<int32_t>(v.status));
    (void)writeAndNotify(v);
    notifyPropertyError(b.propId, 0, StatusCode::NOT_AVAILABLE);
}

bool HondaModuleBase::receiveOwn(const VehiclePropValue& value) {
    restartReception(value.prop);
    const HondaBinding* b = binding(value.prop);
    if (b == nullptr) {
        ALOGE(
                "%s: No binding found for prop=0x%08X",
                __func__,
                static_cast<uint32_t>(value.prop));

        return false;
    }
    // BYTES path first: a well-formed BYTES value has an EMPTY
    // int32Values, so this must run before the int32 checks. The payload
    // is published as-is (no value table applies to a byte string); a
    // wrong-sized one is dropped rather than handed to a client that
    // indexes into it.
    if (!b->initialByteValues.empty() || b->expectedByteValueCount > 0U) {
        if (value.value.byteValues.empty() ||
            (b->expectedByteValueCount > 0U &&
             value.value.byteValues.size() != b->expectedByteValueCount)) {
            return false;
        }
        const PropStatus held = inboundStatus(value);
        logSpecOutputs(*b, value.areaId, elementsOf(value), -1,
                       static_cast<int32_t>(statusFor(held)));
        setStatus(value.prop, value.areaId, held);
        VehiclePropValue update = value;
        if (held != PropStatus::AVAILABLE) {
            update.status = statusFor(held);
        }
        return publishInbound(update) == StatusCode::OK;
    }

    /*
     * Existing INT32 / INT32_VEC path.
     */
    if (value.value.int32Values.empty()) {
        ALOGE(
                "%s: Empty int32 value for prop=0x%08X",
                __func__,
                static_cast<uint32_t>(value.prop));

        return false;
    }
    if (b->expectedInt32ValueCount > 0U &&
        value.value.int32Values.size() != b->expectedInt32ValueCount) {
        return false;
    }
    // HAPPI "Expected Log Output" — the sheets ask for the RAW wire
    // values, so this runs BEFORE the value table maps them, and before
    // the out-of-range branch below drops the update: a value the sheet
    // does not know about is exactly what an integrator needs to see.
    const PropStatus held = inboundStatus(value);
    logSpecOutputs(*b, value.areaId, value.value.int32Values, -1,
                   held != PropStatus::AVAILABLE
                       ? static_cast<int32_t>(statusFor(held))
                       : receivedStatus(*b, value.areaId, value.value.int32Values[0]));

    int32_t raw = value.value.int32Values[0];
    if (ignoresRaw(*b, raw)) {
        return true;  // received, not a change
    }
    if (!takeReadRange(*b, 0U, &raw)) {
        return true;  // the last value stands
    }
    int32_t meaning = 0;
    if (!applyValueTable(*b, raw, &meaning)) {
        // Out-of-table wire value → behaviorOnInputOutOfRange.
        switch (b->onInputOutOfRange) {
            case ErrorAction::USE_INITIAL_VALUE: {
                VehiclePropValue seed = value;
                applyInitialValue(*b, seed);
                setStatus(value.prop, value.areaId, PropStatus::AVAILABLE);
                return publishInbound(seed) == StatusCode::OK;
            }

            case ErrorAction::REJECT_WITH_ERROR:
            case ErrorAction::SET_UNAVAILABLE:
                setStatus(value.prop, value.areaId, PropStatus::ERROR_COMM);
                return false;

            case ErrorAction::RETAIN_PREVIOUS:
            case ErrorAction::DISCARD:
            case ErrorAction::IGNORE:
            case ErrorAction::NO_ACTION:
            case ErrorAction::UNKNOWN:
            default:
                return false;  // drop the input; last good value stands
        }
    }
    setStatus(value.prop, value.areaId, held);
    VehiclePropValue update = value;
    if (held != PropStatus::AVAILABLE) {
        update.status = statusFor(held);
    }
    // A vector property must never be published shorter than its seed:
    // Honda's apps index into it. CAN decoding delivers ONE signal at a
    // time, so widen a short update to the binding's initial length
    // (unset elements keep their initial value) before placing the
    // decoded meaning in element [0].
    if (update.value.int32Values.size() < b->initialInt32Values.size()) {
        std::vector<int32_t> widened = b->initialInt32Values;
        for (std::size_t i = 0; i < update.value.int32Values.size(); ++i) {
            widened[i] = update.value.int32Values[i];
        }
        update.value.int32Values = widened;
    }
    update.value.int32Values[0] = convertInbound(*b, meaning);
    return publishInbound(update) == StatusCode::OK;
}

void HondaModuleBase::onPowerStateChanged(bool fullPower) {
    // R12 default reaction from the binding's spec power action:
    // SET_UNAVAILABLE gates the property off until full power returns;
    // USE_INITIAL_VALUE / SEND_INITIAL_ON_BUS re-seed on the way up.
    for (auto& entry : mBindings) {
        const HondaBinding& b = entry.second;
        if (!fullPower && b.powerBehavior == PowerBehavior::SET_UNAVAILABLE) {
            setStatus(b.propId, 0, PropStatus::UNAVAILABLE);
        } else if (fullPower) {
            if (getStatus(b.propId, 0) == PropStatus::UNAVAILABLE) {
                setStatus(b.propId, 0, PropStatus::NOT_INITIALIZED);
            }
            if (b.sendInitialAtStart) {
                std::lock_guard<std::mutex> lock(mRequestMutex);
                if (std::find(mStartPending.begin(), mStartPending.end(), b.propId) ==
                    mStartPending.end()) {
                    mStartPending.push_back(b.propId);
                }
                mStartHeld = true;
            }
            // An LR select keeps the value last sent across resume.
            if (b.request != RequestSequence::LR_SELECT &&
                (b.powerBehavior == PowerBehavior::USE_INITIAL_VALUE ||
                 b.powerBehavior == PowerBehavior::SEND_INITIAL_ON_BUS)) {
                VehiclePropValue seed{};
                seed.prop = b.propId;
                seed.areaId = 0;

                applyInitialValue(b, seed);

                const StatusCode status = writeAndNotify(seed);

                if (status != StatusCode::OK) {
                    ALOGE(
                            "%s: Failed to apply initial value "
                            "prop=0x%08X status=%d",
                            __func__,
                            static_cast<uint32_t>(b.propId),
                            static_cast<int32_t>(status));
                }
            }
        }
    }
}

void HondaModuleBase::resetAllProperties() {
    // R04 — SysCmm data reset: re-seed every bound property with its
    // initial value and mark it NOT_INITIALIZED until fresh CAN data.
    for (auto& entry : mBindings) {
        const HondaBinding& b = entry.second;
        VehiclePropValue seed{};
        seed.prop = b.propId;
        seed.areaId = 0;

        applyInitialValue(b, seed);
        writeAndNotify(seed);
        setStatus(b.propId, 0, PropStatus::NOT_INITIALIZED);
        IHondaPersistentStore* store = persistentStore();
        if (b.persisted && store != nullptr) {
            (void)store->remove(b.propId);
        }
    }
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
