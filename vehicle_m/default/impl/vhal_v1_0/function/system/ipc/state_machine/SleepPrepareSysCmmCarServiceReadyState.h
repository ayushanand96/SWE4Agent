/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_SleepPrepareSysCmmCarServiceReadyState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_SleepPrepareSysCmmCarServiceReadyState_H_

#include "BaseState.h"
#include "StateId.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @brief SleepPrepareSysCmmCarServiceReadyState class.
 */
class SleepPrepareSysCmmCarServiceReadyState :public BaseState
{
public:
    SleepPrepareSysCmmCarServiceReadyState();
    ~SleepPrepareSysCmmCarServiceReadyState();
    StateId getStateId() const;
    ExpectedPowerComponentState getExpectedStateDisplay() const;
    ExpectedPowerComponentState getExpectedStateMedia() const;

    virtual bool isSleepPreparing() const;

    BaseState* smSuspendReq();
    BaseState* smShutdownReq();
    BaseState* smStatusChangeSleep(const VendorPowerState powerState);
    BaseState* smStatusChangeDeepSleep(const VendorPowerState powerState);
    BaseState* vehicleApPowerStateReportDeepSleepEntry();
    BaseState* vehicleApPowerStateReportShutdownPostpone();
    BaseState* vehicleApPowerStateReportWaitForVhal();
    BaseState* vehicleApPowerStateReportShutdownStart();
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_SleepPrepareSysCmmCarServiceReadyState_H_