/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "IpcWrapper"
#include "Logger.h"
#include <chrono>
#include <queue>
#include <mutex>
#include <unordered_map>
#include <algorithm>
#include <android-base/properties.h>
#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <usrcmmlib.h>
#include <stdlib.h>
#include <asm/siginfo.h>
#include <utils/SystemClock.h>
// #include <cfg/cfglib.h> to remove
#include <OemVehicleHalTypes.h>
#include <cutils/android_reboot.h>
#include "IpcWrapper.h"
#include "IpcWrapperInternal.h"
#include "ExtendedMessageHandler.h"
#include "StringUtils.h"
#include <honda/oem/modules/HondaPowerDispatcher.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

constexpr uint8_t BUFFER_SIZE             = 5U;
constexpr int CONFIG_TOOL_RETURN_VALUE_OK = 0;
constexpr int CONFIG_TOOL_RETURN_VALUE_NG = -1;

constexpr auto SYSTEM_PROPERTY_IPC_READY = "vendor.ipc.ready";
constexpr auto SYSTEM_PROPERTY_DM_READY = "vendor.domainmanager.ready";

static void sendEmptyMessage(const int what);
static void sendMessage(const int what, const int arg1, const int arg2);
static void onSmStatusChangeReq(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason);
static void onSmStatusChangeReqInternal(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason);
static void sendPowerModeReq(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason);
static void onSmInitComplete(void);
static void onSmStartupConfirmation(void);
static void onSmResumeReservation(void);
// static void onSmShutdownPrepareReq(void);
// static void onSmShutdownPrepareReqInternal(void);
static void onSmShutdownReq(void);
static void onSmShutdownReqInternal(void);
static void onSmSuspendReq(void);
static void onSmSuspendReqInternal(void);
// static void onReceiveDeactivationSuppressionKeepAliveRequest(const smIF_timedmode_event timedmode_event);
// static void onReceiveDeactivationSuppressionKeepAliveRequestInternal(const int suppressionReason, const smIF_timedmode_event timedmode_event);
// static void onSmDataResetPreRes(const smIF_data_reset_kind data_reset_kind, const smIF_result result);
// static void onSmDataResetRes(const smIF_userdata_state state, const smIF_result result);
static void sendEventIfQueued(void);
static void sendEvent(const int message_id, const bool need_response);
static void sendEvent(const int message_id, const bool need_response, const int arg);
static void sendEvent(const int message_id, const int message_arg1, const int message_arg2, const bool need_response, const int arg);
static void sendEvent(const PowerModeEvent event);
static bool getDebugSequenceModeInternal();
// static int convertTimedModeEventToSuppressionReason(const smIF_timedmode_event timedModeEvent);
static VendorPowerState convertPowerModeToVendorPowerState(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason);
static string getGVM_PowerModeString(const SS::GVM_PowerMode powerMode);
static string getSmResultString(const SmIF_Result result);
// static string getSmTimedModeEventString(const smIF_timedmode_event event);
static SS::GVM_PowerMode castIntToPowerMode(const int power_mode_num);

/* for SYSTEM IPC START */
static uint8_t getSingleFrameData(std::vector<uint8_t>& usrDataFrame);
static void setBootTypeSysProp(std::vector<uint8_t>& usrDataFrame);
static void setSocStartupTypeSysProp(std::vector<uint8_t>& usrDataFrame);
static void handleAccIgStatus(std::vector<uint8_t>& usrDataFrame, const CommandOperationCode opc);
static void setCanBusStatusSysProp(std::vector<uint8_t>& usrDataFrame, const CommandOperationCode opc);
static void setWelcomeAndOpeningDirectionSettingSysProp(std::vector<uint8_t>& usrDataFrame);
static bool isBitSet(const uint8_t value, const uint8_t bitPosition);
static void setDirectionStatusSysProp(std::vector<uint8_t>& usrDataFrame);
static void setCarModeSysProp(std::vector<uint8_t>& usrDataFrame);
static void setResetTypeSysProp(std::vector<uint8_t>& usrDataFrame);

static bool isPowerManagerCommand(const uint8_t category, const uint8_t opc);
static bool isOpcAndDataValid(const unsigned int opc, const unsigned char * pData, const unsigned int length);
static bool verifyDataLength(const uint8_t opc, const uint8_t length);
static uint8_t getOpcLengthMapValue(const uint8_t opc);
static string getAccIgStatusString(const uint8_t value);

static void *                           spUsrCmmCtrl = nullptr;
static void shutdownNoticeSync();
/* for SYSTEM IPC END */

/* for ConfigTools START */
static int initDataResetTypeToCfg();
static int writeDataResetTypeToCfg(const SysCmmSystemClearType type);
static SysCmmSystemClearType readDataResetTypeFromCfg();
/* for ConfigTools END */

static std::mutex                           sMtx;
static std::queue<PowerModeEvent>           sEventQueue;
static sp<ExtendedMessageHandler>           sMessageHandler;
static std::unordered_map<uint8_t, uint8_t> sOpcLengthMap;

const uint8_t MAP_LENGTH_NOT_FOUND       = 255U;
const uint8_t COMMAND_PARAM_INVALID      = 255U;
const int IPC_STATUS_OK                  = 0;
const int IPC_STATUS_NULL_DATA           = -1;
const int IPC_STATUS_INVALID_DATA        = -2;

// Test Code
static int sIpcErrorStatus = IPC_STATUS_OK;
static bool sDebugSeqMode = false;

/**
 * @fn IpcWrapper::IpcWrapper(const sp<ExtendedMessageHandler> messageHandler)
 * @brief Constructor for IpcWrapper.
 * @param messageHandler[in] : Smart pointer to ExtendedMessageHandler.
 */
IpcWrapper::IpcWrapper(const sp<ExtendedMessageHandler> messageHandler)
    : mDomainManagerClient(
        // on Power Mode Change Request
        [this](const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason) {
            this->exec_cbfunc_StatusChange_Req(powerMode, reason);
        },
        // on Startup Confirmation Response
        [this]() {
            APLOGI("VHAL <- PVM: STARTUP CONFIRMATION RESPONSE");
            this->mStartupNotifTimerPvm.stop();
            this->exec_cbfunc_startup_confirmation();
        }
    ),
    mStartupNotifTimerPvm([this]() {
        if (!this->sendStartupNotificationToDomainManager()) {
            APLOGE("[ERROR] Cannot send Startup Notification to PVM");
        }
    }),
    mStartupNotifTimerVip([]() {
        sendEmptyMessage(MSG_INTERNAL_STARTUP_TYPE_REQ);
    })
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    const std::unique_lock<std::mutex> lock(sMtx);
    std::queue<PowerModeEvent>().swap(sEventQueue);

    sMessageHandler = messageHandler;
    mInitialized = false;

    initializeOpcLengthMap();

    APLOGI("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn IpcWrapper::initialize()
 * @brief initialize IpcWrapper.
 * @return result : Result of initialize. true for success, false for failure.
 */
bool IpcWrapper::initialize()
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);
    bool ret = true;

    if (!mInitialized) {
        APLOGI("[%s](%d) Starting USRCMMD and DomainManager connection threads", __func__, __LINE__);

        // usrcmmd connection thread
        mIpcConnThread = std::thread([this] {
            APLOGI("Waiting for USRCMMD start! prop: %s", SYSTEM_PROPERTY_IPC_READY);
            while (android::base::GetIntProperty(SYSTEM_PROPERTY_IPC_READY, 0) == 0) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            APLOGI("USRCMMD started! (%s). Trying to connect...", SYSTEM_PROPERTY_IPC_READY);

            bool success = false;
            while (!success) {
                success = this->initializeUsrCmm();
                if (!success) {
                    APLOGF("[%s](%d) failed to connect with USRCMMD.", __func__, __LINE__);
                } else {
                    APLOGI("[%s](%d) Connection with USRCMMD has been established", __func__, __LINE__);
                    sendStartupNotificationToVIP();
                }

                // Trying to establish connection with usrcmmd in endless loop - attempt each 100 milliseconds
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        });

        // DomainManager connection thread
        mDmConnThread = std::thread([this](){
            APLOGI("Waiting for DomainManager start! prop: %s", SYSTEM_PROPERTY_DM_READY);
            while (android::base::GetIntProperty(SYSTEM_PROPERTY_DM_READY, 0) == 0) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            APLOGI("DomainManager started! (%s). Trying to connect...", SYSTEM_PROPERTY_DM_READY);

            bool success = false;
            while (!success) {
                success = this->mDomainManagerClient.connect();
                if (!success) {
                    APLOGF("[%s](%d) failed to connect with DomainManager.", __func__, __LINE__);
                } else {
                    APLOGI("[%s](%d) Connection with DomainManager has been established", __func__, __LINE__);
                    this->exec_cbfunc_init_complete(); // onSmInitComplete
                }

                // Trying to establish connection with DomainManager in endless loop - attempt each 100 milliseconds
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        });

        ret = true;
        mInitialized = true;
    } else {
        APLOGW("[%s](%d) already initialized.", __func__, __LINE__);
        ret = false;
    }

    APLOGI("[%s](%d) EXIT", __func__, __LINE__);
    return ret;
}

/**
 * @fn IpcWrapper::~IpcWrapper()
 * @brief Destructor for IpcWrapper.
 */
IpcWrapper::~IpcWrapper()
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    if(mIpcConnThread.joinable()) {
        mIpcConnThread.join();
    }

    if(mDmConnThread.joinable()) {
        mDmConnThread.join();
    }

    APLOGI("[%s](%d) EXIT", __func__, __LINE__);
    return;
}

/**
 * @fn IpcWrapper::finalize()
 * @brief finalize IpcWrapper.
 * @return result : Result of finalize. true for success, false for failure.
 */
bool IpcWrapper::finalize()
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);
    bool success;
    bool ret = true;

    if ( mInitialized ) {
            // finalize usrcmm connection
            success = finalizeUsrCmm();
            if ( !success ) {
                APLOGE("[%s](%d) failed to finalize UsrCmm.", __func__, __LINE__);
                ret = false;
            } else {
                mInitialized = false;
                ret = true;
            }

            // finalize DomainManager connection
            mDomainManagerClient.disconnect();
    } else {
        APLOGW("[%s](%d) Not initialized yet.", __func__, __LINE__);
        ret = false;
    }

    APLOGI("[%s](%d) EXIT", __func__, __LINE__);
    return ret;
}

/**
 * @fn void IpcWrapper::initializeOpcLengthMap()
 * @brief Define the data size for each message between Sys-Soc.
 */
void IpcWrapper::initializeOpcLengthMap()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::ACC_IG_STATUS)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::CAN_BUS_STATUS)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::STARTUP_TYPE_CONFIRM)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::STARTUP_TYPE_NOTI)] = 11U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::SHUTDOWN_NOTICE)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::GVM_ANIMATION_START_REQ)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::GVM_ANIMATION_CANCEL_REQ)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::REFRESH_REQ)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_PREPARE_RES)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_RES)] = 1U;
    sOpcLengthMap[static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_COMPLETE_RES)] = 1U;
}

bool IpcWrapper::sendStartupNotificationToDomainManager() {
    APLOGD("VHAL -> PVM Sending STARTUP NOTIFICATION");
    virt::PowerMngrMsg notifMsg{virt::PowerMngrMsgId::eStartupNotification, {}};
    return mDomainManagerClient.sendPowerMessage(notifMsg);
}

/**
 * @fn int sendPowerModeChangeResponse(const SmIF_Result result)
 * @brief  Sends StatusChange Response to StateManager Client.
 * @param  result[in] : Result of StatusChange Request.
 * @return ret : Result of Status Change Response.
 */
int IpcWrapper::sendPowerModeChangeResponse(const SmIF_Result result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    int ret = -1;

    {
        const std::unique_lock<std::mutex> lock(sMtx);

        if (sEventQueue.empty()) {
            APLOGE("[%s](%d) no request queue", __func__, __LINE__);
            ret = -1;
        } else {
            if (getDebugSequenceModeInternal()) {
                APLOGW("[%s](%d) Because debug mode is enabled, StatusChange Responses will not be sent.", __func__, __LINE__);
                ret = 0;
            }
            else
            {
                const PowerModeEvent frontEvent = sEventQueue.front();
                const SS::GVM_PowerMode powerMode = castIntToPowerMode(frontEvent.arg);
                if (powerMode != SS::GVM_PowerMode::eInvalid) {
                    SEQ_APHLOGI("VHAL -> SM: Status Change Response(powerMode: %s(%d), VendorPowerState: %s(%d), result: %s(%d))", __func__, __LINE__,
                        getGVM_PowerModeString(powerMode).c_str(), frontEvent.arg,
                        getVendorPowerStateString(static_cast<VendorPowerState>(frontEvent.message_arg1)).c_str(), frontEvent.message_arg1,
                        getSmResultString(result).c_str(), (int)result
                    );

                    virt::PowerMngrMsg pmMsg{virt::PowerMngrMsgId::ePowerModeChangeResponse, {}};
                    pmMsg.data.pmChangeResp_GVM.powerMode = powerMode;
                    pmMsg.data.pmChangeResp_GVM.status = ((int)result == smIF_OK);
                    bool sendOk = mDomainManagerClient.sendPowerMessage(pmMsg);
                    ret = sendOk ? smIF_OK : smIF_NOK;
                    if (ret != 0) {
                        SEQ_APHLOGE("VHAL <-- SM!!: Failed: Status Change Response, result_code: %d", __func__, __LINE__, ret);
                    } else {
                        // TODO: DomainManager and PVM does not support shutdown or suspend requests
                        // so here we simulate that to finalize that Shutdown Sequence
                        if (powerMode == SS::GVM_PowerMode::eSuspendToRam) {
                            ALOGI("<<< SIMULATING SM SUSPED REQUEST >>>");
                            onSmSuspendReq();
                        } else if (powerMode == SS::GVM_PowerMode::eDeepSleep) {
                            ALOGI("<<< SIMULATING SM SHUTDOWN REQUEST >>>");
                            onSmShutdownReq();
                        }
                    }
                } else {
                    APLOGE("[%s](%d) power mode is invalid parameter: %d", __func__, __LINE__, frontEvent.arg);
                    ret = -1;
                }
            }
            sEventQueue.pop();
            sendEventIfQueued();
        }

        return ret;
    }
}

// /**
//  * @fn int IpcWrapper::notify_smIF_GVM_PM_send_Timed_Mode_Enable_Event_Notification(const int suppressionReason, const int keepScreen)
//  * @brief  Sends Timed Mode Enable Event to StateManager Client.
//  * @param suppressionReason [in] The type of the suppression reason for which the keep-alive signal is being sent.
//  * @param keepScreen [in] A value indicating whether to keep the screen ON or OFF.
//  * @param isActive [in] A value indicating whether to TimedMode Enable(true) or Disable(false).
//  * @return ret : Result of Timed Mode Event Notification.
//  */
// int IpcWrapper::notify_smIF_GVM_PM_send_Timed_Mode_Event_Notification(const int suppressionReason, const bool keepScreen, const bool isActive)
// {
//     APLOGD("[%s](%d) ENTER, suppressionReason=%d, keepScreen=%d", __func__, __LINE__, suppressionReason, keepScreen);
//     int ret;

//     const smIF_timedmode_event event = convertSuppressionReasonToTimedModeEvent(suppressionReason, keepScreen);
//     SEQ_APHLOGI("VHAL -> SM: TimedMode Request(smIF_timedmode_event: %s(%d), isActive: %s), suppressionReason: %d, keepScreen: %s", __func__, __LINE__,
//         getSmTimedModeEventString(event).c_str(), static_cast<uint8_t>(event),
//         isActive ? "ACTIVE" : "INACTIVE",
//         suppressionReason,
//         keepScreen ? "true" : "false");

//     if (isActive) {
//         ret = smIF_GVM_PM_send_TimedMode_Noti(event, smIF_ACTIVE);
//     } else {
//         ret = smIF_GVM_PM_send_TimedMode_Noti(event, smIF_INACTIVE);
//     }
//     if (ret != 0) {
//         SEQ_APHLOGE("VHAL <-- SM!!: Failed: TimedMode Request, result_code: %d", __func__, __LINE__, ret);
//     }
//     return ret;
// }

// /**
//  * @fn smIF_timedmode_event IpcWrapper::convertSuppressionReasonToTimedModeEvent(const int suppressionReason, const int keepScreen)
//  * @brief Converts suppression reason to a corresponding Timed Mode Event.
//  * @param suppressionReason [in] The type of the suppression reason for which the keep-alive signal is being sent.
//  * @param keepScreen [in] A value indicating whether to keep the screen ON or OFF.
//  * @return smIF_timedmode_event : The corresponding Timed Mode Event for the given suppression reason.
//  */
// smIF_timedmode_event IpcWrapper::convertSuppressionReasonToTimedModeEvent(const int suppressionReason, const bool keepScreen) const {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     smIF_timedmode_event event;
//     switch(suppressionReason)
//     {
//         case static_cast<uint8_t>(SysCmmDeactivationSuppressionReason::BACKUP_RESTORE):
//             event = TIMED_MODE_BACKUP_RESTORE;
//             break;
//         case static_cast<uint8_t>(SysCmmDeactivationSuppressionReason::SETTINGS):
//             event = TIMED_MODE_SETTING;
//             break;
//         case static_cast<uint8_t>(SysCmmDeactivationSuppressionReason::GCC):
//             event = TIMED_MODE_GCC;
//             break;
//         case static_cast<uint8_t>(SysCmmDeactivationSuppressionReason::OTA):
//             if (keepScreen == true)
//             {
//                 event = TIMED_MODE_OTA_FIRST;
//             }
//             else
//             {
//                 event = TIMED_MODE_OTA_SECOND;
//             }
//             break;
//         case static_cast<uint8_t>(SysCmmDeactivationSuppressionReason::PERSONALIZATION):
//             event = TIMED_MODE_PERSONALIZE;
//             break;
//         default:
//             event = smIF_MAX_TIMEDMODE_EVENT;
//             break;
//     }
//     APLOGD("[%s](%d) suppressionReason=%d to smIF_timedmode_event=%d", __func__, __LINE__, static_cast<uint8_t>(event), suppressionReason);
//     return event;
// }

/**
 * @fn void IpcWrapper::sendRefreshResponse(const int32_t result)
 * @brief  Sends Refresh Response to SYSTEM IPC.
 * @param result [in] Result of refresh response.
 */
void IpcWrapper::sendRefreshResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> v;

    if ( result == REFRESH_RES_REQUIRED ) {
        APLOGI("[%s](%d) Refresh REQUIRED.", __func__, __LINE__);
        (void)v.emplace_back(static_cast<uint8_t>(CommandParamRefreshResType::REQUIRED));
    } else {
        APLOGI("[%s](%d) Refresh NO_REQUIRED.", __func__, __LINE__);
        (void)v.emplace_back(static_cast<uint8_t>(CommandParamRefreshResType::NO_REQUIRED));
    }

    SEQ_APLOGI("VHAL -> SYS: Refresh Confirm Response(%s)", __func__, __LINE__,
                ((result == REFRESH_RES_REQUIRED) ? "REQUIRED" : "NO_REQUIRED"));
    (void)vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM),
                            static_cast<uint8_t>(CommandOperationCode::REFRESH_RES),
                            0x00U,
                            v,
                            static_cast<uint8_t>(v.size()));
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

// /**
//  * @fn int IpcWrapper::notify_smIF_GVM_PM_send_keep_timed_res(const int suppressionReason, const bool keepScreen)
//  * @brief  Sends DeactivationSuppression KeepAlive Response to StateManager Client.
//  * @param suppressionReason [in] Type of suppression reason related to the keep-alive signal.
//  * @param keepScreen [in] A value indicating whether to keep the screen ON or OFF.
//  * @return ret : Result of DeactivationSuppression KeepAlive Response.
//  */
// int IpcWrapper::notify_smIF_GVM_PM_send_keep_timed_res(const int suppressionReason, const bool keepScreen)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     int ret;
//     {
//         const smIF_timedmode_event event = convertSuppressionReasonToTimedModeEvent(suppressionReason, keepScreen);
//         SEQ_APLOGI("VHAL -> SM: TimedMode KeepAlive Response(smIF_timedmode_event: %s(%d)), suppressionReason: %d, keepScreen: %d", __func__, __LINE__,
//                 getSmTimedModeEventString(event).c_str(), static_cast<uint8_t>(event),
//                 suppressionReason, keepScreen);
//         ret = smIF_GVM_PM_send_keep_timed_res(event);
//         if (ret != 0) {
//             SEQ_APHLOGE("VHAL <-- SM!!: Failed: TimedMode KeepAlive Response, result_code: %d", __func__, __LINE__, ret);
//         }
//         return ret;
//     }
// }

// /**
//  * @fn int IpcWrapper::sendDataResetPrepareReqToPvm(const int type)
//  * @brief  Sends DataReset Pre-Request to StateManager Client.
//  * @param type [in] Type of data reset.
//  * @return ret : Result of DataReset Pre-Request.
//  * TODO: Waiting for the implementation of SM Client
//  * System clear type : 0: FACTORY 1:DIAG 2:USER_DATA
//  */
// int IpcWrapper::sendDataResetPrepareReqToPvm(const int type) const
// {
//     APLOGD("[%s](%d) ENTER, type = %d", __func__, __LINE__, type);
//     int ret = smIF_result::smIF_NOK;
//     smIF_data_reset_kind smKind = smIF_data_reset_kind::USER_DATA_RESET;
//     const SysCmmSystemClearType clearType = static_cast<SysCmmSystemClearType>(type);

//     switch (clearType) {
//         case SysCmmSystemClearType::FACTORY:
//             smKind = smIF_data_reset_kind::FACTORY_RESET;
//             break;
//         case SysCmmSystemClearType::DIAG:
//             smKind = smIF_data_reset_kind::FACTORY_RESET;
//             break;
//         case SysCmmSystemClearType::USER_DATA:
//             smKind = smIF_data_reset_kind::USER_DATA_RESET;
//             break;
//         default:
//             break;
//     }

//     APLOGI("[%s](%d) [smKind = (%d)]", __func__, __LINE__, smKind);
//     ret = smIF_GVM_PM_send_datareset_pre_req(smKind);
//     if ( smIF_result::smIF_OK == ret ) {
//         APLOGI("[%s](%d) smIF_GVM_PM_send_datareset_pre_req() [smKind = (%d)][return code = (%d)]", __func__, __LINE__, smKind, ret);

//         if ( writeDataResetTypeToCfg(clearType) != IPC_RET_OK ) {
//             APLOGE("[%s](%d) writeDataResetTypeToCfg() failed.", __func__, __LINE__);
//         }
//     } else {
//         APLOGE("[%s](%d) smIF_GVM_PM_send_datareset_pre_req() [smKind = (%d)][return code = (%d)]", __func__, __LINE__, smKind, ret);
//     }
//     return ret;
// }

// /**
//  * @fn int IpcWrapper::sendDataResetStartReqToPvm()
//  * @brief Sends DataReset Request start to SM.
//  * @return ret : Result of DataReset Request.
//  */
// int IpcWrapper::sendDataResetStartReqToPvm() const
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     int ret = smIF_result::smIF_NOK;

//     APLOGI("[%s](%d) [state = (smIF_START)]", __func__, __LINE__);

//     ret = smIF_GVM_PM_send_datareset_req(smIF_userdata_state::smIF_START);
//     if ( smIF_result::smIF_OK == ret ) {
//         APLOGI("[%s](%d) smIF_GVM_PM_send_datareset_req() [smIF_userdata_state = (smIF_START)][return code = (%d)]", __func__, __LINE__, ret);
//     } else {
//         APLOGE("[%s](%d) smIF_GVM_PM_send_datareset_req() [smIF_userdata_state = (smIF_START)][return code = (%d)]", __func__, __LINE__, ret);
//     }
//     return ret;
// }

// /**
//  * @fn int IpcWrapper::sendDataResetCompleteReqToPvm()
//  * @brief Sends DataReset Request complete to SM.
//  * @return ret : Result of DataReset Request.
//  */
// int IpcWrapper::sendDataResetCompleteReqToPvm() const
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     int ret = smIF_result::smIF_NOK;

//     APLOGI("[%s](%d) [state = (smIF_COMPLETED)]", __func__, __LINE__);

//     ret = smIF_GVM_PM_send_datareset_req(smIF_userdata_state::smIF_COMPLETED);
//     if ( smIF_result::smIF_OK == ret ) {
//         APLOGI("[%s](%d) smIF_GVM_PM_send_datareset_req() [smIF_userdata_state = (smIF_COMPLETED)][return code = (%d)]", __func__, __LINE__, ret);
//     } else {
//         APLOGE("[%s](%d) smIF_GVM_PM_send_datareset_req() [smIF_userdata_state = (smIF_COMPLETED)][return code = (%d)]", __func__, __LINE__, ret);
//     }
//     return ret;
// }


// /**
//  * @fn int initDataResetType()
//  * @brief int data reset type.
//  */
// int IpcWrapper::initDataResetType() const
// {
//     return initDataResetTypeToCfg();
// }

// /**
//  * @fn int readDataResetType()
//  * @brief Read data reset type.
//  * @return Success: data reset type, else SysCmmSystemClearType::INVALID.
//  */
// int IpcWrapper::readDataResetType() const
// {
//     return static_cast<int>(readDataResetTypeFromCfg());
// }

// /* Temp Process start */
// /**
//  * @brief update Factory Reset Flag to step2
//  */
// void IpcWrapper::updateDataResetType() const
// {
//     const SysCmmSystemClearType type = readDataResetTypeFromCfg();

//     APLOGD("[%s](%d) ENTER [type = (%d)]", __func__, __LINE__, type);

//     if (SysCmmSystemClearType::FACTORY == type) {
//         (void)writeDataResetTypeToCfg(SysCmmSystemClearType::FACTORY_AFTER_RECOVERY_MODE);
//     } else if (SysCmmSystemClearType::DIAG == type) {
//         (void)writeDataResetTypeToCfg(SysCmmSystemClearType::DIAG_AFTER_RECOVERY_MODE);
//     } else {
//         /* do nothing. */
//     }
// }
// /* Temp Process stop */

// /**
//  * @fn int notify_smIF_GVM_PM_send_startup_notification()
//  * @brief  Sends Startup Notification to StateManager Client.
//  * @return ret : Result of StartupNotification.
//  */
// int IpcWrapper::notify_smIF_GVM_PM_send_startup_notification() const {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);

//     SEQ_APHLOGI("VHAL -> SM: Startup Notification", __func__, __LINE__);
//     const int ret = smIF_GVM_PM_send_startup_notification();
//     if (ret != 0) {
//         SEQ_APHLOGE("VHAL <-- SM!!: Failed: Startup Notification, result_code: %d", __func__, __LINE__, ret);
//     }
//     return ret;
// }

// static string getRebootReason(const int32_t reason)
// {
//     string ret;
//     switch (static_cast<SysCmmRebootReason>(reason)) {
//         case SysCmmRebootReason::DIAG:              ret = "diag";break;
//         case SysCmmRebootReason::GCC:               ret = "gcc";break;
//         case SysCmmRebootReason::CAMERA_DIAG:       ret = "camera_diag";break;
//         case SysCmmRebootReason::FAILURE_RECOVERY:  ret = "failure_recovery";break;
//         case SysCmmRebootReason::FACTORY_RESET:     ret = "factory_reset";break;
//         default:                                    ret = "";break;
//     }
//     return ret;
// }

// /**
//  * RESET_IF(PSDCD)
//  * @fn int sendResetReqToPvm(const int32_t reason, const int32_t type)
//  * @param reason [in] Reason of reset request.
//  * @param type [in] Type of reset request.
//  * @brief  Sends Reset Request to PVM.
//  */
// int IpcWrapper::sendResetReqToPvm(const int32_t reason, const int32_t type) const
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     APLOGD("[%s](%d) reset_type: %d, reset_reason: %d", __func__, __LINE__, type, reason);
//     smIF_reboot_type smType = smIF_reboot_type::Reserved_reboottype;
//     smIF_reboot_state smState = smIF_reboot_state::Normal_Reset;
//     smIF_reboot_reason smReason = smIF_reboot_reason::Other_reason;
//     int ret = -1;

//     switch (static_cast<SysCmmRebootTargetType>(type))
//     {
//         case SysCmmRebootTargetType::GVM:
//             smType = smIF_reboot_type::smIF_GVM_Reset;
//             smState = smIF_reboot_state::AutoReset;
//             break;
//         case SysCmmRebootTargetType::SYSTEM:
//             smType = smIF_reboot_type::smIF_System_Reset;
//             break;
//         default:
//             APLOGE("[%s](%d) Unrecognized reset target type: : %d", __func__, __LINE__, type);
//             break;
//     }

//     switch (static_cast<SysCmmRebootReason>(reason))
//     {
//         case SysCmmRebootReason::DIAG:
//             smReason = smIF_reboot_reason::Diag_Reset;
//             break;
//         case SysCmmRebootReason::GCC:
//             smReason = smIF_reboot_reason::GCC_Reset;
//             break;
//         case SysCmmRebootReason::CAMERA_DIAG:
//             smReason = smIF_reboot_reason::Camera_diag;
//             break;
//         case SysCmmRebootReason::FAILURE_RECOVERY:
//             smReason = smIF_reboot_reason::Unknown_reason;
//             break;
//         case SysCmmRebootReason::FACTORY_RESET:
//             smReason = smIF_reboot_reason::FactoryReset_Start;
//             break;
//         case SysCmmRebootReason::RECOVERY_MODE:
//             smReason = smIF_reboot_reason::RecoveryMode;
//             break;
//         default:
//             APLOGE("[%s](%d) Unrecognized reset reason: : %d", __func__, __LINE__, reason);
//             break;
//     }

//     APLOGI("[%s](%d) [smType = (%d)][smState = (%d)][smReason = (%d)][smComponent = (%d)]", __func__, __LINE__, smType, smState, smReason, smIF_req_comp::smIF_VehicleHAL);
//     ret = smIF_GVM_send_Reset_req(smType, smState, smReason, smIF_req_comp::smIF_VehicleHAL);
//     if ( smIF_result::smIF_OK == ret ) {
//         APLOGI("[%s](%d) [return code = (%d)]", __func__, __LINE__, ret);

//         if (SysCmmRebootTargetType::GVM == static_cast<SysCmmRebootTargetType>(type)) {
//             if (SysCmmRebootReason::RECOVERY_MODE == static_cast<SysCmmRebootReason>(reason)) {
//                 sendEmptyMessage(MSG_INTERNAL_FACTORY_RESET_REQ);
//             } else {
//                 if (android_reboot(ANDROID_RB_RESTART2, 0, getRebootReason(reason).c_str()) != 0) {
//                     APLOGE("[%s](%d) android_reboot failed.", __func__, __LINE__);
//                 }
//             }
//         }

//     } else {
//         APLOGE("[%s](%d) [return code = (%d)]", __func__, __LINE__, ret);
//     }
//     return ret;
// }

// /**
//  * @fn int sendFactoryResetEndNtfToPvm()
//  * @brief  Sends Factory Reset End Notify to PVM.
//  */
// int IpcWrapper::sendFactoryResetEndNtfToPvm() const
// {
//    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//    int ret = -1;
//    ret = smIF_GVM_PM_send_factreset_comp();
//    if ( smIF_result::smIF_OK == ret ) {
//        APLOGI("[%s](%d) [return code = (%d)]", __func__, __LINE__, ret);
//    } else {
//        APLOGE("[%s](%d) [return code = (%d)]", __func__, __LINE__, ret);
//    }
//    return ret;
// }

/**
 * @fn void exec_cbfunc_StatusChange_Req(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
 * @brief  Executes status change request callback.
 * @param  powerMode[in] : Power mode.
 * @param  reason[in] : Reason to power mode change.
 */
void IpcWrapper::exec_cbfunc_StatusChange_Req(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    onSmStatusChangeReqInternal(powerMode, reason);
}

/**
 * @fn void exec_cbfunc_startup_confirmation(void)
 * @brief  Executes startup confirmation callback.
 */
void IpcWrapper::exec_cbfunc_startup_confirmation(void) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    onSmStartupConfirmation();
}

/**
 * @fn void exec_cbfunc_resume_reservation(void)
 * @brief  Executes resume reservation callback.
 */
void IpcWrapper::exec_cbfunc_resume_reservation(void) const
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);

    onSmResumeReservation();
}


/**
 * @fn exec_cbfunc_init_complete(void)
 * @brief  Executes initialization complete callback.
 */
void IpcWrapper::exec_cbfunc_init_complete(void) const {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    onSmInitComplete();
}

/**
 * @fn void exec_cbfunc_shutdown_req(void)
 * @brief  Executes shutdown request callback.
 */
void IpcWrapper::exec_cbfunc_shutdown_req(void) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    onSmShutdownReqInternal();
}

/**
 * @fn void exec_cbfunc_suspend_req(void)
 * @brief  Executes suspend request callback.
 */
void IpcWrapper::exec_cbfunc_suspend_req(void)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    onSmSuspendReqInternal();
}

// /**
//  * @fn void IpcWrapper::exec_cbfunc_deactivation_suppression_keep_alive_notification(const int suppressionReason, const bool keepScreen)
//  * @brief Executes keep alive notification callback.
//  * @param suppressionReason [in] The type of the suppression reason for which the keep-alive signal is being sent.
//  * @param keepScreen [in] A value indicating whether to keep the screen ON or OFF.
//  */
// void IpcWrapper::exec_cbfunc_deactivation_suppression_keep_alive_notification(const int suppressionReason, const bool keepScreen)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     const smIF_timedmode_event event = convertSuppressionReasonToTimedModeEvent(suppressionReason, keepScreen);
//     onReceiveDeactivationSuppressionKeepAliveRequest(event);
// }

/**
 * @fn bool sendEventIfQueued()
 * @brief  if queue is not empty, send the front queue event.
 */
static void sendEventIfQueued()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    while (!sEventQueue.empty())
    {
        const PowerModeEvent frontEvent = sEventQueue.front();
        APLOGD("[%s](%d) now send event, message_id:%d, need_response:%d",
                    __func__, __LINE__, frontEvent.message_id, frontEvent.need_response);
        sendMessage(frontEvent.message_id, frontEvent.message_arg1, frontEvent.message_arg2);

        if (!frontEvent.need_response) {
            sEventQueue.pop();
        } else {
            // wait for response. stop to send events.
            break;
        }
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn bool sendEvent(const int message_id, const bool need_response)
 * @brief  send event from lower layer to Vehicle HAL.
 * @param  message_id[in] : Message ID represent event.
 * @param  need_response[in] : Whether this event need response.
 */
static void sendEvent(const int message_id, const bool need_response)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendEvent(message_id, need_response, -1);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn bool sendEvent(int message_id, const bool need_response, int arg)
 * @brief  send event from lower layer to Vehicle HAL.
 * @param  message_id[in] : Message ID represent event.
 * @param  need_response[in] : Whether this event need response.
 * @param  arg[in] : Extra information.
 */
static void sendEvent(const int message_id, const bool need_response, const int arg)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendEvent(PowerModeEvent{message_id, need_response, arg, -1, -1});
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void sendEvent(const int message_id, const int message_arg1, const int message_arg2, const bool need_response, const int arg)
 * @brief  send event from lower layer to Vehicle HAL.
 * @param  message_id[in] : Message ID represent event.
 * @param  message_arg1[in] : First argument of Message argument.
 * @param  message_arg2[in] : Second argument of Message argument.
 * @param  need_response[in] : Whether this event need response.
 * @param  arg[in] : Extra information.
 */
static void sendEvent(const int message_id, const int message_arg1, const int message_arg2, const bool need_response, const int arg)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendEvent(PowerModeEvent{message_id, need_response, arg, message_arg1, message_arg2});
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn bool sendEvent(const PowerModeEvent event)
 * @brief  send event from lower layer to Vehicle HAL.
 * @param  event[in] : Instance of event information.
 */
static void sendEvent(const PowerModeEvent event)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (sEventQueue.empty()) {
        APLOGD("[%s](%d) now send event, message_id:%d, need_response:%d",
                    __func__, __LINE__, event.message_id, event.need_response);
        sendMessage(event.message_id, event.message_arg1, event.message_arg2);

        if (event.need_response) {
            sEventQueue.push(event);
        }
    } else {
        APLOGD("[%s](%d) another request running, send message later", __func__, __LINE__);
        APLOGD("[%s](%d) [queued event info] message_id:%d, need_response:%d",
                    __func__, __LINE__, event.message_id, event.need_response);
        sEventQueue.push(event);
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn bool getDebugSequenceModeInternal()
 * @brief  Retrieve the current status of debug sequence mode.
 * @return The status of debug sequence mode: true if enabled, false otherwise.
 */
static bool getDebugSequenceModeInternal() {
#ifdef VHAL_IPC_TEST
    APLOGV("[%s](%d) ENTER", __func__, __LINE__);
#endif // VHAL_IPC_TEST
    return sDebugSeqMode;
}

// /**
//  * @fn int IpcWrapper::convertTimedModeEventToSuppressionReason(const smIF_timedmode_event timedModeEvent)
//  * @brief Converts corresponding Timed Mode Event to suppression reason.
//  * @param smIF_timedmode_event : The corresponding Timed Mode Event for the given suppression reason..
//  * @param keepScreen [in] A value indicating whether to keep the screen ON or OFF.
//  * @return smIF_timedmode_event : The corresponding suppression reason for the given Timed Mode Event.
//  */
// static int convertTimedModeEventToSuppressionReason(const smIF_timedmode_event timedModeEvent)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     int suppressionReason;
//     switch(timedModeEvent)
//     {
//         case TIMED_MODE_BACKUP_RESTORE:
//             suppressionReason = static_cast<int32_t>(SysCmmDeactivationSuppressionReason::BACKUP_RESTORE);
//             break;
//         case TIMED_MODE_SETTING:
//             suppressionReason = static_cast<int32_t>(SysCmmDeactivationSuppressionReason::SETTINGS);
//             break;
//         case TIMED_MODE_GCC:
//             suppressionReason = static_cast<int32_t>(SysCmmDeactivationSuppressionReason::GCC);
//             break;
//         case TIMED_MODE_OTA_FIRST:
//         case TIMED_MODE_OTA_SECOND:
//             suppressionReason = static_cast<int32_t>(SysCmmDeactivationSuppressionReason::OTA);
//             break;
//         case TIMED_MODE_PERSONALIZE:
//             suppressionReason = static_cast<int32_t>(SysCmmDeactivationSuppressionReason::PERSONALIZATION);
//             break;
//         default:
//             suppressionReason = static_cast<int32_t>(SysCmmDeactivationSuppressionReason::INVALID);
//             break;
//     }

//     APLOGD("[%s](%d) EXIT, smIF_timedmode_event=%d to suppressionReason=%d", __func__, __LINE__, static_cast<uint8_t>(timedModeEvent), suppressionReason);
//     return suppressionReason;
// }

/**
 * @fn VendorPowerState convertPowerModeToVendorPowerState(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
 * @brief Converts corresponding Timed Mode Event to suppression reason.
 * @param  powerMode[in] : Value of power mode defined by DomainManager.
 * @return converted value of VendorPowerState.
 */
static VendorPowerState convertPowerModeToVendorPowerState(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
{
    switch (powerMode) {
        case SS::GVM_PowerMode::eIdle:
            return VendorPowerState::IDLE;
        case SS::GVM_PowerMode::eFullOperation:
            return VendorPowerState::FULL_OPERATION;
        case SS::GVM_PowerMode::eSuspendToRam:
            return VendorPowerState::SLEEP;
        case SS::GVM_PowerMode::eDeepSleep: {
            if (reason == SS::PowerModeChangeReason::eSafeState_5) {
                return VendorPowerState::FORCE_SLEEP;
            } else if (reason == SS::PowerModeChangeReason::eSystemReset) {
                APLOGI("[POWER_STATE] SystemReset reason in eDeepSleep request");
                return VendorPowerState::DEEP_SLEEP;
            } else {
                return VendorPowerState::DEEP_SLEEP;
            }
        }
        default:
            return VendorPowerState::INVALID;
    }
}

/**
 * @fn static void sendEmptyMessage(const int what)
 * @brief  Sends an empty message.
 * @param  what[in] : Message type.
 */
static void sendEmptyMessage(const int what)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (sMessageHandler != nullptr) {
        sMessageHandler->sendEmptyMessage(what);
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn static void sendMessage(const int what, const int arg1, const int arg2)
 * @brief  Sends a message.
 * @param  what[in] : Message type.
 * @param  arg1[in] : First argument.
 * @param  arg2[in] : Second argument.
 */
static void sendMessage(const int what, const int arg1, const int arg2)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (sMessageHandler != nullptr) {
        sMessageHandler->sendMessage(sMessageHandler->obtainMessage(what, arg1, arg2));
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn static void onSmStatusChangeReq(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
 * @brief  Handles status change requests.
 * @param  powerMode[in] : Power mode.
 * @param  reason[in] : Reason to power mode change.
 */
static void onSmStatusChangeReq(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    SEQ_APHLOGI("VHAL <- SM: Status Change Request(powerMode: %s(%d), reason: %d)", __func__, __LINE__,
                getGVM_PowerModeString(powerMode).c_str(), powerMode, reason);
    if (!getDebugSequenceModeInternal()) {
        onSmStatusChangeReqInternal(powerMode, reason);
    } else {
        APLOGW("[%s](%d) Because debug mode is enabled, Status Change Request will not be executed.", __func__, __LINE__);
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return;
}

static honda::oem::modules::PowerMode toHondaMode(SS::GVM_PowerMode m) {
    using honda::oem::modules::PowerMode;
    switch (m) {
        case SS::GVM_PowerMode::eFullOperation: return PowerMode::FULL_OPERATION;
        case SS::GVM_PowerMode::eIdle:          return PowerMode::IDLE;
        case SS::GVM_PowerMode::eSuspendToRam:  return PowerMode::SUSPEND_TO_RAM;
        case SS::GVM_PowerMode::eDeepSleep:     return PowerMode::DEEP_SLEEP;
        default:                                return PowerMode::INVALID;
    }
}

/**
 * @fn static void onSmStatusChangeReqInternal(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
 * @brief  Handles status change requests.
 * @param  powerMode[in] : Power mode.
 * @param  reason[in] : Reason to power mode change.
 */
 static void onSmStatusChangeReqInternal(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
 {
     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
     {
         std::unique_lock lock(sMtx);
         APLOGD("[%s](%d) powerMode: %d, reason: %d", __func__, __LINE__, powerMode, reason);
         sendPowerModeReq(powerMode, reason);
     }   // ← lock released HERE (before Honda fan-out)
     // Honda fan-out — OUTSIDE the VHAL mutex to avoid deadlock if a
     // module's onPowerStateChanged() writes back through the store.
     honda::oem::modules::HondaPowerDispatcher::instance()
         .dispatchPowerModeWithReason(toHondaMode(powerMode), static_cast<uint8_t>(reason));
     APLOGD("[%s](%d) EXIT", __func__, __LINE__);
     return;
 }

/**
 * @fn static void sendPowerModeReq(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
 * @brief  Sends power mode requests.
 * @param  powerMode[in] : Power mode.
 */
static void sendPowerModeReq(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason)
{
    APLOGD("[%s](%d) ENTER, powerMode: %d", __func__, __LINE__, powerMode);

    int message_id;
    switch (powerMode){
        case SS::GVM_PowerMode::eDeepSleep:
        {
            if (reason == SS::PowerModeChangeReason::eSafeState_5) {
                message_id = MSG_IPC_STATE_CHANGE_REQ_FORCESLEEP;
            } else {
                message_id = MSG_IPC_STATE_CHANGE_REQ_DEEPSLEEP;
            }
            break;
        }
        case SS::GVM_PowerMode::eSuspendToRam:
            message_id = MSG_IPC_STATE_CHANGE_REQ_SLEEP;
            break;
        case SS::GVM_PowerMode::eFullOperation:
            message_id = MSG_IPC_STATE_CHANGE_REQ_FULLOPERATION;
            break;
        case SS::GVM_PowerMode::eIdle:
            message_id = MSG_IPC_STATE_CHANGE_REQ_IDLE;
            break;

        default:
            message_id = MSG_IPC_STATE_CHANGE_REQ_UNKNOWN;
            break;
    }

    VendorPowerState powerState = convertPowerModeToVendorPowerState(powerMode, reason);
    sendEvent(message_id,
        /* message_arg1 */ static_cast<int>(powerState),
        /* message_arg2 */ -1,
        true, static_cast<int>(powerMode));

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return;
}

/**
 * @fn static void onSmInitComplete(void)
 * @brief  Handles completion of initialization.
 */
static void onSmInitComplete(void)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    SEQ_APLOGI("VHAL <- SM: Init Complete", __func__, __LINE__);
    sendEmptyMessage(MSG_IPC_INIT_COMP);
}

/**
 * @fn static void onSmStartupConfirmation(void)
 * @brief  Handles startup confirmation.
 */
static void onSmStartupConfirmation(void)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    SEQ_APHLOGI("VHAL <- SM: Startup Confirmation", __func__, __LINE__);
    sendEmptyMessage(MSG_IPC_STARTUP_CONFIRM);
}

/**
 * @fn static void onResumeReservation(void)
 * @brief  Handles resume reservation.
 */
static void onSmResumeReservation(void)
{
    ALOGD("[%s](%d) ENTER", __func__, __LINE__);

    SEQ_APHLOGI("VHAL <- SM: Resume Reservation", __func__, __LINE__);
    sendEmptyMessage(MSG_IPC_RESUME_RESERVATION);
}

// /**
//  * @fn static void onSmShutdownPrepareReq(void)
//  * @brief  Handles shutdown preparation request.
//  */
// static void onSmShutdownPrepareReq(void)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);

//     SEQ_APLOGI("VHAL <- SM: Shutdown Prepare Request", __func__, __LINE__);
//     if (!getDebugSequenceModeInternal()) {
//         onSmShutdownPrepareReqInternal();
//     } else {
//         APLOGW("[%s](%d) Because debug mode is enabled, Shutdown Prepare Request will not be executed.", __func__, __LINE__);
//     }
// }

// /**
//  * @fn static void onSmShutdownPrepareReqInternal(void)
//  * @brief  Handles shutdown preparation request.
//  */
// static void onSmShutdownPrepareReqInternal(void)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);

//     // [TODO] T.B.D.
// }

/**
 * @fn static void onSmShutdownReq(void)
 * @brief  Handles shutdown request.
 */
static void onSmShutdownReq(void)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    SEQ_APHLOGI("VHAL <- SM: Shutdown Request", __func__, __LINE__);
    if (!getDebugSequenceModeInternal()) {
        onSmShutdownReqInternal();
    } else {
        APLOGW("[%s](%d) Because debug mode is enabled, Shutdown Request will not be executed.", __func__, __LINE__);
    }
}

/**
 * @fn static void onSmShutdownReqInternal(void)
 * @brief  Handles shutdown request.
 */
static void onSmShutdownReqInternal(void)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendEmptyMessage(MSG_IPC_SHUTDOWN_REQ);
}

/**
 * @fn static void onSmSuspendReq(void)
 * @brief  Handles suspend request.
 */
static void onSmSuspendReq(void)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    SEQ_APHLOGI("VHAL <- SM: Suspend Request", __func__, __LINE__);
    if (!getDebugSequenceModeInternal()) {
        onSmSuspendReqInternal();
    } else {
        APLOGW("[%s](%d) Because debug mode is enabled, Suspend Request will not be executed.", __func__, __LINE__);
    }
}

/**
 * @fn static void onSmSuspendReqInternal(void)
 * @brief  Handles suspend request.
 */
static void onSmSuspendReqInternal(void)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendEmptyMessage(MSG_IPC_SUSPEND_REQ);
}

// /**
//  * @fn static void onReceiveDeactivationSuppressionKeepAliveRequest(const smIF_timedmode_event timedmode_event)
//  * @brief  Handles Keep Alive request.
//  * @param timedmode_event [in] The type of the suppression reason for which the keep-alive signal is being sent.
//  */
// static void onReceiveDeactivationSuppressionKeepAliveRequest(const smIF_timedmode_event timedmode_event)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);

//     SEQ_APLOGI("VHAL <- SM: TimedMode KeepAlive Request(timedmode_event: %s(%d))", __func__, __LINE__,
//                 getSmTimedModeEventString(timedmode_event).c_str(), static_cast<uint8_t>(timedmode_event));
//     APLOGI("[%s](%d) Get Deactivation Suppression KeepAlive Request, timedmode_event = %d", __func__, __LINE__, static_cast<uint8_t>(timedmode_event));
//     if (!getDebugSequenceModeInternal()) {
//         const int suppressionReason = convertTimedModeEventToSuppressionReason(timedmode_event);
//         APLOGI("[%s](%d) suppressionReason = %d", __func__, __LINE__, suppressionReason);
//         onReceiveDeactivationSuppressionKeepAliveRequestInternal(suppressionReason, timedmode_event);
//     } else {
//         APLOGW("[%s](%d) Because debug mode is enabled, Suspend Request will not be executed.", __func__, __LINE__);
//     }
// }

// /**
//  * @fn static void onReceiveDeactivationSuppressionKeepAliveRequestInternal(const int suppressionReason)
//  * @brief  Handles Keep Alive request.
//  * @param suppressionReason [in] The suppression reason derived from the timed mode event.
//  * @param timedmode_event [in] The original event type indicating the reason for which the keep-alive signal is being sent.
//  */
// static void onReceiveDeactivationSuppressionKeepAliveRequestInternal(const int suppressionReason, const smIF_timedmode_event timedmode_event)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     APLOGI("[%s](%d) suppressionReason = %d, timedmode_event = %d", __func__, __LINE__, suppressionReason, static_cast<uint8_t>(timedmode_event));
//     int param = EXPECTED_DISPLAY_STATE_ANY;
//     if (timedmode_event == TIMED_MODE_OTA_FIRST)
//     {
//         param = EXPECTED_DISPLAY_STATE_ON;
//     }
//     else if (timedmode_event == TIMED_MODE_OTA_SECOND)
//     {
//         param = EXPECTED_DISPLAY_STATE_OFF;
//     } else {
//         // Added empty else clause to comply with MISRA C++-2008 Rule 6-4-2.
//         APLOGV("[%s](%d) EXPECTED_DISPLAY_STATE_ANY.", __func__, __LINE__);
//     }

//     sendMessage(MSG_IPC_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_REQ, suppressionReason, param);
// }

// /**
//  * @fn static void onSmDataResetPreRes(const smIF_data_reset_kind data_reset_kind, const smIF_result result)
//  * @brief  Handles data reset pre-res.
//  * @param data_reset_kind[in] : Data reset kind.
//  * @param result[in] : Result of data reset pre-request.
//  */
// static void onSmDataResetPreRes(const smIF_data_reset_kind data_reset_kind, const smIF_result result)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     int ret = IPC_RET_NG;
//     APLOGI("[%s](%d) [data_reset_kind = (%d)][result = (%d)]", __func__, __LINE__, data_reset_kind, result);
//     if (result != smIF_result::smIF_OK) {
//         ret = IPC_RET_NG;
//         APLOGE("[%s](%d) MSG_IPC_PVM_DATA_RESET_PREPARE_RES failed. [result = (%d)]", __func__, __LINE__, result);
//     } else {
//         ret = IPC_RET_OK;
//         APLOGI("[%s](%d) MSG_IPC_PVM_DATA_RESET_PREPARE_RES success. [result = (%d)]", __func__, __LINE__, result);
//     }

//     sendMessage(MSG_IPC_PVM_DATA_RESET_PREPARE_RES, ret, 0);
// }

// /**
//  * @fn static void onSmDataResetRes(smIF_userdata_state state, smIF_result result)
//  * @brief  Handles data reset res.
//  * @param state[in] : Data reset state.
//  * @param result[in] : Result of data reset request.
//  */
// static void onSmDataResetRes(const smIF_userdata_state state, const smIF_result result)
// {
//     APLOGD("[%s](%d) ENTER", __func__, __LINE__);
//     int ret = IPC_RET_NG;

//     APLOGI("[%s](%d) [state = (%d)][result = (%d)]", __func__, __LINE__, state, result);

//     if (result != smIF_result::smIF_OK) {
//         ret = IPC_RET_NG;
//         APLOGE("[%s](%d) onSmDataResetRes() failed. [result = (%d)]", __func__, __LINE__, result);
//     } else {
//         ret = IPC_RET_OK;
//     }

//     switch (state) {
//         case smIF_userdata_state::smIF_START:
//             if (IPC_RET_NG == ret) {
//                 APLOGE("[%s](%d) MSG_IPC_PVM_DATA_RESET_START_RES failed. [ret = (%d)]", __func__, __LINE__, ret);
//             } else {
//                 APLOGI("[%s](%d) MSG_IPC_PVM_DATA_RESET_START_RES success. [ret = (%d)]", __func__, __LINE__, ret);
//             }
//             sendMessage(MSG_IPC_PVM_DATA_RESET_START_RES, ret, 0);
//             break;
//         case smIF_userdata_state::smIF_COMPLETED:
//             if (IPC_RET_NG == ret) {
//                 APLOGE("[%s](%d) MSG_IPC_PVM_DATA_RESET_COMPLETE_RES failed. [ret = (%d)]", __func__, __LINE__, ret);
//             } else {
//                 APLOGI("[%s](%d) MSG_IPC_PVM_DATA_RESET_COMPLETE_RES success. [ret = (%d)]", __func__, __LINE__, ret);
//             }
//             sendMessage(MSG_IPC_PVM_DATA_RESET_COMPLETE_RES, ret, 0);
//             break;
//         default:
//             break;
//     }
// }

/**
 * @fn static string getGVM_PowerModeString(const SS::GVM_PowerMode powerMode)
 * @brief  Converts power mode value to a string.
 * @param  powerMode[in] : Value of power mode.
 * @return String representation of power mode.
 */
static string getGVM_PowerModeString(const SS::GVM_PowerMode powerMode) {
    string ret = "";
    switch (powerMode) {
        case SS::GVM_PowerMode::eDeepSleep         : ret = "PM_DEEP_SLEEP_MODE"; break;
        case SS::GVM_PowerMode::eFullOperation     : ret = "PM_FULL_OPERATION_MODE"; break;
        case SS::GVM_PowerMode::eIdle              : ret = "PM_IDLE_MODE"; break;
        case SS::GVM_PowerMode::eSuspendToRam      : ret = "PM_SUSPEND_MODE"; break;
        case SS::GVM_PowerMode::eInvalid           : ret = "PM_INVALID"; break;
        default                 : ret = "Unknown"; break;
    }
    return ret;
}

/**
 * @fn static string getSmResultString(const smIF_result result)
 * @brief  Converts result value to a string.
 * @param  result[in] : Value of result.
 * @return String representation of result.
 */
static string getSmResultString(const SmIF_Result result) {
    string ret = "";
    switch (static_cast<int32_t>(result)) {
        case smIF_OK    : ret = "smIF_OK"; break;
        case smIF_NOK   : ret = "smIF_NOK"; break;
        default         : ret = "Unknown"; break;
    }
    return ret;
}

// /**
//  * @fn static string getSmTimedModeEventString(const smIF_timedmode_event event)
//  * @brief  Converts timed mode event value to a string.
//  * @param  event[in] : Value of timed mode event.
//  * @return String representation of timed mode event.
//  */
// static string getSmTimedModeEventString(const smIF_timedmode_event event) {
//     string ret = "";
//     switch (event) {
//         case TIMED_MODE_SETTING         : ret = "TIMED_MODE_SETTING"; break;
//         case TIMED_MODE_BACKUP_RESTORE  : ret = "TIMED_MODE_BACKUP_RESTORE"; break;
//         case TIMED_MODE_GCC             : ret = "TIMED_MODE_GCC"; break;
//         case TIMED_MODE_OTA_FIRST       : ret = "TIMED_MODE_OTA_FIRST"; break;
//         case TIMED_MODE_OTA_SECOND      : ret = "TIMED_MODE_OTA_SECOND"; break;
//         case TIMED_MODE_RECOVERY_MODE   : ret = "TIMED_MODE_RECOVERY_MODE"; break;
//         case TIMED_MODE_PERSONALIZE     : ret = "TIMED_MODE_PERSONALIZE"; break;
//         default                         : ret = "Unknown"; break;
//     }
//     return ret;
// }

/**
 * @fn static smIF_power_mode castIntToPowerMode(const int power_mode_num)
 * @brief  Converts int parameter to timed mode event.
 * @param  power_mode_num[in] : Int number related to timed mode event.
 * @return smIF_power_mode parameter related to power_mode_num.
 */
static SS::GVM_PowerMode castIntToPowerMode(const int power_mode_num) {
    SS::GVM_PowerMode ret = SS::GVM_PowerMode::eInvalid;
    if ((power_mode_num >= 0) && (power_mode_num <= (int)SS::GVM_PowerMode::eInvalid)) {
        ret = static_cast<SS::GVM_PowerMode>(power_mode_num);
    } else {
        APLOGE("[%s](%d) Invalid status value:%d", __func__, __LINE__, power_mode_num);
    }
    return ret;
}

// /* for StateManagerClient END */

/* for SYSTEM IPC START */
/**
 * @fn bool initializeUsrCmm()
 * @brief  initialize UsrCmm.
 * @return result : Result of initialize. true for success, false for failure.
 */
bool IpcWrapper::initializeUsrCmm() const
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    bool result = true;
    spUsrCmmCtrl = UsrCmmStart(&vhal_ipc_con_callback);
    if (spUsrCmmCtrl != nullptr)
    {
        APLOGD("[%s](%d) start UsrCmmStart", __func__, __LINE__);
    }
    else
    {
        APLOGE("[%s](%d) UsrCmmStart failure.", __func__, __LINE__);
        result = false;
    }

    APLOGI("[%s](%d) EXIT, result=%d(%s)", __func__, __LINE__, result, (result ? "Success" : "Error"));
    return result;
}

/**
 * @fn bool finalizeUsrCmm()
 * @brief  finalize UsrCmm.
 * @return result : Result of finalize. true for success, false for failure.
 */
bool IpcWrapper::finalizeUsrCmm() const
{
    APLOGI("[%s](%d) ENTER", __func__, __LINE__);

    bool result = true;
    int ret;

    if (spUsrCmmCtrl == nullptr) {
        ALOGE("VHAL is not connected with USRCMMD. EXIT");
        return result;
    }

    ret = UsrCmmStop(spUsrCmmCtrl);
    if (ret != 0)
    {
        APLOGE("[%s](%d) UsrCmmStop failure. return code: %d", __func__, __LINE__, ret);
        result = false;
    }

    APLOGI("[%s](%d) EXIT, result=%d(%s)", __func__, __LINE__, result, (result ? "Success" : "Error"));
    return result;
}

/**
 * @fn int32_t IpcWrapper::vhal_ipc_con_send_command( const uint8_t category, const uint8_t opc, const uint8_t opcExt, std::vector<uint8_t> & usrDataFrame, const uint8_t length )
 * @brief Send a command with specified operation codes and data to the communication interface.
 * @param category[in] : Category of the command.
 * @param opc[in] : Operation code for the command.
 * @param opcExt[in] : Extended operation code for the command.
 * @param usrDataFrame[in] : User data frame containing the data to be sent.
 * @param length[in] : Length of the data frame.
 * @return result : Result code of the send operation, 0 for success, -1 for failure.
 */
int32_t IpcWrapper::vhal_ipc_con_send_command(const uint8_t category, const uint8_t opc, const uint8_t opcExt, std::vector<uint8_t> & usrDataFrame, const uint8_t length ) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    bool result = false;

    if (spUsrCmmCtrl == nullptr) {
        ALOGE("VHAL is not connected with USRCMMD! IPC command will not be sent");
        return result ? static_cast<int32_t>(0) : static_cast<int32_t>(-1);
    }

    if (getDebugSequenceModeInternal()) {
        APLOGW("[%s](%d) Because debug mode is enabled, command will not be sent.", __func__, __LINE__);
        result = true;
    } else if ( usrDataFrame.data() == nullptr ) {
        APLOGE("[%s](%d) User data frame is NULL.", __func__, __LINE__);
        result = false;
    } else {
        APLOGI("[%s](%d) Calling UsrCmmSend, category=0x%x opc=0x%x opcExt=0x%x length=%d data=[%s]",
            __func__, __LINE__, category, opc, opcExt, length, StringUtils::formatByteVectorToHexArrayString(usrDataFrame).c_str());
        const int usrcmm_result = UsrCmmSend(spUsrCmmCtrl, static_cast<unsigned int>(category), static_cast<unsigned int>(opc), static_cast<unsigned int>(opcExt), (unsigned char *) usrDataFrame.data(), static_cast<unsigned int>(length));
        if ( usrcmm_result == 0 )
        {
            result = true;
        }
        else
        {
            SEQ_APHLOGE("VHAL <-- usrcmmd!!: Failed to send IPC command(category=0x%x opc=0x%x opcExt=0x%x length=%d data=[%s]), result_code: %d", __func__, __LINE__,
                        category, opc, opcExt, length, StringUtils::formatByteVectorToHexArrayString(usrDataFrame).c_str(),
                        usrcmm_result);
            result = false;
        }
    }

    APLOGD("[%s](%d) EXIT, result=%d(%s)", __func__, __LINE__, result, (result ? "Success" : "Error"));
    return result ? static_cast<int32_t>(0) : static_cast<int32_t>(-1);
}

/**
 * @fn Return<uint8_t> IpcWrapper::getSingleFrameData_test(std::vector<uint8_t>& usrDataFrame)
 * @brief  Retrieves single frame data from the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 * @return Single frame data.
 *         If the size of usrDataFrame is 1, returns the value at index 0.
 *         Otherwise, returns COMMAND_PARAM_INVALID.
 */
uint8_t IpcWrapper::getSingleFrameData_test(std::vector<uint8_t>& usrDataFrame) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getSingleFrameData(usrDataFrame);
}

/**
 * @fn int32_t IpcWrapper::get_error_status()
 * @brief  get test parameter.
 * @return Result of latest error status.
 */
int32_t IpcWrapper::get_error_status() const {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const int32_t ret = sIpcErrorStatus;
    sIpcErrorStatus = IPC_STATUS_OK;
    return ret;
}

/**
 * @fn void IpcWrapper::startupTypeConfirmReq()
 * @brief  Notify startup type.
 */
void IpcWrapper::startupTypeConfirmReq()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> usrDataFrame;
    usrDataFrame.push_back(static_cast<uint8_t>(CommandParamSocStartupType::NORMAL));
    const uint8_t length = static_cast<uint8_t>(usrDataFrame.size());
    SEQ_APHLOGI("VHAL -> SYS: Startup Type Confirmation Request", __func__, __LINE__);
    vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM), static_cast<uint8_t>(CommandOperationCode::STARTUP_TYPE_CONFIRM), 0U, usrDataFrame, length);
}

/**
 * @fn void IpcWrapper::onStartupTypeConfirmResp()
 * @brief  Stop retry timer
 */
void IpcWrapper::onStartupTypeConfirmResp()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    mStartupNotifTimerVip.stop();
}

/**
 * @fn void sendDataResetPrepareReqToSys()
 * @brief data reset prepare request to sys
 */
int32_t IpcWrapper::sendDataResetPrepareReqToSys()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> usrDataFrame;
    usrDataFrame.push_back(static_cast<uint8_t>(CommandParamData::RESERVE));
    const uint8_t length = static_cast<uint8_t>(usrDataFrame.size());
    return vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM), static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_PREPARE_REQ), 0U, usrDataFrame, length);
}

/**
 * @fn static void sendDataResetStartReqToSys()
 * @brief data reset start request to sys
 */
int32_t IpcWrapper::sendDataResetStartReqToSys()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> usrDataFrame;
    usrDataFrame.push_back(static_cast<uint8_t>(CommandParamData::RESERVE));
    const uint8_t length = static_cast<uint8_t>(usrDataFrame.size());
    return vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM), static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_REQ), 0U, usrDataFrame, length);
}

/**
 * @fn static void sendDataResetCompleteReqToSys()
 * @brief data reset complete request to sys
 */
int32_t IpcWrapper::sendDataResetCompleteReqToSys()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> usrDataFrame;
    usrDataFrame.push_back(static_cast<uint8_t>(CommandParamData::RESERVE));
    const uint8_t length = static_cast<uint8_t>(usrDataFrame.size());
    honda::oem::modules::HondaPowerDispatcher::instance().dispatchReset();
    return vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM), static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_COMPLETE_REQ), 0U, usrDataFrame, length);
}

/**
 * @fn void IpcWrapper::vhal_ipc_con_callback_test( const void * p, const uint8_t category, const uint8_t opc, const uint8_t opcExt, unsigned char * pData, const uint8_t length ) const
 * @brief Test callback function for IPC within IpcWrapper class.
 * @param p[in] : Pointer to user communication control information.
 * @param category[in] : Category of the command.
 * @param opc[in] : Operation code for the command.
 * @param opcExt[in] : Extended operation code for the command.
 * @param pData[in] : Pointer to the data frame.
 * @param length[in] : Length of the data frame.
 */
void IpcWrapper::vhal_ipc_con_callback_test( const void * p, const uint8_t category, const uint8_t opc, const uint8_t opcExt, unsigned char * pData, const uint8_t length ) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    vhal_ipc_con_callback_internal(p, category, opc, opcExt, pData, static_cast<uint32_t>(length));
}

/**
 * @fn void IpcWrapper::force_notify_acc_status(const bool accStatus)
 * @brief Tests the IPC callback function based on the ACC status. If the ACC status is ON,
 *        it sets pData to 1, and if OFF, it sets pData to 0, then calls the
 *        vhal_ipc_con_callback function.
 * @param accStatus[in] : The ACC status. true or false as ACC ON or OFF.
 */
void IpcWrapper::force_notify_acc_status(const bool accStatus)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (accStatus) {
        force_notify_acc_ig_status(1);
    } else {
        force_notify_acc_ig_status(0);
    }
}

/**
 * @fn void IpcWrapper::force_notify_acc_ig_status(const int accIgStatus)
 * @brief Tests the IPC callback function based on the ACC and IG status.
 * @param accIgStatus[in] : It indicates the ON/OFF status of ACC and IG within the range of 0 to 2.
 */
void IpcWrapper::force_notify_acc_ig_status(const int accIgStatus)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    CommandParamAccIgStatus accIgStatusData;
    switch (accIgStatus)
    {
        case 0:
            accIgStatusData = CommandParamAccIgStatus::OFF_OFF;
            break;
        case 1:
            accIgStatusData = CommandParamAccIgStatus::ON_OFF;
            break;
        case 2:
            accIgStatusData = CommandParamAccIgStatus::ON_ON;
            break;
        default:
            accIgStatusData = CommandParamAccIgStatus::INVALID_PARAM;
            break;
    }

    const void* p = nullptr;
    const unsigned int category = 0U;
    const unsigned int opc = static_cast<unsigned int>(CommandOperationCode::ACC_IG_STATUS);
    const unsigned int opcExt = 1U;
    unsigned char pData[] = {static_cast<unsigned char>(accIgStatusData)};
    const unsigned int length = static_cast<unsigned int>(sizeof(pData));
    vhal_ipc_con_callback_test(p, category, opc, opcExt, pData, length);
}

/**
 * @fn void IpcWrapper::force_notify_invalid_opc()
 * @brief Tests IPC callback with invalid opc notification.
 */
void IpcWrapper::force_notify_invalid_opc()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    CommandParamAccIgStatus accIgStatusData;
    accIgStatusData = CommandParamAccIgStatus::OFF_OFF;
    const void* p = nullptr;
    const unsigned int category = 0U;
    const unsigned int opc = 255U;
    const unsigned int opcExt = 1U;
    unsigned char pData[] = {static_cast<unsigned char>(accIgStatusData)};
    const unsigned short length = 1U;
    vhal_ipc_con_callback_test(p, category, opc, opcExt, pData, static_cast<uint32_t>(length));
}

/**
 * @fn void IpcWrapper::setDebugSequenceMode(const bool isDebugSequenceMode)
 * @brief  Set the status of debug sequence mode.
 * @param  isDebugSequenceMode[in] : Set for debug sequence mode.
 */
void IpcWrapper::setDebugSequenceMode(const bool isDebugSequenceMode) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    sDebugSeqMode = isDebugSequenceMode;
    APLOGD("[%s](%d) debug sequence mode = %d", __func__, __LINE__, isDebugSequenceMode);
}

/**
 * @fn bool getDebugSequenceMode()
 * @brief  Retrieve the current status of debug sequence mode.
 * @return The status of debug sequence mode: true if enabled, false otherwise.
 */
bool IpcWrapper::getDebugSequenceMode() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return getDebugSequenceModeInternal();
}

void IpcWrapper::exec_shutdownNoticeSync() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    shutdownNoticeSync();
}

/**
 * @fn static uint8_t getSingleFrameData(std::vector<uint8_t>& usrDataFrame)
 * @brief  Retrieves single frame data from the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 * @return Single frame data.
 *         If the size of usrDataFrame is 1, returns the value at index 0.
 *         Otherwise, returns COMMAND_PARAM_INVALID.
 */
static uint8_t getSingleFrameData(std::vector<uint8_t>& usrDataFrame)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    uint8_t resultCommand = COMMAND_PARAM_INVALID;
    if (usrDataFrame.size() == 1U)
    {
        resultCommand = usrDataFrame[0];
    } else {
        resultCommand = COMMAND_PARAM_INVALID;
    }
    return resultCommand;
}

/**
 * @fn static void setBootTypeSysProp(std::vector<uint8_t>& usrDataFrame)
 * @brief  Sets the boot type system property based on the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 */
static void setBootTypeSysProp(std::vector<uint8_t>& usrDataFrame)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const int bootTypeIndex = static_cast<int>(StartupTypeNotificationIndex::COLD_TYPE);
    const size_t bootTypeSize = static_cast<size_t>(bootTypeIndex + 1);
    if (usrDataFrame.size() >= bootTypeSize)
    {
        const CommandParamColdType coldType = static_cast<CommandParamColdType>(usrDataFrame[bootTypeIndex]);
        APLOGI("[%s](%d) Boot Type is %d", __func__, __LINE__, static_cast<int>(coldType));
        switch (coldType)
        {
        case CommandParamColdType::HOT_START:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS, SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_WARM);
            break;
        case CommandParamColdType::COLD_START:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS, SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_COLD);
            break;
        default:
            APLOGE("[%s](%d) Boot Type get INVALID PARAM!!!", __func__, __LINE__);
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS, SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_UNKNOWN);
            break;
        }
    } else {
        APLOGE("[%s](%d) Boot Type get FAILED!!!", __func__, __LINE__);
        android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS, SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_UNKNOWN);
    }
}

/**
 * @fn static void setSocStartupTypeSysProp(std::vector<uint8_t>& usrDataFrame)
 * @brief  Sets the Soc Startup Type system property based on the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 */
static void setSocStartupTypeSysProp(std::vector<uint8_t>& usrDataFrame)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const int socStartupTypeIndex = static_cast<int>(StartupTypeNotificationIndex::SOC_STARTUP_TYPE);
    const size_t socStartupTypeSize = static_cast<size_t>(socStartupTypeIndex + 1);
    if (usrDataFrame.size() >= socStartupTypeSize)
    {
        const CommandParamSocBootType socStartupType = static_cast<CommandParamSocBootType>(usrDataFrame[socStartupTypeIndex]);
        APLOGI("[%s](%d) SOC Startup Type is %d", __func__, __LINE__, static_cast<int>(socStartupType));
        switch (socStartupType)
        {
        case CommandParamSocBootType::COLD_BOOT:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_COLDBOOT);
            break;
        case CommandParamSocBootType::HOT_BOOT:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_WARMBOOT);
            break;
        case CommandParamSocBootType::REBOOT:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_REBOOT);
            break;
        default:
            APLOGE("[%s](%d) SOC Startup Type get INVALID PARAM!!!", __func__, __LINE__);
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_UNKNOWN);
            break;
        }
    } else {
        APLOGE("[%s](%d) SOC Startup Type get FAILED!!!", __func__, __LINE__);
        android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_UNKNOWN);
    }
}

/**
 * @fn static void handleAccIgStatus(std::vector<uint8_t>& usrDataFrame, const CommandOperationCode opc)
 * @brief  Sets the ACC IG status system properties based on the user data frame and operation code.
 * @param  usrDataFrame[in] : User data frame.
 * @param  opc[in]          : Operation code to determine the type of ACC IG Status.
 */
static void handleAccIgStatus(std::vector<uint8_t>& usrDataFrame, const CommandOperationCode opc)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    int accIgIndex = -1;
    string oldAccParam;
    string newAccParam;

    if (opc == CommandOperationCode::STARTUP_TYPE_NOTI)
    {
        accIgIndex = static_cast<int>(StartupTypeNotificationIndex::ACC_IG_STATUS);
    }
    else if (opc == CommandOperationCode::ACC_IG_STATUS)
    {
        accIgIndex = static_cast<int>(AccIgStatusNotificationIndex::ACC_IG_STATUS);
    }
    else
    {
        APLOGE("[%s](%d) get INVALID opc!!!", __func__, __LINE__);
    }

    if ( (accIgIndex > -1) && (usrDataFrame.size() >= (static_cast<size_t>(accIgIndex) + 1U)) )
    {
        const CommandParamAccIgStatus accIgStatus = static_cast<CommandParamAccIgStatus>(usrDataFrame[accIgIndex]);
        bool validAccIgStatusValue = true;
        APLOGI("[%s](%d) Acc Ig is %d, opc is %d", __func__, __LINE__, static_cast<int>(accIgStatus), static_cast<int>(opc));
        switch (accIgStatus)
        {
        case CommandParamAccIgStatus::OFF_OFF:
            APLOGD("ACC Status is OFF, IG Status is OFF");
            newAccParam = SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_OFF;
            break;
        case CommandParamAccIgStatus::ON_OFF:
            APLOGD("ACC Status is ON, IG Status is OFF");
            newAccParam = SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_ON;
            break;
        case CommandParamAccIgStatus::ON_ON:
            APLOGD("ACC Status is ON, IG Status is ON");
            newAccParam = SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_ON;
            break;
        default:
            APLOGE("[%s](%d) ACC IG Status get INVALID PARAM!!!", __func__, __LINE__);
            validAccIgStatusValue = false;
            break;
        }
        if ( validAccIgStatusValue == true ) {
            oldAccParam = android::base::GetProperty(SYSTEM_PROPERTY_AUTOPF_ACC_STATUS, SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_UNKNOWN);
            if (newAccParam != oldAccParam)
            {
                APLOGI("[%s](%d) Update ACC Status, newAccParam = %s, oldAccParam = %s", __func__, __LINE__, newAccParam.c_str(), oldAccParam.c_str());
                android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_ACC_STATUS, newAccParam);
                if (newAccParam == SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_ON) {
                    sendEvent(MSG_IPC_ACC_ON, false);
                } else if (newAccParam == SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_OFF) {
                    sendEvent(MSG_IPC_ACC_OFF, false);
                } else {
                    // DO NOTHING
                    APLOGE("[%s](%d) AccParam get INVALID!!!", __func__, __LINE__);
                }
            }
        }
    }
    else
    {
        APLOGE("[%s](%d) ACC IG Status get FAILED!!!", __func__, __LINE__);
    }
}

/**
 * @fn static void setCanBusStatusSysProp(std::vector<uint8_t>& usrDataFrame, const CommandOperationCode opc)
 * @brief  Sets the CAN Bus Status system property based on the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 * @param  opc[in]          : Operation code to determine the type of Can Bus Status.
 */
static void setCanBusStatusSysProp(std::vector<uint8_t>& usrDataFrame, const CommandOperationCode opc)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    int canBusStatusIndex = -1;
    if (opc == CommandOperationCode::STARTUP_TYPE_NOTI)
    {
        canBusStatusIndex = static_cast<int>(StartupTypeNotificationIndex::CAN_BUS_STATUS);
    }
    else if (opc == CommandOperationCode::CAN_BUS_STATUS)
    {
        canBusStatusIndex = static_cast<int>(CanBusStatusNotificationIndex::CAN_BUS_STATUS);
    }
    else
    {
        APLOGE("[%s](%d) get INVALID opc!!!", __func__, __LINE__);
        canBusStatusIndex = -1;
    }

    if ( (canBusStatusIndex > -1) && (usrDataFrame.size() >= (static_cast<size_t>(canBusStatusIndex) + 1U)) )
    {
        const CommandParamCanBusStatus canButStatus = static_cast<CommandParamCanBusStatus>(usrDataFrame[canBusStatusIndex]);
        APLOGI("[%s](%d) Can Bus Status is %d", __func__, __LINE__, static_cast<int>(canButStatus));
        switch (canButStatus)
        {
        case CommandParamCanBusStatus::SLEEP:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS, SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_SLEEP);
            break;
        case CommandParamCanBusStatus::WAKEUP:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS, SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_WAKEUP);
            break;
        default:
            APLOGE("[%s](%d) CAN Bus Status get INVALID PARAM!!!", __func__, __LINE__);
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS, SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_UNKNOWN);
            break;
        }
    } else {
        APLOGE("[%s](%d) CAN Bus Status get FAILED!!!", __func__, __LINE__);
        android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS, SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_UNKNOWN);
    }
}

/**
 * @fn static void setWelcomeAndOpeningDirectionSettingSysProp(std::vector<uint8_t>& usrDataFrame)
 * @brief  Sets the welcome and opening direction setting system properties based on the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 */
static void setWelcomeAndOpeningDirectionSettingSysProp(std::vector<uint8_t>& usrDataFrame)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const int welcomeAndOpeningDirectionSettingIndex = static_cast<int>(StartupTypeNotificationIndex::OPERATION_WELCOME_DIRECTION_SETTING);
    const size_t welcomeAndOpeningDirectionSettingSize = static_cast<size_t>(welcomeAndOpeningDirectionSettingIndex + 1);
    if (usrDataFrame.size() >= welcomeAndOpeningDirectionSettingSize)
    {
        const uint8_t directionSetting = usrDataFrame[welcomeAndOpeningDirectionSettingIndex];
        APLOGI("[%s](%d) Welcome And Opening Direction Setting is %d", __func__, __LINE__, static_cast<int>(directionSetting));
        if (isBitSet(directionSetting, static_cast<uint8_t>(CommandParamBitPosDirectionSetting::WELCOME_SETTING)))
        {
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING_ON);
        }
        else
        {
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING_OFF);
        }

        if (isBitSet(directionSetting, static_cast<uint8_t>(CommandParamBitPosDirectionSetting::OPENING_SETTING)))
        {
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING_ON);
        }
        else
        {
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING_OFF);
        }
    } else {
        APLOGE("[%s](%d) Welcome And Opening Direction Setting get FAILED!!!", __func__, __LINE__);
        android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING_UNKNOWN);
        android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING, SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING_UNKNOWN);
    }
}

/**
 * @fn static bool isBitSet(const uint8_t value, const uint8_t bitPosition)
 * @brief  Checks if a specific bit is set in a given byte value.
 * @param  value[in]       : The byte value to check.
 * @param  bitPosition[in] : The position of the bit to check.
 * @return True if the specified bit is set, false otherwise.
 */
static bool isBitSet(const uint8_t value, const uint8_t bitPosition)
{
    const uint8_t mask = static_cast<uint8_t>(1U << bitPosition);
    return (value & mask) != 0U;
}

/**
 * @fn static void setDirectionStatusSysProp(std::vector<uint8_t>& usrDataFrame)
 * @brief  Sets the direction Status system property based on the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 */
static void setDirectionStatusSysProp(std::vector<uint8_t>& usrDataFrame)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const int directionStatusIndex = static_cast<int>(StartupTypeNotificationIndex::DIRECTION_STATUS);
    const size_t directionStatusSize = static_cast<size_t>(directionStatusIndex + 1);
    if (usrDataFrame.size() >= directionStatusSize)
    {
        const CommandParamDirectionStatus directionStatus = static_cast<CommandParamDirectionStatus>(usrDataFrame[directionStatusIndex]);
        APLOGI("[%s](%d) Direction Status is %d", __func__, __LINE__, static_cast<int>(directionStatus));
        switch (directionStatus)
        {
        case CommandParamDirectionStatus::NONE:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS, SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_NONE);
            break;
        case CommandParamDirectionStatus::WELCOME:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS, SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_WELCOME);
            break;
        case CommandParamDirectionStatus::OPENING:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS, SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_OPENING);
            break;
        default:
            APLOGE("[%s](%d) Direction Status get INVALID PARAM!!!", __func__, __LINE__);
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS, SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_UNKNOWN);
            break;
        }
    } else {
        APLOGE("[%s](%d) Direction Status get FAILED!!!", __func__, __LINE__);
        android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS, SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_UNKNOWN);
    }
}

/**
 * @fn static void setCarModeSysProp(std::vector<uint8_t>& usrDataFrame)
 * @brief  Sets the CarMode system property based on the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 */
static void setCarModeSysProp(std::vector<uint8_t>& usrDataFrame)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const int carModeIndex = static_cast<int>(StartupTypeNotificationIndex::CAR_MODE);
    const size_t carModeSize = static_cast<size_t>(carModeIndex + 1);
    if (usrDataFrame.size() >= carModeSize)
    {
        const CommandParamCarMode carMode = static_cast<CommandParamCarMode>(usrDataFrame[carModeIndex]);
        APLOGI("[%s](%d) CarMode is %d", __func__, __LINE__, static_cast<int>(carMode));
        switch (carMode)
        {
        case CommandParamCarMode::NORMAL:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CAR_MODE, SYSTEM_PROPERTY_AUTOPF_CAR_MODE_NORMAL);
            break;
        case CommandParamCarMode::TRANSPORT:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CAR_MODE, SYSTEM_PROPERTY_AUTOPF_CAR_MODE_TRANSPORT);
            break;
        case CommandParamCarMode::FACTORY:
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CAR_MODE, SYSTEM_PROPERTY_AUTOPF_CAR_MODE_FACTORY);
            break;
        default:
            APLOGE("[%s](%d) CarMode get INVALID PARAM!!!", __func__, __LINE__);
            android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CAR_MODE, SYSTEM_PROPERTY_AUTOPF_CAR_MODE_UNKNOWN);
            break;
        }
    } else {
        APLOGE("[%s](%d) CarMode get FAILED!!!", __func__, __LINE__);
        android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_CAR_MODE, SYSTEM_PROPERTY_AUTOPF_CAR_MODE_UNKNOWN);
    }
}

/**
 * @fn static void setResetTypeSysProp(std::vector<uint8_t>& usrDataFrame)
 * @brief  Sets the Reset type system property based on the user data frame.
 * @param  usrDataFrame[in] : User data frame.
 */
static void setResetTypeSysProp(std::vector<uint8_t>& usrDataFrame)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    const int resetTypeIndex = static_cast<int>(StartupTypeNotificationIndex::RESET_TYPE);
    const size_t resetTypeSize = static_cast<size_t>(resetTypeIndex) + 1U;
    if (usrDataFrame.size() >= resetTypeSize)
    {
        const CommandParamResetType resetType = static_cast<CommandParamResetType>(usrDataFrame[resetTypeIndex]);
        APLOGI("[%s](%d) resetType is %d", __func__, __LINE__, static_cast<int>(resetType));
        switch (resetType)
        {
        case CommandParamResetType::NORMAL:
            (void)android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_NORMAL);
            break;
        case CommandParamResetType::VUP:
            (void)android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_VUP);
            break;
        case CommandParamResetType::FACTORY_RESET:
            (void)android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_FACTORY_RESET);
            break;
        /* when sys data resetting but system is abnormal reset, so should retry the data retting process. */
        case CommandParamResetType::USER_DATA_RESET:
            (void)android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_USER_DATA_RESET);
            break;
        default:
            APLOGW("[%s](%d) Error type. [ResetType = (%hhu)]", __func__, __LINE__, resetType);
            (void)android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN);
            break;
        }
    } else {
        APLOGE("[%s](%d) ResetType get FAILED!!!", __func__, __LINE__);
        (void)android::base::SetProperty(SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE, SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN);
    }
}

/**
 * @fn static bool isPowerManagerCommand(const uint8_t category, const uint8_t opc) {
 * @brief Verify if the given category code and operation code are valid for SYSTEM IPC.
 * @param category[in] : The category code of the command to be verified.
 * @param opc[in] : The operation code of the command to be verified.
 * @return bool : true if the category code and operation code are valid,
 *                false otherwise.
 */
static bool isPowerManagerCommand(const uint8_t category, const uint8_t opc) {

#ifdef VHAL_IPC_TEST
    APLOGV("[%s](%d) ENTER", __func__, __LINE__);
#endif // VHAL_IPC_TEST

    bool ret = true;
    if (category != static_cast<uint8_t>(CommandCategoryCode::SYSTEM)) {
        ret = false;
    } else if (getOpcLengthMapValue(opc) == MAP_LENGTH_NOT_FOUND) {
        ret = false;
    } else {
        // opc and category is valid.
    }

    return ret;
}

/**
 * @fn static bool isOpcAndDataValid(const unsigned int opc, const unsigned char * pData, const unsigned int length) {
 * @brief Check if the operation code and data frame are valid.
 * @param opc[in] : Operation code for the command.
 * @param pData[in] : Pointer to the data frame.
 * @param length[in] : Length of the data frame.
 * @return bool : true if the operation code and data frame are valid,
 *                false otherwise.
 */
static bool isOpcAndDataValid(const unsigned int opc, const unsigned char * pData, const unsigned int length) {
    bool ret = true;
    if ( (pData == nullptr) || (length <= 0U) )
    {
        APLOGE("[%s](%d) User data frame is NULL.", __func__, __LINE__);
        sIpcErrorStatus = IPC_STATUS_NULL_DATA;
        ret = false;
    } else if ( !verifyDataLength(static_cast<uint8_t>(opc), static_cast<uint8_t>(length)) ) {
        sIpcErrorStatus = IPC_STATUS_NULL_DATA;
        ret = false;
    } else {
        ret = true;
    }
    return ret;
}

/**
 * @fn static void shutdownNoticeSync()
 * @brief execute kernel sync.
 */
static void shutdownNoticeSync()
{
    sync();
    APLOGI("[%s](%d) shutdownNoticeSync called sync();", __func__, __LINE__);
}

/**
 * @fn static bool verifyDataLength(const uint8_t opc, const uint8_t length)
 * @brief Checks if the operation code has the expected length.
 * @param opc[in] : Operation code.
 * @param length[in] : Actual data length for the operation code.
 * @return bool : true if length matches expected length.
 */
static bool verifyDataLength(const uint8_t opc, const uint8_t length) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    uint8_t expectedLength;
    bool ret = false;

    expectedLength = getOpcLengthMapValue(opc);
    if (expectedLength == length) {
        ret = true;
    } else {
        APLOGE("[%s](%d) The data length does not match.", __func__, __LINE__);
        ret = false;
    }
    return ret;
}

/**
 * @fn static uint8_t getOpcLengthMapValue(const uint8_t opc)
 * @brief Retrieves the value associated with the given operation code from the map.
 * @param opc[in] : Operation code to be searched in the map.
 * @return Return<uint8_t> : Value associated with the operation code if found, or MAP_LENGTH_NOT_FOUND if not found.
 */
static uint8_t getOpcLengthMapValue(const uint8_t opc) {
#ifdef VHAL_IPC_TEST
    APLOGV("[%s](%d) ENTER", __func__, __LINE__);
#endif // VHAL_IPC_TEST

    uint8_t resultNum;
    const auto it = sOpcLengthMap.find(opc);
    if ( it != sOpcLengthMap.end() ) {
        resultNum = it->second;
    } else {
        resultNum = MAP_LENGTH_NOT_FOUND;
    }
    return resultNum;
}

/**
 * @fn int initDataResetTypeToCfg()
 * @brief Write Factory Reset Flag
 * @param type[in] System clear type
 * @return It's 0 in case of success.
 */
static int initDataResetTypeToCfg()
{
    // int ret = CONFIG_TOOL_RETURN_VALUE_NG;
    // char value[BUFFER_SIZE] = {0};
    // const FactoryResetFlagValue flag = FactoryResetFlagValue::NO_RESET_REQ;

    // APLOGI("[%s](%d) cfglib_write() AUTOPF_FACTORY_RESET_FLAG : [flag = (%d)]", __func__, __LINE__, flag);

    // (void)sprintf(value,"%d",static_cast<int>(flag));

    // unsigned char temp_value[BUFFER_SIZE];
    // (void)memcpy(&temp_value[0], &value[0], sizeof(temp_value));
    // ret = cfglib_write(static_cast<unsigned short>(AUTOPF_FACTORY_RESET_FLAG), static_cast<unsigned short>(sizeof(value) - 1U), (unsigned char*)temp_value);
    // if (ret != CONFIG_TOOL_RETURN_VALUE_OK) {
    //     APLOGE("[%s](%d) cfglib_write() AUTOPF_FACTORY_RESET_FLAG : [ret = (%d)]", __func__, __LINE__, ret);
    // } else {
    //     APLOGI("[%s](%d) cfglib_write() AUTOPF_FACTORY_RESET_FLAG : [ret = (%d)]", __func__, __LINE__, ret);
    // }

    // return ret;

    return CONFIG_TOOL_RETURN_VALUE_OK;
}

/**
 * @fn int writeDataResetTypeToCfg(SysCmmSystemClearType type)
 * @brief Write Factory Reset Flag
 * @param type[in] System clear type
 * @return It's 0 in case of success.
 */
static int writeDataResetTypeToCfg(const SysCmmSystemClearType type)
{
    // int ret = CONFIG_TOOL_RETURN_VALUE_NG;
    // FactoryResetFlagValue flag = FactoryResetFlagValue::INVALID;

    // APLOGI("[%s](%d) [type = (%d)]", __func__, __LINE__, type);

    // switch (type) {
    //     case SysCmmSystemClearType::FACTORY:
    //         flag = FactoryResetFlagValue::FACTORY_RESET_REQ;
    //         break;
    //     case SysCmmSystemClearType::DIAG:
    //         flag = FactoryResetFlagValue::DIAG_RESET_REQ;
    //         break;
    //     case SysCmmSystemClearType::FACTORY_AFTER_RECOVERY_MODE:
    //         flag = FactoryResetFlagValue::FACTORY_RESET_REQ_AFTER_RECOVERY_MODE;
    //         break;
    //     case SysCmmSystemClearType::DIAG_AFTER_RECOVERY_MODE:
    //         flag = FactoryResetFlagValue::DIAG_RESET_REQ_AFTER_RECOVERY_MODE;
    //         break;
    //     case SysCmmSystemClearType::USER_DATA:
    //         flag = FactoryResetFlagValue::USER_DATA_RESET_REQ;
    //         break;
    //     default:
    //         break;
    // }

    // if (flag != FactoryResetFlagValue::INVALID) {
    //     APLOGI("[%s](%d) cfglib_write() AUTOPF_FACTORY_RESET_FLAG : [flag = (%d)]", __func__, __LINE__, flag);

    //     char value[BUFFER_SIZE] = {0};
    //     (void)sprintf(value,"%d",static_cast<int>(flag));

    //     unsigned char temp_value[BUFFER_SIZE];

    //     (void)memcpy(&temp_value[0], &value[0], sizeof(temp_value));
    //     ret = cfglib_write(static_cast<unsigned short>(AUTOPF_FACTORY_RESET_FLAG), static_cast<unsigned short>(sizeof(value) - 1U), (unsigned char*)temp_value);
    //     if (ret != CONFIG_TOOL_RETURN_VALUE_OK) {
    //         APLOGE("[%s](%d) cfglib_write() AUTOPF_FACTORY_RESET_FLAG : [ret = (%d)]", __func__, __LINE__, ret);
    //     } else {
    //         APLOGI("[%s](%d) cfglib_write() AUTOPF_FACTORY_RESET_FLAG : [ret = (%d)]", __func__, __LINE__, ret);
    //     }
    // } else {
    //     APLOGI("[%s](%d) [type = (%d)][flag = (%d)] System clear type is wrong.", __func__, __LINE__, type, flag);
    // }

    // return ret;
    return 0;
}

/**
 * @fn SysCmmSystemClearType readDataResetTypeFromCfg()
 * @brief Read Reset tyoe
 * @return Success: reset type, else SysCmmSystemClearType::INVALID.
 */
static SysCmmSystemClearType readDataResetTypeFromCfg()
{
    // char value[BUFFER_SIZE] = {0};
    // int ret = CONFIG_TOOL_RETURN_VALUE_NG;
    SysCmmSystemClearType type = SysCmmSystemClearType::INVALID;

    // unsigned char temp_value[BUFFER_SIZE] = {0U};
    // ret = cfglib_read(static_cast<unsigned short>(AUTOPF_FACTORY_RESET_FLAG), static_cast<unsigned short>(sizeof(value) - 1U), (unsigned char*)temp_value);
    // (void)strlcpy(value, reinterpret_cast<const char*>(temp_value), sizeof(value));

    // if(CONFIG_TOOL_RETURN_VALUE_OK == ret) {
    //     FactoryResetFlagValue request = FactoryResetFlagValue::INVALID;
    //     request = static_cast<FactoryResetFlagValue>(std::stoi(value));
    //     APLOGI("[%s](%d) cfglib_read succeed.[factory reset request = (%d)]", __func__, __LINE__, request);

    //     switch (request) {
    //         case FactoryResetFlagValue::FACTORY_RESET_REQ:
    //             type = SysCmmSystemClearType::FACTORY;
    //             break;
    //         case FactoryResetFlagValue::DIAG_RESET_REQ:
    //             type = SysCmmSystemClearType::DIAG;
    //             break;
    //         case FactoryResetFlagValue::FACTORY_RESET_REQ_AFTER_RECOVERY_MODE:
    //             type = SysCmmSystemClearType::FACTORY_AFTER_RECOVERY_MODE;
    //             break;
    //         case FactoryResetFlagValue::DIAG_RESET_REQ_AFTER_RECOVERY_MODE:
    //             type = SysCmmSystemClearType::DIAG_AFTER_RECOVERY_MODE;
    //             break;
    //         case FactoryResetFlagValue::USER_DATA_RESET_REQ:
    //             type = SysCmmSystemClearType::USER_DATA;
    //             break;
    //         default:
    //             break;
    //     }

    //     APLOGI("[%s](%d) [type = (%d)]", __func__, __LINE__, type);
    // } else {
    //     APLOGE("[%s](%d) cfglib_read failed. [ret = (%d)]", __func__, __LINE__, ret);
    // }

    return type;
}

/**
 * @fn void vhal_ipc_con_callback( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
 * @brief Callback function for IPC.
 * @param p[in] : Pointer to user communication control information.
 * @param category[in] : Category of the command.
 * @param opc[in] : Operation code for the command.
 * @param opcExt[in] : Operation extend code for the command.
 * @param pData[in] : Pointer to the data frame.
 * @param length[in] : Length of the data frame.
 */
void vhal_ipc_con_callback( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
{
    ALOGV("SYSCMM::USRCMM -> VHAL::IpcWrapper : callback called { CATEGORY: %d, OPC: %d }", (int)category, (int)opc);

    if (!getDebugSequenceModeInternal()) {
        vhal_ipc_con_callback_internal(p, category, opc, opcExt, pData, length);
    } else {
        ALOGD("SYSCMM::USRCMM -> VHAL::IpcWrapper : DEBUG MODE - callback disabled");
        APLOGW("[%s](%d) Because debug mode is enabled, callback will not be executed.", __func__, __LINE__);
    }
}

/**
 * @fn void vhal_ipc_con_callback_internal( const void* const p, const unsigned int category, const unsigned int opc, const unsigned int opcExt, unsigned char * pData, const unsigned int length )
 * @brief Callback function for IPC.
 * @param p[in] : Pointer to user communication control information.
 * @param category[in] : Category of the command.
 * @param opc[in] : Operation code for the command.
 * @param opcExt[in] : Operation extend code for the command.
 * @param pData[in] : Pointer to the data frame.
 * @param length[in] : Length of the data frame.
 */
void vhal_ipc_con_callback_internal( const void* const p, const unsigned int category, const unsigned int opc, const unsigned int opcExt, unsigned char * pData, const unsigned int length )
{
    ALOGV("SYSCMM::USRCMM -> VHAL::IpcWrapper : vhal_ipc_con_callback_internal");
    if (isPowerManagerCommand(static_cast<uint8_t>(category), static_cast<uint8_t>(opc)) == false) {
        ALOGV("SYSCMM::USRCMM -> VHAL::IpcWrapper : isPowerManagerCommand = FALSE | REJECTED !!!");
        sIpcErrorStatus = IPC_STATUS_NULL_DATA;
    } else if ( isOpcAndDataValid(opc, pData, length) == false ) {
        APLOGE("[%s](%d) isOpcAndDataValid get Error!!!", __func__, __LINE__);
    } else {
        APLOGD("[%s](%d) ENTER", __func__, __LINE__);
        APLOGI("[%s](%d) category=0x%x opc=0x%x opcExt=0x%x length=%d data=[%s]",
            __func__, __LINE__, category, opc, opcExt, length, StringUtils::formatByteArrayToHexArrayString(pData, length).c_str());

        std::vector<uint8_t> usrDataFrame(length);
        uint8_t localPacketData;
        (void) p;
        (void) opcExt;
        /* T.B.D. Design not completed. Temporary process. */
        // CommandParamResetType resetType = CommandParamResetType::NORMAL;

        (void)std::copy_n(pData, length, usrDataFrame.data());

        switch(static_cast<uint8_t>(opc))
        {
            case static_cast<uint8_t>(CommandOperationCode::CAN_BUS_STATUS):
                setCanBusStatusSysProp(usrDataFrame, CommandOperationCode::CAN_BUS_STATUS);
                break;
            case static_cast<uint8_t>(CommandOperationCode::ACC_IG_STATUS):
                {
                    constexpr auto ACC_IG_STATUS_INDEX = static_cast<std::size_t>(AccIgStatusNotificationIndex::ACC_IG_STATUS);
                    if (usrDataFrame.size() > ACC_IG_STATUS_INDEX) {
                        SEQ_APLOGI("VHAL <- SYS: ACC/IG Status Notify(%s (%d))", __func__, __LINE__,
                            getAccIgStatusString(usrDataFrame[static_cast<int>(AccIgStatusNotificationIndex::ACC_IG_STATUS)]).c_str(),
                            usrDataFrame[static_cast<int>(AccIgStatusNotificationIndex::ACC_IG_STATUS)]
                        );
                    }
                    handleAccIgStatus(usrDataFrame, CommandOperationCode::ACC_IG_STATUS);
                }
                break;
            case static_cast<uint8_t>(CommandOperationCode::STARTUP_TYPE_NOTI):
                SEQ_APHLOGI("VHAL <- SYS: Startup Type Confirmation Response", __func__, __LINE__);
                setBootTypeSysProp(usrDataFrame);
                setSocStartupTypeSysProp(usrDataFrame);
                handleAccIgStatus(usrDataFrame, CommandOperationCode::STARTUP_TYPE_NOTI);
                setCanBusStatusSysProp(usrDataFrame, CommandOperationCode::STARTUP_TYPE_NOTI);
                setWelcomeAndOpeningDirectionSettingSysProp(usrDataFrame);
                setDirectionStatusSysProp(usrDataFrame);
                setCarModeSysProp(usrDataFrame);
                setResetTypeSysProp(usrDataFrame);

                sendEvent(MSG_IPC_SYS_STARTUP_TYPE_RES, false);
                break;
            case static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_PREPARE_RES):
            {
	            localPacketData = getSingleFrameData(usrDataFrame);
	            if (localPacketData == static_cast<uint8_t>(CommandParamDataResetResult::OK)) {
	                APLOGI("[%s](%d) MSG_IPC_SYS_DATA_RESET_PREPARE_RES success.", __func__, __LINE__);
	                sendMessage(MSG_IPC_SYS_DATA_RESET_PREPARE_RES, IPC_RET_OK, 0);
	            } else {
	                APLOGE("[%s](%d) MSG_IPC_SYS_DATA_RESET_PREPARE_RES failed.", __func__, __LINE__);
	                sendMessage(MSG_IPC_SYS_DATA_RESET_PREPARE_RES, IPC_RET_NG, 0);
	            }
	            break;
            }
            case static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_RES):
            {
	            localPacketData = getSingleFrameData(usrDataFrame);
	            if (localPacketData == static_cast<uint8_t>(CommandParamDataResetResult::OK)) {
	                APLOGI("[%s](%d) MSG_IPC_SYS_DATA_RESET_START_RES success.", __func__, __LINE__);
	                sendMessage(MSG_IPC_SYS_DATA_RESET_START_RES, IPC_RET_OK, 0);
	            } else {
	                APLOGE("[%s](%d) MSG_IPC_SYS_DATA_RESET_START_RES failed.", __func__, __LINE__);
	                sendMessage(MSG_IPC_SYS_DATA_RESET_START_RES, IPC_RET_NG, 0);
	            }
	            break;
            }
            case static_cast<uint8_t>(CommandOperationCode::USER_DATA_RESET_COMPLETE_RES):
            {
	            localPacketData = getSingleFrameData(usrDataFrame);
	            if (localPacketData == static_cast<uint8_t>(CommandParamDataResetResult::OK)) {
	                APLOGI("[%s](%d) MSG_IPC_SYS_DATA_RESET_COMPLETE_RES success.", __func__, __LINE__);
	                sendMessage(MSG_IPC_SYS_DATA_RESET_COMPLETE_RES, IPC_RET_OK, 0);
	            } else {
	                APLOGE("[%s](%d) MSG_IPC_SYS_DATA_RESET_COMPLETE_RES failed.", __func__, __LINE__);
	                sendMessage(MSG_IPC_SYS_DATA_RESET_COMPLETE_RES, IPC_RET_NG, 0);
	            }
	            break;
            }
            case static_cast<uint8_t>(CommandOperationCode::SHUTDOWN_NOTICE):
                SEQ_APHLOGI("VHAL <- SYS: Shutdown Notice", __func__, __LINE__);
                shutdownNoticeSync();
                break;
            /** Ending Animation Start Request(PSDCD) */
            case static_cast<uint8_t>(CommandOperationCode::GVM_ANIMATION_START_REQ):
                localPacketData = getSingleFrameData(usrDataFrame);
                if (localPacketData == static_cast<uint8_t>(CommandParamAnimationType::CID_ENDING))
                {
                    SEQ_APLOGI("VHAL <- SYS: Animation Start Request(type: CID_Ending)", __func__, __LINE__);
                    sendEmptyMessage(MSG_IPC_ENDING_START_REQ);
                }
                break;
            /** Ending Animation Cancel Request(PSDCD) */
            case static_cast<uint8_t>(CommandOperationCode::GVM_ANIMATION_CANCEL_REQ):
                localPacketData = getSingleFrameData(usrDataFrame);
                if (localPacketData == static_cast<uint8_t>(CommandParamAnimationType::CID_ENDING))
                {
                    SEQ_APLOGI("VHAL <- SYS: Animation Cancel Request(type: CID_Ending)", __func__, __LINE__);
                    sendEmptyMessage(MSG_IPC_ENDING_CANCEL_REQ);
                }
                break;
            /** PSDCD Refresh **/
            case static_cast<uint8_t>(CommandOperationCode::REFRESH_REQ):
                SEQ_APLOGI("VHAL <- SYS: Refresh Confirm Request", __func__, __LINE__);
                sendEmptyMessage(MSG_IPC_REFRESH_REQ);
                break;
            default:
                sIpcErrorStatus = IPC_STATUS_INVALID_DATA;
                break;
        }
        APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    }
}

/**
 * @fn string getAccIgStatusString(const uint8_t value)
 * @brief  Converts ACC/IG status value of IPC command to a string.
 * @param  value[in] : Value of ACC/IG status.
 * @return String representation of ACC/IG status.
 */
static string getAccIgStatusString(const uint8_t value) {
    string ret = "";
    switch (value) {
        case static_cast<uint8_t>(CommandParamAccIgStatus::OFF_OFF) : ret = "ACC: OFF, IG: OFF"; break;
        case static_cast<uint8_t>(CommandParamAccIgStatus::ON_OFF)  : ret = "ACC: ON, IG: OFF"; break;
        case static_cast<uint8_t>(CommandParamAccIgStatus::ON_ON)   : ret = "ACC: ON, IG: ON"; break;
        default                                                     : ret = "Unknown"; break;
    }
    return ret;
}
/* for SYSTEM IPC END */

/* for testing START*/
/**
 * @fn std::queue<PowerModeEvent> get_queue()
 * @brief  Gets internal queue.
 * @return Result of internal event queue.
 */
std::queue<PowerModeEvent> IpcWrapper::get_queue() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    return sEventQueue;
}

/**
 * @fn void push_queue(const PowerModeEvent event)
 * @brief  Push event to internal queue.
 */
void IpcWrapper::push_queue(const PowerModeEvent event)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sEventQueue.push(event);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * Ending Animation Start Response(PSDCD)
 * @fn void sendAnimationStartResponse(const int32_t result)
 * @brief  Send the Ending Animation Start Response.
 * @param  result[in] : Response result.
 */
void IpcWrapper::sendAnimationStartResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> v;
    v.push_back(static_cast<uint8_t>(CommandParamAnimationType::CID_ENDING));
    if ( result == ANIMATION_RES_OK ) {
        v.push_back(static_cast<uint8_t>(CommandParamAnimationResult::OK));
    } else {
        v.push_back(static_cast<uint8_t>(CommandParamAnimationResult::NG));
    }

    SEQ_APLOGI("VHAL -> SYS: Animation Start Response(type: CID_Ending, result: %s(%d))", __func__, __LINE__,
                ((result == ANIMATION_RES_OK) ? "OK" : "NG"), result);
    (void)vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM),
                            static_cast<uint8_t>(CommandOperationCode::GVM_ANIMATION_START_RES),
                            0x00U,
                            v,
                            static_cast<uint8_t>(v.size()));
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}
/**
 * Ending Animation Cancel Response(PSDCD)
 * @fn void sendAnimationCancelResponse(const int32_t result)
 * @brief  Send the Ending Animation Cancel Response.
 * @param  result[in] : Response result.
 */
void IpcWrapper::sendAnimationCancelResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> v;
    v.push_back(static_cast<uint8_t>(CommandParamAnimationType::CID_ENDING));
    if ( result == ANIMATION_RES_OK ) {
        v.push_back(static_cast<uint8_t>(CommandParamAnimationResult::OK));
    } else {
        v.push_back(static_cast<uint8_t>(CommandParamAnimationResult::NG));
    }

    SEQ_APLOGI("VHAL -> SYS: Animation Cancel Response(type: CID_Ending, result: %s(%d))", __func__, __LINE__,
                ((result == ANIMATION_RES_OK) ? "OK" : "NG"), result);
    (void)vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM),
                            static_cast<uint8_t>(CommandOperationCode::GVM_ANIMATION_CANCEL_RES),
                            0x00U,
                            v,
                            static_cast<uint8_t>(v.size()));
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

void IpcWrapper::sendStartupNotificationToPVM() {
    // SEND
    if (!sendStartupNotificationToDomainManager()) {
        APLOGE("[ERROR] Cannot send Startup Notification to PVM");
    }
    // START RETRY TIMER
    mStartupNotifTimerPvm.start(250);
}

void IpcWrapper::sendStartupNotificationToVIP() {
    // SEND
    sendEmptyMessage(MSG_INTERNAL_STARTUP_TYPE_REQ);
    // START RETRY TIMER
    mStartupNotifTimerVip.start(500);
}

/**
 * Ending Animation Finish Response(PSDCD)
 * @fn void sendAnimationFinishResponse(const int32_t result)
 * @brief  Send the Ending Animation Finish Response.
 * @param  result[in] : Response result.
 */
void IpcWrapper::sendAnimationFinishResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::vector<uint8_t> v;

    // Reserved. Currently unused.
    (void)result;

    v.push_back(static_cast<uint8_t>(CommandParamAnimationType::CID_ENDING));

    SEQ_APLOGI("VHAL -> SYS: Animation Finish Notify(type: CID_Ending)", __func__, __LINE__);
    (void)vhal_ipc_con_send_command(static_cast<uint8_t>(CommandCategoryCode::SYSTEM),
                            static_cast<uint8_t>(CommandOperationCode::GVM_ANIMATION_FINISH_NTF),
                            0x00U,
                            v,
                            static_cast<uint8_t>(v.size()));
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn bool sendEvent_test(const PowerModeEvent event)
 * @brief  send event from lower layer to Vehicle HAL.
 * @param  event[in] : Instance of event information.
 */
void IpcWrapper::sendEvent_test(const PowerModeEvent event) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendEvent(event);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn bool sendEventIfQueued_test()
 * @brief  if queue is not empty, send the front queue event.
 */
void IpcWrapper::sendEventIfQueued_test() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendEventIfQueued();
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}
/* for testing END*/

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
