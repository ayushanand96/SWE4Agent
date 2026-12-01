/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2026
 */
#define LOG_TAG "RetryTimer"
#include "Logger.h"
#include <asm/siginfo.h>
#include <functional>
#include <stdlib.h>
#include <unistd.h>

#include "RetryTimer.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

constexpr unsigned int kMSecondResolutionFactor = 1000;
constexpr unsigned int kNanoSecondResolutionFactor = 1000000;
constexpr unsigned int kDefaultTimeoutMs = 250;

static std::function<void(union sigval sval)> globalCallbackWrapper;

static void timerExpiryFuncWrapper(union sigval sval) {
    if (globalCallbackWrapper) {
        globalCallbackWrapper(sval);
    }
}

RetryTimer::RetryTimer(std::function<void()> actionCallback)
    : mIsStopped(false)
    , mActionCallback(actionCallback)
    , mTimeoutMs(kDefaultTimeoutMs)
{
    globalCallbackWrapper = [this](union sigval sval) { this->timerExpiry(sval); };
    createTimer();
}

RetryTimer::~RetryTimer() {
    if (mTimerHandle) {
        stop();
    }
}

void RetryTimer::start(uint16_t timeMs) {
    APLOGD("Start Retry Timer");
    mTimeoutMs = timeMs;

    uint32_t l_u32TSec;
    uint32_t l_u32TnSec;

    /*Get the time-out in terms of seconds*/
    l_u32TSec = (timeMs / kMSecondResolutionFactor);
    /*
     * If the time-out is not in full seconds, get the balance
     * by doing a mod and convert to nano seconds by multiplying by 1000
     * */
    l_u32TnSec = ((timeMs % kMSecondResolutionFactor) * kNanoSecondResolutionFactor);
    if(0 != timerOneshotStart(l_u32TSec, l_u32TnSec)) {
        APLOGE("Timer Start failed");
    } else {
        // timer started clearing stopped flag
        mIsStopped.store(false);
    }
}

void RetryTimer::stop() {
    mIsStopped.store(true);
    std::lock_guard<std::mutex> lock(mTimerMutex);

    APLOGD("Stopping Retry Timer");

    itimerspec itime{};
    itime.it_value.tv_sec = 0;
    itime.it_value.tv_nsec = 0;
    /* pad set the interval sec and nsec to zero explicitly */
    itime.it_interval.tv_sec = 0;
    itime.it_interval.tv_nsec = 0;

    if (NULL != mTimerHandle) {
        int32_t ret_val;
        ret_val = timer_settime(mTimerHandle, 0, &itime, NULL);
        if (0 != ret_val) {
            APLOGE("Stop timer failed: return value %d", ret_val);
        }
    } else {
        APLOGE("mTimerHandle Handle NULL");
    }
}

void RetryTimer::timerExpiry(union sigval sval) {
    if (mIsStopped.load()) {
        APLOGD("Retry Timer timer_expiry, but timer is already stopped. Nothing to do.");
        return;
    }

    APLOGD("Retry Timer timer_expiry. Running action again .sigval %d",
            sval.sival_int);
    mActionCallback();

    // Re-starting timer
    start(mTimeoutMs);
}

void RetryTimer::createTimer() {
    std::lock_guard<std::mutex> lock(mTimerMutex);
    APLOGD("Create Retry Timer");

    sigevent se{};
    se.sigev_notify_function = timerExpiryFuncWrapper;
    se.sigev_notify = SIGEV_THREAD;
    se.sigev_value.sival_ptr = &mTimerHandle;
    se.sigev_notify_attributes = NULL;
    int ret_val = timer_create(CLOCK_MONOTONIC, &se, &mTimerHandle);
    if(ret_val == -1) {
        APLOGE("Retry Timer creation failed");
    }
}

int32_t RetryTimer::timerOneshotStart(uint8_t t_sec, uint32_t t_nsec) {
    std::lock_guard<std::mutex> lock(mTimerMutex);

    int32_t ret_val = -1;
    itimerspec itime{};
    itime.it_value.tv_sec = t_sec;
    itime.it_value.tv_nsec = t_nsec;
    /* pad set the interval sec and nsec to zero explicitly */
    itime.it_interval.tv_sec = 0;
    itime.it_interval.tv_nsec = 0;

    if (NULL != mTimerHandle) {
        ret_val = timer_settime(mTimerHandle, 0, &itime, NULL);
    } else {
        APLOGE("mTimerHandle Handle NULL");
    }
    return ret_val;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
