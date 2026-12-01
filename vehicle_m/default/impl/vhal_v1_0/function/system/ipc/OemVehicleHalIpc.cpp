/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "OemVehicleHalIpc"
#include <thread>
#include <android-base/macros.h>
#include <android-base/properties.h>
#include <IVehicleHardware.h>
#include <android-base/strings.h>
#include <utils/Timers.h>
#include <inttypes.h>
#include <bitset>
#include <map>
#include <mutex>
#include "OemVehicleHalIpc.h"
#include "state_machine/State.h"
#include "state_machine/StateId.h"
#include "state_machine/EventDispatcher.h"
#include "OemVehicleHalIpcCommon.h"
#include "Logger.h"
#include "IpcWrapper.h"
#include "SysCmmAdapter.h"
#include "PowerPolicyId.h"
#include "animation_state_machine/AEventDispatcher.h"
#include "animation_state_machine/AState.h"
#include "animation_state_machine/AStateId.h"

#include <OemVehicleHalTypes.h>



// for Event driven
#define POWERCOMPONENT_STATE_CHANGE_WAIT_NSEC   s2ns(3)

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using ::android::base::EqualsIgnoreCase;

namespace {

// HAPPI Boot_Shutdown "Expected Log Output": "<PROPERTY>: <value>" at Info,
// to logcat and panalog; not the same line twice in a row from one thread
// (HAPPI Common r26).
void happiLog(const std::string& property, const std::string& value) {
    static thread_local std::string tlsLast;
    const std::string line = property + ": " + value;
    if (line == tlsLast) {
        return;
    }
    tlsLast = line;
    ipcWriteLogI((TARGET_LOGCAT_MAIN | TARGET_PANALOG), line.c_str());
}

// The same for a property logged "when the value changes": only when the
// value differs from the one last logged for it.
void happiLogOnChange(const std::string& property, const std::string& value) {
    static std::mutex sMutex;
    static std::map<std::string, std::string> sLast;
    {
        std::lock_guard<std::mutex> lock(sMutex);
        const auto it = sLast.find(property);
        if ((it != sLast.end()) && (it->second == value)) {
            return;
        }
        sLast[property] = value;
    }
    happiLog(property, value);
}

}  // namespace

/**
 * @fn OemVehicleHalIpc::OemVehicleHalIpc(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
 * @brief  Constructor for OemVehicleHalIpc.
 * @param  propStore[in] : Pointer to VehiclePropertyStore.
 * @param  VehicleHal[in] : Pointer to VehicleHal.
 * @param  messageHandler[in] : Pointer to ExtendedMessageHandler.
 */
OemVehicleHalIpc::OemVehicleHalIpc(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal, ExtendedMessageHandler* messageHandler)
    : OemVehicleHalCommon(propStore, VehicleHal),
      mPropStore(propStore)
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("== ColdBoot ==", __func__, __LINE__);
    SEQ_APHLOGI("VHAL -> VHAL: Start", __func__, __LINE__);

    if (messageHandler == nullptr) {
        APLOGD("[%s](%d) MessageHandler is NOT Specified. Creating.", __func__, __LINE__);
        messageHandler = new MessageHandlerImpl(this);
    } else {
        /* for test only */
        APLOGD("[%s](%d) MessageHandler is Specified.", __func__, __LINE__);
    }
    mMessageHandler = messageHandler;
    mSysCmmAdapter = ::ndk::SharedRefBase::make<SysCmmAdapter>(mMessageHandler);
    mIpcWrapper = new IpcWrapper(mMessageHandler);
    mRetryManager = new RetryManager(mMessageHandler); /* Disabled by default */
    updateVhalState(State::getState(StateId::COLDBOOT_INIT));
    initDataResetResRcvState();
    initStartupState();
    mAState = AState::getState(AStateId::IDLE);
    std::queue<string>().swap(mPolicyQueue);

    // for Vhal StateMachine
    // register callback
    EventDispatcher::registerCallback(
        std::bind(&OemVehicleHalIpc::setPropertyFromVehicleForStateMachine, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::createRequiredPowerComponentState, this, std::placeholders::_1),
        std::bind<VehiclePropValuePtr (OemVehicleHalIpc::*)(VehicleApPowerStateReq)>(&OemVehicleHalIpc::createApPowerStateReq, this, std::placeholders::_1),
        std::bind<VehiclePropValuePtr (OemVehicleHalIpc::*)(VehicleApPowerStateReq, VehicleApPowerStateShutdownParam)>(&OemVehicleHalIpc::createApPowerStateReq, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&OemVehicleHalIpc::createLastApPowerStateReq, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::setSysCmmActivationRequest, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::acceptStatusChangeRequest, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::sendStatusChangeResponse, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::sendStartupNotification, this),
        std::bind(&OemVehicleHalIpc::resetStartupSystemProperty),
        std::bind(&OemVehicleHalIpc::startupTypeConfirmReq, this),
        std::bind(&OemVehicleHalIpc::isGarageModeEnabled, this),
        std::bind(&OemVehicleHalIpc::isLastGarageModeEnabled, this),
        std::bind(&OemVehicleHalIpc::updateStartupState, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::checkStartupStateMatch, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::setStartupState, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::reserveApplyPowerPolicy, this, std::placeholders::_1),
        std::bind(&OemVehicleHalIpc::get, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&OemVehicleHalIpc::getStartupState, this),
        std::bind(&OemVehicleHalIpc::getLastApPowerStateReport, this),

        /** Ending Animation call back register(PSDCD) Start */
        std::bind(&OemVehicleHalIpc::getAnimationState, this)
        /** Ending Animation call back register(PSDCD) End */
    );

    /** Ending Animation call back register(PSDCD) Start */
    (void)AEventDispatcher::registerEndingAnimationStartReqCallback(
        std::bind(&OemVehicleHalIpc::sendEndingAnimationStartRequest, this));
    (void)AEventDispatcher::registerEndingAnimationCancelReqCallback(
        std::bind(&OemVehicleHalIpc::sendEndingAnimationCancelRequest, this));
    (void)AEventDispatcher::registerEndingAnimationStartResCallback(
        std::bind(&OemVehicleHalIpc::sendEndingAnimationStartResponse, this, std::placeholders::_1));
    (void)AEventDispatcher::registerEndingAnimationCancelResCallback(
        std::bind(&OemVehicleHalIpc::sendEndingAnimationCancelResponse, this, std::placeholders::_1));
    (void)AEventDispatcher::registerEndingAnimationFinishNtfCallback(
        std::bind(&OemVehicleHalIpc::sendEndingAnimationFinishNtf, this, std::placeholders::_1));
    /** Ending Animation call back register(PSDCD) End */
}

/**
 * @fn OemVehicleHalIpc::~OemVehicleHalIpc()
 * @brief  Destructor for OemVehicleHalIpc.
 */
OemVehicleHalIpc::~OemVehicleHalIpc()
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    // finalize IPC
    mIpcWrapper->finalize();
    delete mIpcWrapper;
    initDataResetResRcvState();

    return;
}

/**
 * @fn void OemVehicleHalIpc::onCreate()
 * @brief  Handles the creation event of the OemVehicleHalIpc.
 */
void OemVehicleHalIpc::onCreate()
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    constexpr size_t kPropertiesIpcSize =
        sizeof(kVehiclePropertiesIpc) / sizeof(kVehiclePropertiesIpc[0]);
    OemVehicleHalCommon::initStaticConfig(kVehiclePropertiesIpc, kPropertiesIpcSize);

    // initialize IPC
    if(mIpcWrapper->initialize()) {
        APLOGI("IpcWrapper started. Waiting for connnections to be established");
        // Waiting for connections with usrcmmd(IPC) and DomainManager(Power)
        // These actions are asynchronous. VHAL initialization is not blocked
    } else {
        APLOGF("[%s](%d) failed to initialize IPC", __func__, __LINE__);
    }
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::get(const VehiclePropValue& requestedPropValue, StatusCode* outStatus)
 * @brief  Retrieves the property value.
 * @param  requestedPropValue[in] : The requested property value.
 * @param  outStatus[out] : The status of the operation.
 * @return A pointer to the property value.
 */
VehiclePropValuePtr OemVehicleHalIpc::get(
        const VehiclePropValue& requestedPropValue,
        StatusCode* outStatus)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    APLOGD("[%s](%d) propValue.prop: %d", __func__, __LINE__, requestedPropValue.prop);

    VehiclePropValuePtr v;
    v = OemVehicleHalCommon::get(requestedPropValue, outStatus);
    if (*outStatus != StatusCode::OK) {
        APLOGE("[%s](%d) getValue failed", __func__, __LINE__);
    }

    return v;

}

/**
 * @fn bool OemVehicleHalIpc::isCanInterrupted()
 * @brief  Check the CAN notification is interrupted.
 * @return True if the CAN notification is interrupted , otherwise false.
 */
bool OemVehicleHalIpc::isCanInterrupted()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    bool ret = false;
    VehiclePropValue v;
    v.prop = toInt(VehicleProperty1::PCM_AC_INFO_CAN_NOTIFICATION_12);
    v.areaId = 0;
    StatusCode status;
    const VehiclePropValuePtr vPtr = get(v, &status);
    if(status == StatusCode::OK){
        uint32_t canStatusStartBitPos;
        uint32_t canStatusBitSize;
        const std::string stringValue = vPtr.get()->value.stringValue;
        const uint32_t canDataBitSize = static_cast<uint32_t>(stringValue.size());
        if (canDataBitSize < CAN_DATA_CAN_STATUS_BIT_SIZE) {
            APLOGW("[%s](%d) The CAN status stringValue size is less than %d. CAN status has not been updated.", __func__, __LINE__, CAN_DATA_CAN_STATUS_BIT_SIZE);
            canStatusStartBitPos = 0U;
            canStatusBitSize = canDataBitSize;
        } else {
            canStatusStartBitPos = canDataBitSize - CAN_DATA_CAN_STATUS_BIT_SIZE;
            canStatusBitSize = CAN_DATA_CAN_STATUS_BIT_SIZE;
        }
        std::bitset<64> propbitset(stringValue, canStatusStartBitPos, canStatusBitSize);
        const uint8_t bitsetValue = static_cast<uint8_t>(propbitset.to_ulong());
        APLOGI("[%s](%d) Can notification bitsetValue: %d", __func__, __LINE__, bitsetValue);
        if ((bitsetValue & CAN_INTERRUPTED) == CAN_INTERRUPTED) {
            APLOGD("[%s](%d) Can is interrupted", __func__, __LINE__);
            ret = true;
        } else {
            APLOGD("[%s](%d) Can is not interrupted", __func__, __LINE__);
        }
    } else {
        APLOGW("[%s](%d) VehiclePropValuePtr get NOK", __func__, __LINE__);
        ret = true;
    }

    return ret;
}

/**
 * @fn StatusCode OemVehicleHalIpc::set(const VehiclePropValue& propValue)
 * @brief  Sets the property value.
 * @param  propValue[in] : The property value to set.
 * @return The status of the operation.
 */
StatusCode OemVehicleHalIpc::set(const VehiclePropValue& propValue) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    APLOGD("[%s](%d) propValue.prop: %d", __func__, __LINE__, propValue.prop);

    StatusCode resultCode = StatusCode::INVALID_ARG;

    // Handle property specific code
    switch (propValue.prop) {
        case static_cast<int>(Aosp_VehicleProperty::AP_POWER_STATE_REPORT):
            happiLog("AP_POWER_STATE_REPORT", getApPowerStateReportString(propValue.value.int32Values[0]));
            mLastApPowerStateReport = propValue.value.int32Values[0];
            switch (propValue.value.int32Values[0]) {
                case toInt(VehicleApPowerStateReport::DEEP_SLEEP_EXIT):
                    // [TODO]: SHOULD SystemHistoryLog output by VhalCompanion, for more more precise timing.
                    SEQ_APHLOGI("== Resume ==", __func__, __LINE__);
                    SEQ_APLOGI("note over CarService: Wait for VHAL", __func__, __LINE__);
                    mMessageHandler->sendEmptyMessage(MSG_POWER_STATE_REPORT_DEEP_SLEEP_EXIT);
                    break;
                case toInt(VehicleApPowerStateReport::SHUTDOWN_CANCELLED):
                    SEQ_APLOGI("note over CarService: Wait for VHAL", __func__, __LINE__);
                    mMessageHandler->sendEmptyMessage(MSG_POWER_STATE_REPORT_SHUTDOWN_CANCELED);
                    break;
                case toInt(VehicleApPowerStateReport::WAIT_FOR_VHAL):
                    SEQ_APLOGI("note over CarService: Wait for VHAL", __func__, __LINE__);
                    mMessageHandler->sendMessage(ExtendedMessage(MSG_POWER_STATE_REPORT_WAIT_FOR_VHAL));
                    break;
                case toInt(VehicleApPowerStateReport::DEEP_SLEEP_ENTRY):
                    SEQ_APLOGI("note over CarService: Wait for VHAL finish", __func__, __LINE__);
                    mMessageHandler->sendEmptyMessage(MSG_POWER_STATE_REPORT_DEEP_SLEEP_ENTRY);
                    break;
                case toInt(VehicleApPowerStateReport::SHUTDOWN_START):
                    SEQ_APLOGI("note over CarService: Wait for VHAL finish", __func__, __LINE__);
                    mMessageHandler->sendEmptyMessage(MSG_POWER_STATE_REPORT_SHUTDOWN_START);
                    break;
                case toInt(VehicleApPowerStateReport::ON):
                    SEQ_APLOGI("note over CarService: On", __func__, __LINE__);
                    mMessageHandler->sendEmptyMessage(MSG_POWER_STATE_REPORT_ON);
                    break;
                case toInt(VehicleApPowerStateReport::SHUTDOWN_POSTPONE):
                    mMessageHandler->sendEmptyMessage(MSG_POWER_STATE_REPORT_SHUTDOWN_POSTPONE);
                    break;
                case toInt(VehicleApPowerStateReport::SHUTDOWN_PREPARE):
                    SEQ_APLOGI("note over CarService: Shutdown Prepare", __func__, __LINE__);
                    mMessageHandler->sendEmptyMessage(MSG_POWER_STATE_REPORT_SHUTDOWN_PREPARE);
                    break;
                default:
                    // Unknown state
                    break;
            }
            SEQ_APLOGI("CarService -> VHAL: set VehicleProperty(propId: AP_POWER_STATE_REPORT(0x%x(%d)), propValue: %s(%d))", __func__, __LINE__,
                        propValue.prop, propValue.prop,
                        getApPowerStateReportString(propValue.value.int32Values[0]).c_str(), propValue.value.int32Values[0]);
            break;
        case static_cast<int>(Aosp_VehicleProperty::CURRENT_POWER_POLICY):
            happiLogOnChange("CURRENT_POWER_POLICY", propValue.value.stringValue);
            SEQ_APLOGI("carpowerpolicyd -> VHAL: set VehicleProperty(propId: CURRENT_POWER_POLICY(0x%x(%d)), propValue: %s)", __func__, __LINE__,
                        propValue.prop, propValue.prop,
                        propValue.value.stringValue.c_str());
            {
                if (propValue.value.stringValue.c_str() == (std::string)PowerPolicyId::DISPLAY_ON) {
                    APLOGD("[%s](%d) PowerPolicyId::DISPLAY_ON", __func__, __LINE__);
                } else if (propValue.value.stringValue.c_str() == (std::string)PowerPolicyId::DISPLAY_OFF) {
                    APLOGD("[%s](%d) PowerPolicyId::DISPLAY_OFF", __func__, __LINE__);
                    mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_APPLY_POWER_POLICY_DISP_OFF);
                } else {
                    // Added empty else clause to comply with MISRA C++-2008 Rule 6-4-2.
                    APLOGV("[%s](%d) power policy: %s", __func__, __LINE__, propValue.value.stringValue.c_str());
                }
                mMessageHandler->sendMessage(ExtendedMessage(MSG_POWER_POLICY_APPLY_FINISHED, propValue.value.stringValue));
            }
            break;
        case static_cast<int>(Pana_VehicleProperty::VENDOR_APPLY_POWER_POLICY):
            SEQ_APLOGI("App_Service -> VHAL: set VehicleProperty(propId: VENDOR_APPLY_POWER_POLICY(0x%x(%d)), propValue: %s)", __func__, __LINE__,
                        propValue.prop, propValue.prop,
                        propValue.value.stringValue.c_str());
            {
                mMessageHandler->sendMessage(ExtendedMessage(MSG_POWER_POLICY_APPLY_RESERVATION, propValue.value.stringValue));
            }
            break;
        default:
            break;
    }

    if (propValue.status != VehiclePropertyStatus::AVAILABLE) {
        APLOGE("[%s](%d) propValue.status is not available", __func__, __LINE__);

        // Android side cannot set property status - this value is the
        // purview of the HAL implementation to reflect the state of
        // its underlying hardware
    } else {
        const auto currentPropValue = mPropStore->readValue(propValue);
        if(!currentPropValue.ok()){
            APLOGE("[%s](%d) currentPropValue is null", __func__, __LINE__);
            resultCode = StatusCode::INVALID_ARG;
        } else if (currentPropValue.value()->status != VehiclePropertyStatus::AVAILABLE) {
            // do not allow Android side to set() a disabled/error property
            APLOGE("[%s](%d) currentPropValue->status is not available", __func__, __LINE__);
            resultCode = StatusCode::NOT_AVAILABLE;
        } else {
            resultCode = OemVehicleHalCommon::set(propValue);
            if (resultCode != StatusCode::OK) {
                APLOGE("[%s](%d) writeValue failed", __func__, __LINE__);
            }
        }
    }

    return resultCode;
}

/**
 * @fn bool OemVehicleHalIpc::setPropertyFromVehicle(const VehiclePropValue& propValue)
 * @brief  Sets the property value from the vehicle.
 * @param  propValue[in] : The property value to set.
 * @return True if successful, false otherwise.
 */
bool OemVehicleHalIpc::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (propValue.prop == (int)Aosp_VehicleProperty::AP_POWER_STATE_REQ) {
        // Element [1] is named only for SHUTDOWN_PREPARE, the one request it
        // applies to; otherwise, and for a code with no name, the number.
        const int32_t state = propValue.value.int32Values[toInt(VehicleApPowerStateReqIndex::STATE)];
        const int32_t param = propValue.value.int32Values[toInt(VehicleApPowerStateReqIndex::ADDITIONAL)];
        std::string stateText = getApPowerStateReqString(state);
        if (stateText == "Unknown") {
            stateText = std::to_string(state);
        }
        std::string paramText = std::to_string(param);
        if (state == toInt(VehicleApPowerStateReq::SHUTDOWN_PREPARE)) {
            const std::string named = getApPowerStateShutdownParamString(param);
            if (named != "Unknown") {
                paramText = named;
            }
        }
        happiLogOnChange("AP_POWER_STATE_REQ", "[" + stateText + ", " + paramText + "]");
        SEQ_APLOGI("CarService <- VHAL: set VehicleProperty(propId: AP_POWER_STATE_REQ(0x%x(%d)), propValue: [state: %s(%d), shutdownParam: %s(%d)])", __func__, __LINE__,
            propValue.prop, propValue.prop,
            getApPowerStateReqString(propValue.value.int32Values[toInt(VehicleApPowerStateReqIndex::STATE)]).c_str(),
            propValue.value.int32Values[toInt(VehicleApPowerStateReqIndex::STATE)],
            getApPowerStateShutdownParamString(propValue.value.int32Values[toInt(VehicleApPowerStateReqIndex::ADDITIONAL)]).c_str(),
            propValue.value.int32Values[toInt(VehicleApPowerStateReqIndex::ADDITIONAL)]);
    } else {
        SEQ_APLOGI("VHAL -> VHAL: set VehicleProperty(propId: 0x%x(%d))", __func__, __LINE__, propValue.prop, propValue.prop);
    }

    const bool success = OemVehicleHalCommon::setPropertyFromVehicle(propValue);
    if (!success) {
        SEQ_APHLOGE("VHAL <-- VHAL!!: Failed to set VehicleProperty(propId: 0x%x(%d))", __func__, __LINE__, propValue.prop, propValue.prop);
    }
    return success;
}

/**
 * @fn bool OemVehicleHalIpc::setPropertyFromVehicleForStateMachine(const VehiclePropValue& propValue)
 * @brief  Sets the property value from internal state machine.
 * @param  propValue[in] : The property value to set.
 * @return True if successful, false otherwise.
 */
bool OemVehicleHalIpc::setPropertyFromVehicleForStateMachine(const VehiclePropValue& propValue)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool ret = false;

    if ((propValue.prop == toInt(Aosp_VehicleProperty::AP_POWER_STATE_REQ)) &&
                (propValue.value.int32Values[toInt(VehicleApPowerStateReqIndex::STATE)] == toInt(VehicleApPowerStateReq::ON))) {
        reserveApplyPowerPolicy(PowerPolicyId::SYSTEM_ALL_ON);
        ret = true;
    } else {
        ret = setPropertyFromVehicle(propValue);
    }

    return ret;
}

/**
 * @fn bool OemVehicleHalIpc::sendApPowerStateReqFromPolicy(const string& policy)
 * @brief  Send ApPowerStateReq related on the CarPowerPolicy.
 * @param  policy[in] : The CarPowerPolicy related to ApPowerStateReq.
 * @return True if success to set ApPowerStateReq, false otherwise.
 */
bool OemVehicleHalIpc::sendApPowerStateReqFromPolicy(const string& policy)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool ret = false;

    if (policy == PowerPolicyId::SYSTEM_ALL_ON) {
        const VehiclePropValuePtr vehiclePropValuePtr = createApPowerStateReq(VehicleApPowerStateReq::ON);
        if (vehiclePropValuePtr != nullptr) {
            ret = setPropertyFromVehicle(*vehiclePropValuePtr);
        } else {
            APLOGF("[%s](%d) createApPowerStateReq failed!!!", __func__, __LINE__);
        }
    } else {
        APLOGW("[%s](%d) Unexpected policy: %s", __func__, __LINE__, policy.c_str());
    }

    return ret;
}

/**
 * @fn bool OemVehicleHalIpc::isApPowerStateRelatedPowerPolicy(const string& policy)
 * @brief  Check the policy is related to ApPowerSateReq.
 * @param  policy[in] : The CarPowerPolicy id.
 * @return True if the policy is related to ApPowerStateReq, false otherwise.
 */
bool OemVehicleHalIpc::isApPowerStateRelatedPowerPolicy(const string& policy)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool ret = false;

    if (policy == PowerPolicyId::SYSTEM_ALL_ON) {
        ret = true;
    }

    return ret;
}

/**
 * @fn void OemVehicleHalIpc::reserveApplyPowerPolicy(const string& policy)
 * @brief  Reserve to apply CarPowerPolicy from vendor.
 * @param  policy[in] : The CarPowerPolicy to apply.
 */
void OemVehicleHalIpc::reserveApplyPowerPolicy(const string& policy)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const bool shouldRun = mPolicyQueue.empty();

    mPolicyQueue.push(policy);
    printPolicyQueue();

    if (shouldRun) {
        runNextPolicyChange();
    }
}

/**
 * @fn bool OemVehicleHalIpc::applyPowerPolicyIfNeeded(const string& policy)
 * @brief  Apply CarPowerPolicy from vendor if needed.
 * @param  policy[in] : The CarPowerPolicy to apply.
 * @return True if success to apply policy, false otherwise.
 */
bool OemVehicleHalIpc::applyPowerPolicyIfNeeded(const string& policy)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    bool shouldApply = true;

    if (policy == PowerPolicyId::PERSONALIZE_RESULT_END) {
        if (mVhalState->getExpectedStateDisplay() == ExpectedPowerComponentState::ON) {
            shouldApply = false;
        }
    } else if (policy == PowerPolicyId::SOUND_START) {
        if (mVhalState->getExpectedStateMedia() == ExpectedPowerComponentState::OFF) {
            shouldApply = false;
        }
    } else {
        // Added empty else clause to comply with MISRA C++-2008 Rule 6-4-2.
        APLOGD("[%s](%d) Using default policy handling for: %s", __func__, __LINE__, policy.c_str());
    }

    if (shouldApply) {
        (void)applyPowerPolicy(policy);
    } else {
        APLOGI("[%s](%d) No need to apply policy: %s", __func__, __LINE__, policy.c_str());
    }

    return shouldApply;
}

/**
 * @fn void OemVehicleHalIpc::handlePolicyApplyFinished(const string& policy, const bool timeout)
 * @brief  Dequeue current policy changed and run next policy change if reserved.
 * @param  policy[in] : The CarPowerPolicy applied.
 * @param  timeout[in] : Is the policy applied timeout.
 */
void OemVehicleHalIpc::handlePolicyApplyFinished(const string& policy, const bool timeout)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (timeout) {
        APLOGW("[%s](%d) apply policy timeout: %s", __func__, __LINE__, policy.c_str());
    }

    if ((mPolicyQueue.empty() == false) && (mPolicyQueue.front() == policy)) {
        APLOGI("[%s](%d) apply policy finish: %s", __func__, __LINE__, policy.c_str());
        if (!timeout) {
            mMessageHandler->removeMessages(MSG_POWER_POLICY_APPLY_TIMEOUT);
        }
        mPolicyQueue.pop();
        printPolicyQueue();
        runNextPolicyChange();
    } else {
        APLOGD("[%s](%d) this policy is not handed on queue: %s", __func__, __LINE__, policy.c_str());
    }
}

/**
 * @fn void OemVehicleHalIpc::runNextPolicyChange()
 * @brief  Apply next policy if reserved.
 */
void OemVehicleHalIpc::runNextPolicyChange()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    while (!mPolicyQueue.empty()) {
        const string nextPolicy = mPolicyQueue.front();
        bool success = false;
        APLOGI("[%s](%d) run next policy: %s", __func__, __LINE__, nextPolicy.c_str());

        if (isApPowerStateRelatedPowerPolicy(nextPolicy)) {
            success = sendApPowerStateReqFromPolicy(nextPolicy);
        } else {
            success = applyPowerPolicyIfNeeded(nextPolicy);
        }

        if(!success) {
            mPolicyQueue.pop();
            printPolicyQueue();
        } else {
            nsecs_t delay;
            if (isApPowerStateRelatedPowerPolicy(nextPolicy)) {
                delay = POWER_STATE_CHANGE_ON_TIMEOUT;
            } else {
                delay = APPLY_POLICY_TIMEOUT;
            }
            mMessageHandler->sendMessageDelayed(ExtendedMessage{MSG_POWER_POLICY_APPLY_TIMEOUT, nextPolicy}, delay);
            break;
        }
    }
}

/**
 * @fn void OemVehicleHalIpc::printPolicyQueue()
 * @brief  Print menber of the internal policy queue.
 */
void OemVehicleHalIpc::printPolicyQueue() {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mPolicyQueue.empty()) {
        APLOGD("[%s](%d) policy queue is empty", __func__, __LINE__);
    } else {
        std::queue<std::string> temp = mPolicyQueue;
        string policyList = "";
        while (!temp.empty()) {
            policyList.append(" [");
            policyList.append(temp.front());
            policyList.append("]");
            temp.pop();
        }
        APLOGI("[%s](%d) Current policy queue list:%s", __func__, __LINE__, policyList.c_str());
    }
}

/**
 * Send Ending Animation Start Request(PSDCD)
 * @fn void OemVehicleHalIpc::sendEndingAnimationStartRequest()
 * @brief  Send the Ending Animation Start request.
 */
void OemVehicleHalIpc::sendEndingAnimationStartRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    mSysCmmAdapter->requestEndingAnimationStart();
}

/**
 * Send Ending Animation Cancel Request(PSDCD)
 * @fn void OemVehicleHalIpc::sendEndingAnimationCancelRequest()
 * @brief  Send the Ending Animation Cancel request.
 */
void OemVehicleHalIpc::sendEndingAnimationCancelRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    mSysCmmAdapter->requestEndingAnimationCancel();
}

/**
 * Send Ending Animation Start Response(PSDCD)
 * @fn void OemVehicleHalIpc::sendEndingAnimationStartResponse(const int32_t& result)
 * @brief  Send the Ending Animation Start Response.
 * @param  result[in] : Response result.
 */
void OemVehicleHalIpc::sendEndingAnimationStartResponse(const int32_t& result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
  //  mIpcWrapper->sendAnimationStartResponse(result);
}

/**
 * Send Ending Animation Cancel Response(PSDCD)
 * @fn void OemVehicleHalIpc::sendEndingAnimationCancelResponse(const int32_t& result)
 * @brief  Send the Ending Animation Cancel Response.
 * @param  result[in] : Response result.
 */
void OemVehicleHalIpc::sendEndingAnimationCancelResponse(const int32_t& result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
   // mIpcWrapper->sendAnimationCancelResponse(result);
}

/**
 * Send Ending Animation Finish Notify Response(PSDCD)
 * @fn void OemVehicleHalIpc::sendEndingAnimationFinishNtf(int32_t result)
 * @brief  Send the Ending Animation Finish Notify.
 * @param  result[in] : Response result.
 */
void OemVehicleHalIpc::sendEndingAnimationFinishNtf(const int32_t& result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
   // mIpcWrapper->sendAnimationFinishResponse(result);
}

/**
 * @fn void OemVehicleHalIpc::setSysCmmActivationRequest(const bool& active)
 * @brief  Sets the SysCmm activation request.
 * @param  active[in] : Activation status.
 */
void OemVehicleHalIpc::setSysCmmActivationRequest(const bool& active)
{
    APLOGD("[%s](%d) ENTER (active=%d)", __func__, __LINE__, active);

    if (active) {
        // Activation
        mSysCmmAdapter->requestActivationToService();
    } else {
        // Deactivation
        mSysCmmAdapter->requestDeactivationToService();
    }
}

/**
 * @fn void OemVehicleHalIpc::onReceiveDeactivationSuppressionKeepAliveRequest(const int suppressionReason)
 * @brief Handles the keep-alive signal with a specified suppression reason.
 * @param suppressionReason [in] The reason type which indicates the condition under which the keep-alive signal is being sent.
 */
void OemVehicleHalIpc::onReceiveDeactivationSuppressionKeepAliveRequest(const int suppressionReason)
{
    APLOGD("[%s](%d) ENTER (suppressionReason=%d)", __func__, __LINE__, suppressionReason);

    mSysCmmAdapter->onReceiveDeactivationSuppressionKeepAliveRequest(suppressionReason);
}

/**
 * @fn bool OemVehicleHalIpc::acceptStatusChangeRequest(const VendorPowerState& powerState)
 * @brief  powerState StatusChange Request.
 * @param  powerState[in] : Requested Power State.
 * @return True if successful, false otherwise.
 */
bool OemVehicleHalIpc::acceptStatusChangeRequest(const VendorPowerState& powerState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool success = true;

    APLOGI("[%s](%d) StatusChangeRequest: %s(%d) is accepted.", __func__, __LINE__,
            getVendorPowerStateString(powerState).c_str(), powerState);
    if (powerState == VendorPowerState::INVALID) {
        APLOGE("[%s](%d) Invalid power state received", __func__, __LINE__);
        success = false;
    } else {
        mSysCmmAdapter->sendPowerStateChangeRequestToService(powerState);
    }

    return success;
}

/**
 * @fn int OemVehicleHalIpc::sendStatusChangeResponse(const SmIF_Result& result)
 * @brief  Send StatusChange Response to StateManager Client.
 * @param  result[in] : Result of StatusChange Request.
 */
int OemVehicleHalIpc::sendStatusChangeResponse(const SmIF_Result& result)
{
    APLOGD("[%s](%d) ENTER (result=%d)", __func__, __LINE__, result);

    const int ret = mIpcWrapper->sendPowerModeChangeResponse(result);
    // mStatusChangeResponseCount++;
    // if (mStatusChangeResponseCount == 1) {
    //     sendFactoryResetEndNtfToPvm();
    // }

    return ret;
}

/**
 * @fn int OemVehicleHalIpc::sendStartupNotification()
 * @brief  Sends Startup Notification to StateManager Client.
 */
int OemVehicleHalIpc::sendStartupNotification()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    // Send STARTUP NOTIFICATION
    // and start retry timer - send STARTUP NOTIFICATION in loop until STARTUP CONFIRMATION received
    mIpcWrapper->sendStartupNotificationToPVM();

    // Update internal state
    updateStartupState(STARTUP_STATE_STARTUP_NOTIFICATION_SENT);
    mMessageHandler->sendEmptyMessage(MSG_INTERNAL_STARTUP_NOTIFICATION_SENT);

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return IPC_RET_OK;
}

/**
 * @fn void OemVehicleHalIpc::startupTypeConfirmReq()
 * @brief  Sends Startup type confirm.
 */
void OemVehicleHalIpc::startupTypeConfirmReq()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    mMessageHandler->sendEmptyMessage(MSG_INTERNAL_STARTUP_TYPE_REQ);
}

/**
 * @fn void OemVehicleHalIpc::resetStartupSystemProperty()
 * @brief Resets the system properties to their default values.
 */
void OemVehicleHalIpc::resetStartupSystemProperty()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS,          SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_UNKNOWN);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE,          SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_UNKNOWN);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE,              SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS,             SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_UNKNOWN);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING_UNKNOWN);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING_UNKNOWN);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS,          SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_UNKNOWN);
    android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CAR_MODE,                  SYSTEM_PROPERTY_AUTOPF_CAR_MODE_UNKNOWN);
}

/**
 * @fn void OemVehicleHalIpc::initStartupState()
 * @brief  Initialize the state indicating whether it is permissible to send the startup notification.
 */
void OemVehicleHalIpc::initStartupState()
{
    mStartupState = STARTUP_STATE_INIT;
}

/**
 * @fn uint32_t OemVehicleHalIpc::getStartupState() const
 * @brief  Get the state indicating whether it is permissible to send the startup notification.
 * @return The state indicating whether the startup notification can be sent.
 */
uint32_t OemVehicleHalIpc::getStartupState() const
{
    return mStartupState;
}

/**
 * @fn int OemVehicleHalIpc::getLastApPowerStateReport()
 * @brief  Retrieve the last reported AP power state.
 * @return The last reported AP power state, or 0 if the callback is not registered.
 */
int OemVehicleHalIpc::getLastApPowerStateReport() const
{
    return mLastApPowerStateReport;
}

/**
 * @fn std::string OemVehicleHalIpc::getStartupStateBitName(const uint32_t bit)
 * @brief  Retrieves the name of a startup state based on its bit value.
 * @param bit  An integer representing a specific startup state.
 * @return  A string representing the name of the startup state, or "UNKNOWN_STATE" if the bit value is unrecognized.
 */
std::string OemVehicleHalIpc::getStartupStateBitName(const uint32_t bit)  {
    std::string resultStr;
    switch (bit) {
        case STARTUP_STATE_DISP_OFF_READY:
            resultStr = "DISP_OFF_READY";
            break;
        case STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY:
            resultStr = "STARTUP_TYPE_NOTIFY_READY";
            break;
        case STARTUP_STATE_BOOT_COMP_READY:
            resultStr = "BOOT_COMP_READY";
            break;
        case STARTUP_STATE_STARTUP_NOTIFICATION_SENT:
            resultStr = "STARTUP_NOTIFICATION_SENT";
            break;
        case STARTUP_STATE_FOREGROUND_USER_STARTING_READY:
            resultStr = "FOREGROUND_USER_STARTING_READY";
            break;
        default:
            resultStr = "UNKNOWN_STATE";
            break;
    }
    return resultStr;
}

/**
 * @fn std::string OemVehicleHalIpc::getStartupStateNames(const uint32_t currentState)
 * @brief  Generates a string representation of enabled and disabled startup states based on the current state.
 * @param currentState  An integer representing the current state as a bitmask.
 * @return  A string that lists the enabled and disabled startup states separated by "enable[]" and "disable[]".
 */
std::string OemVehicleHalIpc::getStartupStateNames(const uint32_t currentState) const
{
    std::vector<std::string> enableList;
    std::vector<std::string> disableList;

    const uint32_t states[] = {
        STARTUP_STATE_DISP_OFF_READY,
        STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY,
        STARTUP_STATE_BOOT_COMP_READY,
        STARTUP_STATE_STARTUP_NOTIFICATION_SENT,
        STARTUP_STATE_FOREGROUND_USER_STARTING_READY
    };

    for (const uint32_t state : states) {
        if ( (currentState & state) != 0U ) {
            enableList.push_back(getStartupStateBitName(state));
        } else {
            disableList.push_back(getStartupStateBitName(state));
        }
    }

    std::string result = "enable[";
    for (size_t i = 0U; i < enableList.size(); ++i) {
        if (i > 0U) {
            result += " | ";
        }
        result += enableList[i];
    }
    result += "], disable[";
    for (size_t i = 0U; i < disableList.size(); ++i) {
        if (i > 0U) {
            result += " | ";
        }
        result += disableList[i];
    }
    result += "]";

    return result;
}

/**
 * @fn void OemVehicleHalIpc::updateStartupState(const uint32_t& add)
 * @brief  Update the state indicating whether it is permissible to send the startup notification.
 */
void OemVehicleHalIpc::updateStartupState(const uint32_t& add)
{
    mStartupState = mStartupState | add;
}

/**
 * @fn bool EventDispatcher::checkStartupStateMatch(const uint32_t& inputStartupState)
 * @brief  Determine whether all bits of the input StartupState are set to on in the latest StartupState
 * @return  Return true if all bits of the input value are set; otherwise, return false.
 */
bool OemVehicleHalIpc::checkStartupStateMatch(const uint32_t& inputStartupState)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool ret;

    if ( (getStartupState() & inputStartupState) == inputStartupState ) {
        ret = true;
    } else {
        ret = false;
    }
    APLOGI("[%s](%d) %s", __func__, __LINE__, getStartupStateNames(getStartupState()).c_str());

    APLOGD("[%s](%d) EXIT, ret = %d", __func__, __LINE__, ret);
    return ret;
}

/**
 * @fn bool OemVehicleHalIpc::setStartupState(const uint32_t& inputStartupState)
 * @brief  Set the state indicating whether it is permissible to send the startup notification.
 */
void OemVehicleHalIpc::setStartupState(const uint32_t& inputStartupState)
{
    mStartupState = inputStartupState;
}

/**
 * @fn void setGarageModeForceEnabled(const bool garagemode)
 * @brief  Sets the garage mode status.
 * @param  garagemode[in] : Boolean value to set the garage mode status.
 */
void OemVehicleHalIpc::setGarageModeForceEnabled(const bool garagemode)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mIsGarageModeForceEnabled = garagemode;
}

/**
 * @fn bool OemVehicleHalIpc::isGarageModeEnabled()
 * @brief  Get GarageMode status.
 */
bool OemVehicleHalIpc::isGarageModeEnabled()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool ret = false;

    if(mIsGarageModeForceEnabled)
    {
        APLOGW("[%s](%d) GarageMode is the force enabled!", __func__, __LINE__);
        ret = true;
    }
    else
    {
        const string carMode = android::base::GetProperty(SYSTEM_PROPERTY_AUTOPF_CAR_MODE, SYSTEM_PROPERTY_AUTOPF_CAR_MODE_UNKNOWN);

        if (carMode == SYSTEM_PROPERTY_AUTOPF_CAR_MODE_NORMAL)
        {
            const CanPropertyGarageModeResult garageModeValue = getGarageModeData();
            APLOGI("[%s](%d) garageMode is %" PRIu64, __func__, __LINE__, garageModeValue);
            if (garageModeValue == CanPropertyGarageModeResult::ENABLE)
            {
                APLOGD("[%s](%d) garageModeValue is CanPropertyGarageModeResult::ENABLE", __func__, __LINE__);
                ret = true;
            }
            else if (garageModeValue == CanPropertyGarageModeResult::DISABLE)
            {
                APLOGD("[%s](%d) garageModeValue is CanPropertyGarageModeResult::DISABLE", __func__, __LINE__);
            }
            else // CanPropertyGarageModeResult::INVALID
            {
                APLOGD("[%s](%d) garageModeValue is CanPropertyGarageModeResult::INVALID", __func__, __LINE__);
            }
        }
        else if ( (carMode == SYSTEM_PROPERTY_AUTOPF_CAR_MODE_TRANSPORT) || (carMode == SYSTEM_PROPERTY_AUTOPF_CAR_MODE_FACTORY) )
        {
            APLOGD("[%s](%d) carMode is SYSTEM_PROPERTY_AUTOPF_CAR_MODE_TRANSPORT or SYSTEM_PROPERTY_AUTOPF_CAR_MODE_FACTORY", __func__, __LINE__);
        }
        else if (carMode == SYSTEM_PROPERTY_AUTOPF_CAR_MODE_UNKNOWN)
        {
            APLOGD("[%s](%d) carMode is SYSTEM_PROPERTY_AUTOPF_CAR_MODE_UNKNOWN", __func__, __LINE__);
        }
        else
        {
            APLOGE("[%s](%d) CarMode and GarageMode are not a valid combination.", __func__, __LINE__);
        }
        APLOGI("[%s](%d) isGarageModeEnabled is %d, CarMode is %s", __func__, __LINE__, ret, carMode.c_str());
    }
    return ret;
}

/**
 * @fn bool OemVehicleHalIpc::isLastGarageModeEnabled()
 * @brief  Check GarageMode executed last sleep sequence.
 * @return True if GarageMode executed last sleep sequence, otherwise false.
 */
bool OemVehicleHalIpc::isLastGarageModeEnabled() const
{
    ALOGD("[%s](%d)", __func__, __LINE__);
    bool ret = false;
    if ((lastVehicleApShutdownParam == toInt(VehicleApPowerStateShutdownParam::CAN_SLEEP)) ||
            (lastVehicleApShutdownParam == toInt(VehicleApPowerStateShutdownParam::SHUTDOWN_ONLY))) {
        ret = true;
    }

    ALOGD("[%s](%d) ret=%d", __func__, __LINE__, ret);
    return ret;
}

/**
 * @fn bool OemVehicleHalIpc::isOwnedProperty(const int32_t propId)
 * @brief  Checks if the property is owned.
 * @param  propId[in] : The ID of the property to check.
 * @return True if the property is owned, false otherwise.
 */
bool OemVehicleHalIpc::isOwnedProperty(const int32_t propId)
{
    bool isOwned = false;

    // Refers to the value registered by kVehicleProperties.
    // (Owned property MUST be included in kVehicleProperties)
    for (auto& it : kVehiclePropertiesIpc) {
        const VehiclePropConfig cfg = it.config;
        if (cfg.prop == propId) {
            APLOGD("%d is IPC Property", propId);
            isOwned = true;
            break;
        }
    }

    return isOwned;
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(const VehicleApPowerStateReq state, const VehicleApPowerStateShutdownParam param)
 * @brief  Creates a power state request.
 * @param  state[in] : The requested power state.
 * @param  param[in] : The shutdown parameter.
 * @return A pointer to the created power state request.
 */
VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(
        const VehicleApPowerStateReq state, const VehicleApPowerStateShutdownParam param) {
    return createApPowerStateReq(toInt(state), toInt(param));
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(const VehicleApPowerStateReq state)
 * @brief  Creates a power state request.
 * @param  state[in] : The requested power state.
 * @return A pointer to the created power state request.
 */
VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(
        const VehicleApPowerStateReq state) {
    return createApPowerStateReq(toInt(state), 0);
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(const int32_t state, const int32_t param)
 * @brief  Creates a power state request.
 * @param  state[in] : The requested power state.
 * @param  param[in] : The shutdown parameter.
 * @return A pointer to the created power state request.
 */
VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(
        const int32_t state, const int32_t param) {
    return createApPowerStateReq(state, param, true);
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(const int32_t state, const int32_t param, const bool isStore)
 * @brief  Creates a power state request.
 * @param  state[in] : The requested power state.
 * @param  param[in] : The shutdown parameter.
 * @param  isStore[in] : The shutdown parameter.
 * @return A pointer to the created power state request.
 */
VehiclePropValuePtr OemVehicleHalIpc::createApPowerStateReq(
        const int32_t state, const int32_t param, const bool isStore) {
    APLOGD("[%s](%d) state=%d, param=%d", __func__, __LINE__, state, param);
    auto req = getValuePool()->obtain(VehiclePropertyType::INT32_VEC, 2U);
    req->prop = toInt(Aosp_VehicleProperty::AP_POWER_STATE_REQ);
    req->areaId = 0;
    req->timestamp = elapsedRealtimeNano();
    req->status = VehiclePropertyStatus::AVAILABLE;
    req->value.int32Values[toInt(VehicleApPowerStateReqIndex::STATE)] = state;
    req->value.int32Values[toInt(VehicleApPowerStateReqIndex::ADDITIONAL)] = param;

    if (isStore && (state != toInt(VehicleApPowerStateReq::CANCEL_SHUTDOWN))) {
        lastVehicleApShutdownState = state;
        lastVehicleApShutdownParam = param;
    }
    return req;
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::createLastApPowerStateReq(const bool& forceImmediately)
 * @param  forceGarageModeDisable[in] : Force disable the GarageMode.
 * @brief  Retry last power state request.
 * @return A pointer to the created power state request.
 */
VehiclePropValuePtr OemVehicleHalIpc::createLastApPowerStateReq(const bool& forceGarageModeDisable)
{
    APLOGD("[%s](%d) forceGarageModeDisable=%d", __func__, __LINE__, forceGarageModeDisable);
    int32_t apParam;
    VehiclePropValuePtr req;
    if (forceGarageModeDisable) {
        apParam = convertGarageModeToDisabled(lastVehicleApShutdownParam);
    } else {
        apParam = lastVehicleApShutdownParam;
    }
    req = createApPowerStateReq(lastVehicleApShutdownState, apParam, false);
    return req;
}

/**
 * @fn string OemVehicleHalIpc::getApPowerStateReportString(const int32_t value)
 * @brief  Converts VehicleApPowerStateReport value to a string.
 * @param  value[in] : Value of VehicleApPowerStateReport.
 * @return String representation of VehicleApPowerStateReport.
 */
string OemVehicleHalIpc::getApPowerStateReportString(const int32_t value) {
    string ret = "";
    switch (value) {
        case toInt(VehicleApPowerStateReport::WAIT_FOR_VHAL)      : ret = "WAIT_FOR_VHAL"; break;
        case toInt(VehicleApPowerStateReport::DEEP_SLEEP_ENTRY)   : ret = "DEEP_SLEEP_ENTRY"; break;
        case toInt(VehicleApPowerStateReport::DEEP_SLEEP_EXIT)    : ret = "DEEP_SLEEP_EXIT"; break;
        case toInt(VehicleApPowerStateReport::SHUTDOWN_POSTPONE)  : ret = "SHUTDOWN_POSTPONE"; break;
        case toInt(VehicleApPowerStateReport::SHUTDOWN_START)     : ret = "SHUTDOWN_START"; break;
        case toInt(VehicleApPowerStateReport::ON)                 : ret = "ON"; break;
        case toInt(VehicleApPowerStateReport::SHUTDOWN_PREPARE)   : ret = "SHUTDOWN_PREPARE"; break;
        case toInt(VehicleApPowerStateReport::SHUTDOWN_CANCELLED) : ret = "SHUTDOWN_CANCELLED"; break;
        default                                                   : ret = "Unknown"; break;
    }
    return ret;
}

/**
 * @fn string OemVehicleHalIpc::getApPowerStateReqString(const int32_t value)
 * @brief  Converts VehicleApPowerStateReq value to a string.
 * @param  value[in] : Value of VehicleApPowerStateReq.
 * @return String representation of VehicleApPowerStateReq.
 */
string OemVehicleHalIpc::getApPowerStateReqString(const int32_t value) {
    string ret = "";
    switch (value) {
        case toInt(VehicleApPowerStateReq::ON)                : ret = "ON"; break;
        case toInt(VehicleApPowerStateReq::SHUTDOWN_PREPARE)  : ret = "SHUTDOWN_PREPARE"; break;
        case toInt(VehicleApPowerStateReq::CANCEL_SHUTDOWN)   : ret = "CANCEL_SHUTDOWN"; break;
        case toInt(VehicleApPowerStateReq::FINISHED)          : ret = "FINISHED"; break;
        default                                               : ret = "Unknown"; break;
    }
    return ret;
}

/**
 * @fn string OemVehicleHalIpc::getApPowerStateShutdownParamString(const int32_t value)
 * @brief  Converts VehicleApPowerStateShutdownParam value to a string.
 * @param  value[in] : Value of VehicleApPowerStateShutdownParam.
 * @return String representation of VehicleApPowerStateShutdownParam.
 */
string OemVehicleHalIpc::getApPowerStateShutdownParamString(const int32_t value) {
    string ret = "";
    switch (value) {
        case toInt(VehicleApPowerStateShutdownParam::SHUTDOWN_IMMEDIATELY): ret = "SHUTDOWN_IMMEDIATELY"; break;
        case toInt(VehicleApPowerStateShutdownParam::CAN_SLEEP)           : ret = "CAN_SLEEP"; break;
        case toInt(VehicleApPowerStateShutdownParam::SHUTDOWN_ONLY)       : ret = "SHUTDOWN_ONLY"; break;
        case toInt(VehicleApPowerStateShutdownParam::SLEEP_IMMEDIATELY)   : ret = "SLEEP_IMMEDIATELY"; break;
        default                                                           : ret = "Unknown"; break;
    }
    return ret;
}

/**
 * @fn int32_t OemVehicleHalIpc::convertGarageModeToDisabled(const int32_t vehicleApShutdownParam)
 * @brief Converts garage mode shutdown/sleep parameters to immediate shutdown/sleep parameters
 * @param vehicleApShutdownParam[in] Vehicle AP shutdown parameter to convert
 * @return Converted shutdown/sleep parameter value
 *         - SLEEP_IMMEDIATELY if input was CAN_SLEEP
 *         - SHUTDOWN_IMMEDIATELY if input was SHUTDOWN_ONLY
 *         - Original parameter value for other cases
 */
int32_t OemVehicleHalIpc::convertGarageModeToDisabled(const int32_t vehicleApShutdownParam)
{
    APLOGD("[%s](%d)", __func__, __LINE__);
    int32_t apParam;
    if (vehicleApShutdownParam == toInt(VehicleApPowerStateShutdownParam::CAN_SLEEP)) {
        apParam = toInt(VehicleApPowerStateShutdownParam::SLEEP_IMMEDIATELY);
    } else if (vehicleApShutdownParam == toInt(VehicleApPowerStateShutdownParam::SHUTDOWN_ONLY)) {
        apParam = toInt(VehicleApPowerStateShutdownParam::SHUTDOWN_IMMEDIATELY);
    } else {
        apParam = vehicleApShutdownParam;
    }

    APLOGD("[%s](%d) apParam=%d", __func__, __LINE__, apParam);
    return apParam;
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::createRequiredPowerComponentState(const StateId& id)
 * @brief  Update Fake-CarPowerPolicy.
 * @param  id[in] : The state ID.
 * @return A pointer to the created power component state.
 */
VehiclePropValuePtr OemVehicleHalIpc::createRequiredPowerComponentState(
        const StateId& id) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    VehiclePropValuePtr req;
    req = getFakeCarPowerPolicyData();
    if(req == nullptr) {
        APLOGE("[%s](%d) FakeCarPowerPolicy get nullptr!!!!!", __func__, __LINE__);
    } else {
        req->timestamp = elapsedRealtimeNano();
        req->status = VehiclePropertyStatus::AVAILABLE;

        switch (id) {
            case StateId::COLDBOOT_INIT:
            case StateId::COLDBOOT_SMCLIENT_READY:
            case StateId::COLDBOOT_ANDROID_READY:
            case StateId::COLDBOOT_SMCLIENT_ANDROID_READY:
            case StateId::IDLE_DEACTIVATED:
            case StateId::HOTBOOT:
                req->value.int32Values[toInt(PowerComponent::WIFI)]                     = toInt(PowerComponentState::ENABLED);
                break;
            case StateId::CAR_POWER_POLICY_ACC_ON:
                req->value.int32Values[toInt(PowerComponent::AUDIO)]                    = toInt(PowerComponentState::ENABLED);
                break;
            case StateId::CAR_POWER_POLICY_ACC_OFF:
                req->value.int32Values[toInt(PowerComponent::AUDIO)]                    = toInt(PowerComponentState::DISABLED);
                break;
            case StateId::FULL_OPERATION_INIT:
            case StateId::FULL_OPERATION_SYSCMM_READY:
                req->value.int32Values[toInt(PowerComponent::AUDIO)]                    = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::MEDIA)]                    = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::DISPLAY)]                  = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::BLUETOOTH)]                = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::WIFI)]                     = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::CELLULAR)]                 = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::ETHERNET)]                 = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::PROJECTION)]               = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::NFC)]                      = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::INPUT)]                    = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::VOICE_INTERACTION)]        = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::VISUAL_INTERACTION)]       = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::TRUSTED_DEVICE_DETECTION)] = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::LOCATION)]                 = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::MICROPHONE)]               = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::CPU)]                      = toInt(PowerComponentState::ENABLED);
                break;
            case StateId::SLEEP_PREPARE_INIT:
            case StateId::SLEEP_PREPARE_SYSCMM_READY:
                req->value.int32Values[toInt(PowerComponent::AUDIO)]                    = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::MEDIA)]                    = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::DISPLAY)]                  = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::BLUETOOTH)]                = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::WIFI)]                     = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::CELLULAR)]                 = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::ETHERNET)]                 = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::PROJECTION)]               = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::NFC)]                      = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::INPUT)]                    = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::VOICE_INTERACTION)]        = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::VISUAL_INTERACTION)]       = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::TRUSTED_DEVICE_DETECTION)] = toInt(PowerComponentState::ENABLED);
                req->value.int32Values[toInt(PowerComponent::LOCATION)]                 = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::MICROPHONE)]               = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::CPU)]                      = toInt(PowerComponentState::ENABLED);
                break;
            case StateId::SLEEP_PREPARE_SYSCMM_CARSERVICE_READY:
                req->value.int32Values[toInt(PowerComponent::AUDIO)]                    = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::MEDIA)]                    = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::DISPLAY)]                  = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::BLUETOOTH)]                = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::WIFI)]                     = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::CELLULAR)]                 = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::ETHERNET)]                 = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::PROJECTION)]               = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::NFC)]                      = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::INPUT)]                    = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::VOICE_INTERACTION)]        = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::VISUAL_INTERACTION)]       = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::TRUSTED_DEVICE_DETECTION)] = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::LOCATION)]                 = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::MICROPHONE)]               = toInt(PowerComponentState::DISABLED);
                req->value.int32Values[toInt(PowerComponent::CPU)]                      = toInt(PowerComponentState::DISABLED);
                break;
            case StateId::SLEEP_PREPARE_CARSERVICE_READY:
            case StateId::FULL_OPERATION_CARSERVICE_READY:
            case StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY:
            case StateId::IDLE_ACTIVATED:
                /* no action */
                break;
            default:
                APLOGE("[%s] get an irregular value.", __func__);
                break;
        }
    }
    return req;
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::getFakeCarPowerPolicyData()
 * @brief  Retrieves fake car power policy data.
 * @return A pointer to the retrieved power policy data.
 */
VehiclePropValuePtr OemVehicleHalIpc::getFakeCarPowerPolicyData()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    // VENDOR_REQUIRED_POWER_COMPONENT_STATES is gone — its propId collided with
    // HONDA_HVAC_FAN_SPEED and Honda's property took precedence (DefaultConfigIpc.h).
    // Reading 0x21410100 now returns fan speed, a one-element vector the caller
    // would index up to PowerComponent::NUM. Return nullptr, which
    // createRequiredPowerComponentState() already handles.
    APLOGW("[%s](%d) Fake-CarPowerPolicy is disabled: VENDOR_REQUIRED_POWER_COMPONENT_STATES "
           "was dropped (propId collision with HONDA_HVAC_FAN_SPEED)", __func__, __LINE__);
    return nullptr;
}

/**
 * @fn VehiclePropValuePtr OemVehicleHalIpc::getGarageModeData()
 * @brief  Retrieves garage mode data from CAN.
 * @return A pointer to the retrieved garage mode data.
 */
CanPropertyGarageModeResult OemVehicleHalIpc::getGarageModeData()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    CanPropertyGarageModeResult garageModeResult = CanPropertyGarageModeResult::INVALID;
    VehiclePropValue v;
    v.prop = toInt(Pana_VehicleProperty::GARAGEMODE_FLG_PCM_AC_INFO);
    v.areaId = 0;
    StatusCode status;
    const VehiclePropValuePtr vPtr = get(v, &status);
    if(status != StatusCode::OK){
        APLOGW("[%s](%d) VehiclePropValuePtr get NOK", __func__, __LINE__);
    } else if ( vPtr->value.stringValue.empty() == true ) {
        APLOGE("[%s](%d) garageMode is empty.", __func__, __LINE__);
    } else if (isCanInterrupted()) {
        APLOGW("[%s](%d) CAN is interrupted", __func__, __LINE__);
        garageModeResult = CanPropertyGarageModeResult::DISABLE;
    } else {
        const uint64_t garageModeValue = stoull(vPtr->value.stringValue);
        if(garageModeValue == static_cast<uint64_t>(CanPropertyGarageModeResult::ENABLE)){
            APLOGD("[%s](%d) GARAGEMODE_FLG_PCM_AC_INFO is CAN_PROPERTY_GARAGE_MODE_ENABLE", __func__, __LINE__);
            garageModeResult = CanPropertyGarageModeResult::ENABLE;
        }
        else if (garageModeValue == static_cast<uint64_t>(CanPropertyGarageModeResult::DISABLE))
        {
            APLOGD("[%s](%d) GARAGEMODE_FLG_PCM_AC_INFO is CAN_PROPERTY_GARAGE_MODE_DISABLE", __func__, __LINE__);
            garageModeResult = CanPropertyGarageModeResult::DISABLE;
        }
        else
        {
            APLOGE("[%s](%d) The correct value could not be retrieved from VehicleProperty.", __func__, __LINE__);
        }
    }

    return garageModeResult;
}

/**
 * @fn void OemVehicleHalIpc::initDataResetResRcvState()
 * @brief  init data reset response received status.
 */
void OemVehicleHalIpc::initDataResetResRcvState()
{
    mDataResetResRcvState = DATA_RESET_RES_RCV_NONE;
}

/**
 * @fn int OemVehicleHalIpc::getDataResetResRcvState()
 * @brief  Get data reset response received status.
 * @return data reset response received status.
 */
uint32_t OemVehicleHalIpc::getDataResetResRcvState() const
{
    return mDataResetResRcvState;
}

/**
 * @fn void OemVehicleHalIpc::updateDataResetResRcvState()
 * @brief  Update data reset response received status.
 */
void OemVehicleHalIpc::updateDataResetResRcvState(const uint32_t add)
{
    mDataResetResRcvState = mDataResetResRcvState | add;
}

/**
 * @fn bool OemVehicleHalIpc::isDataResetResRcvComplete()
 * @brief  Judge all data reset response has been received or not.
 * @return True: all data reset response has been received.
 */
bool OemVehicleHalIpc::isDataResetResRcvComplete() const
{
    if (DATA_RESET_RES_RCV_ALL == getDataResetResRcvState()) {
        return true;
    } else {
        return false;
    }
}

/**
 * @fn bool OemVehicleHalIpc::isAndroidBootCompleted()
 * @brief  Judge android is boot completed or not.
 * @return True: android is boot completed.
 */
bool OemVehicleHalIpc::isAndroidBootCompleted() const
{
    if ((StateId::COLDBOOT_ANDROID_READY == mVhalState->getStateId()) ||
        (StateId::COLDBOOT_SMCLIENT_ANDROID_READY == mVhalState->getStateId()) ||
        (StateId::IDLE_DEACTIVATED == mVhalState->getStateId())) {
        return true;
    } else {
        return false;
    }
}

/**
 * @fn int OemVehicleHalIpc::sendFactoryResetEndNtfToPvm()
 * @brief  Sends Factory Reset End Notify to PVM.
 */
void OemVehicleHalIpc::sendFactoryResetEndNtfToPvm()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_FACTORY_RESET == android::base::GetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN)) {
        /***************************iveksler commenting out the whole thing because of IpcWrapper *
        const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mIpcWrapper->readDataResetType());
        if ((SysCmmSystemClearType::FACTORY_AFTER_RECOVERY_MODE == type) ||
            (SysCmmSystemClearType::DIAG_AFTER_RECOVERY_MODE == type)) {
            APLOGI("After RecoveryMode, send FactoryReset End Notify to PVM.");
            (void)mIpcWrapper->sendFactoryResetEndNtfToPvm();
            (void)mIpcWrapper->initDataResetType();
            (void)android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_NORMAL);
            APLOGI("Update ResetTypeSysProp: %s ", SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_NORMAL.c_str());
        }
        ************************************************************************************************/    
    }
}

/**
 * @fn int OemVehicleHalIpc::sendResetReqToPvm()
 * @param reason [in] Reason of reset request.
 * @param type [in] Type of reset request.
 * @brief  Sends Reset Request to PVM.
 */
void OemVehicleHalIpc::sendResetReqToPvm(const int32_t reason, const int32_t type)
{
    APLOGD("[%s](%d) ENTER [reason = (%d)][type = (%d)]", __func__, __LINE__, reason, type);

   // (void)mIpcWrapper->sendResetReqToPvm(reason, type);
}

/**
 * @fn int OemVehicleHalIpc::readDataResetType()
 * @brief Read data reset type.
 * @return Success: data reset type, else SysCmmSystemClearType::INVALID.
 */
int OemVehicleHalIpc::readDataResetType()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

   // return mIpcWrapper->readDataResetType();
   return 0; // iveksler: commented out IpcWrapper ref.
}

/**
 * @fn int IpcWrapper::sendDataResetPrepareReqToPvm(const int type)
 * @brief  Sends DataReset Prepare Request to PVM.
 * @param type [in] Type of data reset.
 * System clear type : 0: FACTORY 1:DIAG 2:USER_DATA
 */
void OemVehicleHalIpc::sendDataResetPrepareReqToPvm(const int type)
{
    APLOGD("[%s](%d) ENTER [type = (%d)]", __func__, __LINE__, type);
    const ExtendedMessage timeout_message = ExtendedMessage{MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT, IPC_RET_NG, type};
    switch (mRetryManager->getRetryStatus(MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ, DEFAULT_MAX_RETRY_TIMES)) {
        case RETRY_DISABLE:
          //  (void)mIpcWrapper->sendDataResetPrepareReqToPvm(type);
            break;
        case RETRY_ENABLE:
        {
            mRetryManager->updateRetryTimes(MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ);
            const ExtendedMessage retry_message = ExtendedMessage{MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ, type, 0};
            if (false/*IPC_RET_OK != mIpcWrapper->sendDataResetPrepareReqToPvm(type)*/) {
                mMessageHandler->sendMessage(retry_message);
            } else {
                mRetryManager->startResponseMonitoring(retry_message, timeout_message);
            }
            break;
        }
        [[fallthrough]];
        case RETRY_REACH_MAX_TIMES:
            mMessageHandler->sendMessage(timeout_message);
            APLOGE("[%s](%d) retry sendDataResetPrepareReqToPvm failed", __func__, __LINE__);
            break;
        default:
            break;  //do nothing
    }
}

/**
 * @fn int OemVehicleHalIpc::sendDataResetStartReqToPvm()
 * @brief Sends DataReset Request start to PVM.
 */
void OemVehicleHalIpc::sendDataResetStartReqToPvm()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const ExtendedMessage timeout_message = ExtendedMessage{MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT, IPC_RET_NG, 0};
    switch (mRetryManager->getRetryStatus(MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ, DEFAULT_MAX_RETRY_TIMES)) {
        case RETRY_DISABLE:
           // (void)mIpcWrapper->sendDataResetStartReqToPvm();
            break;
        case RETRY_ENABLE:
        {
            mRetryManager->updateRetryTimes(MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ);
            const ExtendedMessage retry_message = ExtendedMessage{MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ};
            if (false/*IPC_RET_OK != mIpcWrapper->sendDataResetStartReqToPvm()*/) {
                mMessageHandler->sendMessage(retry_message);
            } else {
                mRetryManager->startResponseMonitoring(retry_message, timeout_message);
            }
            break;
        }
        [[fallthrough]];
        case RETRY_REACH_MAX_TIMES:
            mMessageHandler->sendMessage(timeout_message);
            APLOGE("[%s](%d) retry sendDataResetStartReqToPvm failed", __func__, __LINE__);
            break;
        default:
            break;  //do nothing
    }
}

/**
 * @fn int OemVehicleHalIpc::sendDataResetCompleteReqToPvm()
 * @brief Sends DataReset Request complete to PVM.
 */
void OemVehicleHalIpc::sendDataResetCompleteReqToPvm()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const ExtendedMessage timeout_message = ExtendedMessage{MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT, IPC_RET_NG, 0};
    switch (mRetryManager->getRetryStatus(MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ, DEFAULT_MAX_RETRY_TIMES)) {
        case RETRY_DISABLE:
          //  (void)mIpcWrapper->sendDataResetCompleteReqToPvm();
            break;
        case RETRY_ENABLE:
        {
            mRetryManager->updateRetryTimes(MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ);
            const ExtendedMessage retry_message = ExtendedMessage{MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ};
            if (false/*IPC_RET_OK != mIpcWrapper->sendDataResetCompleteReqToPvm()*/) {
                mMessageHandler->sendMessage(retry_message);
            } else {
                mRetryManager->startResponseMonitoring(retry_message, timeout_message);
            }
            break;
        }
        [[fallthrough]];
        case RETRY_REACH_MAX_TIMES:
            mMessageHandler->sendMessage(timeout_message);
            APLOGE("[%s](%d) retry sendDataResetCompleteReqToPvm failed", __func__, __LINE__);
            break;
        default:
            break;  //do nothing
    }
}

/**
 * @fn void OemVehicleHalIpc::sendDataResetPrepareReqToSys()
 * @brief data reset prepare request to sys
 */
void OemVehicleHalIpc::sendDataResetPrepareReqToSys()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const ExtendedMessage timeout_message = ExtendedMessage{MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT, IPC_RET_NG, 0/* mIpcWrapper->readDataResetType() */};
    switch (mRetryManager->getRetryStatus(MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ, DEFAULT_MAX_RETRY_TIMES)) {
        case RETRY_DISABLE:
           // (void)mIpcWrapper->sendDataResetPrepareReqToSys();
            break;
        case RETRY_ENABLE:
        {
            mRetryManager->updateRetryTimes(MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ);
            const ExtendedMessage retry_message = ExtendedMessage{MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ};
            if (false/*IPC_RET_OK != mIpcWrapper->sendDataResetPrepareReqToSys()*/) {
                mMessageHandler->sendMessage(retry_message);
            } else {
                mRetryManager->startResponseMonitoring(retry_message, timeout_message);
            }
            break;
        }
        [[fallthrough]];
        case RETRY_REACH_MAX_TIMES:
            mMessageHandler->sendMessage(timeout_message);
            APLOGE("[%s](%d) retry sendDataResetPrepareReqToSys failed", __func__, __LINE__);
            break;
        default:
            break;  //do nothing
    }
}

/**
 * @fn int OemVehicleHalIpc::sendDataResetStartReqToSys()
 * @brief Sends DataReset Request start to SYS.
 */
void OemVehicleHalIpc::sendDataResetStartReqToSys()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const ExtendedMessage timeout_message = ExtendedMessage{MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT, IPC_RET_NG, 0};
    const ExtendedMessage retry_message = ExtendedMessage{MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ};
    switch (mRetryManager->getRetryStatus(MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ, DEFAULT_MAX_RETRY_TIMES)) {
        case RETRY_DISABLE:
           // (void)mIpcWrapper->sendDataResetStartReqToSys();
            break;
        case RETRY_ENABLE:
        {
            mRetryManager->updateRetryTimes(MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ);
            if (false/*IPC_RET_OK != mIpcWrapper->sendDataResetStartReqToSys()*/) {
            if (false/*IPC_RET_OK != mIpcWrapper->sendDataResetStartReqToSys()*/) {
                mMessageHandler->sendMessage(retry_message);
            } else {
                mRetryManager->startResponseMonitoring(retry_message, timeout_message);
            }
            break;
            }
        // TODO: Check for potential bug; RETRY_ENABLE {} contains RETRY_REACH_MAX_TIMES and default
        [[fallthrough]];
        case RETRY_REACH_MAX_TIMES:
            mMessageHandler->sendMessage(timeout_message);
            APLOGE("[%s](%d) retry sendDataResetStartReqToSys failed", __func__, __LINE__);
            break;
        default:
            break;  //do nothing
        }
    }    
}

/**
 * @fn int OemVehicleHalIpc::sendDataResetCompleteReqToSys()
 * @brief Sends DataReset Request complete to Sys.
 */
void OemVehicleHalIpc::sendDataResetCompleteReqToSys()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const ExtendedMessage timeout_message = ExtendedMessage{MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT, IPC_RET_NG, 0};
    switch (mRetryManager->getRetryStatus(MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ, DEFAULT_MAX_RETRY_TIMES)) {
        case RETRY_DISABLE:
           // (void)mIpcWrapper->sendDataResetCompleteReqToSys();
            break;
        case RETRY_ENABLE:
        {
            mRetryManager->updateRetryTimes(MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ);
            const ExtendedMessage retry_message = ExtendedMessage{MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ};
          if (false/*IPC_RET_OK != mIpcWrapper->sendDataResetCompleteReqToSys()*/) {
                mMessageHandler->sendMessage(retry_message);
            } else {
                mRetryManager->startResponseMonitoring(retry_message, timeout_message);
            }
            break;
        }
        [[fallthrough]];
        case RETRY_REACH_MAX_TIMES:
            mMessageHandler->sendMessage(timeout_message);
            APLOGE("[%s](%d) retry sendDataResetCompleteReqToSys failed", __func__, __LINE__);
            break;
        default:
            break;  //do nothing
    }
}

/**
 * @fn void OemVehicleHalIpc::sendDataResetPrepareResponse(const int32_t result, const int32_t type)
 * @brief Sends a response to the system for the specified data reset request.
 * @param result [in] The result of the data reset request processing as an integer.
 * @param type [in] The type of the data reset request processing as an integer.
 */
void OemVehicleHalIpc::sendDataResetPrepareResponse(const int32_t result, const int32_t type)
{
    APLOGD("[%s](%d) ENTER [result = (%d)], [type = (%d)]", __func__, __LINE__, result, type);

    mSysCmmAdapter->sendDataResetPrepareResponseToService(result, type);
}

/**
 * @fn void OemVehicleHalIpc::sendDataResetPrepareComplete(const int32_t result, const int32_t type)
 * @brief Sends complete notify of reset prepare request.
 * @param result [in] The result of the data reset prepare complete processing as an integer.
 * @param type [in] The type of the data reset prepare complete processing as an integer.
 */
void OemVehicleHalIpc::sendDataResetPrepareComplete(const int32_t result, const int32_t type)
{
    APLOGD("[%s](%d) ENTER [result = (%d)], [type = (%d)]", __func__, __LINE__, result, type);

    mSysCmmAdapter->sendDataResetPrepareCompleteToService(result, type);
}

/**
 * @fn void OemVehicleHalIpc::sendFactoryResetRequest()
 * @brief send factory reset request
 */
void OemVehicleHalIpc::sendFactoryResetRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mSysCmmAdapter->sendFactoryResetRequestToService();
}

/**
 * @fn bool OemVehicleHalIpc::dump(const hidl_handle& handle, const hidl_vec<hidl_string>& options)
 * @brief  Dumps the current state of the vehicle HAL IPC.
 * @param  handle[in] : The handle to the IPC.
 * @param  options[in] : The options for the dump command.
 * @return True if the dump was successful.
 */
bool OemVehicleHalIpc::dump(const int& handle, const std::vector<std::string>& options) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const bool ret = true;

    if (options.size() > 0U) {
        const int fd = handle;
        (void)fd;
        if (options[0] == "--help") {
            cmdHelp(fd);
            // Include caller's help options
        } else if ( (options[0] == "ipc") && (options.size() >= 2U) ) {
            if (options[1] == "--status-change-req") {
                (void)dprintf(fd, "Force receive Power Mode Change Request from DomainManager.\n");
                if (options[2] == "idle") {
                    (void)dprintf(fd, "  power_mode: Idle.\n");
                    mIpcWrapper->exec_cbfunc_StatusChange_Req(SS::GVM_PowerMode::eIdle, SS::PowerModeChangeReason::eInvalid);
                } else if (options[2] == "fulloperation") {
                    (void)dprintf(fd, "  power_mode: Full Operation.\n");
                   mIpcWrapper->exec_cbfunc_StatusChange_Req(SS::GVM_PowerMode::eFullOperation, SS::PowerModeChangeReason::eInvalid);
                } else if (options[2] == "suspend") {
                    (void)dprintf(fd, "  power_mode: Suspend.\n");
                    mIpcWrapper->exec_cbfunc_StatusChange_Req(SS::GVM_PowerMode::eSuspendToRam, SS::PowerModeChangeReason::eInvalid);
                } else if (options[2] == "deepsleep") {
                    (void)dprintf(fd, "  power_mode: Deep Sleep.\n");
                    mIpcWrapper->exec_cbfunc_StatusChange_Req(SS::GVM_PowerMode::eDeepSleep, SS::PowerModeChangeReason::eInvalid);
                } else if (options[2] == "forcesleep") {
                    (void)dprintf(fd, "  power_mode: Force Sleep.\n");
                    mIpcWrapper->exec_cbfunc_StatusChange_Req(SS::GVM_PowerMode::eDeepSleep, SS::PowerModeChangeReason::eSafeState_5);
                } else if (options[2] == "unknown") {
                    (void)dprintf(fd, "  power_mode: Unknown.\n");
                    mIpcWrapper->exec_cbfunc_StatusChange_Req(SS::GVM_PowerMode::eInvalid, SS::PowerModeChangeReason::eInvalid);
                } else {
                    (void)dprintf(fd, "Invalid argument.\n");
                }
            } else if (options[1] == "--init-comp") {
                (void)dprintf(fd, "Force exec cbfunc_init_complete.\n");
                mIpcWrapper->exec_cbfunc_init_complete();
            } else if (options[1] == "--startup-confirm") {
                (void)dprintf(fd, "Force exec cbfunc_startup_confirmation.\n");
               mIpcWrapper->exec_cbfunc_startup_confirmation();
            } else if (options[1] == "--resume-reservation") {
                (void)dprintf(fd, "Force exec cbfunc_resume_reservation.\n");
               mIpcWrapper->exec_cbfunc_resume_reservation();
            } else if (options[1] == "--shutdown-req") {
                (void)dprintf(fd, "Force exec cbfunc_shutdown_req.\n");
               mIpcWrapper->exec_cbfunc_shutdown_req();
            } else if (options[1] == "--suspend-req") {
                (void)dprintf(fd, "Force exec cbfunc_suspend_req.\n");
               mIpcWrapper->exec_cbfunc_suspend_req();
            } else if (options[1] == "--acc-on") {
                (void)dprintf(fd, "Force notify ACC ON.\n");
               mIpcWrapper->force_notify_acc_status(true);
            } else if (options[1] == "--acc-off") {
                (void)dprintf(fd, "Force notify ACC OFF.\n");
               mIpcWrapper->force_notify_acc_status(false);
            } else if (options[1] == "--acc-off-ig-off") {
                (void)dprintf(fd, "Force notify ACC OFF, IG OFF.\n");
               mIpcWrapper->force_notify_acc_ig_status(0);
            } else if (options[1] == "--acc-on-ig-off") {
                (void)dprintf(fd, "Force notify ACC ON, IG OFF.\n");
               mIpcWrapper->force_notify_acc_ig_status(1);
            } else if (options[1] == "--acc-on-ig-on") {
                (void)dprintf(fd, "Force notify ACC ON, IG ON.\n");
               mIpcWrapper->force_notify_acc_ig_status(2);
            } else if (options[1] == "--acc-ig-invalid-param") {
                (void)dprintf(fd, "Force notify ACC IG INVALID PARAM.\n");
               mIpcWrapper->force_notify_acc_ig_status(-1);
            } else if (options[1] == "--invalid-opc") {
                (void)dprintf(fd, "Force notify INVALID OPC.\n");
               mIpcWrapper->force_notify_invalid_opc();
            } else if (options[1] == "--set-debug-sequence-mode") {
                if (options[2] == "enable") {
                   mIpcWrapper->setDebugSequenceMode(true);
                    (void)dprintf(fd, "debug sequence mode is enabled\n");
                } else if (options[2] == "disable") {
                   mIpcWrapper->setDebugSequenceMode(false);
                    (void)dprintf(fd, "debug sequence mode is disable\n");
                } else {
                    (void)dprintf(fd, "Invalid argument.\n");
                }
            } else if (options[1] == "--get-debug-sequence-mode") {
                (void)dprintf(fd, "--get-debug-sequence-mode result: %s\n", 0/*mIpcWrapper->getDebugSequenceMode()*/ ? "enable debug sequence mode" : "disable debug sequence mode");
            } else if ( (options[1] == "--keepalive") && (options.size() >= 1U) ) {
                if ( (options[2] == "send") && (options.size() >= 3U) ) {
                    (void)dprintf(fd, "keepalive sending.\n");
                    bool keepScreen = true;
                    if ( (options.size() == 5U) && (options[4] == "false") ) {
                        keepScreen = false;
                    }
                    /********************** iveksler: some kind of debuf output through IPC, commenting out IpcWrapper reference */
                   // mIpcWrapper->exec_cbfunc_deactivation_suppression_keep_alive_notification(std::stoi(options[3].c_str()), keepScreen);
                } else {
                    (void)dprintf(fd, "Invalid argument.\n");
                }
            } else if (options[1] == "--sync") {
                (void)dprintf(fd, "Execute kernel sync.\n");
               mIpcWrapper->exec_shutdownNoticeSync();
            } else {
                (void)dprintf(fd, "Invalid argument.\n");
            }
        } else if ( (options[0] == "debug") && (options.size() >= 2U) ) {
            if (options[1] == "--get") {
                (void)dprintf(fd, "debug: %s\n", isIpcDebugEnable() ? "true" : "false");
            } else if (options[1] == "--set") {
                if (options[2] == "true") {
                    setIpcDebugEnable(true);
                    (void)dprintf(fd, "debug is enabled\n");
                } else if (options[2] == "false") {
                    setIpcDebugEnable(false);
                    (void)dprintf(fd, "debug is disabled\n");
                } else {
                    (void)dprintf(fd, "Invalid argument.\n");
                }
            } else {
                (void)dprintf(fd, "Invalid argument.\n");
            }
        } else if ( (options[0] == "vhalstate") && (options.size() >= 2U) ) {
            if (options[1] == "--get") {
                (void)dprintf(fd, "VhalState: %s\n",
                    State::getStateName(mVhalState->getStateId()).c_str());
            } else if ( (options[1] == "--set") && (options.size() >= 3U) ) {
                (void)dprintf(fd, "set VhalState to %s\n",
                        State::getStateName(static_cast<StateId>(std::stoi(options[2].c_str()))).c_str());
                updateVhalState(State::getState(static_cast<StateId>(std::stoi(options[2].c_str()))));
            } else {
                (void)dprintf(fd, "Invalid argument.\n");
            }
        } else if ( (options[0] == "handler") && (options.size() >= 2U) ) {
            if ( (options[1] == "--sendMessage") && (options.size() >= 3U) ) {
                (void)dprintf(fd, "Send message to handler.\n");
                const int what = stoi(options[2]);
                mMessageHandler->sendEmptyMessage(what);
            } else if ( (options[1] == "--sendMessageDelayed") && (options.size() >= 4U) ) {
                (void)dprintf(fd, "Send delay message to handler.\n");
                const nsecs_t delay = stol(options[2]);
                const int what = stoi(options[3]);
                mMessageHandler->sendMessageDelayed(mMessageHandler->obtainMessage(what), delay);
            } else if ( (options[1] == "--removeMessages") && (options.size() >= 3U )) {
                (void)dprintf(fd, "Remove message from handler.\n");
                const int what = stoi(options[2]);
                mMessageHandler->removeMessages(what);
            } else if ( (options[1] == "--hasMessages") && (options.size() >= 3U) ) {
                const int what = stoi(options[2]);
                const bool result = mMessageHandler->hasMessages(what);
                if (result) {
                    (void)dprintf(fd, "message is in message store.\n");
                } else {
                    (void)dprintf(fd, "message is NOT in message store.\n");
                }
            } else {
                (void)dprintf(fd, "Invalid argument.\n");
            }
        } else if ( (options[0] == "--pcstates") && (options.size() >= 3U) ) {
            setVendorRequiredPowerComponentStates(options[1].c_str(), options[2].c_str());
            (void)dprintf(fd, "updated.\n");
            (void)dprintf(fd, "  target power component: %s.\n", options[1].c_str());
            (void)dprintf(fd, "  target state: %s.\n", options[2].c_str());
        } else if ( (options[0] == "applyCarPowerPolicy") && (options.size() >= 2U) ) {
            (void)dprintf(fd, "Exec applyCarPowerPolicy\n");
            (void)OemVehicleHalIpc::applyPowerPolicy(options[1].c_str());
        } else if ( (options[0] == "reserveApplyCarPowerPolicy") && (options.size() >= 2U) ) {
            (void)dprintf(fd, "Exec reserveApplyCarPowerPolicy\n");
            OemVehicleHalIpc::reserveApplyPowerPolicy(options[1].c_str());
        } else if ( (options[0] == "setCarPowerPolicyGroup") && (options.size() >= 2U) ) {
            (void)dprintf(fd, "Exec setCarPowerPolicyGroup\n");
            (void)OemVehicleHalIpc::setPowerPolicyGroup(options[1].c_str());
        } else if ( (options[0] == "printDeactivationSuppressionList") && (options.size() >= 1U) ) {
            (void)dprintf(fd, "Print current suppression reasons\n");
            (void)dprintf(fd, "[suppressionReason, isKeepScreen]\n");
            for (auto i = mDeactivationSuppressionReasonList.begin(); i != mDeactivationSuppressionReasonList.end(); i++) {
                (void)dprintf(fd, "%d, %s\n", i->suppressionReason, i->isKeepScreen ? "true" : "false");
            }
        } else if ( (options[0] == "garagemode") && (options.size() >= 2U) ) {
            // "--set-default" is an old command, but for compatibility reasons, it accepts the same behavior as "--set-force-enable".
            if ( ((options[1] == "--set-default") || (options[1] == "--set-force-enable")) && (options.size() >= 3U) ) {
                if (options[2] == "enable") {
                    setGarageModeForceEnabled(true);
                } else if (options[2] == "disable") {
                    setGarageModeForceEnabled(false);
                } else {
                    (void)dprintf(fd, "Invalid argument.\n");
                }
                (void)dprintf(fd, "Update Garage Mode Force Enabled: %s\n", mIsGarageModeForceEnabled ? "true" : "false");
            } else if (options[1] == "--get-force-enable") {
                (void)dprintf(fd, "Get Garage Mode Force Enabled: %s\n", mIsGarageModeForceEnabled ? "true" : "false");
            } else if (options[1] == "--get") {
                (void)dprintf(fd, "Current Garage Mode : %s\n", isGarageModeEnabled() ? "true" : "false");
            } else {
                (void)dprintf(fd, "Invalid argument.\n");
            }
        } else if (options[0] == "internal") {
            if (options[1] == "--get-mStartupState") {
                (void)dprintf(fd, "mStartupState: %s\n", getStartupStateNames(getStartupState()).c_str());
            } else {
                (void)dprintf(fd, "Invalid argument.\n");
            }
        } else {
            (void)dprintf(fd, "Invalid option: %s\n", options[0].c_str());
        }
    }
    return ret;
}

/**
 * @fn void OemVehicleHalIpc::cmdHelp(const int fd) const
 * @brief  Prints the help message for command usage.
 * @param  fd[in] : The file descriptor to print the help message to.
 */
void OemVehicleHalIpc::cmdHelp(const int fd) const {
    dprintf(fd, "Usage: \n\n");

    dprintf(fd,
        "vhalstate\n"
        "   control internal state of HAL.\n"
        "\n"
        "  OPTIONS:\n"
        "  --get\n"
        "       get current internal state of HAL.\n"
        "  --set <StateId>\n"
        "       set internal state of HAL to specify id.\n"
        "\n");

    dprintf(fd,
        "debug <OPTIONS>\n"
        "  control debug setting.\n"
        "\n"
        "  OPTIONS:\n"
        "  --set <true|false>\n"
        "       set debug setting ON/OFF\n"
        "  --get\n"
        "       get current debug setting\n"
        "\n");

    dprintf(fd,
        "ipc <OPTIONS>\n"
        "  emulate callback from lower layer component of IPC (for debug use only!)\n"
        "\n"
        "  OPTIONS:\n"
        "  --status-change-req <idle|fulloperation|suspend|deepsleep|unknown>\n"
        "       emulate cbfunc_StatusChange_Req from SM Client\n"
        "  --init-comp\n"
        "       emulate cbfunc_init_complete from SM Client\n"
        "  --startup-confirm\n"
        "       emulate cbfunc_startup_confirmation from SM Client\n"
        "  --resume-reservation\n"
        "       emulate cbfunc_resume_reservation from SM Client\n"
        "  --shutdown-req\n"
        "       emulate cbfunc_shutdown_req from SM Client\n"
        "  --suspend-req\n"
        "       emulate cbfunc_suspend_req from SM Client\n"
        "  --acc-on\n"
        "       emulate ACC status notification (ON)\n"
        "  --acc-off\n"
        "       emulate ACC status notification (OFF)\n"
        "  --acc-off-ig-off\n"
        "       emulate ACC and IG status notification (ACC:OFF, IG:OFF)\n"
        "  --acc-on-ig-off\n"
        "       emulate ACC and IG status notification (ACC:ON, IG:OFF)\n"
        "  --acc-on-ig-on\n"
        "       emulate ACC and IG status notification (ACC:ON, IG:ON)\n"
        "  --acc-ig-invalid-param\n"
        "       emulate INVALID Data on ACC and IG status notification\n"
        "  --acc-ig-invalid-length\n"
        "       emulate INVALID length on ACC and IG status notification\n"
        "  --invalid-opc\n"
        "       emulate INVALID OPC notification\n"
        "  --keepalive send <INTEGER> <OPTION-BOOL>\n"
        "       emulate the KeepAlive event for the value of INTEGER.\n"
        "           OPTIONS-BOOL:\n"
        "             true\n"
        "                  This value can be omitted because it is optional. If omitted, it will default to true.\n"
        "                  Additionally, if an out-of-specification value is set for the fourth argument, it will be set to true.\n"
        "             false\n"
        "                  To turn off the keepScreen flag, please set it to false.\n"
        "  --set-debug-sequence-mode <enable|disable>\n"
        "       control debug sequence mode\n"
        "           OPTIONS:\n"
        "             enable\n"
        "                  enable debug sequence mode\n"
        "                  By executing this command, it will stop communicating with the lower layers.\n"
        "                  This is an approach to prevent sending unintended commands to the lower layers.\n"
        "             disable\n"
        "                  disable debug sequence mode.\n"
        "  --get-debug-sequence-mode\n"
        "       get debug sequence mode status\n"
        "  --sync\n"
        "       Emulate the Sync command in kernel\n"
        "\n");

    dprintf(fd,
        "handler <OPTIONS>\n"
        "  debug the message handler of HAL. (for debug use only!)\n"
        "\n"
        "  OPTIONS:\n"
        "  --sendMessage <MESSAGE_ID>\n"
        "       send massage to message handler\n"
        "  --sendMessageDelayed <DELAY> <MESSAGE_ID>\n"
        "       send massage to message handler with delay\n"
        "  --removeMessages <MESSAGE_ID>\n"
        "       remove massage from message queue\n"
        "  --hasMessages <MESSAGE_ID>\n"
        "       check whether the massage is in message queue\n"
        "\n");

    dprintf(fd,
        "--pcstates <VALUE1> <VALUE2>\n"
        "   DISABLED. VENDOR_REQUIRED_POWER_COMPONENT_STATES was dropped;\n"
        "   its propId collided with HONDA_HVAC_FAN_SPEED.\n"
        "   VELUE1: Power component ID, \n"
        "       Based on {android-root}/vendor/panasonic/interfaces/automotive/vehicle/1.0/types.hal PowerComponent.\n"
        "   VALUE2: Power Component State(Substitution of CarPowerPolicy), \n"
        "       Based on {android-root}/vendor/panasonic/interfaces/automotive/vehicle/1.0/types.hal PowerComponentState.\n"
        "\n");

    dprintf(fd,
        "--applyCarPowerPolicy <POLICY_ID>\n"
        "   Applies the given power policy. (for debug use only!)\n"
        "   POLICY_ID: Power Policy ID defined in Car Power Policy Daemon\n"
        "--reserveApplyCarPowerPolicy <POLICY_ID>\n"
        "   Applies the given power policy avoid duplicated policy setting. (for debug use only!)\n"
        "   POLICY_ID: Power Policy ID defined in Car Power Policy Daemon\n"
        "--setCarPowerPolicyGroup <POLICY_GROUP_ID>\n"
        "   Sets the current power policy group. (for debug use only!)\n"
        "   POLICY_GROUP_ID: Power Policy Group ID defined in Car Power Policy Daemon\n"
        "\n");

    dprintf(fd,
        "printDeactivationSuppressionList\n"
        "   Print list of deactivation suppression reason in vhal.\n"
        "\n");

    dprintf(fd,
        "garagemode <OPTIONS>\n"
        "  control force garage mode.\n"
        "\n"
        "  OPTIONS:\n"
        "  --set-force-enable <enable|disable>\n"
        "       enable/disable the forced activation of garage mode\n"
        "  --get-force-enable\n"
        "       get the forced activation of garage mode\n"
        "  --get\n"
        "       get current setting for garage mode enabled\n"
        "\n");

    dprintf(fd,
        "internal <OPTIONS>\n"
        "  use internal command.\n"
        "\n"
        "  OPTIONS:\n"
        "  --get-mStartupState\n"
        "       get mStartupState\n"
        "\n");

    dprintf(fd,
        "--help\n"
        "   shows this help\n"
        "\n");
}

/**
 * @fn void OemVehicleHalIpc::sendBootCompleted()
 * @brief  Sends a boot completed message.
 */
void OemVehicleHalIpc::sendBootCompleted() const {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("VhalCompanion -> VHAL: Boot Completed", __func__, __LINE__);
    mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_BOOT_COMP);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void OemVehicleHalIpc::sendUserStartingFromFirstForegroundUser()
 * @brief  Sends a onUserStarting message.
 */
void OemVehicleHalIpc::sendUserStartingFromFirstForegroundUser() const {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("VhalCompanion -> VHAL: First Foreground User is started", __func__, __LINE__);
    mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_USER_STARTING_FROM_FIRST_FOREGROUND_USER);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void OemVehicleHalIpc::notifyDisplayState(const bool dispState)
 * @brief Send a display on/off ready event.
 * @param  dispState[in] : display on is true, display off is false.
 */
void OemVehicleHalIpc::notifyDisplayState(const bool dispState) const {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    // [TODO]: SHOULD SystemHistoryLog output by VhalCompanion, for more more precise timing.
    SEQ_APHLOGI("VhalCompanion -> VHAL: DisplayState is changed(%s)", __func__, __LINE__, (dispState ? "ON" : "OFF"));
    if (dispState) {
        // Display on event
    } else {
        mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_DISP_OFF);
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @brief Apply CarPowerPolicy.
 * @param policy[in] : The policy id string to set.
 * @return Result.
 */
::ndk::ScopedAStatus OemVehicleHalIpc::applyPowerPolicy(const std::string policy) const {
    happiLogOnChange("POWER_POLICY_REQ", policy);
    SEQ_APLOGI("VhalCompanion <- VHAL: applyPowerPolicy(policyId: %s)", __func__, __LINE__, policy.c_str());
    ::ndk::ScopedAStatus status;
    status = VehicleExtIpcHal::applyPowerPolicy(policy);
    if (!status.isOk()) {
        SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: applyPowerPolicy(policyId: %s), err: %s", __func__, __LINE__,
            policy.c_str(), status.getDescription().c_str());
    }
    return status;
}

/**
 * @brief Set CarPowerPolicyGroup.
 * @param policyGroup[in] : The policy group id string to set.
 * @return Result.
 */
::ndk::ScopedAStatus OemVehicleHalIpc::setPowerPolicyGroup(const std::string policyGroup) const {
    happiLogOnChange("POWER_POLICY_GROUP_REQ", policyGroup);
    SEQ_APLOGI("VhalCompanion <- VHAL: setPowerPolicyGroup(policyGroupId: %s)", __func__, __LINE__, policyGroup.c_str());
    ::ndk::ScopedAStatus status;
    status = VehicleExtIpcHal::setPowerPolicyGroup(policyGroup);
    if (!status.isOk()) {
        SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: setPowerPolicyGroup(policyGroupId: %s), err: %s", __func__, __LINE__,
            policyGroup.c_str(), status.getDescription().c_str());
    }
    return status;
}

/**
 * @brief Notify HAL Client that Car Service is started.
 * @return Result.
 */
::ndk::ScopedAStatus OemVehicleHalIpc::notifyCarServiceStarted() {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    SEQ_APLOGI("VhalCompanion <- VHAL: notifyCarServiceStarted", __func__, __LINE__);
    ::ndk::ScopedAStatus status;
    status = VehicleExtIpcHal::notifyCarServiceStarted();
    if (!status.isOk()) {
        SEQ_APHLOGE("VHAL --> VHAL!!: Failed to callback: notifyCarServiceStarted(), err: %s", __func__, __LINE__,
            status.getDescription().c_str());
    }
    return status;
}

/**
 * @fn void OemVehicleHalIpc::setVendorRequiredPowerComponentStates(const string section, const string param)
 * @brief  Test code for VENDOR_REQUIRED_POWER_COMPONENT_STATES.
 * @param  section[in] : The section to be set.
 * @param  param[in] : The parameter to be set.
 */
void OemVehicleHalIpc::setVendorRequiredPowerComponentStates(const string section, const string param)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    // `dump --pcstates` used to write a 17-element INT32_VEC to
    // VENDOR_REQUIRED_POWER_COMPONENT_STATES. That propId now belongs to
    // HONDA_HVAC_FAN_SPEED (DefaultConfigIpc.h), so the write would corrupt a
    // Honda property from a debug command. Disabled with the property.
    (void)section;
    (void)param;
    APLOGW("[%s](%d) --pcstates is disabled: VENDOR_REQUIRED_POWER_COMPONENT_STATES "
           "was dropped (propId collision with HONDA_HVAC_FAN_SPEED)", __func__, __LINE__);
}

/**
 * @fn void OemVehicleHalIpc::addDeactivationSuppressionReason(const int suppressionReason, const bool isKeepScreen)
 * @brief  Add the deactivation suppression reason to list.
 * @param  suppressionReason[in] : Id of the deactivation suppression reason.
 * @param  isKeepScreen[in] : Whether the factor need to display something.
 */
void OemVehicleHalIpc::addDeactivationSuppressionReason(const int suppressionReason, const bool isKeepScreen) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    mDeactivationSuppressionReasonList.push_front(OemVehicleHalIpc::DeactivationSuppressionItem{suppressionReason, isKeepScreen});
}

/**
 * @fn void OemVehicleHalIpc::removeDeactivationSuppressionReason(const int suppressionReason)
 * @brief  Remove the deactivation suppression reason from list.
 * @param  suppressionReason[in] : Id of the deactivation suppression reason.
 */
void OemVehicleHalIpc::removeDeactivationSuppressionReason(const int suppressionReason) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (isDeactivationSuppressionReasonExist(suppressionReason)) {
        APLOGV("[%s](%d) Remove suppression reason %d.", __func__, __LINE__, suppressionReason);
        mDeactivationSuppressionReasonList.remove_if([&](const DeactivationSuppressionItem item) { return item.suppressionReason == suppressionReason; });
    } else {
        APLOGW("[%s](%d) Suppression reason %d is not exist. skip remove item.", __func__, __LINE__, suppressionReason);
    }
}

/**
 * @fn void OemVehicleHalIpc::isKeepScreenReasonExist()
 * @brief  Whether factors need display are on list.
 * @return true if at least one DeactivationSuppressionItem has isKeepScreen set to true, otherwise false.
 */
bool OemVehicleHalIpc::isKeepScreenReasonExist() {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool ret = false;
    const auto result = std::find_if(mDeactivationSuppressionReasonList.begin(), mDeactivationSuppressionReasonList.end(),
                [](const DeactivationSuppressionItem item) { return item.isKeepScreen == true; });
    if (result == mDeactivationSuppressionReasonList.end()) {
        APLOGD("[%s](%d) Suppression reason with keep screen is not exist", __func__, __LINE__);
    } else {
        APLOGD("[%s](%d) Suppression reason with keep screen exists", __func__, __LINE__);
        ret = true;
    }
    return ret;
}

/**
 * @fn void OemVehicleHalIpc::isDeactivationSuppressionReasonExist(const int suppressionReason)
 * @brief  whether the factor is on list.
 * @param  suppressionReason[in] : Id of the deactivation suppression reason.
 * @return true if the specific suppression reason is found; false otherwise.
 */
bool OemVehicleHalIpc::isDeactivationSuppressionReasonExist(const int suppressionReason) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool ret = false;
    const auto result = std::find_if(mDeactivationSuppressionReasonList.begin(), mDeactivationSuppressionReasonList.end(),
                [&](const DeactivationSuppressionItem item) { return item.suppressionReason == suppressionReason; });
    if (result == mDeactivationSuppressionReasonList.end()) {
        APLOGD("[%s](%d) Suppression reason %d is not exist", __func__, __LINE__, suppressionReason);
    } else {
        APLOGD("[%s](%d) Suppression reason %d exists", __func__, __LINE__, suppressionReason);
        ret = true;
    }
    return ret;
}

/**
 * @fn void OemVehicleHalIpc::isKeepScreenReason(const int suppressionReason)
 * @brief  whether the factor need to display something.
 * @param  suppressionReason[in] : Id of the deactivation suppression reason.
 * @return true if the keep screen flag is set for the specific suppression reason; false otherwise.
 */
bool OemVehicleHalIpc::isKeepScreenReason(const int suppressionReason) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool isKeepScreen = false;
    auto result = std::find_if(mDeactivationSuppressionReasonList.begin(), mDeactivationSuppressionReasonList.end(),
                [&](const DeactivationSuppressionItem item) { return item.suppressionReason == suppressionReason; });
    if (result == mDeactivationSuppressionReasonList.end()) {
        APLOGW("[%s](%d) Suppression reason %d is not exist", __func__, __LINE__, suppressionReason);
    } else {
        isKeepScreen = result->isKeepScreen;
        APLOGD("[%s](%d) Suppression reason %d is keep screen: %s", __func__, __LINE__, suppressionReason, isKeepScreen ? "true" : "false");
    }
    return isKeepScreen;
}

/**
 * @fn void OemVehicleHalIpc::clearAllDeactivationSuppressionReason()
 * @brief  Clear all deactivation suppression reason on list.
 */
void OemVehicleHalIpc::clearAllDeactivationSuppressionReason() {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (mDeactivationSuppressionReasonList.empty()) {
        APLOGD("[%s](%d) List has no item.", __func__, __LINE__);
    } else {
        mDeactivationSuppressionReasonList.clear();
    }
}

/**
 * @fn void OemVehicleHalIpc::updateVhalState(BaseState* const newState)
 * @brief  Update the vhal state.
 * @param  newState[in] : new vhal state.
 */
void OemVehicleHalIpc::updateVhalState(BaseState* const newState) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (newState == nullptr) {
        APLOGE("[%s](%d) Invalid null state provided!!!", __func__, __LINE__);
        return;
    }

    if ( (mVhalState == nullptr) || (mVhalState->getStateId() != newState->getStateId()) ) {
        // logging of new state
        SEQ_APLOGI("note over VHAL: %s", __func__, __LINE__, newState->getStateName().c_str());
    }

    mVhalState = newState;
    mVhalState->printState(true);
    mSysCmmAdapter->setSleepPrepareState(mVhalState->isSleepPreparing());
}

/**
 * @fn bool OemVehicleHalIpc::hasClient()
 * @brief  Return whether has HAL client or not.
 * @return true: has client/ false: NOT has client.
 */
bool OemVehicleHalIpc::hasClient() {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool hasClient = false;

    const bool hasVhalExtIpcCallback       = hasVehicleExtIpcCallback();
    const bool hasVhalExtIpcSysCmmCallback = mSysCmmAdapter->hasCallback();
    APLOGD("[%s](%d) hasVhalExtIpcCallback      : %s", __func__, __LINE__, (hasVhalExtIpcCallback ? "true" : "false"));
    APLOGD("[%s](%d) hasVhalExtIpcSysCmmCallback: %s", __func__, __LINE__, (hasVhalExtIpcSysCmmCallback ? "true" : "false"));

    // If callbacks are NOT registered yet, treat as no HAL client.
    hasClient = (hasVhalExtIpcCallback || hasVhalExtIpcSysCmmCallback);
    APLOGD("[%s](%d) hasClient: %s", __func__, __LINE__, (hasClient ? "true" : "false"));

    return hasClient;
}

/**
 * @fn bool OemVehicleHalIpc::isColdBooting()
 * @brief  Return whether in cold booting or not.
 * @return true: in cold booting/ false: NOT in cold booting.
 */
bool OemVehicleHalIpc::isColdBooting()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool coldBooting;

    if ((StateId::COLDBOOT_INIT                   == mVhalState->getStateId()) ||
        (StateId::COLDBOOT_SMCLIENT_READY         == mVhalState->getStateId()) ||
        (StateId::COLDBOOT_ANDROID_READY          == mVhalState->getStateId()) ||
        (StateId::COLDBOOT_SMCLIENT_ANDROID_READY == mVhalState->getStateId())
    ) {
        coldBooting = true;
    } else {
        coldBooting = false;
    }
    return coldBooting;
}

/**
 * @fn OemVehicleHalIpc::MessageHandlerImpl::MessageHandlerImpl(OemVehicleHalIpc* const oemVehicleHalIpc)
 * @brief  Constructor for the MessageHandlerImpl class.
 * @param  oemVehicleHalIpc[in] : Pointer to the OemVehicleHalIpc instance.
 */
OemVehicleHalIpc::MessageHandlerImpl::MessageHandlerImpl(OemVehicleHalIpc* const oemVehicleHalIpc) :
    ExtendedMessageHandler(),
    mOemVehicleHalIpc(oemVehicleHalIpc)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
}

/**
 * @fn void OemVehicleHalIpc::MessageHandlerImpl::handleMessage(const ExtendedMessage& message)
 * @brief  Handles the received message.
 * @param  message[in] : The received message.
 */
void OemVehicleHalIpc::MessageHandlerImpl::handleMessage(const ExtendedMessage& message) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    APLOGI("[%s](%d) message.getWhat(): %s(%d)", __func__, __LINE__, getMessageString(message.getWhat()).c_str(), message.getWhat());
    mOemVehicleHalIpc->mVhalState->printState(false);

    switch (message.getWhat()) {
        case MSG_IPC_STATE_CHANGE_REQ_SLEEP:
            mOemVehicleHalIpc->clearAllDeactivationSuppressionReason();
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStatusChangeSleep(static_cast<VendorPowerState>(message.getArg1())));
            break;
        case MSG_IPC_STATE_CHANGE_REQ_FULLOPERATION:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStatusChangeFullOperation(static_cast<VendorPowerState>(message.getArg1())));
            break;
        case MSG_IPC_STATE_CHANGE_REQ_IDLE:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStatusChangeIdle(static_cast<VendorPowerState>(message.getArg1())));
            break;
        case MSG_IPC_STATE_CHANGE_REQ_DEEPSLEEP:
            mOemVehicleHalIpc->clearAllDeactivationSuppressionReason();
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStatusChangeDeepSleep(static_cast<VendorPowerState>(message.getArg1())));
            break;
        case MSG_IPC_STATE_CHANGE_REQ_FORCESLEEP:
            mOemVehicleHalIpc->clearAllDeactivationSuppressionReason();
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStatusChangeForceSleep(static_cast<VendorPowerState>(message.getArg1())));
            break;
        case MSG_IPC_STATE_CHANGE_REQ_UNKNOWN:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStatusChangeUnknown(static_cast<VendorPowerState>(message.getArg1())));
            break;
        case MSG_IPC_SUSPEND_REQ:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smSuspendReq());
            break;
        case MSG_IPC_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_REQ:
            if (mOemVehicleHalIpc->isDeactivationSuppressionReasonExist(message.getArg1())) {
                if ( (mOemVehicleHalIpc->isKeepScreenReason(message.getArg1())) && (message.getArg2() == EXPECTED_DISPLAY_STATE_ON) ) {
                    mOemVehicleHalIpc->onReceiveDeactivationSuppressionKeepAliveRequest(message.getArg1());
                } else if ( (!mOemVehicleHalIpc->isKeepScreenReason(message.getArg1())) && (message.getArg2() == EXPECTED_DISPLAY_STATE_OFF) ){
                    mOemVehicleHalIpc->onReceiveDeactivationSuppressionKeepAliveRequest(message.getArg1());
                } else if (message.getArg2() == EXPECTED_DISPLAY_STATE_ANY){
                    mOemVehicleHalIpc->onReceiveDeactivationSuppressionKeepAliveRequest(message.getArg1());
                } else {
                    APLOGE("[%s](%d) Unexpected combination of DeactivationSuppressionReason and KeepScreen state: DeactivationSuppressionReason=%d, KeepScreen=%d", __func__, __LINE__, message.getArg1(), message.getArg2());
                }
            } else {
                APLOGW("[%s](%d) Received KeepAlive, but DeactivationSuppression is not enabled.", __func__, __LINE__);
            }
            break;
        case MSG_IPC_SHUTDOWN_REQ:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smShutdownReq());
            break;
        case MSG_IPC_INIT_COMP:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smInitComplete());
            break;
        case MSG_INTERNAL_STARTUP_TYPE_REQ:
            // Startup Type confirm request.
            mOemVehicleHalIpc->mIpcWrapper->startupTypeConfirmReq();
            break;
        case MSG_INTERNAL_STARTUP_NOTIFICATION_SENT:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStartupConfirmation());
            break;
        case MSG_IPC_STARTUP_CONFIRM:
            {
                mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->smStartupConfirmation());

                const std::string startUpType = android::base::GetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN);
                const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType());

                if (SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_USER_DATA_RESET == startUpType) {
                    APLOGI("[%s](%d) Sys data reset not complete, retry data reset.", __func__, __LINE__);
                    if (SysCmmSystemClearType::USER_DATA == type) {
                        mOemVehicleHalIpc->sendDataResetPrepareResponse(static_cast<int32_t>(SysCmmResult::SUCCESS), static_cast<int32_t>(type));
                    }
                } else {
                    /* data reset */
                    if (SysCmmSystemClearType::USER_DATA == type) {
                        mOemVehicleHalIpc->sendDataResetCompleteReqToPvm();
                        mOemVehicleHalIpc->sendDataResetCompleteReqToSys();

                        /* only send data reset request to PVM and SYS. So update response status with GVM at here. */
                        mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_GVM);
                    } else {
                        /* do nothing. */
                    }
                }
            }
            break;
        case MSG_IPC_RESUME_RESERVATION:
            ALOGD("MSG_IPC_RESUME_RESERVATION");
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->onResumeReservation());
            break;
        case MSG_VHALCOMPANION_BOOT_COMP:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vhalCompanionBootCompleted());

            if (SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_FACTORY_RESET == android::base::GetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN)) {
                const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType());

                APLOGI("[%s](%d) [type = (%d)]", __func__, __LINE__, type);

                if (SysCmmSystemClearType::FACTORY == type) {
                    mOemVehicleHalIpc->sendDataResetPrepareComplete(static_cast<int32_t>(SysCmmResult::SUCCESS), static_cast<int32_t>(SysCmmSystemClearType::FACTORY));
                } else if (SysCmmSystemClearType::DIAG == type) {
                    mOemVehicleHalIpc->sendDataResetPrepareComplete(static_cast<int32_t>(SysCmmResult::SUCCESS), static_cast<int32_t>(SysCmmSystemClearType::DIAG));
                } else {
                    /* do nothing. */
                }
            }
            break;
        case MSG_VHALCOMPANION_DISP_OFF:
        case MSG_VHALCOMPANION_APPLY_POWER_POLICY_DISP_OFF:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->dispOffReady());
            break;
        case MSG_VHALCOMPANION_USER_STARTING_FROM_FIRST_FOREGROUND_USER:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vhalCompanionUserStartingFromFirstForegroundUser());
            break;
        case MSG_POWER_STATE_REPORT_WAIT_FOR_VHAL:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportWaitForVhal());

            if (mOemVehicleHalIpc->isColdBooting()) {   // Triggered by WAIT_FOR_VHAL Only Once after cold boot.
                APLOGD("[%s](%d) Notify HAL Client that Car Service is started.", __func__, __LINE__);
                (void)mOemVehicleHalIpc->notifyCarServiceStarted();

                //if(mOemVehicleHalIpc->hasClient() == false) {
                //    // for Cold boot sequence emulation with NO HAL client.
                //    APLOGI("[%s](%d) NO HAL client. Trying to emulate sequence of Cold Boot.", __func__, __LINE__);
                //    mOemVehicleHalIpc->mMessageHandler->sendMessageDelayed(
                //        mOemVehicleHalIpc->mMessageHandler->obtainMessage(MSG_INTERNAL_DUMMY_COLD_BOOT_COMPLETED), COLD_BOOT_COMPLETED_DELAY);
                //}
            }
            break;
        case MSG_POWER_STATE_REPORT_ON:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportOn());
            break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_PREPARE:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportShutdownPrepare());
            break;
        case MSG_POWER_STATE_REPORT_DEEP_SLEEP_ENTRY:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportDeepSleepEntry());
            break;
        case MSG_POWER_STATE_REPORT_DEEP_SLEEP_EXIT:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportDeepSleepExit());

            // Hot boot completion sequence emulation:
            // On Suspend-to-RAM resume, Android framework preserves userspace and does
            // not re-broadcast ACTION_BOOT_COMPLETED or USER_STARTING intents.
            // Therefore, VhalCompanionService will not signal boot completion.
            // Emulate boot completed unconditionally to fulfill STARTUP_STATE_ANDROID_READY.
            APLOGI("[%s](%d) DEEP_SLEEP_EXIT: Emulating Hot Boot completion sequence.", __func__, __LINE__);
            mOemVehicleHalIpc->mMessageHandler->sendEmptyMessage(MSG_INTERNAL_DUMMY_HOT_BOOT_COMPLETED);
            break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_POSTPONE:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportShutdownPostpone());
            break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_START:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportShutdownStart());
            break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_CANCELED:
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->vehicleApPowerStateReportShutdownCanceled());
            break;
        case MSG_POWER_POLICY_APPLY_RESERVATION:
            APLOGD("MSG_POWER_POLICY_APPLY_RESERVATION.");
            mOemVehicleHalIpc->reserveApplyPowerPolicy(message.getStringArg1());
            break;
        case MSG_POWER_POLICY_APPLY_FINISHED:
            APLOGD("MSG_POWER_POLICY_APPLY_FINISHED.");
            mOemVehicleHalIpc->handlePolicyApplyFinished(message.getStringArg1(), false);
            break;
        case MSG_POWER_POLICY_APPLY_TIMEOUT:
            APLOGD("MSG_POWER_POLICY_APPLY_TIMEOUT.");
            mOemVehicleHalIpc->handlePolicyApplyFinished(message.getStringArg1(), true /*timeout*/);
            break;
        case MSG_SYSCMM_COMPLETE_RESPONSE:
            APLOGD("sysCmmCompleteResponse start from MSG_SYSCMM_COMPLETE_RESPONSE");
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->sysCmmCompleteResponse());
            break;
        case MSG_SYSCMM_DEACTIVATION_SUPPRESSION_ENABLE:
            APLOGD("notify_smIF_GVM_PM_send_Timed_Mode_Event_Notification start from MSG_SYSCMM_DEACTIVATION_SUPPRESSION_ENABLE");
            if (!mOemVehicleHalIpc->mVhalState->isSleepPreparing()) {
                mOemVehicleHalIpc->addDeactivationSuppressionReason(message.getArg1(), (message.getArg2() > 0) );
               // mOemVehicleHalIpc->mIpcWrapper->notify_smIF_GVM_PM_send_Timed_Mode_Event_Notification(message.getArg1(), static_cast<bool>(message.getArg2()), true);
                if (mOemVehicleHalIpc->isKeepScreenReasonExist()) {
                    mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->keepScreenDeactivationSuppressionEnable());
                }
            } else {
                APLOGW("[%s](%d) Now system is going to sleep. Skip enable deactivation suppression reason %d", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_SYSCMM_DEACTIVATION_SUPPRESSION_DISABLE:
            APLOGD("notify_smIF_GVM_PM_send_Timed_Mode_Event_Notification start from MSG_SYSCMM_DEACTIVATION_SUPPRESSION_DISABLE");
            if ( (!mOemVehicleHalIpc->mVhalState->isSleepPreparing()) && (mOemVehicleHalIpc->isDeactivationSuppressionReasonExist(message.getArg1())) ) {
               // mOemVehicleHalIpc->mIpcWrapper->notify_smIF_GVM_PM_send_Timed_Mode_Event_Notification(message.getArg1(), mOemVehicleHalIpc->isKeepScreenReason(message.getArg1()), false);
                mOemVehicleHalIpc->removeDeactivationSuppressionReason(message.getArg1());
                if (!mOemVehicleHalIpc->isKeepScreenReasonExist()) {
                    mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->keepScreenDeactivationSuppressionsDisable());
                }
            } else {
                APLOGW("[%s](%d) Deactivation suppression reason %d is not enabled. skip disable.", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_SYSCMM_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_RES:
            APLOGD("notify_smIF_GVM_PM_send_keep_timed_res start from MSG_SYSCMM_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_RES");
            if (mOemVehicleHalIpc->isDeactivationSuppressionReasonExist(message.getArg1())) {
              //  mOemVehicleHalIpc->mIpcWrapper->notify_smIF_GVM_PM_send_keep_timed_res(message.getArg1(), mOemVehicleHalIpc->isKeepScreenReason(message.getArg1()));
            } else {
                APLOGW("[%s](%d) received MSG_SYSCMM_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_RES, but the response reason does not exist.", __func__, __LINE__);
            }
            break;
        /** RESET_IF(PSDCD) start*/
        case MSG_SYSCMM_RESET_REQ:
            APLOGD("MSG_SYSCMM_RESET_REQ");
            if ((SysCmmSystemClearType::USER_DATA == static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType())) &&
                (SysCmmRebootReason::RECOVERY_MODE == static_cast<SysCmmRebootReason>(message.getArg1()))) {
                    APLOGI("[%s](%d) GVM user data reset prepare complete, reset to recovery mode.", __func__, __LINE__);

                    mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_GVM);

                    /* all response has been received. */
                    if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                        mOemVehicleHalIpc->sendResetReqToPvm(static_cast<int32_t>(SysCmmRebootReason::RECOVERY_MODE), message.getArg2());
                        mOemVehicleHalIpc->initDataResetResRcvState();
                    } else {
                        /* Wait for SYS/PVM data reset complete. */
                    }
            } else {
                /* Normal reset request. */
                mOemVehicleHalIpc->sendResetReqToPvm(message.getArg1(), message.getArg2());
            }
            break;
        /** RESET_IF(PSDCD) end */
        case MSG_IPC_ACC_ON:
            APLOGD("ACC ON");
            // VhalState does not changed by ACC Events.
            mOemVehicleHalIpc->mSysCmmAdapter->notifyAccStatusToService(true);
            break;
        case MSG_SYSCMM_DATA_RESET_PREPARE_REQ:
            // Data reset prepare request.
            APLOGD("MSG_SYSCMM_DATA_RESET_PREPARE_REQ");
            mOemVehicleHalIpc->sendDataResetPrepareReqToPvm(message.getArg1());
            break;
        case MSG_IPC_PVM_DATA_RESET_PREPARE_RES:
            // Data reset prepare response from PVM.
            APLOGD("MSG_IPC_PVM_DATA_RESET_PREPARE_RES");
            mOemVehicleHalIpc->mRetryManager->retryOrStopResponseMonitoring(MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ, message.getArg1());
            if (IPC_RET_OK == message.getArg1()) {
                const int type = mOemVehicleHalIpc->readDataResetType();
                if (static_cast<int32_t>(SysCmmSystemClearType::USER_DATA) == type) {
                    mOemVehicleHalIpc->sendDataResetPrepareReqToSys();
                } else {
                    mOemVehicleHalIpc->sendDataResetPrepareResponse(message.getArg1(), type);
                }
            } else {
                /* Recover FactoryReset flag*/
                if ( /*mOemVehicleHalIpc->mIpcWrapper->initDataResetType() != IPC_RET_OK */ false ) {
                    APLOGE("[%s](%d) initDataResetTypeToCfg() failed.", __func__, __LINE__);
                }
                APLOGE("[%s](%d) MSG_IPC_PVM_DATA_RESET_PREPARE_RES failed. [result = (%d)]", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_IPC_SYS_DATA_RESET_PREPARE_RES:
            // Data reset prepare response from sys.
            APLOGD("MSG_IPC_SYS_DATA_RESET_PREPARE_RES");
            mOemVehicleHalIpc->mRetryManager->retryOrStopResponseMonitoring(MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ, message.getArg1());
            if (IPC_RET_OK == message.getArg1()) {
                const int type = mOemVehicleHalIpc->readDataResetType();
                mOemVehicleHalIpc->sendDataResetPrepareResponse(message.getArg1(), type);
            } else {
                APLOGE("[%s](%d) MSG_IPC_SYS_DATA_RESET_PREPARE_RES failed. [result = (%d)]", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_SYSCMM_DATA_RESET_REQ:
            // Data reset request.
            APLOGD("MSG_SYSCMM_DATA_RESET_REQ");
            mOemVehicleHalIpc->initDataResetResRcvState();
            mOemVehicleHalIpc->sendDataResetStartReqToPvm();
            mOemVehicleHalIpc->sendDataResetStartReqToSys();
            break;
        case MSG_IPC_PVM_DATA_RESET_START_RES:
            APLOGD("MSG_IPC_PVM_DATA_RESET_START_RES");
            mOemVehicleHalIpc->mRetryManager->retryOrStopResponseMonitoring(MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ, message.getArg1());
            if (IPC_RET_OK == message.getArg1()) {
                mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_PVM);

                if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                    mOemVehicleHalIpc->sendResetReqToPvm(static_cast<int32_t>(SysCmmRebootReason::RECOVERY_MODE), static_cast<int32_t>(SysCmmRebootTargetType::GVM));
                    mOemVehicleHalIpc->initDataResetResRcvState();
                }
            } else {
                /* Recover FactoryReset flag*/
                if ( /*mOemVehicleHalIpc->mIpcWrapper->initDataResetType() != IPC_RET_OK*/ false ) {
                    APLOGE("[%s](%d) initDataResetTypeToCfg() failed.", __func__, __LINE__);
                }
                APLOGE("[%s](%d) MSG_IPC_PVM_DATA_RESET_START_RES failed. [result = (%d)]", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_IPC_PVM_DATA_RESET_COMPLETE_RES:
            APLOGD("MSG_IPC_PVM_DATA_RESET_COMPLETE_RES");
            /* data reset complete response from PVM. */
            mOemVehicleHalIpc->mRetryManager->retryOrStopResponseMonitoring(MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ, message.getArg1());
            if (IPC_RET_OK == message.getArg1()) {
                const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType());
                if (SysCmmSystemClearType::USER_DATA == type) {
                    mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_PVM);
                    /* all response has been received. */
                    if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                        //(void)mOemVehicleHalIpc->mIpcWrapper->initDataResetType();
                        mOemVehicleHalIpc->initDataResetResRcvState();
                    } else {
                        /* Wait for SYS/PVM data reset complete response. */
                    }
                } else {
                    /* do nothing. */
                }
            } else {
                APLOGE("[%s](%d) MSG_IPC_PVM_DATA_RESET_COMPLETE_RES() failed. [result = (%d)]", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_IPC_SYS_DATA_RESET_START_RES:
            APLOGD("MSG_IPC_SYS_DATA_RESET_START_RES");
            mOemVehicleHalIpc->mRetryManager->retryOrStopResponseMonitoring(MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ, message.getArg1());
            if (IPC_RET_OK == message.getArg1()) {
                mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_SYS);

                if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                    mOemVehicleHalIpc->sendResetReqToPvm(static_cast<int32_t>(SysCmmRebootReason::RECOVERY_MODE), static_cast<int32_t>(SysCmmRebootTargetType::GVM));
                    mOemVehicleHalIpc->initDataResetResRcvState();
                }
            } else {
                APLOGE("[%s](%d) MSG_IPC_SYS_DATA_RESET_START_RES() failed. [result = (%d)]", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_IPC_SYS_DATA_RESET_COMPLETE_RES:
            APLOGD("MSG_IPC_SYS_DATA_RESET_COMPLETE_RES");
            mOemVehicleHalIpc->mRetryManager->retryOrStopResponseMonitoring(MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ, message.getArg1());
            /* data reset complete response from SYS. */
            if (IPC_RET_OK == message.getArg1()) {
                const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType());
                if (SysCmmSystemClearType::USER_DATA == type) {
                    mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_SYS);
                    /* all response has been received. */
                    if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                       // (void)mOemVehicleHalIpc->mIpcWrapper->initDataResetType();
                        mOemVehicleHalIpc->initDataResetResRcvState();
                    } else {
                        /* Wait for SYS/PVM data reset complete response. */
                    }
                } else {
                    /* do nothing. */
                }
            } else {
                APLOGE("[%s](%d) MSG_IPC_SYS_DATA_RESET_COMPLETE_RES() failed. [result = (%d)]", __func__, __LINE__, message.getArg1());
            }
            break;
        case MSG_INTERNAL_FACTORY_RESET_REQ:
            {
                // Start Android factory reset.
                APLOGD("MSG_INTERNAL_FACTORY_RESET_REQ");

                /* Temp Process start */
               // mOemVehicleHalIpc->mIpcWrapper->updateDataResetType();
                /* Temp Process end */

                mOemVehicleHalIpc->sendFactoryResetRequest();
            }
            break;
        case MSG_IPC_SYS_STARTUP_TYPE_RES:
            APLOGD("MSG_IPC_SYS_STARTUP_TYPE_RES");
            mOemVehicleHalIpc->mIpcWrapper->onStartupTypeConfirmResp();
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->startupTypeNotification());

            if (SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_FACTORY_RESET == android::base::GetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN)) {
                const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType());

                APLOGI("[%s](%d) [type = (%d)]", __func__, __LINE__, type);
                if (true == mOemVehicleHalIpc->isAndroidBootCompleted()) {
                    if (SysCmmSystemClearType::FACTORY == type) {
                        mOemVehicleHalIpc->sendDataResetPrepareComplete(static_cast<int32_t>(SysCmmResult::SUCCESS), static_cast<int32_t>(SysCmmSystemClearType::FACTORY));
                    } else if (SysCmmSystemClearType::DIAG == type) {
                        mOemVehicleHalIpc->sendDataResetPrepareComplete(static_cast<int32_t>(SysCmmResult::SUCCESS), static_cast<int32_t>(SysCmmSystemClearType::DIAG));
                    } else {
                        /* do nothing. */
                    }
                }

            }
            break;
        case MSG_IPC_ACC_OFF:
            APLOGD("ACC OFF");
            // VhalState does not changed by ACC Events.
            mOemVehicleHalIpc->mSysCmmAdapter->notifyAccStatusToService(false);
            break;
        /** Ending Animation(PSDCD) start */
        case MSG_IPC_ENDING_START_REQ:
            APLOGD("Ending Animation start request.");
            mOemVehicleHalIpc->mAState = mOemVehicleHalIpc->mAState->onEndingAnimationStartRequest();
            mOemVehicleHalIpc->mAState->printState(true);
            break;
        case MSG_SYSCMM_ENDING_START_RES:
            APLOGD("Ending Animation start response.");
            mOemVehicleHalIpc->mAState = mOemVehicleHalIpc->mAState->onEndingAnimationStartResponse(message.getArg1());
            mOemVehicleHalIpc->mAState->printState(true);
            // Should be after transition of Animation State to ENDING_ANIMATION_STARTED
            mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->onEndingAnimationStartRes(message.getArg1()));
            break;
        case MSG_IPC_ENDING_CANCEL_REQ:
            APLOGD("Ending Animation cancel request.");
            mOemVehicleHalIpc->mAState = mOemVehicleHalIpc->mAState->onEndingAnimationCancelRequest();
            mOemVehicleHalIpc->mAState->printState(true);
            break;
        case MSG_SYSCMM_ENDING_CANCEL_RES:
            APLOGD("Ending Animation cancel response.");
            mOemVehicleHalIpc->mAState = mOemVehicleHalIpc->mAState->onEndingAnimationCancelResponse(message.getArg1());
            mOemVehicleHalIpc->mAState->printState(true);
            break;
        case MSG_SYSCMM_ENDING_FINISH_RES:
            APLOGD("Ending Animation has finished.");
            if ((AStateId::ENDING_ANIMATION_STARTED == mOemVehicleHalIpc->getAnimationState()) ||
                (AStateId::ENDING_ANIMATION_CANCELING == mOemVehicleHalIpc->getAnimationState())) {
                mOemVehicleHalIpc->updateVhalState(mOemVehicleHalIpc->mVhalState->onEndingAnimationFinishRes());
            }
            mOemVehicleHalIpc->mAState = mOemVehicleHalIpc->mAState->onEndingAnimationFinishNotify(message.getArg1());
            mOemVehicleHalIpc->mAState->printState(true);
            break;
        /** Ending Animation(PSDCD) end*/
        /** Refresh(PSDCD) start */
        case MSG_IPC_REFRESH_REQ:
            APLOGD("Send Refresh Request.");
            mOemVehicleHalIpc->mSysCmmAdapter->requestRefreshToService();
            break;
        case MSG_SYSCMM_REFRESH_RESPONSE:
            APLOGD("Send Refresh Response.");
           // mOemVehicleHalIpc->mIpcWrapper->sendRefreshResponse(message.getArg1());
            break;
        /** Refresh(PSDCD) end */
        /** RetryManager start */
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ:
            mOemVehicleHalIpc->sendDataResetPrepareReqToPvm(message.getArg1());
            break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ:
            mOemVehicleHalIpc->sendDataResetStartReqToPvm();
            break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ:
            mOemVehicleHalIpc->sendDataResetCompleteReqToPvm();
            break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ:
            mOemVehicleHalIpc->sendDataResetPrepareReqToSys();
            break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ:
            mOemVehicleHalIpc->sendDataResetStartReqToSys();
            break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ:
            mOemVehicleHalIpc->sendDataResetCompleteReqToSys();
            break;
        /* Processing of timeout or reaching the maximum number of retries */
        case MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT:
            if (static_cast<int32_t>(SysCmmSystemClearType::USER_DATA) == message.getArg2()) {
                mOemVehicleHalIpc->sendDataResetPrepareReqToSys();
            } else {
                mOemVehicleHalIpc->sendDataResetPrepareResponse(message.getArg1(), message.getArg2());
            }
            break;
        case MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT:
            mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_PVM);
            if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                mOemVehicleHalIpc->sendResetReqToPvm(static_cast<int32_t>(SysCmmRebootReason::RECOVERY_MODE), static_cast<int32_t>(SysCmmRebootTargetType::GVM));
                mOemVehicleHalIpc->initDataResetResRcvState();
            }
            break;
        case MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT:
        {
            const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType());
            if (SysCmmSystemClearType::USER_DATA == type) {
                mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_PVM);
                /* all response has been received. */
                if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                  //  (void)mOemVehicleHalIpc->mIpcWrapper->initDataResetType();
                    mOemVehicleHalIpc->initDataResetResRcvState();
                } else {
                    /* Wait for SYS/PVM data reset complete response. */
                }
            } else {
                /* do nothing. */
            }
            break;
        }
        case MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT:
            mOemVehicleHalIpc->sendDataResetPrepareResponse(message.getArg1(), message.getArg2());
            break;
        case MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT:
            mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_SYS);
            if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                mOemVehicleHalIpc->sendResetReqToPvm(static_cast<int32_t>(SysCmmRebootReason::RECOVERY_MODE), static_cast<int32_t>(SysCmmRebootTargetType::GVM));
                mOemVehicleHalIpc->initDataResetResRcvState();
            }
            break;
        case MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT:
        {
            const SysCmmSystemClearType type = static_cast<SysCmmSystemClearType>(mOemVehicleHalIpc->readDataResetType());
            if (SysCmmSystemClearType::USER_DATA == type) {
                mOemVehicleHalIpc->updateDataResetResRcvState(DATA_RESET_RES_RCV_SYS);
                /* all response has been received. */
                if (true == mOemVehicleHalIpc->isDataResetResRcvComplete()) {
                    // (void)mOemVehicleHalIpc->mIpcWrapper->initDataResetType();
                    mOemVehicleHalIpc->initDataResetResRcvState();
                } else {
                    /* Wait for SYS/PVM data reset complete response. */
                }
            } else {
                /* do nothing. */
            }
            break;
        }
        /* Processing of timeout or reaching the maximum number of retries End*/
        /*** RetryManager* end*/
        case MSG_INTERNAL_DEACTIVATION_RES_TIMEOUT:
            /* write system history and collect log */
            SEQ_APHLOGC("VHAL -> VHAL!!: Deactivation Response Timeout", __func__, __LINE__);
            break;
        case MSG_INTERNAL_ENDING_FINISH_RES_TIMEOUT:
            /* write system history */
            SEQ_APHLOGE("VHAL -> VHAL!!: Ending Finish Response Timeout", __func__, __LINE__);
            break;
        case MSG_INTERNAL_DUMMY_COLD_BOOT_COMPLETED:
            mOemVehicleHalIpc->mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_BOOT_COMP);
            mOemVehicleHalIpc->mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_USER_STARTING_FROM_FIRST_FOREGROUND_USER);
            mOemVehicleHalIpc->mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_DISP_OFF);
            break;
        case MSG_INTERNAL_DUMMY_HOT_BOOT_COMPLETED:
            mOemVehicleHalIpc->mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_BOOT_COMP);
            mOemVehicleHalIpc->mMessageHandler->sendEmptyMessage(MSG_VHALCOMPANION_USER_STARTING_FROM_FIRST_FOREGROUND_USER);
            break;
        default:
            APLOGW("Unknown message: %d", message.getWhat());
            break;
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * Get Ending Animation State(PSDCD)
 * @fn AStateID OemVehicleHalIpc::getAnimationState()
 * @brief  Get current Animation State.
 * @return The StateId of the Ending Animation State.
 */
AStateId OemVehicleHalIpc::getAnimationState()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this->mAState->getStateId();
}

/**
 * @fn string OemVehicleHalIpc::MessageHandlerImpl::getMessageString(const int messageId)
 * @brief  Converts the message ID to a string.
 * @param  messageId[in] : The ID of the message.
 * @return The string representation of the message ID.
 */
string OemVehicleHalIpc::MessageHandlerImpl::getMessageString(const int messageId) const {
    string ret = "";

    switch (messageId) {
        case MSG_IPC_STATE_CHANGE_REQ_SLEEP:                     ret = "MSG_IPC_STATE_CHANGE_REQ_SLEEP"; break;
        case MSG_IPC_STATE_CHANGE_REQ_FULLOPERATION:             ret = "MSG_IPC_STATE_CHANGE_REQ_FULLOPERATION"; break;
        case MSG_IPC_STATE_CHANGE_REQ_IDLE:                      ret = "MSG_IPC_STATE_CHANGE_REQ_IDLE"; break;
        case MSG_IPC_STATE_CHANGE_REQ_DEEPSLEEP:                 ret = "MSG_IPC_STATE_CHANGE_REQ_DEEPSLEEP"; break;
        case MSG_IPC_STATE_CHANGE_REQ_FORCESLEEP:                ret = "MSG_IPC_STATE_CHANGE_REQ_FORCESLEEP"; break;
        case MSG_IPC_STATE_CHANGE_REQ_UNKNOWN:                   ret = "MSG_IPC_STATE_CHANGE_REQ_UNKNOWN"; break;
        case MSG_IPC_SUSPEND_REQ:                                ret = "MSG_IPC_SUSPEND_REQ"; break;
        case MSG_IPC_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_REQ:    ret = "MSG_IPC_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_REQ"; break;
        case MSG_IPC_SHUTDOWN_REQ:                               ret = "MSG_IPC_SHUTDOWN_REQ"; break;
        case MSG_IPC_INIT_COMP:                                  ret = "MSG_IPC_INIT_COMP"; break;
        case MSG_IPC_STARTUP_CONFIRM:                            ret = "MSG_IPC_STARTUP_CONFIRM"; break;
        case MSG_INTERNAL_STARTUP_NOTIFICATION_SENT:             ret = "MSG_INTERNAL_STARTUP_NOTIFICATION_SENT"; break;
        case MSG_IPC_ACC_ON:                                     ret = "MSG_IPC_ACC_ON"; break;
        case MSG_IPC_ACC_OFF:                                    ret = "MSG_IPC_ACC_OFF"; break;
        case MSG_IPC_ENDING_START_REQ:                           ret = "MSG_IPC_ENDING_START_REQ";break;
        case MSG_IPC_ENDING_CANCEL_REQ:                          ret = "MSG_IPC_ENDING_CANCEL_REQ";break;
        case MSG_VHALCOMPANION_BOOT_COMP:                        ret = "MSG_VHALCOMPANION_BOOT_COMP"; break;
        case MSG_VHALCOMPANION_DISP_OFF:                         ret = "MSG_VHALCOMPANION_DISP_OFF"; break;
        case MSG_VHALCOMPANION_APPLY_POWER_POLICY_DISP_OFF:      ret = "MSG_VHALCOMPANION_APPLY_POWER_POLICY_DISP_OFF"; break;
        case MSG_VHALCOMPANION_USER_STARTING_FROM_FIRST_FOREGROUND_USER: ret = "MSG_VHALCOMPANION_USER_STARTING_FROM_FIRST_FOREGROUND_USER"; break;
        case MSG_POWER_STATE_REPORT_WAIT_FOR_VHAL:               ret = "MSG_POWER_STATE_REPORT_WAIT_FOR_VHAL"; break;
        case MSG_POWER_STATE_REPORT_ON:                          ret = "MSG_POWER_STATE_REPORT_ON"; break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_PREPARE:            ret = "MSG_POWER_STATE_REPORT_SHUTDOWN_PREPARE"; break;
        case MSG_POWER_STATE_REPORT_DEEP_SLEEP_ENTRY:            ret = "MSG_POWER_STATE_REPORT_DEEP_SLEEP_ENTRY"; break;
        case MSG_POWER_STATE_REPORT_DEEP_SLEEP_EXIT:             ret = "MSG_POWER_STATE_REPORT_DEEP_SLEEP_EXIT"; break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_POSTPONE:           ret = "MSG_POWER_STATE_REPORT_SHUTDOWN_POSTPONE"; break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_START:              ret = "MSG_POWER_STATE_REPORT_SHUTDOWN_START"; break;
        case MSG_POWER_STATE_REPORT_SHUTDOWN_CANCELED:           ret = "MSG_POWER_STATE_REPORT_SHUTDOWN_CANCELED"; break;
        case MSG_SYSCMM_COMPLETE_RESPONSE:                       ret = "MSG_SYSCMM_COMPLETE_RESPONSE"; break;
        case MSG_SYSCMM_DEACTIVATION_SUPPRESSION_ENABLE:         ret = "MSG_SYSCMM_DEACTIVATION_SUPPRESSION_ENABLE"; break;
        case MSG_SYSCMM_DEACTIVATION_SUPPRESSION_DISABLE:        ret = "MSG_SYSCMM_DEACTIVATION_SUPPRESSION_DISABLE"; break;
        case MSG_SYSCMM_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_RES: ret = "MSG_SYSCMM_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_RES"; break;
        case MSG_SYSCMM_RESET_REQ:                               ret = "MSG_SYSCMM_RESET_REQ"; break;
        case MSG_SYSCMM_DATA_RESET_PREPARE_REQ:                  ret = "MSG_SYSCMM_DATA_RESET_PREPARE_REQ"; break;
        case MSG_IPC_PVM_DATA_RESET_PREPARE_RES:                 ret = "MSG_IPC_PVM_DATA_RESET_PREPARE_RES"; break;
        case MSG_IPC_SYS_DATA_RESET_PREPARE_RES:                 ret = "MSG_IPC_SYS_DATA_RESET_PREPARE_RES"; break;
        case MSG_SYSCMM_DATA_RESET_REQ:                          ret = "MSG_SYSCMM_DATA_RESET_REQ"; break;
        case MSG_IPC_PVM_DATA_RESET_START_RES:                   ret = "MSG_IPC_PVM_DATA_RESET_START_RES"; break;
        case MSG_IPC_PVM_DATA_RESET_COMPLETE_RES:                ret = "MSG_IPC_PVM_DATA_RESET_COMPLETE_RES"; break;
        case MSG_IPC_RESUME_RESERVATION:                         ret = "MSG_IPC_RESUME_RESERVATION"; break;
        case MSG_IPC_SYS_DATA_RESET_START_RES:                   ret = "MSG_IPC_SYS_DATA_RESET_START_RES"; break;
        case MSG_IPC_SYS_DATA_RESET_COMPLETE_RES:                ret = "MSG_IPC_SYS_DATA_RESET_COMPLETE_RES"; break;
        case MSG_IPC_SYS_STARTUP_TYPE_RES:                       ret = "MSG_IPC_SYS_STARTUP_TYPE_RES"; break;
        case MSG_POWER_POLICY_APPLY_RESERVATION:                 ret = "MSG_POWER_POLICY_APPLY_RESERVATION"; break;
        case MSG_POWER_POLICY_APPLY_FINISHED:                    ret = "MSG_POWER_POLICY_APPLY_FINISHED"; break;
        case MSG_POWER_POLICY_APPLY_TIMEOUT:                     ret = "MSG_POWER_POLICY_APPLY_TIMEOUT"; break;
        case MSG_INTERNAL_FACTORY_RESET_REQ:                     ret = "MSG_INTERNAL_FACTORY_RESET_REQ"; break;
        case MSG_INTERNAL_STARTUP_TYPE_REQ:                      ret = "MSG_INTERNAL_STARTUP_TYPE_REQ"; break;
        case MSG_SYSCMM_ENDING_START_RES:                        ret = "MSG_SYSCMM_ENDING_START_RES";break;
        case MSG_SYSCMM_ENDING_CANCEL_RES:                       ret = "MSG_SYSCMM_ENDING_CANCEL_RES";break;
        case MSG_SYSCMM_ENDING_FINISH_RES:                       ret = "MSG_SYSCMM_ENDING_FINISH_RES";break;
        case MSG_SYSCMM_REFRESH_RESPONSE:                        ret = "MSG_SYSCMM_REFRESH_RESPONSE";break;
        case MSG_IPC_REFRESH_REQ:                                ret = "MSG_IPC_REFRESH_REQ";break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ:      ret = "MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ";break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ:        ret = "MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ";break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ:     ret = "MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ";break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ:      ret = "MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ";break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ:        ret = "MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ";break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ:     ret = "MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ";break;
        case MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT:         ret = "MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT";break;
        case MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT:           ret = "MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT";break;
        case MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT:        ret = "MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT";break;
        case MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT:         ret = "MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT";break;
        case MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT:           ret = "MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT";break;
        case MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT:        ret = "MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT";break;
        case MSG_INTERNAL_DEACTIVATION_RES_TIMEOUT:              ret = "MSG_INTERNAL_DEACTIVATION_RES_TIMEOUT";break;
        case MSG_INTERNAL_ENDING_FINISH_RES_TIMEOUT:             ret = "MSG_INTERNAL_ENDING_FINISH_RES_TIMEOUT";break;
        case MSG_INTERNAL_DUMMY_COLD_BOOT_COMPLETED:             ret = "MSG_INTERNAL_DUMMY_COLD_BOOT_COMPLETED";break;
        case MSG_INTERNAL_DUMMY_HOT_BOOT_COMPLETED:              ret = "MSG_INTERNAL_DUMMY_HOT_BOOT_COMPLETED";break;
        default:                                                 ret = "Unknown"; break;
    }

    return ret;
}

/**
 * @fn void OemVehicleHalIpc::setDebug(const bool debug)
 * @brief  Sets the debug mode.
 * @param  debug[in] : The desired state of debug mode.
 */
void OemVehicleHalIpc::setDebug(const bool debug) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    APLOGI("[%s](%d) set ipc debug as %d", __func__, __LINE__, debug);
    setIpcDebugEnable(debug);
}

/**
 * @fn bool OemVehicleHalIpc::isDebug()
 * @brief  Checks if debug mode is enabled.
 * @return True if debug mode is enabled, false otherwise.
 */
bool OemVehicleHalIpc::isDebug() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const bool debug = isIpcDebugEnable();
    APLOGI("[%s](%d) current ipc debug is %d", __func__, __LINE__, debug);

    return debug;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
