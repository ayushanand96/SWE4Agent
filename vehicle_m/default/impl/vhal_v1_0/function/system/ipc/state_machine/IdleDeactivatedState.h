/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_IdleDeactivatedState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_IdleDeactivatedState_H_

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
 * @brief IdleDeactivatedState class.
 */
class IdleDeactivatedState :public BaseState
{
public:
    IdleDeactivatedState();
    ~IdleDeactivatedState();
    StateId getStateId() const;
    virtual ExpectedPowerComponentState getExpectedStateDisplay() const;
    ExpectedPowerComponentState getExpectedStateMedia() const;

    BaseState* smStatusChangeSleep(const VendorPowerState powerState);
    BaseState* smStatusChangeFullOperation(const VendorPowerState powerState);
    BaseState* smStatusChangeIdle(const VendorPowerState powerState);
    BaseState* smStatusChangeDeepSleep(const VendorPowerState powerState);
    BaseState* smStatusChangeForceSleep(const VendorPowerState powerState);
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_IdleDeactivatedState_H_