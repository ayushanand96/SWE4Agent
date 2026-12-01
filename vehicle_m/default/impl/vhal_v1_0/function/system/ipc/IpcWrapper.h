/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_IpcWrapper_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_IpcWrapper_H_

#include <mutex>
#include <queue>
#include <thread>
// for DomainManager
#include <DomainManagerClient.hpp>
#include "ExtendedMessageHandler.h"
#include "OemVehicleHalIpcCommon.h"
#include "utils/RetryTimer.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

enum class SmIF_Result : int
{
    OK = smIF_OK,
    NOK = smIF_NOK
};

enum class FactoryResetFlagValue: int {
    INVALID = -1,
    NO_RESET_REQ,
    FACTORY_RESET_REQ,
    DIAG_RESET_REQ,
    FACTORY_RESET_REQ_AFTER_RECOVERY_MODE,
    DIAG_RESET_REQ_AFTER_RECOVERY_MODE,
    USER_DATA_RESET_REQ,
};

constexpr int IPC_RET_OK = 0;  //SysCmmResult::SUCCESS
constexpr int IPC_RET_NG = -1; //SysCmmResult::FAILED

/**
 * Ending Animation response result(PSDCD)
 */
enum
{
    ANIMATION_RES_OK = 0x00,
    ANIMATION_RES_NG = 0x01
};

/**
 * Refresh response result(PSDCD)
 */
enum
{
    REFRESH_RES_NO_REQUIRED = 0x00,  //RefreshResponseType::NO_REQUIRED
    REFRESH_RES_REQUIRED = 0x01  //RefreshResponseType::REQUIRED
};

/**
 * @brief Data menber class for handling power mode event.
 */
class PowerModeEvent
{
public:
    int message_id;
    bool need_response;
    int arg;
    int message_arg1;
    int message_arg2;
};

/**
 * @brief IUsrCmmInterface class.
 */
class IpcWrapper
{

public:
    IpcWrapper(const sp<ExtendedMessageHandler> messageHandler);
    ~IpcWrapper();
    bool initialize();
    bool finalize();

protected:
    // DomainManager and Power Management
    dm::DomainManagerClient mDomainManagerClient;

private:
    bool mInitialized;
    std::thread mIpcConnThread;
    std::thread mDmConnThread;

    RetryTimer mStartupNotifTimerPvm;
    RetryTimer mStartupNotifTimerVip;

    // for testing
    std::queue<PowerModeEvent> get_queue() const;
    static void push_queue(const PowerModeEvent event);
    void sendEvent_test(const PowerModeEvent event) const;
    void sendEventIfQueued_test() const;
    static void initializeOpcLengthMap();




/* for DomainManagerClient START */
public:
    void sendStartupNotificationToPVM();
    int sendPowerModeChangeResponse(const SmIF_Result result);
private:
    bool sendStartupNotificationToDomainManager();
/* for DomainManagerClient END */

    /* for StateManagerClient START */
    // private:
    //     smIF_timedmode_event convertSuppressionReasonToTimedModeEvent(const int suppressionReason, const bool keepScreen) const;
public:
    //     int notify_smIF_GVM_PM_send_startup_notification() const;
    //     int notify_smIF_GVM_PM_send_Timed_Mode_Event_Notification(const int suppressionReason, const bool keepScreen, const bool isActive);
    //     int notify_smIF_GVM_PM_send_keep_timed_res(const int suppressionReason, const bool keepScreen);
    //     int sendResetReqToPvm(const int32_t reason, const int32_t type) const;
    //     int sendFactoryResetEndNtfToPvm() const;
    //     int sendDataResetPrepareReqToPvm(const int type) const;
    //     int sendDataResetStartReqToPvm() const;
    //     int sendDataResetCompleteReqToPvm() const;
    //     // for debug
    static void exec_cbfunc_StatusChange_Req(const SS::GVM_PowerMode powerMode, const SS::PowerModeChangeReason reason);
    void exec_cbfunc_startup_confirmation(void) const;
    void exec_cbfunc_resume_reservation(void) const;
    void exec_cbfunc_init_complete(void) const;
    void exec_cbfunc_shutdown_req(void) const;
    static void exec_cbfunc_suspend_req(void);
//     void exec_cbfunc_deactivation_suppression_keep_alive_notification(const int suppressionReason, const bool keepScreen);
/* for StateManagerClient END */

/* for SYSTEM IPC START */
private:
    bool initializeUsrCmm() const;
    bool finalizeUsrCmm() const;
public:
    int32_t vhal_ipc_con_send_command( const uint8_t category, const uint8_t opc, const uint8_t opcExt, std::vector<uint8_t> & usrDataFrame, const uint8_t length ) const;
    void startupTypeConfirmReq();
    void onStartupTypeConfirmResp();
    int32_t sendDataResetPrepareReqToSys();
    int32_t sendDataResetStartReqToSys();
    int32_t sendDataResetCompleteReqToSys();
    //Refresh Response
    void sendRefreshResponse(const int32_t result);
    //Ending Animation Response
    void sendAnimationStartResponse(const int32_t result);
    void sendAnimationCancelResponse(const int32_t result);
    void sendAnimationFinishResponse(const int32_t result);
    // for debug
    void force_notify_acc_status(const bool accStatus);
    void force_notify_acc_ig_status(const int accIgStatus);
    void force_notify_invalid_opc();
    void setDebugSequenceMode(const bool isDebugSequenceMode) const;
    bool getDebugSequenceMode() const;
    void exec_shutdownNoticeSync(void) const;
    // for testing
    void vhal_ipc_con_callback_test( const void * p, const uint8_t category, const uint8_t opc, const uint8_t opcExt, unsigned char * pData, const uint8_t length ) const;

private:
    void sendStartupNotificationToVIP();
    // for testing
    uint8_t getSingleFrameData_test(std::vector<uint8_t>& usrDataFrame) const;
    int32_t get_error_status() const;
/* for SYSTEM IPC END */

/* for ConfigTools START */
public:
    int initDataResetType() const;
    int readDataResetType() const;
    /* Temp Process start */
    void updateDataResetType() const;
    /* Temp Process end */
/* for ConfigTools END */

#ifdef VHAL_IPC_TEST
public:
    friend class IpcWrapperTest;
#endif // VHAL_IPC_TEST
};
/* for SYSTEM IPC START */
extern "C" void vhal_ipc_con_callback( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length );
extern "C" void vhal_ipc_con_callback_internal( const void* const p, const unsigned int category, const unsigned int opc, const unsigned int opcExt, unsigned char * pData, const unsigned int length );
/* for SYSTEM IPC END */

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_IpcWrapper_H_
