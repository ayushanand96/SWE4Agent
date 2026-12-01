/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_IdleActivatedState"
#include "Logger.h"
#include "IdleActivatedState.h"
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
 * @fn IdleActivatedState::IdleActivatedState()
 * @brief  Constructs the IdleActivatedState.
 */
IdleActivatedState::IdleActivatedState(){}

/**
 * @fn IdleActivatedState::~IdleActivatedState()
 * @brief  Destructs the IdleActivatedState.
 */
IdleActivatedState::~IdleActivatedState(){}

/**
 * @fn StateId IdleActivatedState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId IdleActivatedState::getStateId() const
{
    return StateId::IDLE_ACTIVATED;
}

/**
 * @fn ExpectedPowerComponentState IdleActivatedState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState IdleActivatedState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState IdleActivatedState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState IdleActivatedState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* IdleActivatedState::smStatusChangeSleep(const VendorPowerState powerState)
 * @brief  Changes the SM status to sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedState::smStatusChangeSleep(const VendorPowerState powerState)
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
    EventDispatcher::setSysCmmActivationRequest(false);
    return getState(StateId::SLEEP_PREPARE_INIT);
}

/**
 * @fn BaseState* IdleActivatedState::smStatusChangeFullOperation(const VendorPowerState powerState)
 * @brief  Changes the SM status to full operation.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedState::smStatusChangeFullOperation(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    const int lastApPowerStateReportValue = EventDispatcher::getLastApPowerStateReport();
    if (lastApPowerStateReportValue != toInt(VehicleApPowerStateReport::ON)) {
        APLOGW("[%s](%d) VehicleApPowerStateReport is in an invalid state. Attempting to restore.", __func__, __LINE__);
        const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::ON);
        if (vehiclePropValuePtr != nullptr)
        {
            EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
        }
        else
        {
            APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
        }
    } else {
        APLOGD("[%s](%d) VehicleApPowerStateReport is already ON.", __func__, __LINE__);
        EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_ON);
    }

    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY);
}

/**
 * @fn BaseState* IdleActivatedState::smStatusChangeDeepSleep(const VendorPowerState powerState)
 * @brief  Changes the SM status to deep sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedState::smStatusChangeDeepSleep(const VendorPowerState powerState)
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
    EventDispatcher::setSysCmmActivationRequest(false);
    return getState(StateId::SLEEP_PREPARE_INIT);
}

/**
 * @fn BaseState* IdleActivatedState::smStatusChangeForceSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to force sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedState::smStatusChangeForceSleep(const VendorPowerState powerState)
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
    EventDispatcher::setSysCmmActivationRequest(false);
    return getState(StateId::SLEEP_PREPARE_INIT);
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor