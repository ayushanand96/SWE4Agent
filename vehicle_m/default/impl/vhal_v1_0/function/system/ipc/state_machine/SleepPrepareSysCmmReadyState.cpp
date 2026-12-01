/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_SleepPrepareSysCmmReadyState"
#include "Logger.h"
#include "SleepPrepareSysCmmReadyState.h"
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
 * @fn SleepPrepareSysCmmReadyState::SleepPrepareSysCmmReadyState()
 * @brief  Constructs the SleepPrepareSysCmmReadyState.
 */
SleepPrepareSysCmmReadyState::SleepPrepareSysCmmReadyState(){}

/**
 * @fn SleepPrepareSysCmmReadyState::~SleepPrepareSysCmmReadyState()
 * @brief  Destructs the SleepPrepareSysCmmReadyState.
 */
SleepPrepareSysCmmReadyState::~SleepPrepareSysCmmReadyState(){}

/**
 * @fn StateId SleepPrepareSysCmmReadyState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId SleepPrepareSysCmmReadyState::getStateId() const
{
    return StateId::SLEEP_PREPARE_SYSCMM_READY;
}

/**
 * @fn bool SleepPrepareSysCmmReadyState::isSleepPreparing()
 * @brief  Check whether system is going to sleep.
 * @return True if system is going to sleep, otherwise false.
 */
bool SleepPrepareSysCmmReadyState::isSleepPreparing() const
{
    return true;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareSysCmmReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState SleepPrepareSysCmmReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareSysCmmReadyState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState SleepPrepareSysCmmReadyState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportWaitForVhal()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createLastApPowerStateReq(false);
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }

    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportDeepSleepEntry()
 * @brief  Reports the vehicle AP power state deep sleep entry.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportDeepSleepEntry()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::SLEEP_PREPARE_SYSCMM_CARSERVICE_READY);
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportShutdownPostpone()
 * @brief  Postpones the vehicle AP power state shutdown.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportShutdownPostpone()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    //DO NOTHING
    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportShutdownStart()
 * @brief  Reports the vehicle AP power state shutdown start.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareSysCmmReadyState::vehicleApPowerStateReportShutdownStart()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::SLEEP_PREPARE_SYSCMM_CARSERVICE_READY);
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyState::onResumeReservation()
 * @brief Received a resume reservation while suspend process.
 * @return Pointer to the new state.
 */
 BaseState* SleepPrepareSysCmmReadyState::onResumeReservation()
 {
     ALOGD("[%s](%d) ENTER", __func__, __LINE__);
     BaseState* nextState = this;
     if (EventDispatcher::isLastGarageModeEnabled())
     {
        const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::CANCEL_SHUTDOWN);
        if (vehiclePropValuePtr != nullptr)
        {
            EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
            nextState = getState(StateId::SLEEP_PREPARE_SYSCMM_READY_CAR_SERVICE_CANCELLING);
        }
        else
        {
            APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
        }
     }
     return nextState;
 }

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor