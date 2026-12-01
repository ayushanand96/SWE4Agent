/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_AEventDispatcher_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_AEventDispatcher_H_

#include "AStateId.h"
#include "IpcWrapper.h"
#include <functional>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {



class AEventDispatcher
{
public:
    using EndingAnimationStartReqCallbackType = std::function<void()>;
    using EndingAnimationCancelReqCallbackType = std::function<void()>;
    using EndingAnimationStartResCallbackType = std::function<void(const int32_t&)>;
    using EndingAnimationCancelResCallbackType = std::function<void(const int32_t&)>;
    using EndingAnimationFinishNtfCallbackType = std::function<void(const int32_t&)>;


    // register callback
    static int registerEndingAnimationStartReqCallback(EndingAnimationStartReqCallbackType const callback);
    static int registerEndingAnimationCancelReqCallback(EndingAnimationCancelReqCallbackType const callback);
    static int registerEndingAnimationStartResCallback(EndingAnimationStartResCallbackType const callback);
    static int registerEndingAnimationCancelResCallback(EndingAnimationCancelResCallbackType const callback);
    static int registerEndingAnimationFinishNtfCallback(EndingAnimationFinishNtfCallbackType const callback);

    // exec callback
    static void sendEndingAnimationStartRequest();
    static void sendEndingAnimationCancelRequest();
    static void sendEndingAnimationStartResponse(const int32_t result);
    static void sendEndingAnimationCancelResponse(const int32_t result);
    static void sendEndingAnimationFinishNtf(const int32_t result);

private:
    static EndingAnimationStartReqCallbackType mEndingAnimationStartReqCallback;
    static EndingAnimationCancelReqCallbackType mEndingAnimationCancelReqCallback;
    static EndingAnimationStartResCallbackType mEndingAnimationStartResCallback;
    static EndingAnimationCancelResCallbackType mEndingAnimationCancelResCallback;
    static EndingAnimationFinishNtfCallbackType mEndingAnimationFinishNtfCallback;
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_AEventDispatcher_H_
