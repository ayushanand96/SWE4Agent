/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_ColdbootSMClientReadyState"
#include "Logger.h"
#include "ColdbootSMClientReadyState.h"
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
 * @fn ColdbootSMClientReadyState::ColdbootSMClientReadyState()
 * @brief  Constructs the ColdbootSMClientReadyState.
 */
ColdbootSMClientReadyState::ColdbootSMClientReadyState(){}

/**
 * @fn ColdbootSMClientReadyState::~ColdbootSMClientReadyState()
 * @brief  Destructs the ColdbootSMClientReadyState.
 */
ColdbootSMClientReadyState::~ColdbootSMClientReadyState(){}

/**
 * @fn StateId ColdbootSMClientReadyState::getStateId()
 * @brief  Retrieves the state ID of the ColdbootSMClientReadyState.
 * @return The state ID of the ColdbootSMClientReadyState.
 */
StateId ColdbootSMClientReadyState::getStateId() const
{
    return StateId::COLDBOOT_SMCLIENT_READY;
}

/**
 * @fn ExpectedPowerComponentState ColdbootSMClientReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState ColdbootSMClientReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState ColdbootSMClientReadyState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState ColdbootSMClientReadyState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* ColdbootSMClientReadyState::vhalCompanionBootCompleted()
 * @brief  Handles the completion of the VHAl companion boot.
 * @return BaseState* The current state after the user starting event and the VHAl companion boot is complete.
 *                    Returns the current state if the system is not ready.
 */
BaseState* ColdbootSMClientReadyState::vhalCompanionBootCompleted()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    BaseState* nextState = nullptr;
    EventDispatcher::updateStartupState(STARTUP_STATE_BOOT_COMP_READY);
    if(EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
        EventDispatcher::sendStartupNotification();
        nextState = getState(StateId::COLDBOOT_SMCLIENT_ANDROID_READY);
    } else if(EventDispatcher::checkStartupStateMatch(STARTUP_STATE_ANDROID_READY)) {
        nextState = getState(StateId::COLDBOOT_SMCLIENT_ANDROID_READY);
    } else {
        nextState = this;
    }
    return nextState;
}

/**
 * @fn BaseState* ColdbootSMClientReadyState::vhalCompanionUserStartingFromFirstForegroundUser()
 * @brief  Handles the User Starting Event.
 * @return BaseState* The current state after the user starting event and the VHAl companion boot is complete.
 *                    Returns the current state if the system is not ready.
 */
BaseState* ColdbootSMClientReadyState::vhalCompanionUserStartingFromFirstForegroundUser()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    BaseState* nextState = nullptr;
    EventDispatcher::updateStartupState(STARTUP_STATE_FOREGROUND_USER_STARTING_READY);
    if(EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
        EventDispatcher::sendStartupNotification();
        nextState = getState(StateId::COLDBOOT_SMCLIENT_ANDROID_READY);
    } else if(EventDispatcher::checkStartupStateMatch(STARTUP_STATE_ANDROID_READY)) {
        nextState = getState(StateId::COLDBOOT_SMCLIENT_ANDROID_READY);
    } else {
        nextState = this;
    }
    return nextState;
}

/**
 * @fn BaseState* ColdbootSMClientReadyState::startupTypeNotification()
 * @brief  Handles to receive of the startupTypeNotification.
 * @return The current state.
 */
BaseState* ColdbootSMClientReadyState::startupTypeNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY);
    return this;
}

/**
 * @fn BaseState* ColdbootSMClientReadyState::dispOffReady()
 * @brief  Handles the event for readying the display off.
 * @return The current state.
 */
BaseState* ColdbootSMClientReadyState::dispOffReady()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_DISP_OFF_READY);
    return this;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor