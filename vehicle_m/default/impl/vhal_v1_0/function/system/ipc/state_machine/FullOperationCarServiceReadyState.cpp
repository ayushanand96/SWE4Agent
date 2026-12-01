/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_FullOperationCarServiceReadyState"
#include "Logger.h"
#include "FullOperationCarServiceReadyState.h"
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
 * @fn FullOperationCarServiceReadyState::FullOperationCarServiceReadyState()
 * @brief  Constructs the FullOperationCarServiceReadyState.
 */
FullOperationCarServiceReadyState::FullOperationCarServiceReadyState(){}

/**
 * @fn FullOperationCarServiceReadyState::~FullOperationCarServiceReadyState()
 * @brief  Destructs the FullOperationCarServiceReadyState.
 */
FullOperationCarServiceReadyState::~FullOperationCarServiceReadyState(){}

/**
 * @fn StateId FullOperationCarServiceReadyState::getStateId()
 * @brief  Returns the state ID.
 * @return State ID of FullOperationCarServiceReadyState.
 */
StateId FullOperationCarServiceReadyState::getStateId() const
{
    return StateId::FULL_OPERATION_CARSERVICE_READY;
}

/**
 * @fn ExpectedPowerComponentState BaseState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState FullOperationCarServiceReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::ON;
}

/**
 * @fn BaseState* FullOperationCarServiceReadyState::sysCmmCompleteResponse()
 * @brief  Completion notification from SysCmmService.
 * @return Pointer to the new state after SysCmm activation.
 */
BaseState* FullOperationCarServiceReadyState::sysCmmCompleteResponse()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY);
}

/**
 * @fn BaseState* FullOperationCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* FullOperationCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::ON);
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

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor