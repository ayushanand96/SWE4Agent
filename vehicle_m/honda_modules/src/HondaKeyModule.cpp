/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaKeyModule.cpp — see HondaKeyModule.h.
 */
#include <honda/oem/modules/HondaKeyModule.h>

#include <atomic>
#include <cstdio>

#if defined(HONDA_KEY_USRCMM)
#include <usrcmmlib.h>
#endif

// HAPPI Common "Log output": the Error level when an error occurs.
#if defined(__ANDROID__)
#include <log/log.h>
#define HONDA_KEY_ERROR(tag, msg) \
    ((void)__android_log_print(ANDROID_LOG_ERROR, (tag), "%s", (msg)))
#else
#define HONDA_KEY_ERROR(tag, msg) ((void)std::fprintf(stderr, "E/%s: %s\n", (tag), (msg)))
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {

// Multimedia-pad areas (1-10 = A-J) of the gesture area table, read with
// the 26M key and event code lists. Talk F, track left C, track right D;
// a swipe on the volume pad: I up, J down. Areas the lists do not settle
// (the cross pad's up, down and centre, the volume mute push, the ECU
// adjust switch) report nothing.
constexpr uint8_t kAreaC = 3;
constexpr uint8_t kAreaD = 4;
constexpr uint8_t kAreaF = 6;
constexpr uint8_t kAreaI = 9;
constexpr uint8_t kAreaJ = 10;

constexpr int32_t kKeycodeVoiceAssist = 231;
constexpr int32_t kKeycodeVolumeMute = 164;
constexpr int32_t kKeycodeMediaPrevious = 88;
constexpr int32_t kKeycodeMediaNext = 87;
constexpr int32_t kEventVolumeDown = 1001;
constexpr int32_t kEventVolumeUp = 1002;

const HondaKeyArea kMultimediaAreas[] = {
    {kAreaC, kKeycodeMediaPrevious, 0},
    {kAreaD, kKeycodeMediaNext, 0},
    {kAreaF, kKeycodeVoiceAssist, 0},
    {kAreaI, 0, kEventVolumeUp},
    {kAreaJ, 0, kEventVolumeDown},
};

// VehicleDisplay::MAIN, the target of every 26M key.
constexpr int32_t kDisplayMain = 0;

std::atomic<HondaKeyModule*> gInstance{nullptr};

#if defined(HONDA_KEY_USRCMM)
// libusrcmm's callback, on the library's receive thread.
void onUsrCmm(void*, unsigned int category, unsigned int opc, unsigned int, unsigned char* data,
              unsigned int length) {
    HondaKeyModule* const module = HondaKeyModule::instance();
    if (module != nullptr) {
        (void)module->onVipCommand(category, opc, data, length);
    }
}
#endif

// The L commander roll field as a signed count: +1..+7 up, -1..-7 down,
// 0 released.
int32_t linRoll(uint8_t field) {
    if (field >= 0x01U && field <= 0x07U) {
        return field;
    }
    if (field >= 0x09U && field <= 0x0FU) {
        return -(0x10 - static_cast<int32_t>(field));
    }
    return 0;
}

uint32_t bigEndian32(const uint8_t* p) {
    return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) | static_cast<uint32_t>(p[3]);
}

}  // namespace

const HondaKeyArea* keyAreaFor(uint8_t area) {
    for (const HondaKeyArea& a : kMultimediaAreas) {
        if (a.area == area) {
            return &a;
        }
    }
    return nullptr;
}

HondaKeyModule::HondaKeyModule(::honda::oem::VehiclePropertyStore* propStore,
                               ::honda::oem::IVehicleHardware* vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}

HondaKeyModule::~HondaKeyModule() {
#if defined(HONDA_KEY_USRCMM)
    if (mUsrCmm != nullptr) {
        (void)UsrCmmStop(mUsrCmm);
    }
#endif
    HondaKeyModule* self = this;
    (void)gInstance.compare_exchange_strong(self, nullptr);
}

HondaKeyModule* HondaKeyModule::instance() {
    return gInstance.load();
}

bool HondaKeyModule::isManagedProperty(int32_t propId) {
    return propId == kHondaDisableKeyEvent || propId == kHwKeyInput ||
           propId == kHwCustomInput || propId == kHwRotaryInput;
}

void HondaKeyModule::onCreate() {
    const ::honda::oem::ConfigDeclaration configs[] = {
        {
            /*.config =*/{
                /*.prop =*/kHondaDisableKeyEvent,
                /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
                /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
                /*.areaConfigs =*/{},
            },
            /*.initialValue =*/{.int32Values = {0}},
        },
        {
            /*.config =*/{
                /*.prop =*/kHwCustomInput,
                /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
                /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
                /*.areaConfigs =*/{},
            },
            /*.initialValue =*/{.int32Values = {0, 0, 0}},
        },
        {
            /*.config =*/{
                /*.prop =*/kHwRotaryInput,
                /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
                /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
                /*.areaConfigs =*/{},
            },
            /*.initialValue =*/{.int32Values = {0, 0, 0}},
        },
    };
    initStaticConfig(configs, sizeof(configs) / sizeof(configs[0]));
    // No bindings; this caches getName() as the log tag of the spec rows.
    seedBindings(nullptr, 0U);
    gInstance.store(this);
#if defined(HONDA_KEY_USRCMM)
    mUsrCmm = UsrCmmStart(onUsrCmm);
    if (mUsrCmm == nullptr) {
        HONDA_KEY_ERROR(logTag(), "UsrCmmStart failed: no steering switch input");
    }
#endif
}

bool HondaKeyModule::onVipCommand(unsigned int category, unsigned int opc, const uint8_t* data,
                                  std::size_t length) {
    if (category != kVipCategorySystem) {
        return false;
    }
    if (opc == kVipGestureResult) {
        return onGestureResult(data, length);
    }
    if (opc == kVipSteeringSwitchResult) {
        return onSteeringSwitchResult(data, length);
    }
    return false;
}

VehiclePropValuePtr HondaKeyModule::get(const VehiclePropValue& request,
                                        StatusCode* outStatus) {
    // No bindings: a read is the store, as OemVehicleHalBase::get() answers
    // it. handleGet() needs a binding and would refuse every one.
    auto result = mPropStore->readValue(request);
    if (result.ok() && result.value() != nullptr) {
        if (outStatus) *outStatus = StatusCode::OK;
        return std::move(result.value());
    }
    if (outStatus) *outStatus = StatusCode::INVALID_ARG;
    return nullptr;
}

StatusCode HondaKeyModule::set(const VehiclePropValue& value) {
    if (value.prop == kHwKeyInput) {
        return value.value.int32Values.size() >= 2U &&
                       onKeyRecord(value.value.int32Values[0], value.value.int32Values[1])
                   ? StatusCode::OK
                   : StatusCode::INVALID_ARG;
    }
    if (value.prop != kHondaDisableKeyEvent || value.value.int32Values.empty()) {
        return StatusCode::INVALID_ARG;
    }
    const bool disable = value.value.int32Values[0] != 0;
    emitSpecLog(disable ? "HONDA_DISABLE_KEYEVENT TRUE" : "HONDA_DISABLE_KEYEVENT FALSE");
    std::lock_guard<std::mutex> lock(mKeyMutex);
    if (disable && !mDisabled) {
        for (auto& held : mHeld) {
            cancelLocked(held.first, held.second);
        }
    }
    mDisabled = disable;
    VehiclePropValue stored = value;
    stored.value.int32Values = {disable ? 1 : 0};
    return writeAndNotify(stored);
}

bool HondaKeyModule::setPropertyFromVehicle(const VehiclePropValue& value) {
    if (value.prop != kHwKeyInput) {
        return false;
    }
    // Every HW_KEY_INPUT record is this module's, so none reaches
    // subscribers past HONDA_DISABLE_KEYEVENT; one it cannot use is dropped.
    if (value.value.int32Values.size() < 2U ||
        !onKeyRecord(value.value.int32Values[0], value.value.int32Values[1])) {
        HONDA_KEY_ERROR(logTag(), "HW_KEY_INPUT record dropped: not a key DOWN or UP");
    }
    return true;
}

bool HondaKeyModule::onGestureResult(const uint8_t* payload, std::size_t size) {
    if (payload == nullptr || size != kGestureResultSize) {
        char line[96];
        (void)std::snprintf(line, sizeof(line), "GestureJudgementResultNtf of %zu bytes dropped",
                            payload == nullptr ? static_cast<std::size_t>(0) : size);
        HONDA_KEY_ERROR(logTag(), line);
        return false;
    }
    const uint8_t* side = payload + kGestureMultimediaOffset;
    const uint32_t gestures = bigEndian32(side);
    const int32_t swipes = side[4];
    const HondaKeyArea* area = keyAreaFor(side[5]);
    const bool pushed = (gestures & (kGesturePush | kGestureLongPush)) != 0U;
    const int32_t key = (pushed && area != nullptr) ? area->keycode : 0;

    std::lock_guard<std::mutex> lock(mKeyMutex);
    const bool starting = mStarting;
    mStarting = false;
    if (key != mPadKey) {
        if (mPadKey != 0) {
            releaseLocked(mPadKey);
        }
        mPadKey = key;
        if (key != 0) {
            if (starting) {
                holdUnreportedLocked(key);
            } else {
                pressLocked(key);
            }
        }
    }
    if ((gestures & kGestureSwipe) != 0U && area != nullptr && area->swipeEvent != 0 &&
        swipes > 0 && !mDisabled) {
        if (swipes > kKeyRepeatMax) {
            char line[64];
            (void)std::snprintf(line, sizeof(line), "HW_CUSTOM Out of range value. repeat=%d",
                                swipes);
            emitSpecLog(line);
        } else {
            reportCustom(area->swipeEvent, swipes);
        }
    }
    return true;
}

bool HondaKeyModule::onSteeringSwitchResult(const uint8_t* payload, std::size_t size) {
    if (payload == nullptr || size != kSteeringSwitchResultSize) {
        char line[96];
        (void)std::snprintf(line, sizeof(line), "SteeringSwitchResultNtf of %zu bytes dropped",
                            payload == nullptr ? static_cast<std::size_t>(0) : size);
        HONDA_KEY_ERROR(logTag(), line);
        return false;
    }
    if (payload[0] != kSteeringOemHonda || payload[1] != kSteeringPatternHondaLin) {
        char line[96];
        (void)std::snprintf(line, sizeof(line),
                            "SteeringSwitchResultNtf OEM 0x%02X type 0x%02X not taken",
                            static_cast<unsigned>(payload[0]), static_cast<unsigned>(payload[1]));
        HONDA_KEY_ERROR(logTag(), line);
        return false;
    }
    std::set<int32_t> down;
    if (payload[kLinVrTalk] == 0x01U) {
        down.insert(kKeycodeVoiceAssist);
    }
    if (payload[kLinCommanderLPush] == 0x01U) {
        down.insert(kKeycodeVolumeMute);
    }
    if (payload[kLinSeek] == 0x01U) {
        down.insert(kKeycodeMediaNext);
    } else if (payload[kLinSeek] == 0x02U) {
        down.insert(kKeycodeMediaPrevious);
    }
    const uint8_t rollField = payload[kLinCommanderLRoll];
    const int32_t roll = linRoll(rollField);

    std::lock_guard<std::mutex> lock(mKeyMutex);
    const bool starting = mStarting;
    mStarting = false;
    for (const int32_t key : mLinKeys) {
        if (down.count(key) == 0U) {
            releaseLocked(key);
        }
    }
    for (const int32_t key : down) {
        if (mLinKeys.count(key) != 0U) {
            continue;
        }
        if (starting) {
            holdUnreportedLocked(key);
        } else {
            pressLocked(key);
        }
    }
    mLinKeys = down;
    // A count held from before start is not reported; nor is the same
    // count again, which is the 1000 ms resend of the same state.
    const bool changed = rollField != mLinRoll;
    mLinRoll = roll == 0 ? 0U : rollField;
    if (changed && roll != 0 && !starting && !mDisabled) {
        reportCustom(roll > 0 ? kEventVolumeUp : kEventVolumeDown, roll > 0 ? roll : -roll);
    }
    return true;
}

bool HondaKeyModule::onKeyRecord(int32_t action, int32_t keycode) {
    if (keycode <= 0 || (action != kKeyActionDown && action != kKeyActionUp)) {
        return false;
    }
    // A record is a press or release as it happens, so it is reported even
    // as the first input after start; only the VIP's switch state can show
    // a key held from before.
    std::lock_guard<std::mutex> lock(mKeyMutex);
    mStarting = false;
    if (action == kKeyActionUp) {
        releaseLocked(keycode);
        return true;
    }
    if (mHeld.count(keycode) != 0U) {
        return true;  // already down
    }
    pressLocked(keycode);
    return true;
}

bool HondaKeyModule::onCustomEvent(int32_t event, int32_t repeat) {
    if (event <= 0) {
        return false;
    }
    std::lock_guard<std::mutex> lock(mKeyMutex);
    mStarting = false;
    if (mDisabled) {
        return true;
    }
    if (repeat < 0 || repeat > kKeyRepeatMax) {
        char line[64];
        (void)std::snprintf(line, sizeof(line), "HW_CUSTOM Out of range value. repeat=%d", repeat);
        emitSpecLog(line);
        return true;
    }
    reportCustom(event, repeat);
    return true;
}

void HondaKeyModule::markInputLive() {
    std::lock_guard<std::mutex> lock(mKeyMutex);
    mStarting = false;
}

void HondaKeyModule::onPowerStateChanged(bool fullPower) {
    if (!fullPower) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(mKeyMutex);
        startLocked();
    }
    VehiclePropValue allow{};
    allow.prop = kHondaDisableKeyEvent;
    allow.value.int32Values = {0};
    (void)writeAndNotify(allow);
}

void HondaKeyModule::startLocked() {
    mHeld.clear();
    mPadKey = 0;
    mLinKeys.clear();
    mLinRoll = 0;
    mDisabled = false;
    mStarting = true;
    ++mGen;
}

void HondaKeyModule::pressLocked(int32_t keycode) {
    HeldKey& held = mHeld[keycode];
    held.reported = false;
    held.cancelled = false;
    held.gen = ++mGen;
    if (mDisabled) {
        return;  // held back; its release is not reported either
    }
    reportKey(kKeyActionDown, keycode);
    held.reported = true;
    const uint32_t gen = held.gen;
    // One timer per keycode, the whole code in the key.
    scheduleKeyed((static_cast<int64_t>(static_cast<uint32_t>(kHwKeyInput)) << 32) |
                      static_cast<uint32_t>(keycode),
                  kKeyFailsafeMs,
                  [this, keycode, gen] { failsafe(keycode, gen); });
}

void HondaKeyModule::holdUnreportedLocked(int32_t keycode) {
    HeldKey& held = mHeld[keycode];
    held.cancelled = true;
    held.gen = ++mGen;
}

void HondaKeyModule::releaseLocked(int32_t keycode) {
    const auto it = mHeld.find(keycode);
    if (it == mHeld.end()) {
        return;
    }
    if (it->second.reported && !it->second.cancelled && !mDisabled) {
        reportKey(kKeyActionUp, keycode);
    }
    mHeld.erase(it);
}

void HondaKeyModule::failsafe(int32_t keycode, uint32_t gen) {
    std::lock_guard<std::mutex> lock(mKeyMutex);
    const auto it = mHeld.find(keycode);
    if (it == mHeld.end() || it->second.gen != gen) {
        return;  // released, or pressed again since
    }
    cancelLocked(keycode, it->second);
}

void HondaKeyModule::cancelLocked(int32_t keycode, HeldKey& key) {
    if (!key.reported || key.cancelled) {
        return;
    }
    key.cancelled = true;
    reportCustom(kKeyCancelBase + keycode, 0);
}

void HondaKeyModule::reportKey(int32_t action, int32_t keycode) {
    char line[80];
    (void)std::snprintf(line, sizeof(line), "HW_KEY action=%d keycode=%d targetDisplay=%d",
                        action, keycode, kDisplayMain);
    emitSpecLog(line);
    VehiclePropValue v{};
    v.prop = kHwKeyInput;
    v.value.int32Values = {action, keycode, kDisplayMain};
    (void)writeAndNotify(v);
}

void HondaKeyModule::reportCustom(int32_t event, int32_t repeat) {
    char line[80];
    (void)std::snprintf(line, sizeof(line), "HW_CUSTOM event=%d targetDisplay=%d repeat=%d",
                        event, kDisplayMain, repeat);
    emitSpecLog(line);
    VehiclePropValue v{};
    v.prop = kHwCustomInput;
    v.value.int32Values = {event, kDisplayMain, repeat};
    (void)writeAndNotify(v);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
