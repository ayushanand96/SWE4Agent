/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#define LOG_TAG "SysCmmAdapter"

#include <mutex>
#include <android-base/properties.h>
#include <utils/SystemClock.h>
#include <sys/types.h>
#include "Logger.h"
#include <OemVehicleHalTypes.h>
#include "SysCmmAdapter.h"
#include "OemVehicleHalIpcCommon.h"
#include "StringUtils.h"


namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn SysCmmAdapter::SysCmmAdapter(const sp<ExtendedMessageHandler> messageHandler)
 * @brief Constructor.
 * @param messageHandler[in] : Smart pointer to message handler of HAL.
 */
SysCmmAdapter::SysCmmAdapter(const sp<ExtendedMessageHandler> messageHandler)
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    mMessageHandler = messageHandler;
    mIsSleepPreparing = false;

    APLOGI("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn SysCmmAdapter::~SysCmmAdapter()
 * @brief  Destructor.
 */
SysCmmAdapter::~SysCmmAdapter()
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    APLOGI("[%s](%d) EXIT", __func__, __LINE__);
    return;
}

/**
 * @fn ::ndk::ScopedAStatus SysCmmAdapter::registerSysCmmCallback(const std::shared_ptr<IVehicleExtIpcSysCmmCallback>& callback)
 * @brief Register callback from service.
 * @param cb[in]: callback class instance.
 */
 ::ndk::ScopedAStatus SysCmmAdapter::registerSysCmmCallback(const std::shared_ptr<IVehicleExtIpcSysCmmCallback>& callback)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mSysCmmInterfaceCallback = callback;

    // Notify current power state immediately, if already requested.
    {
        const std::unique_lock<std::mutex> lock(mLastRequestedPowerStateMtx); // Lock for access mLastRequestedPowerState

        if (mLastRequestedPowerState != VendorPowerState::INVALID) {
            APLOGI("[%s](%d) PowerState is already requested. Send immediately: %s(%d)", __func__, __LINE__,
                    getVendorPowerStateString(mLastRequestedPowerState).c_str(), mLastRequestedPowerState);
            (void)sendPowerStateChangeRequestToServiceInternal(mLastRequestedPowerState);
        } else {
            APLOGD("[%s](%d) No PowerState is requested yet.", __func__, __LINE__);
        }
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn ::ndk::ScopedAStatus SysCmmAdapter::sendCommand(const std::string& cmd, int32_t* _aidl_return)
 * @brief Send command from service.
 * @param cmd[in]: command string.
 */
 ::ndk::ScopedAStatus SysCmmAdapter::sendCommand(const std::string& cmd, int32_t* const _aidl_return) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    *_aidl_return = handleCommandFromService(cmd);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * Ending Animation Response(PSDCD)
 * @fn Return<int32_t> VehicleExtIpcHalManager::sendAnimationResponse(const int32_t res, const int32_t result)
 * @brief Sends the Ending Animation response with the specified reason and res.
 * @param res[in] : The response of animation request.
 * @param result[in] : The result of response.
 * @return Returns the result of the response command execution as an integer.
 */
 ::ndk::ScopedAStatus SysCmmAdapter::sendAnimationResponse(const int32_t res, const int32_t result, int32_t* const _aidl_return) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SysCmmResultCode syscmmresult = SysCmmResultCode::SUCCESS;
    ExtendedMessage msg = ExtendedMessage();
    msg.setArg1(0);
    msg.setArg2(0);

    switch(static_cast<AnimationResponse>(res)){
        case AnimationResponse::ENDING_START_RES:
            SEQ_APLOGI("SysCmm -> VHAL: Ending Start Response(result: %s)", __func__, __LINE__,
                        ((static_cast<AnimationResponseResult>(result) == AnimationResponseResult::OK) ? "OK" : "NG"));
            mMessageHandler->removeMessages(MSG_SYSCMM_ENDING_START_RES);
            msg.setWhat(MSG_SYSCMM_ENDING_START_RES);

            if (static_cast<AnimationResponseResult>(result) == AnimationResponseResult::OK) {
                // set response timeout event
                mMessageHandler->sendMessageDelayed(
                    mMessageHandler->obtainMessage(MSG_INTERNAL_ENDING_FINISH_RES_TIMEOUT),
                    ENDING_FINISH_RES_TIMEOUT_NSEC);

                // for measure response time
                mLastEndingStartReqTime = android::uptimeMillis();
            }
            break;
        case AnimationResponse::ENDING_CANCEL_RES:
            SEQ_APLOGI("SysCmm -> VHAL: Ending Cancel Response(result: %s)", __func__, __LINE__,
                        ((static_cast<AnimationResponseResult>(result) == AnimationResponseResult::OK) ? "OK" : "NG"));
            msg.setWhat(MSG_SYSCMM_ENDING_CANCEL_RES);
            break;
        case AnimationResponse::ENDING_FINISH_RES:
            // clear response timeout event
            mMessageHandler->removeMessages(MSG_INTERNAL_ENDING_FINISH_RES_TIMEOUT);

            SEQ_APLOGI("SysCmm -> VHAL: Ending Finish Response(result: %s), took %d ms.", __func__, __LINE__,
                        ((static_cast<AnimationResponseResult>(result) == AnimationResponseResult::OK) ? "OK" : "NG"),
                        (android::uptimeMillis() - mLastEndingStartReqTime));
            msg.setWhat(MSG_SYSCMM_ENDING_FINISH_RES);
            break;
        default:
            syscmmresult = SysCmmResultCode::FAILED;
            APLOGE("[%s](%d) Invalid Animation Response Type", __func__, __LINE__);
            break;
    }

    if (SysCmmResultCode::SUCCESS == syscmmresult)
    {
        APLOGD("[%s](%d) [res = (%d)][result = (%d)].", __func__, __LINE__, res, result);
        msg.setArg1(result);
        sendMessageToHal(msg);
    } else {
        APLOGE("[%s](%d) [res = (%d)][result = (%d)].", __func__, __LINE__, res, result);
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    *_aidl_return = static_cast<int32_t>(syscmmresult);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn ::ndk::ScopedAStatus SysCmmAdapter::sendDeactivationSuppressionEvent( const int32_t suppressionReason, const bool isKeepScreen, const bool isEnable, int32_t* _aidl_return)
 * @brief Sends a deactivation suppression event.
 * @param suppressionReason [in] The type of the Reason for which deactivation suppression is being sent.
 * @param isKeepScreen [in] Indicates whether to keep the screen on during deactivation suppression.
 * @param isEnable [in] Indicates whether the deactivation suppression is being enabled or disabled.
 * @return Returns the result of the deactivation suppression event processing as an integer.
 */
 ::ndk::ScopedAStatus SysCmmAdapter::sendDeactivationSuppressionEvent(const int32_t suppressionReason, const bool isKeepScreen, const bool isEnable, int32_t* const _aidl_return) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("SysCmm -> VHAL: Deactivation Suppression Request(reason: %s(%d), isKeepScreen: %s, isEnable: %s)", __func__, __LINE__,
                getDeactivationSuppressionReasonString(suppressionReason).c_str(), suppressionReason,
                (isKeepScreen ? "true" : "false"), (isEnable ? "true" : "false"));
    const std::unique_lock<std::mutex> lock(mMtx); // Lock for access mIsSleepPreparing

    SysCmmResult ret = SysCmmResult::SUCCESS;
    if (!mIsSleepPreparing)
    {
        const SysCmmDeactivationSuppressionReason reason = static_cast<SysCmmDeactivationSuppressionReason>(suppressionReason);
        switch(reason)
        {
            case SysCmmDeactivationSuppressionReason::BACKUP_RESTORE:
            case SysCmmDeactivationSuppressionReason::SETTINGS:
            case SysCmmDeactivationSuppressionReason::GCC:
            case SysCmmDeactivationSuppressionReason::OTA:
            case SysCmmDeactivationSuppressionReason::PERSONALIZATION:
                APLOGD("SysCmmAdapter::[%s](%d) suppressionReason=%d, isKeepScreen=%d, isEnable=%d", __func__, __LINE__, suppressionReason, isKeepScreen, isEnable);
                sendDeactivationSuppressionToHal(suppressionReason,  isKeepScreen, isEnable);
                break;
            default:
                APLOGW("SysCmmAdapter::[%s](%d) ENABLE INVALID PARAM", __func__, __LINE__);
                ret = SysCmmResult::FAILED;
                break;
        }
    } else {
        if (isEnable) {
            APLOGW("SysCmmAdapter::[%s](%d) Now system is going to sleep, Skip send deactivation suppression event", __func__, __LINE__);
            ret = SysCmmResult::FAILED;
        } else {
            APLOGW("SysCmmAdapter::[%s](%d) Now system is going to sleep, and all deactivation suppression event is already disabled", __func__, __LINE__);
        }
    }
    APLOGD("SysCmmAdapter::[%s](%d) EXIT", __func__, __LINE__);

    *_aidl_return = static_cast<int32_t>(ret);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn ::ndk::ScopedAStatus SysCmmAdapter::sendDeactivationSuppressionKeepAliveResponse( const int32_t suppressionReason)
 * @brief Sends a keep-alive signal to the system for the specified application.
 * @param suppressionReason [in] The type of the suppression reason for which the keep-alive signal is being sent.
 * @return Returns void.
 */
 ::ndk::ScopedAStatus SysCmmAdapter::sendDeactivationSuppressionKeepAliveResponse(const int32_t suppressionReason)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("SysCmm -> VHAL: Deactivation Suppression KeepAlive Response(reason: %s(%d))", __func__, __LINE__,
                getDeactivationSuppressionReasonString(suppressionReason).c_str(), suppressionReason);
    sendDeactivationSuppressionKeepAliveResponseToHal(suppressionReason);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * RESET_IF(PSDCD)
 * @fn ::ndk::ScopedAStatus SysCmmAdapter::requestReboot(int32_t reason, int32_t type, int32_t startType, int32_t* _aidl_return)
 * @brief Send Reset command from service.
 * @param reason[in]: reason string.
 * @param type[in]: type string.
 */
 ::ndk::ScopedAStatus SysCmmAdapter::requestReboot(const int32_t reason, const int32_t type, const int32_t startType, int32_t* const _aidl_return)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SysCmmResultCode result = SysCmmResultCode::SUCCESS;
    ExtendedMessage msg = ExtendedMessage();
    msg.setArg1(0);
    msg.setArg2(0);

    switch (static_cast<SysCmmRebootReason>(reason))
    {
        case SysCmmRebootReason::DIAG:
        case SysCmmRebootReason::GCC:
        case SysCmmRebootReason::CAMERA_DIAG:
        case SysCmmRebootReason::FAILURE_RECOVERY:
        case SysCmmRebootReason::FACTORY_RESET:
        case SysCmmRebootReason::RECOVERY_MODE:
            msg.setArg1(reason);
            break;
        default:
            msg.setArg1(static_cast<int32_t>(SysCmmRebootReason::INVALID));
            result = SysCmmResultCode::FAILED;
            break;
    }

    switch (static_cast<SysCmmRebootTargetType>(type))
    {
        case SysCmmRebootTargetType::GVM:
        case SysCmmRebootTargetType::SYSTEM:
            msg.setArg2(type);
            break;
        default:
            msg.setArg2(static_cast<int32_t>(SysCmmRebootTargetType::INVALID));
            result = SysCmmResultCode::FAILED;
            break;
    }

    if (SysCmmResultCode::SUCCESS == result)
    {
        APLOGD("[%s](%d) [reason = (%d)][type = (%d)][startType = (%d)].", __func__, __LINE__, reason, type, startType);
        msg.setWhat(MSG_SYSCMM_RESET_REQ);
        sendMessageToHal(msg);
    } else {
        APLOGE("[%s](%d) [reason = (%d)][type = (%d)][startType = (%d)].", __func__, __LINE__, reason, type, startType);
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    *_aidl_return = static_cast<int32_t>(result);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn void SysCmmAdapter::requestActivationToService()
 * @brief Request Activation to service.
 */
void SysCmmAdapter::requestActivationToService()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if ( hasCallback() ) {
        const int32_t code = static_cast<int32_t>(SysCmmEventCode::ACTIVATION);
        const string  cmd  = createActivationCommand();
        SEQ_APLOGI("SysCmm <- VHAL: Activation Request", __func__, __LINE__);
        sendCommandToService(code, cmd);

        // for measure response time
        mLastCommonSynchronizedReqTime = android::uptimeMillis();
    } else {
        APLOGI("[%s](%d) Callback is NOT registered. Treating as received response of 'Success'.", __func__, __LINE__);
        sendMessageToHal(MSG_SYSCMM_COMPLETE_RESPONSE);
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::requestDeactivationToService()
 * @brief Request Deactivation to service.
 */
void SysCmmAdapter::requestDeactivationToService()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if ( hasCallback() ) {
        const int32_t code = static_cast<int32_t>(SysCmmEventCode::DEACTIVATION);
        const string  cmd  = createDeactivationCommand();
        SEQ_APLOGI("SysCmm <- VHAL: Deactivation Request", __func__, __LINE__);
        sendCommandToService(code, cmd);

        // set response timeout event
        mMessageHandler->sendMessageDelayed(
            mMessageHandler->obtainMessage(MSG_INTERNAL_DEACTIVATION_RES_TIMEOUT),
            DEACTIVATION_RES_TIMEOUT_NSEC);

        // for measure response time
        mLastCommonSynchronizedReqTime = android::uptimeMillis();
    } else {
        APLOGI("[%s](%d) Callback is NOT registered. Treating as received response of 'Success'.", __func__, __LINE__);
        sendMessageToHal(MSG_SYSCMM_COMPLETE_RESPONSE);
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::requestRefreshToService()
 * @brief Request Refresh to service.
 */
void SysCmmAdapter::requestRefreshToService()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if ( hasCallback() ) {
        const int32_t code = static_cast<int32_t>(SysCmmEventCode::REFRESH);
        const string  cmd  = createRefreshCommand();
        SEQ_APLOGI("SysCmm <- VHAL: Refresh Confirm Request", __func__, __LINE__);
        sendCommandToService(code, cmd);
    } else {
        APLOGI("[%s](%d) Callback is NOT registered. Treating as received response of 'Refresh is NOT Required'.", __func__, __LINE__);
        ExtendedMessage msg;
        msg.setWhat(MSG_SYSCMM_REFRESH_RESPONSE);
        msg.setArg1(static_cast<int32_t>(RefreshResponseType::NO_REQUIRED));
        sendMessageToHal(msg);
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * Ending Animation Start Request(PSDCD)
 * @fn void SysCmmAdapter::requestEndingAnimationStart()
 * @brief Request EndingAnimationStart.
 */
void SysCmmAdapter::requestEndingAnimationStart()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("SysCmm <- VHAL: Ending Start Request", __func__, __LINE__);

    if (true == mMessageHandler->hasMessages(MSG_SYSCMM_ENDING_START_RES)){
        mMessageHandler->removeMessages(MSG_SYSCMM_ENDING_START_RES);
    }

    if ( hasCallback() ) {
        sendAnimationRequestToService(static_cast<int32_t>(AnimationRequest::ENDING_START_REQ));

        mMessageHandler->sendMessageDelayed(
        mMessageHandler->obtainMessage(MSG_SYSCMM_ENDING_START_RES, static_cast<int32_t>(SysCmmCommand::RESPONSE_NG), 0),
        seconds_to_nanoseconds(ANIMATION_RESPONSE_INTERVAL));
    } else {
        APLOGI("[%s](%d) Callback is NOT registered. Treating as received response of 'Success' and 'Ending is Finished'.", __func__, __LINE__);
        int32_t result = static_cast<int32_t>(SysCmmResultCode::FAILED);
        (void)sendAnimationResponse(
            static_cast<int32_t>(AnimationResponse::ENDING_START_RES),
            static_cast<int32_t>(SysCmmResult::SUCCESS),
            &result
        );
        (void)sendAnimationResponse(
            static_cast<int32_t>(AnimationResponse::ENDING_FINISH_RES),
            static_cast<int32_t>(SysCmmResult::SUCCESS),
            &result
        );
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * Ending Animation Cancel Request(PSDCD)
 * @fn void SysCmmAdapter::requestEndingAnimationCancel()
 * @brief Request EndingAnimationCancel.
 */
void SysCmmAdapter::requestEndingAnimationCancel()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("SysCmm <- VHAL: Ending Cancel Request", __func__, __LINE__);

    if ( hasCallback() ) {
        sendAnimationRequestToService(static_cast<int32_t>(AnimationRequest::ENDING_CANCEL_REQ));
    } else {
        APLOGI("[%s](%d) Callback is NOT registered. Treating as received response of 'Success'.", __func__, __LINE__);
        int32_t result = static_cast<int32_t>(SysCmmResultCode::FAILED);
        (void)sendAnimationResponse(
            static_cast<int32_t>(AnimationResponse::ENDING_CANCEL_RES),
            static_cast<int32_t>(SysCmmResult::SUCCESS),
            &result
        );
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::notifyAccStatusToService(const bool on)
 * @brief Notify ACC status to service.
 * @param on[in]: ACC status.
 */
void SysCmmAdapter::notifyAccStatusToService(const bool on)
{
    APLOGD("[%s](%d) ENTER on = %d", __func__, __LINE__, on);
    SEQ_APLOGI("SysCmm <- VHAL: ACC Status Notify(%s)", __func__, __LINE__, (on ? "ON" : "OFF"));

    int32_t code;
    if (on) {
        code = static_cast<int32_t>(SysCmmEventCode::ACC_ON);
    } else {
        code = static_cast<int32_t>(SysCmmEventCode::ACC_OFF);
    }
    sendCommandToService(code);

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return;
}

/**
 * @fn void SysCmmAdapter::sendDataResetPrepareResponseToService(const int32_t result, const int32_t type)
 * @brief Sends a response to the system for the specified data reset request.
 * @param result [in] The result of the data reset request processing as an integer.
 * @param type [in] The type of the data reset request processing as an integer.
 */
void SysCmmAdapter::sendDataResetPrepareResponseToService(const int32_t result, const int32_t type)
{
    APLOGD("[%s](%d) result=%d, type=%d", __func__, __LINE__, result, type);
    if (mSysCmmInterfaceCallback != nullptr) {
        const ::ndk::ScopedAStatus status = mSysCmmInterfaceCallback->onReceiveDataResetPrepareResponse(result, type);
        if (!status.isOk()) {
            SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: onReceiveDataResetPrepareResponse(result: %d, type: %d), err: %s", __func__, __LINE__,
                                result, type, status.getDescription().c_str());
        }
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::sendDataResetPrepareCompleteToService(const int32_t result, const int32_t type)
 * @brief Sends a notification to the system for the specified data reset request.
 * @param result [in] The result of the data reset request processing as an integer.
 * @param type [in] The type of the data reset request processing as an integer.
 */
void SysCmmAdapter::sendDataResetPrepareCompleteToService(const int32_t result, const int32_t type)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (mSysCmmInterfaceCallback != nullptr) {
        const ::ndk::ScopedAStatus status = mSysCmmInterfaceCallback->onReceiveDataResetPrepareComplete(result, type);
        if (!status.isOk()) {
            SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: onReceiveDataResetPrepareComplete(result: %d, type: %d), err: %s", __func__, __LINE__,
                                result, type, status.getDescription().c_str());
        }
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::sendFactoryResetRequestToService()
 * @brief Sends a notification to the system for the factory reset ready.
 * Factory Reset Peapare Notify
 */
void SysCmmAdapter::sendFactoryResetRequestToService()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (mSysCmmInterfaceCallback != nullptr) {
        const ::ndk::ScopedAStatus status = mSysCmmInterfaceCallback->onReceiveFactoryResetRequest();
        if (!status.isOk()) {
            SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: onReceiveFactoryResetRequest(), err: %s", __func__, __LINE__,
                                status.getDescription().c_str());
        }
    }
}

/**
 * @fn void SysCmmAdapter::onReceiveDeactivationSuppressionKeepAliveRequest(const int32_t suppressionReason)
 * @brief Handles the reception of a keep-alive signal for the specified application.
 * @param suppressionReason [in] The type of the suppression reason for which the keep-alive signal is received.
 */
void SysCmmAdapter::onReceiveDeactivationSuppressionKeepAliveRequest(const int32_t suppressionReason)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    sendDeactivationSuppressionKeepAliveRequestToService(suppressionReason);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::sendPowerStateChangeRequestToService(const VendorPowerState powerState)
 * @brief Send PowerState Change Request to Service.
 * @param powerState [in] Requested PowerState.
 */
void SysCmmAdapter::sendPowerStateChangeRequestToService(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    {
        const std::unique_lock<std::mutex> lock(mLastRequestedPowerStateMtx); // Lock for access mLastRequestedPowerState

        (void)sendPowerStateChangeRequestToServiceInternal(powerState);
        mLastRequestedPowerState = powerState;
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn bool SysCmmAdapter::sendPowerStateChangeRequestToServiceInternal(const VendorPowerState powerState)
 * @brief Send PowerState Change Request to Service.
 * @param powerState [in] Requested PowerState.
 * @return Whether callback is success or not.
 */
bool SysCmmAdapter::sendPowerStateChangeRequestToServiceInternal(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool success = false;

    APLOGD("[%s](%d) Power state change is requested: %d", __func__, __LINE__, static_cast<int>(powerState));
    if (mSysCmmInterfaceCallback != nullptr) {
        SEQ_APLOGI("SysCmm <- VHAL: PowerState Change Request (powerState: %s(%d))", __func__, __LINE__,
                            getVendorPowerStateString(powerState).c_str(), powerState);
        const ::ndk::ScopedAStatus status = mSysCmmInterfaceCallback->onPowerStateChangeRequest(powerState);
        if (!status.isOk()) {
            SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback of PowerState Change Request (powerState: %s(%d)), err: %s", __func__, __LINE__,
                                getVendorPowerStateString(powerState).c_str(), powerState, status.getDescription().c_str());
        }
        success = status.isOk();
    } else {
        APLOGW("[%s](%d) Callback is NOT registered.", __func__, __LINE__);
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return success;
}

/**
 * @fn int32_t SysCmmAdapter::handleCommandFromService(const string cmd)
 * @brief Verifies the response code from a command and sends corresponding messages or status.
 * @param cmd[in]: The command whose response code is to be verified.
 * @return Returns EVENT_RESPONSE_SUCCESS if the response is OK, or EVENT_RESPONSE_FAILED for any other status.
 */
int32_t SysCmmAdapter::handleCommandFromService(const string cmd) {
    APLOGD("[%s](%d) ENTER cmd = %s", __func__, __LINE__, cmd.c_str());

    SysCmmResultCode result = SysCmmResultCode::SUCCESS;
    const SysCmmCommand parseCommand = parseCommandFromService(cmd.c_str());
    ExtendedMessage msg = ExtendedMessage();
    msg.setArg1(0);
    msg.setArg2(0);

    switch(parseCommand)
    {
        case SysCmmCommand::RESPONSE_OK:
            APLOGD("[%s](%d) OK Response", __func__, __LINE__);
            // clear response timeout event
            mMessageHandler->removeMessages(MSG_INTERNAL_DEACTIVATION_RES_TIMEOUT);

            SEQ_APLOGI("SysCmm -> VHAL: Response(OK), took %d ms.", __func__, __LINE__, (android::uptimeMillis() - mLastCommonSynchronizedReqTime));
            sendMessageToHal(MSG_SYSCMM_COMPLETE_RESPONSE);
            break;
        case SysCmmCommand::RESPONSE_NG:
            APLOGD("[%s](%d) NG Response", __func__, __LINE__);
            // clear response timeout event
            mMessageHandler->removeMessages(MSG_INTERNAL_DEACTIVATION_RES_TIMEOUT);

            SEQ_APLOGI("SysCmm -> VHAL: Response(NG), took %d ms.", __func__, __LINE__, (android::uptimeMillis() - mLastCommonSynchronizedReqTime));
            break;
        case SysCmmCommand::REFRESH_REBOOT_REQUIRED:
            APLOGD("[%s](%d) refresh reboot required", __func__, __LINE__);
            SEQ_APLOGI("SysCmm -> VHAL: Refresh Confirm Response(REQUIRED)", __func__, __LINE__);
            msg.setWhat(MSG_SYSCMM_REFRESH_RESPONSE);
            msg.setArg1(static_cast<int32_t>(RefreshResponseType::REQUIRED));
            sendMessageToHal(msg);
            break;
        case SysCmmCommand::REFRESH_REBOOT_NO_REQUIRED:
            APLOGD("[%s](%d) refresh reboot not required", __func__, __LINE__);
            SEQ_APLOGI("SysCmm -> VHAL: Refresh Confirm Response(NOT REQUIRED)", __func__, __LINE__);
            msg.setWhat(MSG_SYSCMM_REFRESH_RESPONSE);
            msg.setArg1(static_cast<int32_t>(RefreshResponseType::NO_REQUIRED));
            sendMessageToHal(msg);
            break;
        case SysCmmCommand::RESPONSE_NOT_PARAM:
            APLOGD("[%s](%d) NOT Parameter Response", __func__, __LINE__);
            SEQ_APLOGI("SysCmm -> VHAL: No parameter Response", __func__, __LINE__);
            break;
        default:
            APLOGE("[%s](%d) Failed parse cmd: %s", __func__, __LINE__, cmd.c_str());
            result = SysCmmResultCode::FAILED;
            break;
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return static_cast<int32_t>(result);
}

/**
 * @fn void SysCmmAdapter::sendMessageToHal(const int what)
 * @brief Send message to message handler of HAL.
 * @param what[in]: Message id.
 */
void SysCmmAdapter::sendMessageToHal(const int what)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mMessageHandler->sendEmptyMessage(what);

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn Return<int32_t> SysCmmAdapter::requestDataResetPrepare(const int32_t type)
 * @brief Requests data reset prepare.
 * @param type[in]: The type of the data reset prapare.
 */
 ::ndk::ScopedAStatus SysCmmAdapter::requestDataResetPrepare(int32_t type, int32_t* _aidl_return)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    APLOGD("[%s](%d) [type = (%d)]", __func__, __LINE__, type);
    SysCmmResultCode result = SysCmmResultCode::FAILED;

    switch(static_cast<SysCmmSystemClearType>(type)) {
        case SysCmmSystemClearType::FACTORY:
        case SysCmmSystemClearType::DIAG:
        case SysCmmSystemClearType::USER_DATA:
            mMessageHandler->sendMessage(mMessageHandler->obtainMessage(MSG_SYSCMM_DATA_RESET_PREPARE_REQ, type, 0));
            result = SysCmmResultCode::SUCCESS;
            break;
        default:
            result = SysCmmResultCode::FAILED;
            break;
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    *_aidl_return = static_cast<int32_t>(result);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn ::ndk::ScopedAStatus SysCmmAdapter::requestDataReset(int32_t type, int32_t* _aidl_return)
 * @brief Requests data reset.
 * @param type[in]: The type of the data reset.
 */
::ndk::ScopedAStatus SysCmmAdapter::requestDataReset(int32_t type, int32_t* _aidl_return)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    APLOGD("[%s](%d) [type = (%d)]", __func__, __LINE__, type);
    SysCmmResultCode result = SysCmmResultCode::FAILED;

    switch(static_cast<SysCmmSystemClearType>(type)) {
        case SysCmmSystemClearType::USER_DATA:
            mMessageHandler->sendEmptyMessage(MSG_SYSCMM_DATA_RESET_REQ);
            result = SysCmmResultCode::SUCCESS;
            break;
        default:
            result = SysCmmResultCode::FAILED;
            break;
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    *_aidl_return = static_cast<int32_t>(result);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn void SysCmmAdapter::sendDeactivationSuppressionToHal(const int32_t suppressionReason, const bool isKeepScreen, const bool isEnable)
 * @brief Sends a deactivation suppression event.
 * @param suppressionReason [in] The type of the Reason for which deactivation suppression is being sent.
 * @param isKeepScreen [in] Indicates whether to keep the screen on during deactivation suppression.
 * @param isEnable [in] Indicates whether the deactivation suppression is being enabled or disabled.
 */
void SysCmmAdapter::sendDeactivationSuppressionToHal(const int32_t suppressionReason, const bool isKeepScreen, const bool isEnable)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (isEnable)
    {
        const int32_t what = MSG_SYSCMM_DEACTIVATION_SUPPRESSION_ENABLE;
        const int32_t keepScreenInt = static_cast<int32_t>(isKeepScreen);
        mMessageHandler->sendMessage(mMessageHandler->obtainMessage(what, suppressionReason, keepScreenInt));
    }
    else
    {
        const int32_t what = MSG_SYSCMM_DEACTIVATION_SUPPRESSION_DISABLE;
        mMessageHandler->sendMessage(mMessageHandler->obtainMessage(what, suppressionReason, 0));
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::sendDeactivationSuppressionKeepAliveResponseToHal(const int32_t suppressionReason)
 * @brief Sends a keep-alive message to the HAL message handler.
 * @param suppressionReason [in] The type of the suppression reason for which the keep-alive signal is being sent.
 */
void SysCmmAdapter::sendDeactivationSuppressionKeepAliveResponseToHal(const int32_t suppressionReason)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const int32_t what = MSG_SYSCMM_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_RES;
    mMessageHandler->sendMessage(mMessageHandler->obtainMessage(what, suppressionReason, 0));

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * RESET_IF(PSDCD)
 * @fn void SysCmmAdapter::sendMessageToHal(const ExtendedMessage message)
 * @brief Send message to message handler of HAL.
 * @param message[in]: Message.
 */
void SysCmmAdapter::sendMessageToHal(const ExtendedMessage message)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mMessageHandler->sendMessage(message);

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::sendCommandToService(const int32_t code)
 * @brief Send Command to service.
 * @param code[in]: The integer code associated with the command.
 */
void SysCmmAdapter::sendCommandToService(const int32_t code)
{
    APLOGD("[%s](%d) ENTER code = %d", __func__, __LINE__, code);

    sendCommandToService(code, "");

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * Send Ending Animation Request(PSDCD)
 * @fn void SysCmmAdapter::sendAnimationRequestToService(const int32_t req)
 * @brief Send Animation Request to service.
 * @param req[in]: The animation request.
 */
void SysCmmAdapter::sendAnimationRequestToService(const int32_t req)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mSysCmmInterfaceCallback != nullptr) {
        const ::ndk::ScopedAStatus status = mSysCmmInterfaceCallback->onReceiveAnimationRequest(req);
        if (!status.isOk()) {
            SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: onReceiveAnimationRequest(req: %d), err: %s", __func__, __LINE__,
                                req, status.getDescription().c_str());
        }
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::sendCommandToService(const unsigned int code, const string cmd)
 * @brief Send command and associated code to service.
 * @param code[in]: The integer code associated with the command.
 * @param cmd[in]: The command to be notified.
 */
void SysCmmAdapter::sendCommandToService(const int32_t code, const string cmd)
{
    APLOGD("[%s](%d) ENTER code = %d, cmd = %s", __func__, __LINE__, code, cmd.c_str());

    if (mSysCmmInterfaceCallback != nullptr) {
        const ::ndk::ScopedAStatus status = mSysCmmInterfaceCallback->onReceiveCommand(code, cmd);
        if (!status.isOk()) {
            SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: onReceiveCommand(code: %d, cmd: %s), err: %s", __func__, __LINE__,
                            code, cmd.c_str(), status.getDescription().c_str());
        }
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void SysCmmAdapter::sendDeactivationSuppressionKeepAliveRequestToService(const int32_t suppressionReason)
 * @brief Notifies the service of a keep-alive signal for the specified suppression reason.
 * @param suppressionReason [in] The type of the suppression reason for which the keep-alive signal is being sent.
 */
void SysCmmAdapter::sendDeactivationSuppressionKeepAliveRequestToService(const int32_t suppressionReason)
{
    APLOGD("[%s](%d) ENTER suppressionReason = %d", __func__, __LINE__, suppressionReason);

    if (mSysCmmInterfaceCallback != nullptr) {
        SEQ_APLOGI("SysCmm <- VHAL: Deactivation Suppression KeepAlive Request(reason: %s(%d))", __func__, __LINE__,
                    getDeactivationSuppressionReasonString(suppressionReason).c_str(), suppressionReason);
        const ::ndk::ScopedAStatus status = mSysCmmInterfaceCallback->onReceiveDeactivationSuppressionKeepAliveRequest(suppressionReason);
        if (!status.isOk()) {
            SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: onReceiveDeactivationSuppressionKeepAliveRequest(suppressionReason: %d), err: %s", __func__, __LINE__,
                                suppressionReason, status.getDescription().c_str());
        }
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn int32_t SysCmmAdapter::parseCommandFromService(const char* const text)
 * @brief  Parse response the command from service.
 * @param  text[in] : The command text.
 * @return The value of parse result.
 */
SysCmmCommand SysCmmAdapter::parseCommandFromService(const std::string& text) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    SysCmmCommand ret = SysCmmCommand::INVALID;
    if (text.empty()) {
        APLOGE("[%s](%d) text is NULL.", __func__, __LINE__);
    } else if (text.length() > MAX_TEXT_LENGTH) {
        APLOGE("[%s](%d) text length is too long: %zu", __func__, __LINE__, text.length());
    } else {
        APLOGD("[%s](%d) (text:%s, length:%zu)", __func__, __LINE__, text.c_str(), text.length());

        ret = SysCmmCommand::RESPONSE_NOT_PARAM;
        std::vector<std::string> cmds = StringUtils::splitString(text, SysCmmCommandString::SEPARATER);
        const size_t i = cmds.size();
        APLOGD("[%s](%d) (i:%zu)", __func__, __LINE__, i);
        if (i < 3U) {
            APLOGE("[%s](%d) This command is not in the expected format.", __func__, __LINE__);
            ret = SysCmmCommand::RESPONSE_INVALID_PARAMS;
        } else if (string(cmds[2]) == SysCmmCommandString::CMD_RESPONSE) {
            if (i > 3U) {
                if (string(cmds[3]) == SysCmmCommandString::RESPONSE_OK.c_str()) {
                    APLOGD("[%s](%d) SysCmmService response have 'OK' params.", __func__, __LINE__);
                    ret = SysCmmCommand::RESPONSE_OK;
                } else if (string(cmds[3]) == SysCmmCommandString::RESPONSE_NG.c_str()) {
                    APLOGD("[%s](%d) SysCmmService response have 'NG' params.", __func__, __LINE__);
                    ret = SysCmmCommand::RESPONSE_NG;
                } else {
                    APLOGE("[%s](%d) SysCmmService response have not 'OK' and 'NG' params.", __func__, __LINE__);
                    ret = SysCmmCommand::RESPONSE_INVALID_PARAMS;
                }
            } else {
                APLOGE("[%s](%d) SysCmmService response has less data.", __func__, __LINE__);
                ret = SysCmmCommand::RESPONSE_INVALID_PARAMS;
            }
        } else if (string(cmds[2]) == SysCmmCommandString::CMD_REFRESH_RESPONSE) {
            if (i > 3U) {
                if (string(cmds[3]) == SysCmmCommandString::REFRESH_REBOOT_REQUIRED.c_str()) {
                    APLOGD("[%s](%d) refresh reboot required.", __func__, __LINE__);
                    ret = SysCmmCommand::REFRESH_REBOOT_REQUIRED;
                } else if (string(cmds[3]) == SysCmmCommandString::REFRESH_REBOOT_NO_REQUIRED.c_str()) {
                    APLOGD("[%s](%d) refresh reboot not required.", __func__, __LINE__);
                    ret = SysCmmCommand::REFRESH_REBOOT_NO_REQUIRED;
                } else {
                    APLOGE("[%s](%d) refresh reboot response have no params.", __func__, __LINE__);
                    ret = SysCmmCommand::RESPONSE_INVALID_PARAMS;
                }
            }
        } else if (string(cmds[2]) == SysCmmCommandString::CMD_DEACTIVATION_NOT_E911) {
            APLOGD("[%s](%d) SysCmmService response 'not_e911' params.", __func__, __LINE__);
            ret = SysCmmCommand::RESPONSE_NOT_PARAM;
        } else if (string(cmds[2]) == SysCmmCommandString::CMD_DEACTIVATION_E911_CANCEL) {
            APLOGD("[%s](%d) SysCmmService response 'e911_cancel' params.", __func__, __LINE__);
            ret = SysCmmCommand::RESPONSE_NOT_PARAM;
        } else {
            APLOGE("[%s](%d) The cmds does not have valid Params.", __func__, __LINE__);
            ret = SysCmmCommand::RESPONSE_INVALID_PARAMS;
        }
    }
    APLOGD("[%s](%d) (ret:%d)", __func__, __LINE__, ret);
    return ret;
}

/**
 * @fn string SysCmmAdapter::createActivationCommand()
 * @brief Creates an activation command to send to service.
 * @return The created activation command.
 */
string SysCmmAdapter::createActivationCommand()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const string startupParam = android::base::GetProperty(SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS, SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_UNKNOWN);
    const string startupCommand = getStartupCommand(startupParam);

    const string command = createCommand(std::to_string(static_cast<int32_t>(SysCmmEventCode::ACTIVATION)), startupCommand);

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return command;
}

/**
 * @fn string SysCmmAdapter::createDeactivationCommand()
 * @brief Creates a deactivation command to send to service.
 * @return The created deactivation command.
 */
string SysCmmAdapter::createDeactivationCommand()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const string command = createCommand(std::to_string(static_cast<int32_t>(SysCmmEventCode::DEACTIVATION)), "");

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return command;
}

/**
 * @fn string SysCmmAdapter::createRefreshCommand()
 * @brief Creates an refresh command to send to service.
 * @return The created refresh command.
 */
string SysCmmAdapter::createRefreshCommand()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const string command = createCommand(std::to_string((int32_t)SysCmmEventCode::REFRESH), "");

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return command;
}

/**
 * @fn string SysCmmAdapter::createCommand(const string eventCode, const string optionParam)
 * @brief Creates command to send to service.
 * @param eventCode[in] : The response code of the command.
 * @param optionParam[in] : The optional parameter for the command.
 * @return The created framework command.
 */
string SysCmmAdapter::createCommand(const string& eventCode, const string& optionParam) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    string command = eventCode;

    if (!optionParam.empty())
    {
        command += SysCmmCommandString::SEPARATER + optionParam;
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return command;
}

/**
 * @fn string SysCmmAdapter::getStartupCommand(const string& startupParam)
 * @brief Gets the startup command based on the startup parameter.
 * @param startupParam[in] : The startup parameter.
 * @return The startup command.
 */
string SysCmmAdapter::getStartupCommand(const string& startupParam) const
{
    APLOGD("[%s](%d) ENTER startupParam = %s", __func__, __LINE__, startupParam.c_str());

    string command;
    if (startupParam == SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_COLD) {
        command = SysCmmCommandString::BOOT_TYPE_COLD;
    } else {
        command = SysCmmCommandString::BOOT_TYPE_WARM;
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return command;
}

/**
 * @fn void SysCmmAdapter::setSleepPrepareState(const bool isSleepPreparing)
 * @brief Set the sleep preparing state on vhal state.
 * @param isSleepPreapring[in] : Sleep preparing state on vhal state.
 */
void SysCmmAdapter::setSleepPrepareState(const bool isSleepPreparing)
{
    const std::unique_lock<std::mutex> lock(mMtx); // Lock for access mIsSleepPreparing
    mIsSleepPreparing = isSleepPreparing;
}

/**
 * @fn bool SysCmmAdapter::hasCallback()
 * @brief Return whether callback is registered or not.
 * @return true: registered/ false: NOT registered.
 */
bool SysCmmAdapter::hasCallback() const {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const bool ret = (mSysCmmInterfaceCallback != nullptr);

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return ret;
}

/**
 * @fn string SysCmmAdapter::getDeactivationSuppressionReasonString(const int32_t suppressionReason)
 * @brief  Converts Deactivation suppression reason value to a string.
 * @param  suppressionReason[in] : Value of Deactivation suppression reason.
 * @return String representation of Deactivation suppression reason.
 */
string SysCmmAdapter::getDeactivationSuppressionReasonString(const int32_t suppressionReason) {
    string ret = "";
    switch (suppressionReason) {
        case static_cast<int32_t>(SysCmmDeactivationSuppressionReason::INVALID)         : ret = "INVALID"; break;
        case static_cast<int32_t>(SysCmmDeactivationSuppressionReason::BACKUP_RESTORE)  : ret = "BACKUP_RESTORE"; break;
        case static_cast<int32_t>(SysCmmDeactivationSuppressionReason::SETTINGS)        : ret = "SETTINGS"; break;
        case static_cast<int32_t>(SysCmmDeactivationSuppressionReason::GCC)             : ret = "GCC"; break;
        case static_cast<int32_t>(SysCmmDeactivationSuppressionReason::OTA)             : ret = "OTA"; break;
        case static_cast<int32_t>(SysCmmDeactivationSuppressionReason::PERSONALIZATION) : ret = "PERSONALIZATION"; break;
        default                                                                         : ret = "Unknown"; break;
    }
    return ret;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
