/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_FullOperationSysCmmCarServiceReadyState"
#include "Logger.h"
#include "FullOperationSysCmmCarServiceReadyState.h"
#include "EventDispatcher.h"
#include "AStateId.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn FullOperationSysCmmCarServiceReadyState::FullOperationSysCmmCarServiceReadyState()
 * @brief  Constructs the FullOperationSysCmmCarServiceReadyState.
 */
FullOperationSysCmmCarServiceReadyState::FullOperationSysCmmCarServiceReadyState(){}

/**
 * @fn FullOperationSysCmmCarServiceReadyState::~FullOperationSysCmmCarServiceReadyState()
 * @brief  Destructs the FullOperationSysCmmCarServiceReadyState.
 */
FullOperationSysCmmCarServiceReadyState::~FullOperationSysCmmCarServiceReadyState(){}

/**
 * @fn StateId FullOperationSysCmmCarServiceReadyState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId FullOperationSysCmmCarServiceReadyState::getStateId() const
{
    return StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY;
}

/**
 * @fn ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::ON;
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyState::smStatusChangeFullOperation(const VendorPowerState powerState)
 * @brief  Changes the SM status to full operation.
 * @return Pointer to the current state.
 */
BaseState* FullOperationSysCmmCarServiceReadyState::smStatusChangeFullOperation(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    //Already on requested state. Only response as OK.
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return this;
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyState::smStatusChangeIdle(const VendorPowerState powerState)
 * @brief  Changes the SM status to idle.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmCarServiceReadyState::smStatusChangeIdle(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    // From FullOperation the request is PrepareShutdown (SYS3 StartupShutdown
    // 2-14): SHUTDOWN_PREPARE goes to CarService at once, any ending animation
    // runs alongside CarService's shutdown preparation, and the response is
    // sent by the SleepPrepare states once CarService reports SHUTDOWN_START.
    //relate Animation State(PSDCD)
    const AStateId id = EventDispatcher::getAnimationState();
    if(id == AStateId::ENDING_ANIMATION_STARTED){
        EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF_ENDING_START);
        setEndingAnimationUnderShutdown(true);
    } else {
        EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF);
    }
    // Power-off or suspend, and with or without garage mode, is decided in
    // one place so that this request agrees with the one HondaVehicleHalIpc
    // sends ahead of it; CarService keeps the first non-postponable type.
    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(
            VehicleApPowerStateReq::SHUTDOWN_PREPARE, EventDispatcher::shutdownPrepareParam());
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }
    EventDispatcher::setSysCmmActivationRequest(false);
    return getState(StateId::SLEEP_PREPARE_INIT);
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyState::smStatusChangeForceSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to force sleep.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmCarServiceReadyState::smStatusChangeForceSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF);
    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(VehicleApPowerStateReq::SHUTDOWN_PREPARE, VehicleApPowerStateShutdownParam::SHUTDOWN_IMMEDIATELY);
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }
    EventDispatcher::setSysCmmActivationRequest(false);
    return getState(StateId::SLEEP_PREPARE_INIT);
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyState::keepScreenDeactivationSuppressionEnable()
 * @brief  Sends a notification to enable the keep screen timed mode for suppression deactivation.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmCarServiceReadyState::keepScreenDeactivationSuppressionEnable()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_TIMED_ON_KEEP_DISPLAY);
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* FullOperationSysCmmCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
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