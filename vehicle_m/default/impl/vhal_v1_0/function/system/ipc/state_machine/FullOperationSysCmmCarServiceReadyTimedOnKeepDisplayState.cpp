/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState"
#include "Logger.h"
#include "FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState.h"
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
 * @fn FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState()
 * @brief  Constructs the FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState.
 */
FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState(){}

/**
 * @fn FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::~FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState()
 * @brief  Destructs the FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState.
 */
FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::~FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState(){}

/**
 * @fn StateId FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::getStateId() const
{
    return StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_TIMED_ON_KEEP_DISPLAY;
}

/**
 * @fn ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::ON;
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::smStatusChangeFullOperation(const VendorPowerState powerState)
 * @brief  Changes the SM status to full operation.
 * @return Pointer to the current state.
 */
BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::smStatusChangeFullOperation(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    //Already on requested state. Only response as OK.
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return this;
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::smStatusChangeIdle(const VendorPowerState powerState)
 * @brief  Changes the SM status to idle.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::smStatusChangeIdle(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    // PrepareShutdown (SYS3 StartupShutdown 2-14); see
    // FullOperationSysCmmCarServiceReadyState::smStatusChangeIdle().
    EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF);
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
 * @fn BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::smStatusChangeForceSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to force sleep.
 * @return Pointer to the new state.
 */
BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::smStatusChangeForceSleep(const VendorPowerState powerState)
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
 * @fn BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::keepScreenDeactivationSuppressionsDisable()
 * @brief  Sends a notification to disable all keep screen timed mode for suppression deactivation.
 * @return Pointer to the new state.
 */
BaseState *FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::keepScreenDeactivationSuppressionsDisable()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getState(StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY);
}

/**
 * @fn BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState::vehicleApPowerStateReportWaitForVhal()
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