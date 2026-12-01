/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_EventDispatcher"
#include "Logger.h"
#include "EventDispatcher.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

EventDispatcher::SetPropertyFromVehicleCallbackType EventDispatcher::mSetPropertyFromVehicleCallback = nullptr;
EventDispatcher::CreateRequiredPowerComponentStateCallbackType EventDispatcher::mCreateRequiredPowerComponentStateCallback = nullptr;
EventDispatcher::CreateApPowerStateReqCallbackType EventDispatcher::mCreateApPowerStateReqCallback = nullptr;
EventDispatcher::CreateApPowerStateReqWithShutdownParamCallbackType EventDispatcher::mCreateApPowerStateReqWithShutdownParamCallback = nullptr;
EventDispatcher::CreateLastApPowerStateReqCallbackType EventDispatcher::mCreateLastApPowerStateReqCallback = nullptr;
EventDispatcher::SetSysCmmActivationRequestCallbackType EventDispatcher::mSetSysCmmActivationRequestCallback = nullptr;
EventDispatcher::AcceptStatusChangeRequestType EventDispatcher::mAcceptStatusChangeRequestCallback = nullptr;
EventDispatcher::SendStatusChangeResponseCallbackType EventDispatcher::mSendStatusChangeResponseCallback = nullptr;
EventDispatcher::SendStartupNotificationCallbackType EventDispatcher::mSendStartupNotificationCallback = nullptr;
EventDispatcher::StartupTypeConfirmReqCallbackType EventDispatcher::mStartupTypeConfirmReqCallback = nullptr;
EventDispatcher::ResetStartupSystemPropertyCallbackType EventDispatcher::mResetStartupSystemPropertyCallback = nullptr;
EventDispatcher::IsGarageModeEnabledCallbackType EventDispatcher::mIsGarageModeEnabledCallback = nullptr;
EventDispatcher::IsShutdownRequestedCallbackType EventDispatcher::mIsShutdownRequestedCallback = nullptr;
EventDispatcher::IsLastGarageModeEnabledCallbackType EventDispatcher::mIsLastGarageModeEnabledCallback = nullptr;
EventDispatcher::UpdateStartupStateCallbackType EventDispatcher::mUpdateStartupStateCallback = nullptr;
EventDispatcher::CheckStartupStateMatchCallbackType EventDispatcher::mCheckStartupStateMatchCallback = nullptr;
EventDispatcher::SetStartupStateCallbackType EventDispatcher::mSetStartupStateCallback = nullptr;
EventDispatcher::ApplyPowerPolicyCallbackType EventDispatcher::mApplyPowerPolicyCallback = nullptr;
EventDispatcher::GetPropertyFromVehicleCallbackType EventDispatcher::mGetPropertyFromVehicleCallback = nullptr;
EventDispatcher::GetStartupStateCallbackType EventDispatcher::mGetStartupStateCallback = nullptr;
EventDispatcher::GetLastApPowerStateReportCallbackType EventDispatcher::mGetLastApPowerStateReportCallback = nullptr;
EventDispatcher::GetAnimationStateCallbackType EventDispatcher::mGetAnimationStateCallback = nullptr;

/**
 * @fn void EventDispatcher::registerCallback(
 *          SetPropertyFromVehicleCallbackType                  setPropertyFromVehicleCallback,
 *          CreateRequiredPowerComponentStateCallbackType       createRequiredPowerComponentStateCallback,
 *          CreateApPowerStateReqCallbackType                   createApPowerStateReqCallback,
 *          CreateApPowerStateReqWithShutdownParamCallbackType  createApPowerStateReqWithShutdownParamCallback,
 *          CreateLastApPowerStateReqCallbackType               createLastApPowerStateReqCallback,
 *          SetSysCmmActivationRequestCallbackType              setSysCmmActivationRequestCallback,
 *          AcceptStatusChangeRequestType                       acceptStatusChangeRequestCallback,
 *          SendStatusChangeResponseCallbackType                sendStatusChangeResponseCallback,
 *          SendStartupNotificationCallbackType                 sendStartupNotificationCallback,
 *          ResetStartupSystemPropertyCallbackType              resetStartupSystemPropertyCallback,
 *          StartupTypeConfirmReqCallbackType                   startupTypeConfirmReqCallback,
 *          IsGarageModeEnabledCallbackType                     isGarageModeEnabledCallback,
 *          IsLastGarageModeEnabledCallbackType                 isLastGarageModeEnabledCallback,
 *          UpdateStartupStateCallbackType                      updateStartupStateCallback,
 *          CheckStartupStateMatchCallbackType                  checkStartupStateMatchCallback,
 *          SetStartupStateCallbackType                         setStartupStateCallback,
 *          ApplyPowerPolicyCallbackType                        applyPowerPolicyCallback,
 *          GetPropertyFromVehicleCallbackType                  getPropertyFromVehicleCallback,
 *          GetStartupStateCallbackType                         getStartupStateCallback,
 *          GetLastApPowerStateReportCallbackType               getLastApPowerStateReportCallback,
 *          GetAnimationStateCallbackType                       getAnimationStateCallback)
 * @brief  Registers callback.
 * @param  callback[in] : SetPropertyFromVehicleCallbackType.
 * @param  callback[in] : CreateRequiredPowerComponentStateCallbackType.
 * @param  callback[in] : CreateApPowerStateReqCallbackType.
 * @param  callback[in] : CreateApPowerStateReqWithShutdownParamCallbackType.
 * @param  callback[in] : CreateLastApPowerStateReqCallbackType.
 * @param  callback[in] : SetSysCmmActivationRequestCallbackType.
 * @param  callback[in] : AcceptStatusChangeRequestType.
 * @param  callback[in] : SendStatusChangeResponseCallbackType.
 * @param  callback[in] : SendStartupNotificationCallbackType.
 * @param  callback[in] : ResetStartupSystemPropertyCallbackType.
 * @param  callback[in] : StartupTypeConfirmReqCallbackType.
 * @param  callback[in] : IsGarageModeEnabledCallbackType.
 * @param  callback[in] : IsLastGarageModeEnabledCallbackType.
 * @param  callback[in] : UpdateStartupStateCallbackType.
 * @param  callback[in] : CheckStartupStateMatchCallbackType.
 * @param  callback[in] : SetStartupStateCallbackType.
 * @param  callback[in] : ApplyPowerPolicyCallbackType.
 * @param  callback[in] : GetPropertyFromVehicleCallbackType.
 * @param  callback[in] : GetStartupStateCallbackType.
 * @param  callback[in] : GetLastApPowerStateReportCallbackType.
 * @param  callback[in] : GetAnimationStateCallbackType.
 */
void EventDispatcher::registerCallback(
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
)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mSetPropertyFromVehicleCallback                 = setPropertyFromVehicleCallback;
    mCreateRequiredPowerComponentStateCallback      = createRequiredPowerComponentStateCallback;
    mCreateApPowerStateReqCallback                  = createApPowerStateReqCallback;
    mCreateApPowerStateReqWithShutdownParamCallback = createApPowerStateReqWithShutdownParamCallback;
    mCreateLastApPowerStateReqCallback              = createLastApPowerStateReqCallback;
    mSetSysCmmActivationRequestCallback             = setSysCmmActivationRequestCallback;
    mAcceptStatusChangeRequestCallback              = acceptStatusChangeRequestCallback;
    mSendStatusChangeResponseCallback               = sendStatusChangeResponseCallback;
    mSendStartupNotificationCallback                = sendStartupNotificationCallback;
    mResetStartupSystemPropertyCallback             = resetStartupSystemPropertyCallback;
    mStartupTypeConfirmReqCallback                  = startupTypeConfirmReqCallback;
    mIsGarageModeEnabledCallback                    = isGarageModeEnabledCallback;
    mIsLastGarageModeEnabledCallback                = isLastGarageModeEnabledCallback;
    mUpdateStartupStateCallback                     = updateStartupStateCallback;
    mCheckStartupStateMatchCallback                 = checkStartupStateMatchCallback;
    mSetStartupStateCallback                        = setStartupStateCallback;
    mApplyPowerPolicyCallback                       = applyPowerPolicyCallback;
    mGetPropertyFromVehicleCallback                 = getPropertyFromVehicleCallback;
    mGetStartupStateCallback                        = getStartupStateCallback;
    mGetLastApPowerStateReportCallback              = getLastApPowerStateReportCallback;
    mGetAnimationStateCallback                      = getAnimationStateCallback;
}

/**
 * @fn bool EventDispatcher::setPropertyFromVehicle(VehiclePropValue& propValue)
 * @brief  Sets a property from the vehicle.
 * @param  propValue[in] : VehiclePropValue.
 * @return True if the property was successfully set, false otherwise.
 */
bool EventDispatcher::setPropertyFromVehicle(VehiclePropValue& propValue)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mSetPropertyFromVehicleCallback != nullptr)
    {
        return mSetPropertyFromVehicleCallback(propValue);
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return false;
}

/**
 * @fn VehiclePropValuePtr EventDispatcher::createRequiredPowerComponentState(const StateId& id)
 * @brief  Creates the required power component state.
 * @param  id[in] : StateId.
 * @return Pointer to VehiclePropValue if successful, nullptr otherwise.
 */
VehiclePropValuePtr EventDispatcher::createRequiredPowerComponentState(const StateId& id)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mCreateRequiredPowerComponentStateCallback != nullptr)
    {
        APLOGW("[%s](%d) Why call the Fake-CarPowerPolicy function?", __func__, __LINE__);
        return mCreateRequiredPowerComponentStateCallback(id);
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return nullptr;
}

/**
 * @fn VehiclePropValuePtr EventDispatcher::createApPowerStateReq(const VehicleApPowerStateReq state)
 * @brief  Creates an AP power state request.
 * @param  state[in] : VehicleApPowerStateReq.
 * @return Pointer to VehiclePropValue if successful, nullptr otherwise.
 */
VehiclePropValuePtr EventDispatcher::createApPowerStateReq(const VehicleApPowerStateReq state)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mCreateApPowerStateReqCallback != nullptr)
    {
        return mCreateApPowerStateReqCallback(state);
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return nullptr;
}

/**
 * @fn VehiclePropValuePtr EventDispatcher::createApPowerStateReqWithShutdownParam(const VehicleApPowerStateReq state, const VehicleApPowerStateShutdownParam param)
 * @brief  Creates an AP power state request with shutdown parameter.
 * @param  state[in] : VehicleApPowerStateReq.
 * @param  param[in] : VehicleApPowerStateShutdownParam.
 * @return Pointer to VehiclePropValue if successful, nullptr otherwise.
 */
VehiclePropValuePtr EventDispatcher::createApPowerStateReqWithShutdownParam(const VehicleApPowerStateReq state, const VehicleApPowerStateShutdownParam param)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mCreateApPowerStateReqWithShutdownParamCallback != nullptr)
    {
        return mCreateApPowerStateReqWithShutdownParamCallback(state, param);
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return nullptr;
}

/**
 * @fn void EventDispatcher::setSysCmmActivationRequest(const bool& active)
 * @brief  Sets the SysCmm activation request.
 * @param  active[in] : Boolean indicating whether to activate or not.
 */
void EventDispatcher::setSysCmmActivationRequest(const bool& active)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mSetSysCmmActivationRequestCallback != nullptr)
    {
        mSetSysCmmActivationRequestCallback(active);
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
}

/**
 * @fn VehiclePropValuePtr EventDispatcher::createLastApPowerStateReq(const bool& forceGarageModeDisable)
 * @param  forceGarageModeDisable[in] : Force disable the GarageMode.
 * @brief  Retry a last AP power state request.
 * @return Pointer to VehiclePropValue if successful, nullptr otherwise.
 */
VehiclePropValuePtr EventDispatcher::createLastApPowerStateReq(const bool& forceGarageModeDisable)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mCreateLastApPowerStateReqCallback != nullptr)
    {
        return mCreateLastApPowerStateReqCallback(forceGarageModeDisable);
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return nullptr;
}

/**
 * @fn int EventDispatcher::acceptStatusChangeRequest(const VendorPowerState& powerState)
 * @brief  powerState StatusChange Request.
 * @param  powerState[in] : Requested Power State.
 * @return True if successful, false otherwise.
 */
bool EventDispatcher::acceptStatusChangeRequest(const VendorPowerState& powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool success = false;

    if (mAcceptStatusChangeRequestCallback != nullptr)
    {
        success = mAcceptStatusChangeRequestCallback(powerState);
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }

    return success;
}

/**
 * @fn int EventDispatcher::sendStatusChangeResponse(const SmIF_Result& result)
 * @brief  Sends an StatusChange Response.
 * @param  result[in] : result of StatusChang Request.
 * @return Result of sending response.
 */
int EventDispatcher::sendStatusChangeResponse(const SmIF_Result& result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mSendStatusChangeResponseCallback != nullptr)
    {
        return mSendStatusChangeResponseCallback(result);
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return -1;
}

/**
 * @fn int EventDispatcher::sendStartupNotification()
 * @brief  Sends an Startup Notification.
 * @return Result of sending notification.
 */
int EventDispatcher::sendStartupNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mSendStartupNotificationCallback != nullptr)
    {
        return mSendStartupNotificationCallback();
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return -1;
}

/**
 * @fn void EventDispatcher::startupTypeConfirmReq()
 * @brief  Sends an Startup type confirm.
 */
void EventDispatcher::startupTypeConfirmReq()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mStartupTypeConfirmReqCallback != nullptr)
    {
        mStartupTypeConfirmReqCallback();
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
}

/**
 * @fn void EventDispatcher::resetStartupSystemProperty()
 * @brief Resets the system properties to their default values.
 */
void EventDispatcher::resetStartupSystemProperty()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mResetStartupSystemPropertyCallback != nullptr)
    {
        mResetStartupSystemPropertyCallback();
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
}

/**
 * @fn int EventDispatcher::isGarageModeEnabled()
 * @brief  Gets GarageMode Status.
 * @return Status of GarageMode.
 */
bool EventDispatcher::isGarageModeEnabled()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mIsGarageModeEnabledCallback != nullptr)
    {
        return mIsGarageModeEnabledCallback();
    }
    APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);

    return false;
}

void EventDispatcher::setIsShutdownRequestedCallback(const IsShutdownRequestedCallbackType& callback)
{
    mIsShutdownRequestedCallback = callback;
}

bool EventDispatcher::isShutdownRequested()
{
    if (mIsShutdownRequestedCallback != nullptr)
    {
        return mIsShutdownRequestedCallback();
    }
    return false;
}

VehicleApPowerStateShutdownParam EventDispatcher::shutdownPrepareParam()
{
    if (isShutdownRequested()) {
        return VehicleApPowerStateShutdownParam::SHUTDOWN_IMMEDIATELY;
    }
    return isGarageModeEnabled() ? VehicleApPowerStateShutdownParam::CAN_SLEEP
                                 : VehicleApPowerStateShutdownParam::SLEEP_IMMEDIATELY;
}

/**
 * @fn bool EventDispatcher::isLastGarageModeEnabled()
 * @brief Retrive VehicleApShutdownParam set lately.
 */
bool EventDispatcher::isLastGarageModeEnabled()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mIsLastGarageModeEnabledCallback != nullptr)
    {
        return mIsLastGarageModeEnabledCallback();
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }

    return true; // return true and cancel garagemode to suspend quickly.
}

/**
 * @fn void EventDispatcher::updateStartupState(const uint32_t& add)
 * @brief  Update the state indicating whether it is permissible to send the startup notification
 */
void EventDispatcher::updateStartupState(const uint32_t& add)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mUpdateStartupStateCallback != nullptr)
    {
        mUpdateStartupStateCallback(add);
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
}

/**
 * @fn bool EventDispatcher::checkStartupStateMatch(const uint32_t& inputStartupState)
 * @brief  Determine whether all bits of the input StartupState are set to on in the latest StartupState
 * @return  Return true if all bits of the input value are set; otherwise, return false.
 */
bool EventDispatcher::checkStartupStateMatch(const uint32_t& inputStartupState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mCheckStartupStateMatchCallback != nullptr)
    {
        return mCheckStartupStateMatchCallback(inputStartupState);
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
    return false;
}

/**
 * @fn void EventDispatcher::setStartupState(const uint32_t& inputStartupState)
 * @brief  Set the state to indicate that the startup notification send state is in suspend mode.
 */
void EventDispatcher::setStartupState(const uint32_t& inputStartupState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mSetStartupStateCallback != nullptr)
    {
        mSetStartupStateCallback(inputStartupState);
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
}

/**
 * @fn void EventDispatcher::applyPowerPolicy(const string policy)
 * @brief  Applies the given power policy.
 * @param  policy[in] : ID of power policy.
 */
void EventDispatcher::applyPowerPolicy(const string policy)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mApplyPowerPolicyCallback != nullptr)
    {
        mApplyPowerPolicyCallback(policy);
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::getPropertyFromVehicle(const VehiclePropValue& requestedPropValue, StatusCode* outStatus)
 * @brief  Retrieves the property value.
 * @param  requestedPropValue[in] : The requested property value.
 * @param  outStatus[out] : The status of the operation.
 * @return A pointer to the property value.
 */
VehiclePropValuePtr EventDispatcher::getPropertyFromVehicle(const VehiclePropValue& requestedPropValue, StatusCode* outStatus)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    VehiclePropValuePtr ptr = nullptr;

    if (mGetPropertyFromVehicleCallback != nullptr)
    {
        ptr = mGetPropertyFromVehicleCallback(requestedPropValue, outStatus);
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
    return ptr;
}

/**
 * @fn uint32_t EventDispatcher::getStartupState()
 * @brief  Get the state indicating whether it is permissible to send the startup notification.
 * @return The state indicating whether the startup notification can be sent.
 */
uint32_t EventDispatcher::getStartupState()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    uint32_t startupState = STARTUP_STATE_INIT;

    if (mGetStartupStateCallback != nullptr)
    {
        startupState = mGetStartupStateCallback();
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
    return startupState;
}

/**
 * @fn int EventDispatcher::getLastApPowerStateReport()
 * @brief  Retrieve the last reported AP power state.
 * @return The last reported AP power state, or 0 if the callback is not registered.
 */
int EventDispatcher::getLastApPowerStateReport()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    int returnCode = 0;

    if (mGetLastApPowerStateReportCallback != nullptr)
    {
        returnCode = mGetLastApPowerStateReportCallback();
    } else {
        APLOGW("[%s](%d) Callback is not registered. Can not call function", __func__, __LINE__);
    }
    return returnCode;
}

/**
 * @fn AStateID EventDispatcher::getAnimationState()
 * @brief  Get current Animation State.
 */
AStateId EventDispatcher::getAnimationState()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (mGetAnimationStateCallback != nullptr)
    {
        return mGetAnimationStateCallback();
    }
    return AStateId::BASE;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor