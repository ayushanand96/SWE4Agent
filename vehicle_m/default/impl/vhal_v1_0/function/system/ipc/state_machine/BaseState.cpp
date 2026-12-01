/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_BaseState"
#include "Logger.h"
#include "BaseState.h"
#include "State.h"
#include "EventDispatcher.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn StateId BaseState::getStateId()
 * @brief  Retrieves the state ID of the BaseState.
 * @return The state ID of the BaseState.
 */
StateId BaseState::getStateId() const
{
    return StateId::BASE;
}

/**
 * @fn StateId BaseState::getStateName()
 * @brief  Retrieves the state name.
 * @return string value of the state name.
 */
string BaseState::getStateName() const
{
    return State::getStateName(this->getStateId());
}

/**
 * @fn bool BaseState::isSleepPreparing()
 * @brief  Check whether system is going to sleep.
 * @return True if system is going to sleep, otherwise false.
 */
bool BaseState::isSleepPreparing() const
{
    return false;
}

/**
 * @fn void BaseState::printState(const bool isDebug)
 * @brief  Prints the current state of the BaseState for purposes.
 * @param  isDebug[in] : Switch the log output destination to either Debug or Information.
 */
void BaseState::printState(const bool isDebug) const
{
    if (isDebug)
    {
    APLOGD("[%s](%d) %s state now", __func__, __LINE__,
            State::getStateName(this->getStateId()).c_str()); // debug
    }
    else {
    APLOGI("[%s](%d) %s state now", __func__, __LINE__,
            State::getStateName(this->getStateId()).c_str());
    }
}

/**
 * @fn BaseState* BaseState::getState(const StateId afterState)
 * @brief  Retrieves the state corresponding to the given state ID.
 * @param  afterState[in] : The ID of the state to retrieve.
 * @return The state corresponding to the given state ID.
 */
BaseState* BaseState::getState(const StateId afterState) const
{
    APLOGD("[%s](%d) switchState(%d)", __func__, __LINE__, afterState);
    const StateId beforeState = this->getStateId();
    if (beforeState != afterState)
    {
        APLOGI("*** VhalState : [%s] -> [%s]",
                State::getStateName(beforeState).c_str(), State::getStateName(afterState).c_str());
    }
    return State::getState(afterState);
}

/**
 * @fn ExpectedPowerComponentState BaseState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState BaseState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::NO_MATTER;
}

/**
 * @fn ExpectedPowerComponentState BaseState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState BaseState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::NO_MATTER;
}

/**
 * @fn BaseState* BaseState::smStatusChangeSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to sleep.
 * @return The current state.
 */
BaseState* BaseState::smStatusChangeSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::NOK);
    return this;
}

/**
 * @fn BaseState* BaseState::smStatusChangeFullOperation(const VendorPowerState powerState)
 * @brief  Changes the state machine to full operation.
 * @return The current state.
 */
BaseState* BaseState::smStatusChangeFullOperation(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::NOK);
    return this;
}

/**
 * @fn BaseState* BaseState::smStatusChangeIdle(const VendorPowerState powerState)
 * @brief  Changes the state machine to idle.
 * @return The current state.
 */
BaseState* BaseState::smStatusChangeIdle(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::NOK);
    return this;
}

/**
 * @fn BaseState* BaseState::smStatusChangeDeepSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to deep sleep.
 * @return The current state.
 */
BaseState* BaseState::smStatusChangeDeepSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::NOK);
    return this;
}

/**
 * @fn BaseState* BaseState::smStatusChangeForceSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to force sleep.
 * @return The current state.
 */
BaseState *BaseState::smStatusChangeForceSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::NOK);
    return this;
}

/**
 * @fn BaseState* BaseState::smStatusChangeUnknown(const VendorPowerState powerState)
 * @brief  Receive another power mode status and nothing to do.
 * @return The current state.
 */
BaseState *BaseState::smStatusChangeUnknown(const VendorPowerState powerState)
{
    APLOGE("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::NOK);
    return this;
}

/**
 * @fn BaseState* BaseState::smInitComplete()
 * @brief  Completes the state machine initialization.
 * @return The current state.
 */
BaseState* BaseState::smInitComplete()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::smStartupConfirmation()
 * @brief  Confirms the state machine startup.
 * @return The current state.
 */
BaseState* BaseState::smStartupConfirmation()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::smSuspendReq()
 * @brief  Handles a suspend request for the state machine.
 * @return The current state.
 */
BaseState* BaseState::smSuspendReq()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::smShutdownReq()
 * @brief  Handles a shutdown request for the state machine.
 * @return The current state.
 */
BaseState* BaseState::smShutdownReq()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::onResumeReservation()
 * @brief Received a resume notification while suspend process.
 * @return The current state.
 */
BaseState* BaseState::onResumeReservation()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vhalCompanionBootCompleted()
 * @brief  Handles the completion of the VHAL companion boot.
 * @return The current state.
 */
BaseState* BaseState::vhalCompanionBootCompleted()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vhalCompanionUserStartingFromFirstForegroundUser()
 * @brief  Handles the User Starting Event.
 * @return The current state.
 */
BaseState* BaseState::vhalCompanionUserStartingFromFirstForegroundUser()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportWaitForVhal()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportOn()
 * @brief  Reports the vehicle AP power state as on.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportOn()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportShutdownPrepare()
 * @brief  Prepares to report the vehicle AP power state for shutdown.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportShutdownPrepare()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportDeepSleepEntry()
 * @brief  Reports the entry of the vehicle AP power state into deep sleep.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportDeepSleepEntry()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportDeepSleepExit()
 * @brief  Reports the exit of the vehicle AP power state from deep sleep.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportDeepSleepExit()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportShutdownPostpone()
 * @brief  Postpones the report of the vehicle AP power state shutdown.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportShutdownPostpone()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportShutdownStart()
 * @brief  Starts the report of the vehicle AP power state shutdown.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportShutdownStart()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::vehicleApPowerStateReportShutdownCanceled()
 * @brief  Starts the report of the vehicle AP power state shutdown canceled.
 * @return The current state.
 */
BaseState* BaseState::vehicleApPowerStateReportShutdownCanceled()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::sysCmmCompleteResponse()
 * @brief  Completion notification from SysCmmService.
 * @return The current state.
 */
BaseState* BaseState::sysCmmCompleteResponse()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}


/**
 * @fn BaseState* BaseState::keepScreenDeactivationSuppressionEnable()
 * @brief Sends a notification to enable the keep screen timed mode for suppression deactivation.
 * @return The current state.
 */
BaseState* BaseState::keepScreenDeactivationSuppressionEnable()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::keepScreenDeactivationSuppressionsDisable()
 * @brief Sends a notification to disable all keep screen timed mode for suppression deactivation.
 * @return The current state.
 */
BaseState* BaseState::keepScreenDeactivationSuppressionsDisable()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::startupTypeNotification()
 * @brief Received a startup type notification.
 * @return The current state.
 */
BaseState* BaseState::startupTypeNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::dispOffReady()
 * @brief  Handles the event for readying the display off.
 * @return The current state.
 */
BaseState* BaseState::dispOffReady()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn BaseState* BaseState::onEndingAnimationStartRes()
 * @brief Received a ending animation Start response.
 * @return The current state.
 */
BaseState* BaseState::onEndingAnimationStartRes(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)result;
    return this;
}

/**
 * @fn BaseState* BaseState::onEndingAnimationFinishRes()
 * @brief Received a ending animation finish response.
 * @return The current state.
 */
BaseState* BaseState::onEndingAnimationFinishRes()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (sEndingAnimationUnderShutdown && isSleepPreparing()) {
        EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF_ENDING_END);
    }
    sEndingAnimationUnderShutdown = false;
    return this;
}

bool BaseState::sEndingAnimationUnderShutdown = false;

/**
 * @fn void BaseState::setEndingAnimationUnderShutdown(const bool running)
 * @brief  Records that an ending animation runs under PrepareShutdown.
 * @param  running[in] : true while it runs.
 */
void BaseState::setEndingAnimationUnderShutdown(const bool running)
{
    sEndingAnimationUnderShutdown = running;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
