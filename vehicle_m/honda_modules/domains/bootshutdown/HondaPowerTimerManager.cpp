/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPowerTimerManager.cpp — see HondaPowerTimerManager.h.
 */
#include "HondaPowerTimerManager.h"

#include <honda/oem/modules/HondaGoldenAidl.h>
#include <honda/oem/modules/HondaPowerLogText.h>

#include <cinttypes>
#include <cstdio>
#include <limits>

// Tagged liblog calls, not ALOG*: no LOG_TAG define here that could
// collide with Panasonic's Logger.h.
#if defined(__ANDROID__)
#include <log/log.h>
#define HONDA_TIMER_LOG(...) \
    ((void)__android_log_print(ANDROID_LOG_INFO, "honda_power_timer", __VA_ARGS__))
#else
#define HONDA_TIMER_LOG(...)                               \
    ((void)std::fprintf(stderr, "I/honda_power_timer: "),  \
     (void)std::fprintf(stderr, __VA_ARGS__),              \
     (void)std::fprintf(stderr, "\n"))
#endif

namespace honda {
namespace oem {
namespace modules {

namespace {

namespace g = ::honda::oem::golden;

template <typename E>
constexpr int32_t raw(E e) {
    return static_cast<int32_t>(e);
}

const int32_t kUnknown[HondaPowerTimerManager::kSlotCount] = {
        raw(g::KeyOffTimer::UNKNOWN), raw(g::PrepareRunning::UNKNOWN),
        raw(g::Refresh::UNKNOWN), raw(g::Sleep::UNKNOWN)};
const int32_t kOff[HondaPowerTimerManager::kSlotCount] = {
        raw(g::KeyOffTimer::OFF), raw(g::PrepareRunning::OFF),
        raw(g::Refresh::OFF), raw(g::Sleep::OFF)};
const int32_t kTimeOut[HondaPowerTimerManager::kSlotCount] = {
        raw(g::KeyOffTimer::TIME_OUT), raw(g::PrepareRunning::TIME_OUT),
        raw(g::Refresh::TIME_OUT), raw(g::Sleep::TIME_OUT)};

}  // namespace

HondaPowerTimerManager& HondaPowerTimerManager::instance() {
    static HondaPowerTimerManager* const sInstance = [] {
        auto* m = new HondaPowerTimerManager();
        const PowerMode now = HondaPowerDispatcher::instance().addPowerModeListener(
                [m](PowerMode mode) { m->onPowerMode(mode); });
        m->seedPowerMode(now);
        return m;
    }();
    return *sInstance;
}

HondaPowerTimerManager::HondaPowerTimerManager(int32_t keyOffTimeoutMs,
                                               int32_t preOperationTimeoutMs)
    : mKeyOffTimeoutMs(keyOffTimeoutMs),
      mPreOperationTimeoutMs(preOperationTimeoutMs),
      mSlots(kUnknown, kUnknown + kSlotCount) {}

HondaPowerTimerManager::~HondaPowerTimerManager() = default;

void HondaPowerTimerManager::attach(Publisher publisher, GarageModeEnd endGarageMode) {
    std::lock_guard<std::mutex> lock(mLock);
    mPublish = std::move(publisher);
    mEndGarageMode = std::move(endGarageMode);
    if (mPublishPending) {
        publish();
    }
}

void HondaPowerTimerManager::detach() {
    std::lock_guard<std::mutex> lock(mLock);
    cancel(kKeyOffKey);
    cancel(kPreOperationKey);
    cancel(kGarageKey);
    mPublish = nullptr;
    mEndGarageMode = nullptr;
}

void HondaPowerTimerManager::seedPowerMode(PowerMode mode) {
    {
        std::lock_guard<std::mutex> lock(mLock);
        if (mModeSeen) {
            return;
        }
    }
    onPowerMode(mode);
}

void HondaPowerTimerManager::onPowerMode(PowerMode mode) {
    std::lock_guard<std::mutex> lock(mLock);
    const PowerMode was = mMode;
    mMode = mode;
    mModeSeen = true;
    if (was == mode) {
        return;
    }
    HONDA_TIMER_LOG("power mode %d -> %d", raw(was), raw(mode));

    if (mode != PowerMode::FULL_OPERATION) {
        cancel(kKeyOffKey);
    }
    if (was == PowerMode::IDLE) {
        // A new Idle entry decides its own kind and runs its own timer.
        mIdleKind = IdleKind::kUnknown;
        mPreOperationDone = false;
    }
    if (mode == PowerMode::SUSPEND_TO_RAM || mode == PowerMode::DEEP_SLEEP) {
        cancel(kGarageKey);
    }
    evaluatePreOperation();
}

void HondaPowerTimerManager::onConditions(const Conditions& c) {
    std::lock_guard<std::mutex> lock(mLock);

    if (!mColdStartDone) {
        mColdStartDone = true;
        for (std::size_t s = 0; s < kSlotCount; ++s) {
            if (mSlots[s] == kUnknown[s]) {
                mSlots[s] = (s == kSleepSlot) ? kTimeOut[s] : kOff[s];
                mPublishPending = true;
            }
        }
    }

    const Acc was = mAcc;
    mAcc = c.accOn ? Acc::kOn : Acc::kOff;
    if (mAcc == Acc::kOn) {
        cancel(kKeyOffKey);
    } else if (was == Acc::kOn && mMode == PowerMode::FULL_OPERATION) {
        HONDA_TIMER_LOG("ACC OFF in FullOperation: KeyOffTimer %d ms", mKeyOffTimeoutMs);
        setSlot(kKeyOffSlot, kOff[kKeyOffSlot]);
        arm(kKeyOffKey, mKeyOffTimeoutMs);
    }
    if (c.welcomeState2) {
        cancel(kKeyOffKey);
    }

    if (c.preOperationWakeup && mMode == PowerMode::IDLE &&
        mIdleKind == IdleKind::kUnknown) {
        mIdleKind = IdleKind::kPreOperation;
    }
    evaluatePreOperation();

    if (mPublishPending) {
        publish();
    }
}

void HondaPowerTimerManager::onPowerStateReq(PowerStateReq req,
                                             uint32_t garageModeTimerSec) {
    std::lock_guard<std::mutex> lock(mLock);
    if (req != PowerStateReq::PREPARE_SUSPEND) {
        cancel(kGarageKey);
        if (req == PowerStateReq::PREPARE_OFF) {
            // Defect PIFMTNKCDC-30125: Stop all pending timers when transitioning to shutdown
            cancel(kPreOperationKey);
            cancel(kKeyOffKey);
            mIdleKind = IdleKind::kUnknown;
        } else if (req == PowerStateReq::NORMAL_RUNNING) {
            cancel(kPreOperationKey);
            mIdleKind = IdleKind::kUnknown;
        }
        return;
    }
    // Transitioning to PREPARE_SUSPEND: cancel PreOperation and KeyOff timers
    cancel(kPreOperationKey);
    cancel(kKeyOffKey);
    mIdleKind = IdleKind::kUnknown;
    if (garageModeTimerSec == 0) {
        return;
    }
    const uint64_t ms = static_cast<uint64_t>(garageModeTimerSec) * 1000U;
    const int32_t afterMs =
            ms > static_cast<uint64_t>(std::numeric_limits<int32_t>::max())
                    ? std::numeric_limits<int32_t>::max()
                    : static_cast<int32_t>(ms);
    HONDA_TIMER_LOG("PREPARE_SUSPEND: GarageModeTimer %" PRIu32 " s", garageModeTimerSec);
    arm(kGarageKey, afterMs);
}

void HondaPowerTimerManager::onInternalStateReq(InternalStateReq req) {
    std::lock_guard<std::mutex> lock(mLock);
    mIdleKind = (req == InternalStateReq::PREPARE_RUNNING) ? IdleKind::kPreOperation
                                                           : IdleKind::kPowerSaving;
    evaluatePreOperation();
}

void HondaPowerTimerManager::onDeepSleepTimerExpiry(bool expired) {
    std::lock_guard<std::mutex> lock(mLock);
    setSlot(kSleepSlot, expired ? kTimeOut[kSleepSlot] : kOff[kSleepSlot]);
}

void HondaPowerTimerManager::onRefreshTimerExpiry(bool expired) {
    std::lock_guard<std::mutex> lock(mLock);
    setSlot(kRefreshSlot, expired ? kTimeOut[kRefreshSlot] : kOff[kRefreshSlot]);
}

std::vector<int32_t> HondaPowerTimerManager::slots() const {
    std::lock_guard<std::mutex> lock(mLock);
    return mSlots;
}

bool HondaPowerTimerManager::keyOffRunning() const {
    std::lock_guard<std::mutex> lock(mLock);
    return mRunning[kKeyOffKey];
}

bool HondaPowerTimerManager::preOperationRunning() const {
    std::lock_guard<std::mutex> lock(mLock);
    return mRunning[kPreOperationKey];
}

bool HondaPowerTimerManager::garageRunning() const {
    std::lock_guard<std::mutex> lock(mLock);
    return mRunning[kGarageKey];
}

void HondaPowerTimerManager::evaluatePreOperation() {
    const bool inPreOperation =
            mMode == PowerMode::IDLE && mIdleKind == IdleKind::kPreOperation;
    if (inPreOperation && !mRunning[kPreOperationKey] && !mPreOperationDone) {
        HONDA_TIMER_LOG("Idle for pre-operation: PreOperationTimer %d ms",
                        mPreOperationTimeoutMs);
        setSlot(kPreOperationSlot, kOff[kPreOperationSlot]);
        arm(kPreOperationKey, mPreOperationTimeoutMs);
    } else if (!inPreOperation) {
        cancel(kPreOperationKey);
    }
}

void HondaPowerTimerManager::setSlot(Slot slot, int32_t value) {
    if (mSlots[slot] == value) {
        return;
    }
    mSlots[slot] = value;
    mPublishPending = true;
    publish();
}

void HondaPowerTimerManager::publish() {
    if (!mPublish) {
        return;  // attach() publishes what is pending
    }
    mPublishPending = !mPublish(mSlots);
    // HAPPI "Expected Log Output", when the value changes. A value the
    // store refused is logged by the publisher and logged here once stored.
    if (!mPublishPending && mSlots != mLogged) {
        mLogged = mSlots;
        HONDA_TIMER_LOG("%s", powerLogLine(kLogPowerTimerEvent, mSlots).c_str());
    }
}

void HondaPowerTimerManager::arm(TimerKey key, int32_t afterMs) {
    const uint32_t gen = ++mGen[key];
    mRunning[key] = true;
    mTimer.arm(key, afterMs, [this, key, gen] {
        std::lock_guard<std::mutex> lock(mLock);
        expired(key, gen);
    });
}

void HondaPowerTimerManager::cancel(TimerKey key) {
    if (!mRunning[key]) {
        return;
    }
    ++mGen[key];
    mRunning[key] = false;
    mTimer.cancel(key);
}

void HondaPowerTimerManager::expired(TimerKey key, uint32_t gen) {
    if (mGen[key] != gen || !mRunning[key]) {
        return;  // re-armed or cancelled since this callback was handed out
    }
    mRunning[key] = false;
    switch (key) {
        case kKeyOffKey:
            HONDA_TIMER_LOG("KeyOffTimer expired");
            setSlot(kKeyOffSlot, kTimeOut[kKeyOffSlot]);
            break;
        case kPreOperationKey:
            HONDA_TIMER_LOG("PreOperationTimer expired");
            mPreOperationDone = true;
            setSlot(kPreOperationSlot, kTimeOut[kPreOperationSlot]);
            break;
        case kGarageKey: {
            const bool sent = mEndGarageMode && mEndGarageMode();
            HONDA_TIMER_LOG("GarageModeTimer expired: AP_POWER_STATE_REQ(SHUTDOWN_PREPARE, "
                            "SLEEP_IMMEDIATELY) %s", sent ? "sent" : "NOT sent");
            break;
        }
    }
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
