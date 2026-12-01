/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 */
#include <honda/oem/modules/HondaOneShotTimer.h>

#include <algorithm>
#include <utility>

namespace honda {
namespace oem {
namespace modules {

HondaOneShotTimer::HondaOneShotTimer() {
    // Started here, after every other member exists, so run() never sees
    // a half-built object whatever the member order in the header.
    mThread = std::thread([this] { run(); });
}

HondaOneShotTimer::~HondaOneShotTimer() {
    {
        std::lock_guard<std::mutex> lock(mMutex);

        mStop = true;
        mEntries.clear();
    }
    mCv.notify_all();
    mThread.join();
}

void HondaOneShotTimer::arm(int64_t key, int32_t afterMs,
                            std::function<void()> fn) {
    if (!fn) {
        cancel(key);
        return;
    }

    const auto due = std::chrono::steady_clock::now() +
                     std::chrono::milliseconds(afterMs);

    {
        std::lock_guard<std::mutex> lock(mMutex);

        mEntries[key] = Entry{due, std::move(fn)};
    }
    mCv.notify_all();
}

void HondaOneShotTimer::cancel(int64_t key) {
    std::lock_guard<std::mutex> lock(mMutex);

    (void)mEntries.erase(key);
}

std::size_t HondaOneShotTimer::pending() const {
    std::lock_guard<std::mutex> lock(mMutex);

    return mEntries.size();
}

HondaOneShotTimer::Entries::iterator HondaOneShotTimer::earliest() {
    return std::min_element(mEntries.begin(), mEntries.end(),
                            [](const Entries::value_type& a,
                               const Entries::value_type& b) {
                                return a.second.due < b.second.due;
                            });
}

bool HondaOneShotTimer::takeDue(std::function<void()>* fn) {
    std::unique_lock<std::mutex> lock(mMutex);

    // Every pass starts from the current set of entries. arm() and
    // cancel() notify mCv, so a wait ends as soon as the set changes and
    // the earliest entry is chosen afresh.
    while (!mStop) {
        const auto next = earliest();

        if (next == mEntries.end()) {
            mCv.wait(lock);
        } else if (next->second.due > std::chrono::steady_clock::now()) {
            mCv.wait_until(lock, next->second.due);
        } else {
            *fn = std::move(next->second.fn);
            mEntries.erase(next);
            return true;
        }
    }
    return false;
}

void HondaOneShotTimer::run() {
    std::function<void()> fn;

    // The callback runs with mMutex released: it may call arm() or
    // cancel(), and the module's own lock is taken inside it, so holding
    // mMutex here would invert the lock order against the request thread
    // (module lock, then arm()).
    while (takeDue(&fn)) {
        fn();
        fn = nullptr;
    }
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
