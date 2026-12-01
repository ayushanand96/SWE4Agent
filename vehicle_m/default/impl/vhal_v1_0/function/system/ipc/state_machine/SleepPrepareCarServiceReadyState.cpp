/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_SleepPrepareCarServiceReadyState"
#include "Logger.h"
#include "SleepPrepareCarServiceReadyState.h"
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
 * @fn SleepPrepareCarServiceReadyState::SleepPrepareCarServiceReadyState()
 * @brief  Constructs the SleepPrepareCarServiceReadyState.
 */
SleepPrepareCarServiceReadyState::SleepPrepareCarServiceReadyState(){}

/**
 * @fn SleepPrepareCarServiceReadyState::~SleepPrepareCarServiceReadyState()
 * @brief  Destructs the SleepPrepareCarServiceReadyState.
 */
SleepPrepareCarServiceReadyState::~SleepPrepareCarServiceReadyState(){}

/**
 * @fn StateId SleepPrepareCarServiceReadyState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId SleepPrepareCarServiceReadyState::getStateId() const
{
    return StateId::SLEEP_PREPARE_CARSERVICE_READY;
}

/**
 * @fn bool SleepPrepareCarServiceReadyState::isSleepPreparing()
 * @brief  Check whether system is going to sleep.
 * @return True if system is going to sleep, otherwise false.
 */
bool SleepPrepareCarServiceReadyState::isSleepPreparing() const
{
    return true;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareCarServiceReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState SleepPrepareCarServiceReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareCarServiceReadyState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState SleepPrepareCarServiceReadyState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* SleepPrepareCarServiceReadyState::vehicleApPowerStateReportShutdownPostpone()
 * @brief  Postpones the vehicle AP power state shutdown.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareCarServiceReadyState::vehicleApPowerStateReportShutdownPostpone()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    //DO NOTHING
    return this;
}

/**
 * @fn BaseState* SleepPrepareCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* SleepPrepareCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createLastApPowerStateReq(true);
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
 * @fn BaseState* SleepPrepareCarServiceReadyState::sysCmmCompleteResponse()
 * @brief  Completion notification from SysCmmService.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareCarServiceReadyState::sysCmmCompleteResponse()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::SLEEP_PREPARE_SYSCMM_CARSERVICE_READY);
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor