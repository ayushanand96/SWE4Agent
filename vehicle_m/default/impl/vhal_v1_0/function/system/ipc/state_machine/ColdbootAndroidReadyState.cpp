/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_ColdbootAndroidReadyState"
#include "Logger.h"
#include "ColdbootAndroidReadyState.h"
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
 * @fn ColdbootAndroidReadyState::ColdbootAndroidReadyState()
 * @brief  Constructs the ColdbootAndroidReadyState.
 */
ColdbootAndroidReadyState::ColdbootAndroidReadyState(){}

/**
 * @fn ColdbootAndroidReadyState::~ColdbootAndroidReadyState()
 * @brief  Destructs the ColdbootAndroidReadyState.
 */
ColdbootAndroidReadyState::~ColdbootAndroidReadyState(){}

/**
 * @fn StateId ColdbootAndroidReadyState::getStateId()
 * @brief  Retrieves the state ID of the ColdbootAndroidReadyState.
 * @return The state ID of the ColdbootAndroidReadyState.
 */
StateId ColdbootAndroidReadyState::getStateId() const
{
    return StateId::COLDBOOT_ANDROID_READY;
}

/**
 * @fn ExpectedPowerComponentState ColdbootAndroidReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState ColdbootAndroidReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState ColdbootAndroidReadyState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState ColdbootAndroidReadyState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* ColdbootAndroidReadyState::smInitComplete()
 * @brief  Handles the completion of the SM initialization.
 * @return The state after the SM initialization is complete.
 */
BaseState* ColdbootAndroidReadyState::smInitComplete()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if(EventDispatcher::checkStartupStateMatch(STARTUP_STATE_STARTUP_NOTIFICATION_READY)) {
        EventDispatcher::sendStartupNotification();
    }
    return getState(StateId::COLDBOOT_SMCLIENT_ANDROID_READY);
}

/**
 * @fn BaseState* ColdbootAndroidReadyState::startupTypeNotification()
 * @brief  Handles to receive of the startupTypeNotification.
 * @return The current state.
 */
BaseState* ColdbootAndroidReadyState::startupTypeNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::updateStartupState(STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY);
    return this;
}

/**
 * @fn BaseState* ColdbootAndroidReadyState::dispOffReady()
 * @brief  Handles the event for readying the display off.
 * @return The current state.
 */
BaseState* ColdbootAndroidReadyState::dispOffReady()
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