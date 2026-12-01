/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_EventDispatcher_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_EventDispatcher_H_

#include "DefaultConfigIpc.h"
#include "StateId.h"
#include <functional>
#include "AStateId.h"
#include "IpcWrapper.h"
#include <VehicleObjectPool.h>

#include "OemVehicleHalIpcCommon.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace std;
using namespace aidl::android::hardware::automotive::vehicle;
using VehiclePropValuePtr = android::hardware::automotive::vehicle::recyclable_ptr<VehiclePropValue>;


class EventDispatcher
{
public:
    using SetPropertyFromVehicleCallbackType = std::function<bool(VehiclePropValue& propValue)>;
    using CreateRequiredPowerComponentStateCallbackType = std::function<VehiclePropValuePtr(const StateId& id)>;
    using CreateApPowerStateReqCallbackType = std::function<VehiclePropValuePtr(VehicleApPowerStateReq state)>;
    using CreateApPowerStateReqWithShutdownParamCallbackType = std::function<VehiclePropValuePtr(VehicleApPowerStateReq state, VehicleApPowerStateShutdownParam param)>;
    using CreateLastApPowerStateReqCallbackType = std::function<VehiclePropValuePtr(const bool& forceGarageModeDisable)>;
    using SetSysCmmActivationRequestCallbackType = std::function<void(const bool& active)>;
    using AcceptStatusChangeRequestType = std::function<bool(const VendorPowerState& powerState)>;
    using SendStatusChangeResponseCallbackType = std::function<int(const SmIF_Result& result)>;
    using SendStartupNotificationCallbackType = std::function<int()>;
    using StartupTypeConfirmReqCallbackType = std::function<void()>;
    using ResetStartupSystemPropertyCallbackType = std::function<void()>;
    using IsGarageModeEnabledCallbackType = std::function<bool()>;
    using IsLastGarageModeEnabledCallbackType = std::function<bool()>;
    using UpdateStartupStateCallbackType = std::function<void(const uint32_t& add)>;
    using CheckStartupStateMatchCallbackType = std::function<bool(const uint32_t& inputStartupState)>;
    using SetStartupStateCallbackType = std::function<void(const uint32_t& inputStartupState)>;
    using ApplyPowerPolicyCallbackType = std::function<void(string policy)>;
    using GetPropertyFromVehicleCallbackType = std::function<VehiclePropValuePtr(const VehiclePropValue& requestedPropValue, StatusCode* outStatus)>;
    using GetStartupStateCallbackType = std::function<uint32_t()>;
    using GetLastApPowerStateReportCallbackType = std::function<int()>;
    using GetAnimationStateCallbackType = std::function<AStateId()>;

    // register callback
    static void registerCallback(
        const SetPropertyFromVehicleCallbackType                  setPropertyFromVehicleCallback,
        const CreateRequiredPowerComponentStateCallbackType       createRequiredPowerComponentStateCallback,
        const CreateApPowerStateReqCallbackType                   createApPowerStateReqCallback,
        const CreateApPowerStateReqWithShutdownParamCallbackType  createApPowerStateReqWithShutdownParamCallback,
        const CreateLastApPowerStateReqCallbackType               createLastApPowerStateReqCallback,
        const SetSysCmmActivationRequestCallbackType              setSysCmmActivationRequestCallback,
        const AcceptStatusChangeRequestType                       acceptStatusChangeRequestCallback,
        const SendStatusChangeResponseCallbackType                sendStatusChangeResponseCallback,
        const SendStartupNotificationCallbackType                 sendStartupNotificationCallback,
        const ResetStartupSystemPropertyCallbackType              resetStartupSystemPropertyCallback,
        const StartupTypeConfirmReqCallbackType                   startupTypeConfirmReqCallback,
        const IsGarageModeEnabledCallbackType                     isGarageModeEnabledCallback,
        const IsLastGarageModeEnabledCallbackType                 isLastGarageModeEnabledCallback,
        const UpdateStartupStateCallbackType                      updateStartupStateCallback,
        const CheckStartupStateMatchCallbackType                  checkStartupStateMatchCallback,
        const SetStartupStateCallbackType                         setStartupStateCallback,
        const ApplyPowerPolicyCallbackType                        applyPowerPolicyCallback,
        const GetPropertyFromVehicleCallbackType                  getPropertyFromVehicleCallback,
        const GetStartupStateCallbackType                         getStartupStateCallback,
        const GetLastApPowerStateReportCallbackType               getLastApPowerStateReportCallback,
        const GetAnimationStateCallbackType                       getAnimationStateCallback
        );

    // exec callback
    static bool setPropertyFromVehicle(VehiclePropValue& propValue);
    static VehiclePropValuePtr createRequiredPowerComponentState(const StateId& id);
    static VehiclePropValuePtr createApPowerStateReq(const VehicleApPowerStateReq state);
    static VehiclePropValuePtr createApPowerStateReqWithShutdownParam(const VehicleApPowerStateReq state, const VehicleApPowerStateShutdownParam param);
    static VehiclePropValuePtr createLastApPowerStateReq(const bool& forceGarageModeDisable);
    static void setSysCmmActivationRequest(const bool& active);
    static bool acceptStatusChangeRequest(const VendorPowerState& powerState);
    static int sendStatusChangeResponse(const SmIF_Result& result);
    static int sendStartupNotification();
    static void startupTypeConfirmReq();
    static void resetStartupSystemProperty();
    static bool isGarageModeEnabled();
    // Whether the transition CarService is being asked to prepare ends in
    // power-off (PrepareShutdown, SystemReset) rather than suspend-to-RAM
    // (PrepareSuspend). Decides the VehicleApPowerStateShutdownParam of the
    // SHUTDOWN_PREPARE the states send. Registered apart from
    // registerCallback() by the component that knows the Honda request.
    using IsShutdownRequestedCallbackType = std::function<bool()>;
    static void setIsShutdownRequestedCallback(const IsShutdownRequestedCallbackType& callback);
    static bool isShutdownRequested();
    // The SHUTDOWN_PREPARE parameter for the current transition: power-off
    // when isShutdownRequested(), else CAN_SLEEP with garage mode and
    // SLEEP_IMMEDIATELY without.
    static VehicleApPowerStateShutdownParam shutdownPrepareParam();
    static bool isLastGarageModeEnabled();
    static void updateStartupState(const uint32_t& add);
    static bool checkStartupStateMatch(const uint32_t& inputStartupState);
    static void setStartupState(const uint32_t& inputStartupState);
    static void applyPowerPolicy(const string policy);
    static VehiclePropValuePtr getPropertyFromVehicle(const VehiclePropValue& requestedPropValue, StatusCode* outStatus);
    static uint32_t getStartupState();
    static int getLastApPowerStateReport();
    static AStateId getAnimationState();

private:
    static SetPropertyFromVehicleCallbackType mSetPropertyFromVehicleCallback;
    static CreateRequiredPowerComponentStateCallbackType mCreateRequiredPowerComponentStateCallback;
    static CreateApPowerStateReqCallbackType mCreateApPowerStateReqCallback;
    static CreateApPowerStateReqWithShutdownParamCallbackType mCreateApPowerStateReqWithShutdownParamCallback;
    static CreateLastApPowerStateReqCallbackType mCreateLastApPowerStateReqCallback;
    static SetSysCmmActivationRequestCallbackType mSetSysCmmActivationRequestCallback;
    static AcceptStatusChangeRequestType mAcceptStatusChangeRequestCallback;
    static SendStatusChangeResponseCallbackType mSendStatusChangeResponseCallback;
    static SendStartupNotificationCallbackType mSendStartupNotificationCallback;
    static StartupTypeConfirmReqCallbackType mStartupTypeConfirmReqCallback;
    static ResetStartupSystemPropertyCallbackType mResetStartupSystemPropertyCallback;
    static IsGarageModeEnabledCallbackType mIsGarageModeEnabledCallback;
    static IsShutdownRequestedCallbackType mIsShutdownRequestedCallback;
    static IsLastGarageModeEnabledCallbackType mIsLastGarageModeEnabledCallback;
    static UpdateStartupStateCallbackType mUpdateStartupStateCallback;
    static CheckStartupStateMatchCallbackType mCheckStartupStateMatchCallback;
    static SetStartupStateCallbackType mSetStartupStateCallback;
    static ApplyPowerPolicyCallbackType mApplyPowerPolicyCallback;
    static GetPropertyFromVehicleCallbackType mGetPropertyFromVehicleCallback;
    static GetStartupStateCallbackType mGetStartupStateCallback;
    static GetLastApPowerStateReportCallbackType mGetLastApPowerStateReportCallback;
    static GetAnimationStateCallbackType mGetAnimationStateCallback;
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_EventDispatcher_H_
