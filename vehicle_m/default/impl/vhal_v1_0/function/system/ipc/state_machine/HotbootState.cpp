/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_HotbootState"
#include "Logger.h"
#include "HotbootState.h"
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
 * @fn HotbootState::HotbootState()
 * @brief  Constructs the HotbootState.
 */
HotbootState::HotbootState(){}

/**
 * @fn HotbootState::~HotbootState()
 * @brief  Destructs the HotbootState.
 */
HotbootState::~HotbootState(){}

/**
 * @fn StateId HotbootState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId HotbootState::getStateId() const
{
    return StateId::HOTBOOT;
}

/**
 * @fn ExpectedPowerComponentState HotbootState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState HotbootState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState HotbootState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState HotbootState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}


/**
 * @fn BaseState* HotbootState::smStartupConfirmation()
 * @brief  Confirms the SM startup.
 * @return Pointer to the new state.
 */
BaseState* HotbootState::smStartupConfirmation()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::IDLE_DEACTIVATED);
}

/**
 * @fn BaseState* HotbootState::vehicleApPowerStateReportDeepSleepExit()
 * @brief  Reports the vehicle AP power state exit from deep sleep.
 * @return Pointer to the current state.
 */
BaseState* HotbootState::vehicleApPowerStateReportDeepSleepExit()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::startupTypeConfirmReq();
    return this;
}

/**
 * @fn BaseState* HotbootState::startupTypeNotification()
 * @brief Received a startup type notification.
 * @return Pointer to the current state.
 */
BaseState* HotbootState::startupTypeNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    EventDispatcher::updateStartupState(STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY);
    if (!(EventDispatcher::getStartupState() & STARTUP_STATE_STARTUP_NOTIFICATION_SENT) &&
        EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
        EventDispatcher::sendStartupNotification();
    }
    return this;
}

/**
 * @fn BaseState* HotbootState::vhalCompanionBootCompleted()
 * @brief  Handles the completion of the VHAl companion boot.
 * @return The state after the VHAl companion boot is complete.
 */
BaseState* HotbootState::vhalCompanionBootCompleted()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_BOOT_COMP_READY);
    if (!(EventDispatcher::getStartupState() & STARTUP_STATE_STARTUP_NOTIFICATION_SENT) &&
        EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
        EventDispatcher::sendStartupNotification();
    }
    return this;
}

/**
 * @fn BaseState* HotbootState::vhalCompanionUserStartingFromFirstForegroundUser()
 * @brief  Handles the User Starting Event.
 * @return BaseState* The current state after the user starting event and the VHAl companion boot is complete.
 *                    Returns the current state if the system is not ready.
 */
BaseState* HotbootState::vhalCompanionUserStartingFromFirstForegroundUser()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_FOREGROUND_USER_STARTING_READY);
    if (!(EventDispatcher::getStartupState() & STARTUP_STATE_STARTUP_NOTIFICATION_SENT) &&
        EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
        EventDispatcher::sendStartupNotification();
    }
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