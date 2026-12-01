/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPowerDispatcher.cpp — power fan-out to the Honda domain modules.
 */
#include <honda/oem/modules/HondaPowerDispatcher.h>

#include <honda/oem/modules/HondaModuleBase.h>

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

HondaPowerDispatcher& HondaPowerDispatcher::instance() {
    static HondaPowerDispatcher sInstance;
    return sInstance;
}

void HondaPowerDispatcher::registerModule(HondaModuleBase* module) {
    if (module == nullptr) {
        return;
    }
    std::lock_guard<std::mutex> g(mLock);
    mModules.push_back(module);
}

void HondaPowerDispatcher::unregisterModule(HondaModuleBase* module) {
    std::lock_guard<std::mutex> g(mLock);
    mModules.erase(std::remove(mModules.begin(), mModules.end(), module),
                   mModules.end());
}

bool HondaPowerDispatcher::isFullPower(PowerMode mode) {
    // Operational modes → properties available; suspend / sleep →
    // gated off (SET_UNAVAILABLE) and re-seeded on the way back up.
    // NB: IDLE is treated as operational (system still up, reduced) —
    // integrator to confirm against the SS power semantics.
    switch (mode) {
        case PowerMode::FULL_OPERATION:
        case PowerMode::IDLE:
        case PowerMode::INVALID:  // don't gate everything off on invalid
            return true;
        case PowerMode::SUSPEND_TO_RAM:
        case PowerMode::DEEP_SLEEP:
            return false;
    }
    return true;  // GCOVR_EXCL_LINE: switch is exhaustive
}

void HondaPowerDispatcher::dispatchPowerMode(PowerMode mode) {
    const bool fullPower = isFullPower(mode);
    std::vector<PowerModeListener> listeners;
    {
        // Modules are called under the lock: unregisterModule() runs in a
        // module's destructor, and the lock is what keeps it alive here.
        std::lock_guard<std::mutex> g(mLock);
        mLastMode = mode;
        for (HondaModuleBase* m : mModules) {
            m->onPowerStateChanged(fullPower);
        }
        listeners = mListeners;
    }
    for (const PowerModeListener& listener : listeners) {
        listener(mode);
    }
}

void HondaPowerDispatcher::dispatchPowerModeWithReason(PowerMode mode, uint8_t reason) {
    dispatchPowerMode(mode);
    std::vector<PowerModeWithReasonListener> reasonListeners;
    {
        std::lock_guard<std::mutex> g(mLock);
        reasonListeners = mReasonListeners;
    }
    for (const auto& listener : reasonListeners) {
        listener(mode, reason);
    }
}

PowerMode HondaPowerDispatcher::addPowerModeListener(PowerModeListener listener) {
    std::lock_guard<std::mutex> g(mLock);
    if (listener) {
        mListeners.push_back(std::move(listener));
    }
    return mLastMode;
}

void HondaPowerDispatcher::addPowerModeWithReasonListener(PowerModeWithReasonListener listener) {
    std::lock_guard<std::mutex> g(mLock);
    if (listener) {
        mReasonListeners.push_back(std::move(listener));
    }
}

void HondaPowerDispatcher::dispatchIg1(bool on) {
    std::lock_guard<std::mutex> g(mLock);
    for (HondaModuleBase* m : mModules) {
        m->onIg1Changed(on);
    }
}

void HondaPowerDispatcher::dispatchMeterLinkUp() {
    std::lock_guard<std::mutex> g(mLock);
    for (HondaModuleBase* m : mModules) {
        m->resendPersistedToMeter();
    }
}

void HondaPowerDispatcher::dispatchShutdownStart() {
    std::lock_guard<std::mutex> g(mLock);
    for (HondaModuleBase* m : mModules) {
        m->onShutdownStart();
    }
}

void HondaPowerDispatcher::dispatchReset() {
    std::lock_guard<std::mutex> g(mLock);
    for (HondaModuleBase* m : mModules) {
        m->resetAllProperties();
    }
}

HondaModuleBase* HondaPowerDispatcher::moduleFor(int32_t propId) const {
    std::lock_guard<std::mutex> g(mLock);
    for (HondaModuleBase* m : mModules) {
        if (m->isManagedProperty(propId)) {
            return m;
        }
    }
    return nullptr;
}

std::size_t HondaPowerDispatcher::registeredCount() const {
    std::lock_guard<std::mutex> g(mLock);
    return mModules.size();
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
