/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyState_H_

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
 * @brief FullOperationSysCmmCarServiceReadyState class.
 */
class FullOperationSysCmmCarServiceReadyState :public BaseState
{
public:
    FullOperationSysCmmCarServiceReadyState();
    ~FullOperationSysCmmCarServiceReadyState();
    StateId getStateId() const;
    ExpectedPowerComponentState getExpectedStateDisplay() const;

    BaseState* smStatusChangeFullOperation(const VendorPowerState powerState);
    BaseState* smStatusChangeIdle(const VendorPowerState powerState);
    BaseState* smStatusChangeForceSleep(const VendorPowerState powerState);
    BaseState* keepScreenDeactivationSuppressionEnable();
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyState_H_