/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_HotbootState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_HotbootState_H_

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
 * @brief HotbootState class.
 */
class HotbootState :public BaseState
{
public:
    HotbootState();
    ~HotbootState();
    StateId getStateId() const;
    virtual ExpectedPowerComponentState getExpectedStateDisplay() const;
    virtual ExpectedPowerComponentState getExpectedStateMedia() const;

    BaseState* vehicleApPowerStateReportDeepSleepExit();
    BaseState* startupTypeNotification();
    BaseState* vhalCompanionBootCompleted();
    BaseState* vhalCompanionUserStartingFromFirstForegroundUser();
    BaseState* smStartupConfirmation();
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_HotbootState_H_