/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPowerDispatcher.h — fans a platform power transition out to every
 * Honda domain module (the R12 onPowerStateChanged / R04 reset seam).
 *
 * The Panasonic FunctionStore holds the modules as OemVehicleHalCommon*
 * and has no power broadcast; the AOSP power state is owned by the ipc
 * module, whose IpcWrapper holds the dm::DomainManagerClient and exchanges
 * power messages with the host Power Manager (PVM) through the Domain
 * Manager relay. So each HondaModuleBase self-registers here at
 * construction, and the ipc module drives this dispatcher from the two
 * places it learns of a transition:
 *
 *   INBOUND (PVM → modules), from IpcWrapper::exec_cbfunc_StatusChange_Req:
 *   - HondaPowerDispatcher::instance().dispatchPowerMode(toHondaMode(mode))
 *   - SysCmm data-reset → HondaPowerDispatcher::instance().dispatchReset()
 *
 * OUTBOUND (modules → PVM) is NOT handled here. A Honda power REQUEST
 * (HONDA_POWER_STATE_REQ) is owned by HondaVehicleHalIpc (the subclass of
 * Panasonic's ipc module, see ipc/HondaVehicleHalIpc.*) and sent as the
 * SYS3 OemPowerModeChangeInd through the DomainManagerClient IpcWrapper
 * already owns — the Honda FunctionStore modules never see it. This class
 * is inbound-only.
 *
 * See HondaPowerDispatcher.cpp for the GVM_PowerMode → operational
 * mapping and README "Power / boot-shutdown".
 */
#pragma once

#include <cstdint>
#include <functional>
#include <mutex>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class HondaModuleBase;

// Platform power modes we react to. 1:1 with SS::GVM_PowerMode from the
// SystemServices SS power library (inc/ss_power_modes.h) — the enum only
// has four real modes + invalid. Kept as a local enum so the modules
// don't depend on the host power headers; map with toHondaMode() at the
// ipc-module hook (by name, so it survives the legacy renumbering
// guarded by SS_SYSTEMMANAGER_LEGACY_IPC).
enum class PowerMode : int32_t {
    FULL_OPERATION = 0,  // SS::GVM_PowerMode::eFullOperation — available
    IDLE = 1,            // SS::GVM_PowerMode::eIdle — operational (reduced)
    SUSPEND_TO_RAM = 2,  // SS::GVM_PowerMode::eSuspendToRam — going down
    DEEP_SLEEP = 3,      // SS::GVM_PowerMode::eDeepSleep — going down
    INVALID = 4,         // SS::GVM_PowerMode::eInvalid — no gating
};

class HondaPowerDispatcher {
public:
    using PowerModeListener = std::function<void(PowerMode)>;
    using PowerModeWithReasonListener = std::function<void(PowerMode, uint8_t)>;

    static HondaPowerDispatcher& instance();

    // Called by HondaModuleBase ctor/dtor — do not call directly.
    void registerModule(HondaModuleBase* module);
    void unregisterModule(HondaModuleBase* module);

    // Fan a power transition out to every registered Honda module
    // (maps PowerMode → fullPower, then module->onPowerStateChanged()).
    void dispatchPowerMode(PowerMode mode);
    // Dispatch power mode along with specific change reason.
    void dispatchPowerModeWithReason(PowerMode mode, uint8_t reason);
    // SysCmm data-reset → module->resetAllProperties() on every module.
    void dispatchReset();
    // CarService reported AP_POWER_STATE_REPORT SHUTDOWN_START →
    // module->onShutdownStart() on every module.
    void dispatchShutdownStart();
    // An IG1 change → module->onIg1Changed() on every module.
    void dispatchIg1(bool on);
    // The Meter link came up → module->resendPersistedToMeter() on every
    // module.
    void dispatchMeterLinkUp();

    // Every later dispatchPowerMode() also calls listener with the raw
    // mode, after the modules and outside the lock, so a listener may
    // take its own locks. Returns the mode last dispatched (INVALID
    // before the first), read under the same lock as the registration.
    PowerMode addPowerModeListener(PowerModeListener listener);
    void addPowerModeWithReasonListener(PowerModeWithReasonListener listener);

    // Whether a mode counts as "full power / operational" for the
    // per-property SET_UNAVAILABLE / re-seed reactions.
    static bool isFullPower(PowerMode mode);

    // The registered module that manages propId, or nullptr. The
    // propId slices are disjoint, so there is at most one.
    HondaModuleBase* moduleFor(int32_t propId) const;

    std::size_t registeredCount() const;

private:
    HondaPowerDispatcher() = default;
    mutable std::mutex mLock;
    std::vector<HondaModuleBase*> mModules;
    std::vector<PowerModeListener> mListeners;
    std::vector<PowerModeWithReasonListener> mReasonListeners;
    PowerMode mLastMode = PowerMode::INVALID;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
