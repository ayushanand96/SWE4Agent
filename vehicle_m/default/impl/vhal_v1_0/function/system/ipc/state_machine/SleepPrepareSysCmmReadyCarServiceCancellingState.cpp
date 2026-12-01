/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */
#define LOG_TAG "VhalState_SleepPrepareSysCmmReadyCarServiceCancellingState"
#include <log/log.h>
#include "Logger.h"
#include "SleepPrepareSysCmmReadyCarServiceCancellingState.h"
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
 * @fn SleepPrepareSysCmmReadyCarServiceCancellingState::SleepPrepareSysCmmReadyCarServiceCancellingState()
 * @brief  Constructs the SleepPrepareSysCmmReadyCarServiceCancellingState.
 */
SleepPrepareSysCmmReadyCarServiceCancellingState::SleepPrepareSysCmmReadyCarServiceCancellingState(){}

/**
 * @fn SleepPrepareSysCmmReadyCarServiceCancellingState::~SleepPrepareSysCmmReadyCarServiceCancellingState()
 * @brief  Destructs the SleepPrepareSysCmmReadyCarServiceCancellingState.
 */
SleepPrepareSysCmmReadyCarServiceCancellingState::~SleepPrepareSysCmmReadyCarServiceCancellingState(){}

/**
 * @fn StateId SleepPrepareSysCmmReadyCarServiceCancellingState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId SleepPrepareSysCmmReadyCarServiceCancellingState::getStateId() const
{
    return StateId::SLEEP_PREPARE_SYSCMM_READY_CAR_SERVICE_CANCELLING;
}

/**
 * @fn bool SleepPrepareSysCmmReadyCarServiceCancellingState::isSleepPreparing()
 * @brief  Check whether system is going to sleep.
 * @return True if system is going to sleep, otherwise false.
 */
bool SleepPrepareSysCmmReadyCarServiceCancellingState::isSleepPreparing() const
{
    return true;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareSysCmmReadyCarServiceCancellingState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState SleepPrepareSysCmmReadyCarServiceCancellingState::getExpectedStateDisplay() const
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareSysCmmReadyCarServiceCancellingState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState SleepPrepareSysCmmReadyCarServiceCancellingState::getExpectedStateMedia() const
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportWaitForVhal()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createLastApPowerStateReq(true);
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }

    return getState(StateId::SLEEP_PREPARE_SYSCMM_READY);
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportDeepSleepEntry()
 * @brief  Reports the vehicle AP power state deep sleep entry.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportDeepSleepEntry()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    // Do not send car service ready notification while sleep cancelling.
    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportShutdownPostpone()
 * @brief  Postpones the vehicle AP power state shutdown.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportShutdownPostpone()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    //DO NOTHING
    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportShutdownStart()
 * @brief  Reports the vehicle AP power state shutdown start.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportShutdownStart()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    // Do not send car service ready notification while sleep cancelling.
    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportShutdownCanceled()
 * @brief  Starts the report of the vehicle AP power state shutdown canceled.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareSysCmmReadyCarServiceCancellingState::vehicleApPowerStateReportShutdownCanceled()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createLastApPowerStateReq(true);
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }

    return getState(StateId::SLEEP_PREPARE_SYSCMM_READY);
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor