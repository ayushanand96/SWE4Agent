/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaOneShotTimer.h — keyed one-shot callbacks on one worker thread.
 */
#pragma once

#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <thread>

namespace honda {
namespace oem {
namespace modules {

// Runs each armed callback once, on the timer's own thread, when its
// delay has passed. A key holds at most one pending callback: arming a
// key that is already pending replaces it, so the earlier callback never
// runs. Callbacks run with no timer lock held and may arm or cancel.
//
// Destroying the timer stops the thread and drops whatever is pending;
// a callback already running is waited for. So an owner that a callback
// refers to must destroy the timer before it destroys itself.
class HondaOneShotTimer {
public:
    HondaOneShotTimer();
    ~HondaOneShotTimer();
    HondaOneShotTimer(const HondaOneShotTimer&) = delete;
    HondaOneShotTimer& operator=(const HondaOneShotTimer&) = delete;

    // An empty fn cancels the key instead of arming it.
    void arm(int64_t key, int32_t afterMs, std::function<void()> fn);
    void cancel(int64_t key);
    std::size_t pending() const;

private:
    struct Entry {
        std::chrono::steady_clock::time_point due;
        std::function<void()> fn;
    };
    using Entries = std::map<int64_t, Entry>;

    // The entry with the nearest due time; end() when nothing is armed.
    // Caller holds mMutex.
    Entries::iterator earliest();
    // Blocks until an entry is due or the timer is stopping. Hands the
    // due callback out with the lock released and returns true; returns
    // false only when stopping.
    bool takeDue(std::function<void()>* fn);
    void run();

    mutable std::mutex mMutex;
    std::condition_variable mCv;
    Entries mEntries;
    bool mStop = false;
    std::thread mThread;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
