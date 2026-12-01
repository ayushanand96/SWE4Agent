/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2026
 */
#include <atomic>
#include <cstdint>
#include <functional>
#include <mutex>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

class RetryTimer{
public:
    RetryTimer() = delete;

    RetryTimer(std::function<void()> actionCallback);
    ~RetryTimer();

     // Delete copy operations
    RetryTimer(const RetryTimer&) = delete;
    RetryTimer& operator=(const RetryTimer&) = delete;

    // Delete move operations
    RetryTimer(RetryTimer&&) = delete;
    RetryTimer& operator=(RetryTimer&&) = delete;

    void start(uint16_t timeMs);
    void stop();

private:
    std::mutex mTimerMutex;
    std::atomic<bool> mIsStopped;
    timer_t mTimerHandle;
    std::function<void()> mActionCallback;
    uint16_t mTimeoutMs;

    void createTimer();
    int32_t timerOneshotStart(uint8_t t_sec, uint32_t t_nsec );
    void timerExpiry(union sigval sval);
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
