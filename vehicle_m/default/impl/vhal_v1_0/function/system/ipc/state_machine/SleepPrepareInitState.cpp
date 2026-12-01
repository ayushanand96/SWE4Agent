/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_SleepPrepareInitState"
#include "Logger.h"
#include "SleepPrepareInitState.h"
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
 * @fn SleepPrepareInitState::SleepPrepareInitState()
 * @brief  Constructs the SleepPrepareInitState.
 */
SleepPrepareInitState::SleepPrepareInitState(){}

/**
 * @fn SleepPrepareInitState::~SleepPrepareInitState()
 * @brief  Destructs the SleepPrepareInitState.
 */
SleepPrepareInitState::~SleepPrepareInitState(){}

/**
 * @fn StateId SleepPrepareInitState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId SleepPrepareInitState::getStateId() const
{
    return StateId::SLEEP_PREPARE_INIT;
}

/**
 * @fn bool SleepPrepareInitState::isSleepPreparing()
 * @brief  Check whether system is going to sleep.
 * @return True if system is going to sleep, otherwise false.
 */
bool SleepPrepareInitState::isSleepPreparing() const
{
    return true;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareInitState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState SleepPrepareInitState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareInitState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState SleepPrepareInitState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* SleepPrepareInitState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* SleepPrepareInitState::vehicleApPowerStateReportWaitForVhal()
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
 * @fn BaseState* SleepPrepareInitState::vehicleApPowerStateReportDeepSleepEntry()
 * @brief  Reports the vehicle AP power state deep sleep entry.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareInitState::vehicleApPowerStateReportDeepSleepEntry()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::SLEEP_PREPARE_CARSERVICE_READY);
}

/**
 * @fn BaseState* SleepPrepareInitState::vehicleApPowerStateReportShutdownPostpone()
 * @brief  Postpones the vehicle AP power state shutdown.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareInitState::vehicleApPowerStateReportShutdownPostpone()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    //DO NOTHING
    return this;
}

/**
 * @fn BaseState* SleepPrepareInitState::vehicleApPowerStateReportShutdownStart()
 * @brief  Reports the vehicle AP power state shutdown start.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareInitState::vehicleApPowerStateReportShutdownStart()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::SLEEP_PREPARE_CARSERVICE_READY);
}

/**
 * @fn BaseState* SleepPrepareInitState::sysCmmCompleteResponse()
 * @brief  Completion notification from SysCmmService.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareInitState::sysCmmCompleteResponse()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::SLEEP_PREPARE_SYSCMM_READY);
}

/**
 * @fn BaseState* SleepPrepareInitState::onResumeReservation()
 * @brief Received a resume reservation while suspend process.
 * @return Pointer to the new state.
 */
 BaseState* SleepPrepareInitState::onResumeReservation()
 {
     ALOGD("[%s](%d) ENTER", __func__, __LINE__);
     BaseState* nextState = this;
     if (EventDispatcher::isLastGarageModeEnabled())
     {
        const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::CANCEL_SHUTDOWN);
        if (vehiclePropValuePtr != nullptr)
        {
            EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
            nextState = getState(StateId::SLEEP_PREPARE_INIT_CAR_SERVICE_CANCELLING);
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