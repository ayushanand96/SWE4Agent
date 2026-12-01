/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting"
#include "Logger.h"
#include "FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting.h"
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
 * @fn FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting()
 * @brief  Constructs the FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting.
 */
FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting(){}

/**
 * @fn FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::~FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting()
 * @brief  Destructs the FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting.
 */
FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::~FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting(){}

/**
 * @fn StateId FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::getStateId() const
{
    return StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_ENDING_ANIMATION_FINISH_WAITING;
}

/**
 * @fn ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::ON;
}

/**
 * @fn ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::smStatusChangeForceSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to force sleep.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::smStatusChangeForceSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF);
    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(VehicleApPowerStateReq::SHUTDOWN_PREPARE, VehicleApPowerStateShutdownParam::SHUTDOWN_IMMEDIATELY);
    if (vehiclePropValuePtr != nullptr)
    {
        (void)EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }
    EventDispatcher::setSysCmmActivationRequest(false);
    return getState(StateId::SLEEP_PREPARE_INIT);
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::onEndingAnimationFinishRes()
 * @brief  Received a ending animation finish response.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting::onEndingAnimationFinishRes()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF_ENDING_END);
    (void)EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::IDLE_ACTIVATED);
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor