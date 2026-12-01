/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */
#define LOG_TAG "VhalState_SleepPrepareInitCarServiceCancellingState"
#include <log/log.h>
#include "Logger.h"
#include "SleepPrepareInitCarServiceCancellingState.h"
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
 * @fn SleepPrepareInitCarServiceCancellingState::SleepPrepareInitCarServiceCancellingState()
 * @brief  Constructs the SleepPrepareInitCarServiceCancellingState.
 */
SleepPrepareInitCarServiceCancellingState::SleepPrepareInitCarServiceCancellingState(){}

/**
 * @fn SleepPrepareInitCarServiceCancellingState::~SleepPrepareInitCarServiceCancellingState()
 * @brief  Destructs the SleepPrepareInitCarServiceCancellingState.
 */
SleepPrepareInitCarServiceCancellingState::~SleepPrepareInitCarServiceCancellingState(){}

/**
 * @fn StateId SleepPrepareInitCarServiceCancellingState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId SleepPrepareInitCarServiceCancellingState::getStateId() const
{
    return StateId::SLEEP_PREPARE_INIT_CAR_SERVICE_CANCELLING;
}

/**
 * @fn bool SleepPrepareInitCarServiceCancellingState::isSleepPreparing()
 * @brief  Check whether system is going to sleep.
 * @return True if system is going to sleep, otherwise false.
 */
bool SleepPrepareInitCarServiceCancellingState::isSleepPreparing() const
{
    return true;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareInitCarServiceCancellingState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState SleepPrepareInitCarServiceCancellingState::getExpectedStateDisplay() const
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareInitCarServiceCancellingState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState SleepPrepareInitCarServiceCancellingState::getExpectedStateMedia() const
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportWaitForVhal()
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

    return getState(StateId::SLEEP_PREPARE_INIT);
}

/**
 * @fn BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportDeepSleepEntry()
 * @brief  Reports the vehicle AP power state deep sleep entry.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportDeepSleepEntry()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    // Do not send car service ready notification while sleep cancelling.
    return this;
}


/**
 * @fn BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportShutdownPostpone()
 * @brief  Postpones the vehicle AP power state shutdown.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportShutdownPostpone()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    //DO NOTHING
    return this;
}

/**
 * @fn BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportShutdownStart()
 * @brief  Reports the vehicle AP power state shutdown start.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportShutdownStart()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    // Do not send car service ready notification while sleep cancelling.
    return this;
}

/**
 * @fn BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportShutdownCanceled()
 * @brief  Starts the report of the vehicle AP power state shutdown canceled.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareInitCarServiceCancellingState::vehicleApPowerStateReportShutdownCanceled()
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

    return getState(StateId::SLEEP_PREPARE_INIT);
}

/**
 * @fn BaseState* SleepPrepareInitCarServiceCancellingState::sysCmmCompleteResponse()
 * @brief  Completion notification from SysCmmService.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareInitCarServiceCancellingState::sysCmmCompleteResponse()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::SLEEP_PREPARE_SYSCMM_READY_CAR_SERVICE_CANCELLING);
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor