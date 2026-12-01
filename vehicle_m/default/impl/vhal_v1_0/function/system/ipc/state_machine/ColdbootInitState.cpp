/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_ColdbootInitState"
#include "Logger.h"
#include "ColdbootInitState.h"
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
 * @fn ColdbootInitState::ColdbootInitState()
 * @brief  Constructs the ColdbootInitState.
 */
ColdbootInitState::ColdbootInitState(){}

/**
 * @fn ColdbootInitState::~ColdbootInitState()
 * @brief  Destructs the ColdbootInitState.
 */
ColdbootInitState::~ColdbootInitState(){}

/**
 * @fn StateId ColdbootInitState::getStateId()
 * @brief  Retrieves the state ID of the ColdbootInitState.
 * @return The state ID of the ColdbootInitState.
 */
StateId ColdbootInitState::getStateId() const
{
    return StateId::COLDBOOT_INIT;
}

/**
 * @fn ExpectedPowerComponentState ColdbootInitState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState ColdbootInitState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState ColdbootInitState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState ColdbootInitState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* ColdbootInitState::smInitComplete()
 * @brief  Handles the completion of the SM initialization.
 * @return The state after the SM initialization is complete.
 */
BaseState* ColdbootInitState::smInitComplete()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::COLDBOOT_SMCLIENT_READY);
}

/**
 * @fn BaseState* ColdbootInitState::vhalCompanionBootCompleted()
 * @brief  Handles the completion of the VHAl companion boot.
 * @return BaseState* The current state after the user starting event and the VHAl companion boot is complete.
 *                    Returns the current state if the system is not ready.
 */
BaseState* ColdbootInitState::vhalCompanionBootCompleted()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    BaseState* nextState = nullptr;
    EventDispatcher::updateStartupState(STARTUP_STATE_BOOT_COMP_READY);

    if ( EventDispatcher::checkStartupStateMatch(STARTUP_STATE_ANDROID_READY) ) {
        nextState = getState(StateId::COLDBOOT_ANDROID_READY);
    } else {
        nextState = this;
    }

    return nextState;
}

/**
 * @fn BaseState* ColdbootInitState::vhalCompanionUserStartingFromFirstForegroundUser()
 * @brief  Handles the User Starting Event.
 * @return BaseState* The current state after the user starting event and the VHAl companion boot is complete.
 *                    Returns the current state if the system is not ready.
 */
BaseState* ColdbootInitState::vhalCompanionUserStartingFromFirstForegroundUser()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    BaseState* nextState = nullptr;
    EventDispatcher::updateStartupState(STARTUP_STATE_FOREGROUND_USER_STARTING_READY);

    if ( EventDispatcher::checkStartupStateMatch(STARTUP_STATE_ANDROID_READY) ) {
        nextState = getState(StateId::COLDBOOT_ANDROID_READY);
    } else {
        nextState = this;
    }

    return nextState;
}

/**
 * @fn BaseState* ColdbootInitState::startupTypeNotification()
 * @brief  Handles to receive of the startupTypeNotification.
 * @return The current state.
 */
BaseState* ColdbootInitState::startupTypeNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY);
    return this;
}

/**
 * @fn BaseState* ColdbootInitState::dispOffReady()
 * @brief  Handles the event for readying the display off.
 * @return The current state.
 */
BaseState* ColdbootInitState::dispOffReady()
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