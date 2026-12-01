/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState_SleepPrepareSysCmmCarServiceReadyState"
#include "Logger.h"
#include "SleepPrepareSysCmmCarServiceReadyState.h"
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
 * @fn static void sendShutdownFinished()
 * @brief  Sends AP_POWER_STATE_REQ(FINISHED) for a shutdown, unless it is the
 *         last request already sent. The GVMShutdown request, the SM shutdown
 *         request and SHUTDOWN_START can each be the one that sends it.
 */
static void sendShutdownFinished()
{
    const VehiclePropValuePtr lastReq = EventDispatcher::createLastApPowerStateReq(false);
    if ((lastReq != nullptr) &&
        (lastReq->value.int32Values[toInt(VehicleApPowerStateReqIndex::STATE)] == toInt(VehicleApPowerStateReq::FINISHED))) {
        APLOGI("[%s](%d) FINISHED already sent", __func__, __LINE__);
        return;
    }
    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::FINISHED);
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
    }
}

/**
 * @fn SleepPrepareSysCmmCarServiceReadyState::SleepPrepareSysCmmCarServiceReadyState()
 * @brief  Constructs the SleepPrepareSysCmmCarServiceReadyState.
 */
SleepPrepareSysCmmCarServiceReadyState::SleepPrepareSysCmmCarServiceReadyState(){}

/**
 * @fn SleepPrepareSysCmmCarServiceReadyState::~SleepPrepareSysCmmCarServiceReadyState()
 * @brief  Destructs the SleepPrepareSysCmmCarServiceReadyState.
 */
SleepPrepareSysCmmCarServiceReadyState::~SleepPrepareSysCmmCarServiceReadyState(){}

/**
 * @fn StateId SleepPrepareSysCmmCarServiceReadyState::getStateId()
 * @brief  Returns the state ID.
 * @return The state ID.
 */
StateId SleepPrepareSysCmmCarServiceReadyState::getStateId() const
{
    return StateId::SLEEP_PREPARE_SYSCMM_CARSERVICE_READY;
}

/**
 * @fn bool SleepPrepareSysCmmCarServiceReadyState::isSleepPreparing()
 * @brief  Check whether system is going to sleep.
 * @return True if system is going to sleep, otherwise false.
 */
bool SleepPrepareSysCmmCarServiceReadyState::isSleepPreparing() const
{
    return true;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareSysCmmCarServiceReadyState::getExpectedStateDisplay()
 * @brief  Retrieves expected Display component state on this state.
 * @return Expected Display component state.
 */
ExpectedPowerComponentState SleepPrepareSysCmmCarServiceReadyState::getExpectedStateDisplay() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn ExpectedPowerComponentState SleepPrepareSysCmmCarServiceReadyState::getExpectedStateMedia()
 * @brief  Retrieves expected Media component state on this state.
 * @return Expected Media component state.
 */
ExpectedPowerComponentState SleepPrepareSysCmmCarServiceReadyState::getExpectedStateMedia() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return ExpectedPowerComponentState::OFF;
}

/**
 * @fn BaseState* SleepPrepareSysCmmCarServiceReadyState::smSuspendReq()
 * @brief  Processes the SM suspend request and reset Vehicle Startup System Properties.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::smSuspendReq()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    BaseState* nextState = nullptr;
    EventDispatcher::resetStartupSystemProperty();
    EventDispatcher::setStartupState(STARTUP_STATE_SUSPEND_REQUEST_READY);

    const int lastApPowerStateReportValue = EventDispatcher::getLastApPowerStateReport();
    if (lastApPowerStateReportValue == toInt(VehicleApPowerStateReport::DEEP_SLEEP_ENTRY) ||
        lastApPowerStateReportValue == toInt(VehicleApPowerStateReport::SHUTDOWN_START)) {
        const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::FINISHED);
        if (vehiclePropValuePtr != nullptr)
        {
            EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
            nextState = getState(StateId::HOTBOOT);
        }
        else
        {
            APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
            nextState = this;
        }
    } else {
        APLOGW("[%s](%d) get smSuspendReq, but AP_POWER_STATE_REPORT is not DEEP_SLEEP_ENTRY", __func__, __LINE__);
        nextState = this;
    }

    return nextState;
}

/**
 * @fn BaseState* SleepPrepareSysCmmCarServiceReadyState::smStatusChangeDeepSleep(const VendorPowerState powerState)
 * @brief  GVMShutdown, the request that follows the PrepareShutdown response
 *         (SYS3 StartupShutdown 2-3): FINISHED to CarService, then the
 *         response.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::smStatusChangeSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);
    const int lastApPowerStateReportValue = EventDispatcher::getLastApPowerStateReport();
    if (lastApPowerStateReportValue == toInt(VehicleApPowerStateReport::SHUTDOWN_START) ||
        lastApPowerStateReportValue == toInt(VehicleApPowerStateReport::DEEP_SLEEP_ENTRY)) {
        sendShutdownFinished();
    } else {
        APLOGW("[%s](%d) get smStatusChangeSleep, but AP_POWER_STATE_REPORT is %d", __func__, __LINE__, lastApPowerStateReportValue);
    }
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return getState(StateId::HOTBOOT);
}

/**
 * @fn BaseState* SleepPrepareSysCmmCarServiceReadyState::smStatusChangeDeepSleep(const VendorPowerState powerState)
 * @brief  GVMShutdown, the request that follows the PrepareShutdown response
 *         (SYS3 StartupShutdown 2-3): FINISHED to CarService, then the
 *         response.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::smStatusChangeDeepSleep(const VendorPowerState powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::acceptStatusChangeRequest(powerState);
    const int lastApPowerStateReportValue = EventDispatcher::getLastApPowerStateReport();
    if (lastApPowerStateReportValue == toInt(VehicleApPowerStateReport::SHUTDOWN_START)) {
        sendShutdownFinished();
    } else {
        APLOGW("[%s](%d) get smStatusChangeDeepSleep, but AP_POWER_STATE_REPORT is not SHUTDOWN_START", __func__, __LINE__);
    }
    EventDispatcher::sendStatusChangeResponse(SmIF_Result::OK);
    return this;
}

/**
 * @fn BaseState* ShutdownPrepareState::smShutdownReq()
 * @brief  Requests the SM shutdown.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::smShutdownReq()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    EventDispatcher::setStartupState(STARTUP_STATE_SHUTDOWN_REQUEST_READY);

    const int lastApPowerStateReportValue = EventDispatcher::getLastApPowerStateReport();
    if (lastApPowerStateReportValue == toInt(VehicleApPowerStateReport::SHUTDOWN_START)) {
        sendShutdownFinished();
    } else {
        APLOGW("[%s](%d) get smShutdownReq, but AP_POWER_STATE_REPORT is not SHUTDOWN_START", __func__, __LINE__);
    }

    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportDeepSleepEntry()
 * @brief  Reports the vehicle AP power state deep sleep entry.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportDeepSleepEntry()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    BaseState* nextState = nullptr;

    if ( EventDispatcher::getStartupState() == STARTUP_STATE_SUSPEND_REQUEST_READY ) {
        const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createApPowerStateReq(VehicleApPowerStateReq::FINISHED);
        if (vehiclePropValuePtr != nullptr)
        {
            EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
        }
        else
        {
            APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
        }
        nextState = getState(StateId::HOTBOOT);
    } else {
        APLOGW("[%s](%d) get vehicleApPowerStateReportDeepSleepEntry, but getStartupState is not Suspend Ready", __func__, __LINE__);
        nextState = this;
    }
    return nextState;
}

/**
 * @fn BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportShutdownPostpone()
 * @brief  Postpones the vehicle AP power state shutdown.
 * @return Pointer to the current state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportShutdownPostpone()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    //DO NOTHING
    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
 * @brief  Waits for VHAL to report the vehicle AP power state.
 * @return The current state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportWaitForVhal()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const VehiclePropValuePtr vehiclePropValuePtr = EventDispatcher::createLastApPowerStateReq(true);
    if (vehiclePropValuePtr != nullptr)
    {
        EventDispatcher::setPropertyFromVehicle(*vehiclePropValuePtr);
    }
    else
    {
        APLOGF("[%s](%d) get failed!!!", __func__, __LINE__);
    }

    return this;
}

/**
 * @fn BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportShutdownStart()
 * @brief  Reports the vehicle AP power state shutdown start.
 * @return Pointer to the new state.
 */
BaseState* SleepPrepareSysCmmCarServiceReadyState::vehicleApPowerStateReportShutdownStart()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if ( EventDispatcher::getStartupState() == STARTUP_STATE_SHUTDOWN_REQUEST_READY ) {
        sendShutdownFinished();
    } else {
        APLOGW("[%s](%d) get vehicleApPowerStateReportShutdownStart, but getStartupState is not shutdown Ready", __func__, __LINE__);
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