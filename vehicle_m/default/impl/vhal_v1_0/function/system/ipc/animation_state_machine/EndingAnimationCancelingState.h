/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_EndingAnimationCancelingState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_EndingAnimationCancelingState_H_

#include "ABaseState.h"
#include "AStateId.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @brief EndingAnimationCancelingState class.
 */
class EndingAnimationCancelingState :public ABaseState
{
public:
    EndingAnimationCancelingState();
    ~EndingAnimationCancelingState();
    AStateId getStateId() const;

    ABaseState* onEndingAnimationStartRequest();
    ABaseState* onEndingAnimationStartResponse(const int32_t result);
    ABaseState* onEndingAnimationCancelRequest();
    ABaseState* onEndingAnimationCancelResponse(const int32_t result);
    ABaseState* onEndingAnimationFinishNotify(const int32_t result);
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_EndingAnimationCancelingState_H_