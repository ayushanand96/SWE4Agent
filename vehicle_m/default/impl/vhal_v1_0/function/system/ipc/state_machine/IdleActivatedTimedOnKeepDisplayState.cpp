/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_IdleActivatedTimedOnKeepDisplayState"
#include "Logger.h"
#include "IdleActivatedTimedOnKeepDisplayState.h"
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
 * @fn IdleActivatedTimedOnKeepDisplayState::IdleActivatedTimedOnKeepDisplayState()
 * @brief  Constructs the IdleActivatedTimedOnKeepDisplayState.
 */
IdleActivatedTimedOnKeepDisplayState::IdleActivatedTimedOnKeepDisplayState(){}

/**
 * @fn IdleActivatedTimedOnKeepDisplayState::~IdleActivatedTimedOnKeepDisplayState()
 * @brief  Destructs the IdleActivatedTimedOnKeepDisplayState.
 */
IdleActivatedTimedOnKeepDisplayState::~IdleActivatedTimedOnKeepDisplayState(){}

/**
 * @fn StateId IdleActivatedTimedOnKeepDisplayState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId IdleActivatedTimedOnKeepDisplayState::getStateId() const
{
    return StateId::IDLE_ACTIVATED_TIMED_ON_KEEP_DISPLAY;
}

/**
 * @fn BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeSleep(const VendorPowerState powerState)
 * @brief  Changes the SM status to sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF);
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
 * @fn ExpectedPowerComponentState IdleActivatedTimedOnKeepDisplayState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState IdleActivatedTimedOnKeepDisplayState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::ON;
}

/**
 * @fn ExpectedPowerComponentState IdleActivatedTimedOnKeepDisplayState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState IdleActivatedTimedOnKeepDisplayState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeFullOperation(const VendorPowerState powerState)
 * @brief  Changes the SM status to full operation.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeFullOperation(const VendorPowerState powerState)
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
        EventDispatcher::applyPowerPolicy(PowerPolicyId::KEEP_DISPLAY_TIMED_END);
    }

    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_TIMED_ON_KEEP_DISPLAY);
}

/**
 * @fn BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeDeepSleep(const VendorPowerState powerState)
 * @brief  Changes the SM status to deep sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeDeepSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);

    EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF);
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
 * @fn BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeForceSleep(const VendorPowerState powerState)
 * @brief  Changes the state machine to force sleep.
 * @return Pointer to the new state.
 */
BaseState* IdleActivatedTimedOnKeepDisplayState::smStatusChangeForceSleep(const VendorPowerState powerState)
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
 * @fn BaseState* IdleActivatedTimedOnKeepDisplayState::keepScreenDeactivationSuppressionsDisable()
 * @brief  Sends a notification to disable all keep screen timed mode for suppression deactivation.
 * @return Pointer to the new state.
 */
BaseState *IdleActivatedTimedOnKeepDisplayState::keepScreenDeactivationSuppressionsDisable()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::applyPowerPolicy(PowerPolicyId::ACC_OFF);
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