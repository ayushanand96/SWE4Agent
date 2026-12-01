/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_BaseState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_BaseState_H_

#include <string>
#include <OemVehicleHalTypes.h>
#include "StateId.h"
#include "PowerPolicyId.h"
#include "ExpectedPowerComponentState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace std;

/**
 * @brief BaseState class.
 */
class BaseState
{
private:
    static bool sEndingAnimationUnderShutdown;

public:
    using VendorPowerState = aidl::vendor::panasonic::hardware::automotive::vehicle_m::VendorPowerState;
    virtual ~BaseState() = default;

    virtual StateId getStateId() const;
    virtual string getStateName() const;
    virtual void printState(const bool isDebug) const; // 出力関数

    virtual BaseState* getState(const StateId afterState) const;

    virtual bool isSleepPreparing() const; // Sleep遷移中かどうかを確認

    // An ending animation PrepareShutdown started under ACC_OFF_ENDING_START
    // is still running; onEndingAnimationFinishRes() applies
    // ACC_OFF_ENDING_END for it.
    static void setEndingAnimationUnderShutdown(const bool running);

    // 現在の状態における各Component電源状態の期待値を取得
    virtual ExpectedPowerComponentState getExpectedStateDisplay() const;
    virtual ExpectedPowerComponentState getExpectedStateMedia() const;

    // SM ClientからのStatus Change Request
    virtual BaseState* smStatusChangeSleep(const VendorPowerState powerState);
    virtual BaseState* smStatusChangeFullOperation(const VendorPowerState powerState);
    virtual BaseState* smStatusChangeIdle(const VendorPowerState powerState);
    virtual BaseState* smStatusChangeDeepSleep(const VendorPowerState powerState);
    virtual BaseState *smStatusChangeForceSleep(const VendorPowerState powerState);
    virtual BaseState *smStatusChangeUnknown(const VendorPowerState powerState);

    // SM ClientからのStatus Change Request以外のイベント
    virtual BaseState* smInitComplete();
    virtual BaseState* smStartupConfirmation();
    virtual BaseState* smSuspendReq();
    virtual BaseState* smShutdownReq();
    virtual BaseState* onResumeReservation();

    // VhalCompanionServiceがイベントトリガーとなる通知
    virtual BaseState* vhalCompanionBootCompleted();
    virtual BaseState* vhalCompanionUserStartingFromFirstForegroundUser();
    virtual BaseState* dispOffReady();

    // CarServiceからのAP_POWER_STATE_REPORT
    virtual BaseState* vehicleApPowerStateReportWaitForVhal();
    virtual BaseState* vehicleApPowerStateReportOn();
    virtual BaseState* vehicleApPowerStateReportShutdownPrepare();
    virtual BaseState* vehicleApPowerStateReportDeepSleepEntry();
    virtual BaseState* vehicleApPowerStateReportDeepSleepExit();
    virtual BaseState* vehicleApPowerStateReportShutdownPostpone();
    virtual BaseState* vehicleApPowerStateReportShutdownStart();
    virtual BaseState* vehicleApPowerStateReportShutdownCanceled();

    // SysCmmからの完了応答
    virtual BaseState* sysCmmCompleteResponse();
    virtual BaseState* keepScreenDeactivationSuppressionEnable();
    virtual BaseState* keepScreenDeactivationSuppressionsDisable();

    virtual BaseState* startupTypeNotification();

    virtual BaseState* onEndingAnimationStartRes(const int32_t result);

    virtual BaseState* onEndingAnimationFinishRes();
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_BaseState_H_
