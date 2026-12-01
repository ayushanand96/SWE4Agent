/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_FullOperationInitState"
#include "Logger.h"
#include "FullOperationInitState.h"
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
 * @fn FullOperationInitState::FullOperationInitState()
 * @brief  Constructs the FullOperationInitState.
 */
FullOperationInitState::FullOperationInitState(){}

/**
 * @fn FullOperationInitState::~FullOperationInitState()
 * @brief  Destructs the FullOperationInitState.
 */
FullOperationInitState::~FullOperationInitState(){}

/**
 * @fn StateId FullOperationInitState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId FullOperationInitState::getStateId() const
{
    return StateId::FULL_OPERATION_INIT;
}

/**
 * @fn ExpectedPowerComponentState BaseState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState FullOperationInitState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::ON;
}

/**
 * @fn BaseState* FullOperationInitState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* FullOperationInitState::vehicleApPowerStateReportWaitForVhal()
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
 * @fn BaseState* FullOperationInitState::vehicleApPowerStateReportOn()
 * @brief  Reports the vehicle AP power state on.
 * @return Pointer to the new state.
 */
BaseState* FullOperationInitState::vehicleApPowerStateReportOn()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::FULL_OPERATION_CARSERVICE_READY);
}

/**
 * @fn BaseState* FullOperationInitState::sysCmmCompleteResponse()
 * @brief  Completion notification from SysCmmService.
 * @return Pointer to the new state.
 */
BaseState* FullOperationInitState::sysCmmCompleteResponse()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::FULL_OPERATION_SYSCMM_READY);
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor