/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaVehicleHalIpc — subclass of Panasonic's ipc FunctionStore module
 * (OemVehicleHalIpc) that OWNS the Honda power-request property
 * HONDA_POWER_STATE_REQ and drives it out per SYS3
 * (TKCDC_SYS3_H_StartupShutdown) as an OemPowerModeChangeInd. Everything
 * else (AP_POWER_STATE, CURRENT_POWER_POLICY, the boot/shutdown state
 * machine, usrcmm, DomainManagerClient) is inherited unchanged from the
 * Panasonic base — no source is copied.
 *
 * Register this in OemVehicleHalHalFunctionStore::initialize() INSTEAD OF
 * OemVehicleHalIpc (it is a drop-in: same getName()/HAL_FUNC_ID_IPC, same
 * inbound behaviour). Because FunctionStore set() dispatch is
 * first-match-by-isOwnedProperty and the ipc module is registered ahead of
 * the Honda per-domain block, a set(HONDA_POWER_STATE_REQ) lands here.
 *
 * Integration-only (builds against the real vehicle_m headers on target,
 * against tests/ipc_contract_stubs/ in CI). The generator excludes
 * HONDA_POWER_STATE_REQ from the Honda per-domain modules so this is its
 * sole owner (config + get + set).
 *
 * Required (mechanical) Panasonic changes — access widening only, no logic:
 *   OemVehicleHalIpc::mIpcWrapper     private → protected
 *   OemVehicleHalIpc::mMessageHandler private → protected
 *   IpcWrapper::mDomainManagerClient  private → protected
 */
#pragma once

#include "OemVehicleHalIpc.h"  // vendor::panasonic::…::impl::ipc::OemVehicleHalIpc

#include <atomic>
#include <cstdint>
#include <mutex>
#include <vector>
#include <honda/oem/modules/HondaPowerDispatcher.h>

// Forward declaration only — full definition needed in .cpp
namespace SS {
    struct OperatingConditionData;
}

namespace honda {
namespace oem {
namespace ipc {

namespace pasa_ipc =
    ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc;

class HondaVehicleHalIpc : public pasa_ipc::OemVehicleHalIpc {
public:
    using pasa_ipc::OemVehicleHalIpc::OemVehicleHalIpc;  // inherit constructors

    // Detaches HondaPowerTimerManager, whose garage-mode sink calls this.
    ~HondaVehicleHalIpc() override;

    // Register the Honda ipc config (HONDA_POWER_STATE_REQ) and swap the
    // base IpcWrapper for HondaIpcWrapper (adds sendOemPowerModeChangeInd).
    void onCreate() override;

    // Own HONDA_POWER_STATE_REQ in addition to the Panasonic ipc props.
    bool isOwnedProperty(int32_t propId) override;

    // Route HONDA_POWER_STATE_REQ to the SYS3 OemPowerModeChangeInd path;
    // delegate every other property to the Panasonic base unchanged.
    ::aidl::android::hardware::automotive::vehicle::StatusCode set(
        const ::aidl::android::hardware::automotive::vehicle::VehiclePropValue&
            value) override;

    // INBOUND — SystemOperating_Conditions_Ntf (eSystemOperatingConditionsNtf)
    // decoded and published to the HONDA report property. Registered with the
    // (Honda) IpcWrapper in onCreate(); invoked by the Domain Manager callback.
    void onSystemOperatingConditions(const ::SS::OperatingConditionData& conditions);

    // Inbound: PowerMode with reason dispatched from PVM / DomainManager
    void onPowerModeWithReason(modules::PowerMode mode, uint8_t reason);

    // Updates and publishes HONDA_ICB_NOTIFICATION with the given HalInitializeState.
    bool publishHalInitializeState(int32_t state);

    // Reservation control for AP_POWER_STATE_REQ(CANCEL_SHUTDOWN)
    void reserveCancelShutdown(bool reserve) { mCancelShutdownReserved.store(reserve); }
    bool isCancelShutdownReserved() const { return mCancelShutdownReserved.load(); }

    // The last HONDA_POWER_STATE_REQ asked for power-off (PREPARE_OFF or a
    // SystemReset), not suspend. Read by the state machine through
    // EventDispatcher::isShutdownRequested().
    bool isShutdownRequested() const { return mShutdownRequested.load() || mSystemResetActive.load(); }

private:
    std::atomic<bool> mCancelShutdownReserved{false};
    std::atomic<bool> mSystemResetActive{false};
    std::atomic<bool> mShutdownRequested{false};
    // HalInitializeState as HONDA_ICB_NOTIFICATION carries it: IMCOMPLETE
    // from a shutdown or suspend decision until CarService is ON again.
    // The SystemOperating_Conditions_Ntf build reads it, so a notification
    // cannot flip the slot back.
    std::atomic<int32_t> mHalInitState{1};   // HalInitializeState::COMPLETED
    mutable std::mutex mIcbLock;
    std::vector<int32_t> mIcbLastPublished;

    // Dispatches AP_POWER_STATE_REQ to Android CarService via setPropertyFromVehicle.
    bool sendApPowerStateReq(int32_t state, int32_t param);

    // GarageModeTimer expiry: AP_POWER_STATE_REQ(SHUTDOWN_PREPARE,
    // SLEEP_IMMEDIATELY) to CarService.
    bool sendGarageModeEnd();
};

}  // namespace ipc
}  // namespace oem
}  // namespace honda
