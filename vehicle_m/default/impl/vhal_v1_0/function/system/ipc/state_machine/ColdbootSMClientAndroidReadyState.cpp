/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_ColdbootSMClientAndroidReadyState"
#include "Logger.h"
#include "ColdbootSMClientAndroidReadyState.h"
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
 * @fn ColdbootSMClientAndroidReadyState::ColdbootSMClientAndroidReadyState()
 * @brief  Constructs the ColdbootSMClientAndroidReadyState.
 */
ColdbootSMClientAndroidReadyState::ColdbootSMClientAndroidReadyState(){}

/**
 * @fn ColdbootSMClientAndroidReadyState::~ColdbootSMClientAndroidReadyState()
 * @brief  Destructs the ColdbootSMClientAndroidReadyState.
 */
ColdbootSMClientAndroidReadyState::~ColdbootSMClientAndroidReadyState(){}

/**
 * @fn StateId ColdbootSMClientAndroidReadyState::getStateId()
 * @brief  Retrieves the state ID of the ColdbootSMClientAndroidReadyState.
 * @return The state ID of the ColdbootSMClientAndroidReadyState.
 */
StateId ColdbootSMClientAndroidReadyState::getStateId() const
{
    return StateId::COLDBOOT_SMCLIENT_ANDROID_READY;
}

/**
 * @fn ExpectedPowerComponentState ColdbootSMClientAndroidReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState ColdbootSMClientAndroidReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState ColdbootSMClientAndroidReadyState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState ColdbootSMClientAndroidReadyState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* ColdbootSMClientAndroidReadyState::smStartupConfirmation()
 * @brief  Handles the confirmation of the SM startup.
 * @return The state after the SM startup is confirmed.
 */
BaseState* ColdbootSMClientAndroidReadyState::smStartupConfirmation()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::IDLE_DEACTIVATED);
}

/**
 * @fn BaseState* ColdbootSMClientAndroidReadyState::startupTypeNotification()
 * @brief  Handles to receive of the startupTypeNotification.
 * @return The current state.
 */
BaseState* ColdbootSMClientAndroidReadyState::startupTypeNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY);
    if (EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
        EventDispatcher::sendStartupNotification();
    }
    return this;
}

/**
 * @fn BaseState* ColdbootSMClientAndroidReadyState::dispOffReady()
 * @brief  Handles the event for readying the display off.
 * @return The current state.
 */
BaseState* ColdbootSMClientAndroidReadyState::dispOffReady()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_DISP_OFF_READY);
    if (EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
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