/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_AState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_AState_H_
#include "ABaseState.h"
#include <string>
#include "AStateId.h"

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
 * @brief State class.
 */
class AState
{
public:
    static ABaseState* getState(const AStateId state);
    static string getStateName(const AStateId state);

private:
    static ABaseState* mBase;
    static ABaseState* mIdleState;
    static ABaseState* mEndingAnimationStartWaitingState;
    static ABaseState* mEndingAnimationStartedState;
    static ABaseState* mEndingAnimationCancelingState;
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_AState_H_