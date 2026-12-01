/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPowerTimerManager — the four timers HONDA_POWER_TIMER_EVENT
 * reports, and the GarageModeTimer that ends a PREPARE_SUSPEND.
 *
 *   slot  timer          runs                         value set
 *   [0]   KeyOffTimer    here, 300 ms                 KeyOffTimer
 *   [1]   PreOperation   here, 2 min                  PrepareRunning
 *   [2]   Refresh        on the PVM, expiry notified  Refresh
 *   [3]   Sleep          on the PVM, expiry notified  Sleep
 *
 * Each slot holds its timer's enum from Honda's AIDL (UNKNOWN 0, OFF 1,
 * TIME_OUT 2). A timer this class runs puts its slot to OFF when it
 * starts and to TIME_OUT when it expires, so every expiry reaches the PF
 * as a change. A stopped timer leaves its slot at OFF.
 *
 *   KeyOffTimer   starts when ACC goes from ON to OFF in FullOperation;
 *                 stops on ACC ON, WelcomeState.STATE_2 or leaving
 *                 FullOperation.
 *   PreOperation  starts on entering Idle for pre-operation (the PF asked
 *                 for PREPARE_RUNNING, or the PVM woke the GVM for
 *                 pre-operation); stops on leaving it. Runs once per
 *                 entry.
 *   Garage        starts on a PREPARE_SUSPEND that reached the PVM, for
 *                 its GarageModeTimer; any other power request, suspend
 *                 or deep sleep cancels it. On expiry the GarageModeEnd
 *                 sink sends AP_POWER_STATE_REQ(SHUTDOWN_PREPARE,
 *                 SLEEP_IMMEDIATELY). 0 s expires at once.
 *
 * The first SystemOperating_Conditions after boot fills every slot still
 * UNKNOWN with the cold-start state: OFF, and TIME_OUT for Sleep.
 *
 * Inputs arrive on the Domain Manager thread, binder threads and the
 * timer thread; one mutex orders them. The sinks are called with it held
 * and must not call back into this class.
 *
 * No Panasonic dependency: the IPC module decodes what it receives and
 * supplies the sinks, so this builds and runs on host.
 */
#pragma once

#include <honda/oem/modules/HondaOneShotTimer.h>
#include <honda/oem/modules/HondaPowerDispatcher.h>
#include <honda/oem/modules/HondaPowerReq.h>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class HondaPowerTimerManager {
public:
    enum Slot : std::size_t {
        kKeyOffSlot = 0,
        kPreOperationSlot = 1,
        kRefreshSlot = 2,
        kSleepSlot = 3,
        kSlotCount = 4,
    };

    static constexpr int32_t kKeyOffTimeoutMs = 300;
    static constexpr int32_t kPreOperationTimeoutMs = 120000;

    // What the IPC module decodes from SystemOperating_Conditions_Ntf.
    struct Conditions {
        bool accOn;
        bool welcomeState2;       // WelcomeState.STATE_2
        bool preOperationWakeup;  // WakeupInfo bit 1
    };

    // Publishes HONDA_POWER_TIMER_EVENT with all four slots. False when
    // the store refused it; the same value is offered again on the next
    // input.
    using Publisher = std::function<bool(const std::vector<int32_t>&)>;
    // Sends AP_POWER_STATE_REQ(SHUTDOWN_PREPARE, SLEEP_IMMEDIATELY).
    using GarageModeEnd = std::function<bool()>;

    // The instance the VHAL uses. Listens to HondaPowerDispatcher and is
    // never destroyed, because the dispatcher keeps that listener.
    static HondaPowerTimerManager& instance();

    explicit HondaPowerTimerManager(int32_t keyOffTimeoutMs = kKeyOffTimeoutMs,
                                    int32_t preOperationTimeoutMs = kPreOperationTimeoutMs);
    ~HondaPowerTimerManager();
    HondaPowerTimerManager(const HondaPowerTimerManager&) = delete;
    HondaPowerTimerManager& operator=(const HondaPowerTimerManager&) = delete;

    void attach(Publisher publisher, GarageModeEnd endGarageMode);
    // Drops the sinks and cancels every timer.
    void detach();

    void onPowerMode(PowerMode mode);
    // The mode current when the listener was added; ignored once
    // onPowerMode() has run.
    void seedPowerMode(PowerMode mode);
    void onConditions(const Conditions& c);
    // Called only for a request the PVM accepted.
    void onPowerStateReq(PowerStateReq req, uint32_t garageModeTimerSec);
    void onInternalStateReq(InternalStateReq req);
    void onDeepSleepTimerExpiry(bool expired);
    void onRefreshTimerExpiry(bool expired);

    std::vector<int32_t> slots() const;
    bool keyOffRunning() const;
    bool preOperationRunning() const;
    bool garageRunning() const;

private:
    enum TimerKey : int64_t { kKeyOffKey = 0, kPreOperationKey = 1, kGarageKey = 2 };
    enum class Acc { kUnknown, kOff, kOn };
    enum class IdleKind { kUnknown, kPreOperation, kPowerSaving };

    // Caller holds mLock for all of these.
    void setSlot(Slot slot, int32_t value);
    void publish();
    void arm(TimerKey key, int32_t afterMs);
    void cancel(TimerKey key);
    void evaluatePreOperation();
    void expired(TimerKey key, uint32_t gen);

    const int32_t mKeyOffTimeoutMs;
    const int32_t mPreOperationTimeoutMs;
    mutable std::mutex mLock;
    Publisher mPublish;
    GarageModeEnd mEndGarageMode;
    std::vector<int32_t> mSlots;
    // The value last logged as HONDA_POWER_TIMER_EVENT.
    std::vector<int32_t> mLogged;
    bool mPublishPending = false;
    bool mColdStartDone = false;
    PowerMode mMode = PowerMode::INVALID;
    bool mModeSeen = false;
    Acc mAcc = Acc::kUnknown;
    IdleKind mIdleKind = IdleKind::kUnknown;
    bool mPreOperationDone = false;
    // Per key: bumped on every arm and cancel. A callback the timer had
    // already handed out when its key was re-armed or cancelled carries
    // an older value and does nothing.
    uint32_t mGen[3] = {0U, 0U, 0U};
    bool mRunning[3] = {false, false, false};
    // Last, so it is destroyed first: its callbacks use the members above.
    HondaOneShotTimer mTimer;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
