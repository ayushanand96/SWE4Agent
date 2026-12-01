/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState_H_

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
 * @brief FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState class.
 */
class FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState : public BaseState
{
public:
    FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState();
    ~FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState();
    StateId getStateId() const;
    ExpectedPowerComponentState getExpectedStateDisplay() const;

    BaseState* smStatusChangeFullOperation(const VendorPowerState powerState);
    BaseState* smStatusChangeIdle(const VendorPowerState powerState);
    BaseState* smStatusChangeForceSleep(const VendorPowerState powerState);
    BaseState* keepScreenDeactivationSuppressionsDisable();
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState_H_