/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_IdleDeactivatedState"
#include "Logger.h"
#include "IdleDeactivatedState.h"
#include "EventDispatcher.h"
#include "DefaultConfigIpc.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn IdleDeactivatedState::IdleDeactivatedState()
 * @brief  Constructs the IdleDeactivatedState.
 */
IdleDeactivatedState::IdleDeactivatedState(){}

/**
 * @fn IdleDeactivatedState::~IdleDeactivatedState()
 * @brief  Destructs the IdleDeactivatedState.
 */
IdleDeactivatedState::~IdleDeactivatedState(){}

/**
 * @fn StateId IdleDeactivatedState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId IdleDeactivatedState::getStateId() const
{
    return StateId::IDLE_DEACTIVATED;
}

/**
 * @fn ExpectedPowerComponentState IdleDeactivatedState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState IdleDeactivatedState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState IdleDeactivatedState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState IdleDeactivatedState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* IdleDeactivatedState::smStatusChangeSleep(const VendorPowerState powerState)
 * @brief  Changes the SM status to sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleDeactivatedState::smStatusChangeSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    VehiclePropValuePtr vehiclePropValuePtr;
    if (EventDispatcher::isGarageModeEnabled()){
        vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(VehicleApPowerStateReq::SHUTDOWN_PREPARE, VehicleApPowerStateShutdownParam::CAN_SLEEP);
    } else {
        vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(VehicleApPowerStateReq::SHUTDOWN_PREPARE, VehicleApPowerStateShutdownParam::SLEEP_IMMEDIATELY);
    }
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
 * @fn BaseState* IdleDeactivatedState::smStatusChangeFullOperation(const VendorPowerState powerState)
 * @brief  Changes the SM status to full operation.
 * @return Pointer to the new state.
 */
BaseState* IdleDeactivatedState::smStatusChangeFullOperation(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::ON);
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }
    EventDispatcher::setSysCmmActivationRequest(true);
    return getState(StateId::FULL_OPERATION_INIT);
}

/**
 * @fn BaseState* IdleDeactivatedState::smStatusChangeIdle(const VendorPowerState powerState)
 * @brief  Changes the state machine to idle.
 * @return Pointer to the current state.
 */
BaseState* IdleDeactivatedState::smStatusChangeIdle(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    (void)powerState;
    //Already on requested state. Only response as OK.
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return this;
}

/**
 * @fn BaseState* IdleDeactivatedState::smStatusChangeDeepSleep(const VendorPowerState powerState)
 * @brief  Changes the SM status to deep sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleDeactivatedState::smStatusChangeDeepSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    VehiclePropValuePtr vehiclePropValuePtr;
    if (EventDispatcher::isGarageModeEnabled()){
        vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(VehicleApPowerStateReq::SHUTDOWN_PREPARE, VehicleApPowerStateShutdownParam::SHUTDOWN_ONLY);
    } else {
        vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(VehicleApPowerStateReq::SHUTDOWN_PREPARE, VehicleApPowerStateShutdownParam::SHUTDOWN_IMMEDIATELY);
    }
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
 * @fn BaseState* BaseState::smStatusChangeForceSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to force sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleDeactivatedState::smStatusChangeForceSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReqWithShutdownParam(VehicleApPowerStateReq::SHUTDOWN_PREPARE, VehicleApPowerStateShutdownParam::SHUTDOWN_IMMEDIATELY);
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