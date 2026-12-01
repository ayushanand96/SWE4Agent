/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_ABaseState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_ABaseState_H_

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
 * @brief ABaseState class.
 */
class ABaseState
{
public:
    virtual ~ABaseState() = default;

    virtual AStateId getStateId() const;
    virtual void printState(const bool isDebug) const;

    virtual ABaseState* getState(const AStateId afterState) const;

    virtual ABaseState* onEndingAnimationStartRequest();
    virtual ABaseState* onEndingAnimationStartResponse(const int32_t result);
    virtual ABaseState* onEndingAnimationCancelRequest();
    virtual ABaseState* onEndingAnimationCancelResponse(const int32_t result);
    virtual ABaseState* onEndingAnimationFinishNotify(const int32_t result);
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_animation_state_machine_ABaseState_H_
