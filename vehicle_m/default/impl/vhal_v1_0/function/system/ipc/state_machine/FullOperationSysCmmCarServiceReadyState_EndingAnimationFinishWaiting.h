/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting_H_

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
 * @brief FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting class.
 */
class FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting :public BaseState
{
public:
    FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting();
    ~FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting();
    StateId getStateId() const;
    ExpectedPowerComponentState getExpectedStateDisplay() const;
    ExpectedPowerComponentState getExpectedStateMedia() const;

    BaseState* smStatusChangeForceSleep(const VendorPowerState powerState);
    BaseState* onEndingAnimationFinishRes();
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting_H_