/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationCarServiceReadyState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationCarServiceReadyState_H_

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
 * @brief FullOperationCarServiceReadyState class.
 */
class FullOperationCarServiceReadyState :public BaseState
{
public:
    FullOperationCarServiceReadyState();
    ~FullOperationCarServiceReadyState();
    StateId getStateId() const;
    ExpectedPowerComponentState getExpectedStateDisplay() const;

    BaseState* sysCmmCompleteResponse();
    BaseState* vehicleApPowerStateReportWaitForVhal();
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationCarServiceReadyState_H_