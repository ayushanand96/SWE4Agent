/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_FullOperationSysCmmReadyState"
#include "Logger.h"
#include "FullOperationSysCmmReadyState.h"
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
 * @fn FullOperationSysCmmReadyState::FullOperationSysCmmReadyState()
 * @brief  Constructs the FullOperationSysCmmReadyState.
 */
FullOperationSysCmmReadyState::FullOperationSysCmmReadyState(){}

/**
 * @fn FullOperationSysCmmReadyState::~FullOperationSysCmmReadyState()
 * @brief  Destructs the FullOperationSysCmmReadyState.
 */
FullOperationSysCmmReadyState::~FullOperationSysCmmReadyState(){}

/**
 * @fn StateId FullOperationSysCmmReadyState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId FullOperationSysCmmReadyState::getStateId() const
{
    return StateId::FULL_OPERATION_SYSCMM_READY;
}

/**
 * @fn ExpectedPowerComponentState FullOperationSysCmmReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState FullOperationSysCmmReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::ON;
}

/**
 * @fn BaseState* FullOperationSysCmmReadyState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* FullOperationSysCmmReadyState::vehicleApPowerStateReportWaitForVhal()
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
 * @fn BaseState* FullOperationSysCmmReadyState::vehicleApPowerStateReportOn()
 * @brief  Reports the vehicle AP power state on.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmReadyState::vehicleApPowerStateReportOn()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY);
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor