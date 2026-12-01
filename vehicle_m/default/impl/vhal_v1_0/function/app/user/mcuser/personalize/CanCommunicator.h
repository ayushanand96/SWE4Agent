#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_CanCommunicator_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_CanCommunicator_H_


#include <algorithm>
#include <map>
#include <vector>
#include <memory>
#include <unordered_map>
#include <utils/SystemClock.h>
#include <thread>
#include <queue>
#include <condition_variable>
#include <system_error>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <errno.h>
#include <poll.h>
#include <cutils/sockets.h>
#include <sys/un.h>
#include <RecurrentTimer.h>
#include <VehiclePropertyStore.h>

#include <linux/can.h>
#include "OemVehicleHalCommon.h"
#include "../../../function/system/can/DefaultConfigCAN.h"
#include "../../../../../common/can/include/vhal_v1_0/VehicleExtCanHal.h"

#include "Personalize.h" // MISRA C++-2008 Rule 0-1-4 CID:5177027
#include "../../../OemVehicleDataParser.h"
#include "../../../OemVehicleCanInfoDefine.h"
#include "../../../OemVehiclekeymapInfoDefine.h"
#include "../../common/GlobalMutex.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{

using namespace std;
using namespace android;
using namespace android::hardware;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace vendor;
using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0::can;
using namespace std::placeholders;
using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::can;

using VehiclePropValuePtr = recyclable_ptr<VehiclePropValue>;
using VehiclePropData = OemVehicleDataParser::VehiclePropData;

typedef void (*FUNC)(void* arg, int type, struct canfd_frame candata);
constexpr int TIME_OUT_NANOSECOND = 2000000000;  //2秒間  


/**
 * @brief CanCommunicator class
 */
class CanCommunicator
{
private:
    CanCommunicator();
    ~CanCommunicator();
    static void initInstance();
    // 自身のアドレス
    static CanCommunicator* sInstance;

    // 初期化フラグ
    static std::once_flag initInstanceFlag;

    OemVehicleDataParser *mDataParser;

    //タイマーカウンター
    int driver_register_request_timeout_counter;
    int driver_register_switch_request_stop_counter;
    int driver_switch_request_timeout_counter;
    int driver_id_switch_response_counter;

    //タイマークッキー
    enum TimerCookie {
        DRIVER_REGISTER_REQUEST_TIMER,
        DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER,
        DRIVER_SWITCH_REQUEST_TIMER,
        DRIVER_ID_SWITCH_RESPONSE_TIMER,
    };

    //ドライバ登録・変更状態通知
    enum ResultCode {
        COMPLETE = 0,
        FAILURE = 1,
    };

    // Can data frame position
    enum CanDataPosition{
        PRSNLSYS_REQ1 = 10,
        PRSNLSYS_REQ2 = 11,
        PRSNLSYS_REQ3 = 12,
        PRSNLSYS_REQ4 = 13,
        PRSNLSYS_SWITCH_ID_CDC_RES = 14,

        // PrsnlSys_BCM_CMU_Comm (48D)
        PRSNLSYS_RES1 = 0,
        PRSNLSYS_RES2 = 1,
        PRSNLSYS_RES3 = 2,
        PRSNLSYS_RES4 = 3,
        RECALL_DPOS_RES = 7,

        // PrsnlSys_BCM_Status_Comm (48E)
        PRSNLSYS_STATE1 = 0,
        PRSNLSYS_STATE2 = 1,
        PRSNLSYS_ID1_REGIST_STATE = 2,
        PRSNLSYS_ID2_REGIST_STATE = 3,
        PRSNLSYS_ID3_REGIST_STATE = 4,
        PRSNLSYS_ID4_REGIST_STATE = 5,
        PRSNLSYS_ID5_REGIST_STATE = 6,
        PRSNLSYS_ID6_REGIST_STATE = 7,
        PRSNLSYS_ID_STATE = 8,
        PRSNLSYS_SWITCH_ID_CDC_REQ = 9,
        PRSNLSYS_TRANSITION_PROHIBIT = 10,
        RECALL_DPOS_STATE = 13,
        PRSNLSYS_IDDB_STATE = 14,
        PRSNLSYS_STATE3 = 15,

        // BCM_Customize_Response_01 (0x481)
        CSTMZRSP_FACIAL_IDEN_ONOFF = 70,
        CSTMZRSP_INIT_ALL_BODY_PRSNL = 71,
        // BCM_Customize_Status_01 (0x482)
        CSTMZSTAT_FACIAL_IDEN_ONOFF = 71,
        // ADU_Customize_Response_01 (0x491)
        CSTMZRSP_INIT_ALL_ADAS_PRSNL = 39,
        // Push_Start_Status (0x050)
        POWER_CONTROL_STATUS = 0,
    };

    enum SendType {
        CAN_REQUEST = 0,
        CAN_RESPONSE = 1,
        CAN_RESET = 2,
    };

    uint8_t LastData_CMU_Charge_Info_16;
    uint8_t LastData_CMU_Charge_Info_17;

    // 内部保持CANシグナルデータ
    uint8_t LastData_PrsnlSys_State1;
    uint8_t LastData_PrsnlSys_Transition_Prohibit;

    static const uint32_t PRSNLSYS_REQ_CAN_ID = 0x470U; // MISRA C++-2008 Rule 5-0-4 CID:5177256
    static const uint8_t PRSNLSYS_REQ_CAN_SIGNAL_LENGTH = 32U; // MISRA C++-2008 Rule 5-0-4 CID:5177256

    static void callbackFunc(void* const arg, const int type, const struct canfd_frame candata); // MISRA C++-2008 Rule 7-1-1 CID:5177386 5177518 5177512

    // Can信号受信時の処理
    void onNotify(const struct canfd_frame candata); // MISRA C++-2008 Rule 7-1-1 CID:5177376

    // ドライバ登録応答受信
    void onDriverRegisterResponse(const int response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576441

    // 現在選択ID受信
    static void onReceiveCurrentDriverId(const int driverId); // MISRA C++-2008 Rule 9-3-3 CID:5177450 MISRA C++-2008 Rule 7-1-1 CID:5177362

    // ドライバ登録状態通知受信
    void onDriverRegisterStatus(const int state_type); // MISRA C++-2008 Rule 7-1-1 CID:5576349

    // ドライバ切替応答受信
    void onDriverSwitchResponse(const int response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576367

    // ドライバ切替状態通知受信
    void onDriverSwitchStatus(const int state_type); // MISRA C++-2008 Rule 7-1-1 CID:5576313

    // ドライバID切替要求受信
    void onDriverIdSwitchRequest(const uint8_t request_type, const int driverId); // MISRA C++-2008 Rule 7-1-1 CID:5205762 5205778

    // 空きID情報受信
    static void onDriverRegisterState(const std::vector<int>& id); //Todo　配列の項目数修正

    // Can信号通知  PRSNLSYS_BCM_STATUS_COMM(0x48E)
    static void onNotifySysState(const std::vector<uint8_t> candata);

    // Can信号通知  PRSNLSYS_BCM_CMU_COMM(0x48D)
    static void onNotifySysRes(const std::vector<uint8_t> candata);

    // Can信号通知  BCM_Customize_Response_01(0x481)
    static void onNotifyBcmCustomizeRes(const std::vector<uint8_t> candata);

    // Can信号通知  BCM_Customize_Status_01 (0x482)
    static void onNotifyBcmCustomizeStatus(const std::vector<uint8_t> candata);

    // Can信号通知  ADU_Customize_Response_01 (0x491)
    static void onNotifyAduCustomizeRes(const std::vector<uint8_t> candata);

    // Can信号通知  Push_Start_Status (0x050)
    static void onNotifyPushStartStatus(const std::vector<uint8_t> candata);

    // 受信した信号の処理
    std::vector<uint8_t> convertCanSignalToFrameData(const struct canfd_frame candata);

    // 送信信号の設定
    static void setSendCanData(canfd_frame &candata, const int signal_iterator, const uint8_t value); //送信したい信号の設定  MISRA C++-2008 Rule 9-3-3 MISRA C++-2008 Rule 7-1-1 CID:5177396 5177437


    static string make_bit_mask(const OemVehicleCanSignalData CanSignalData); // MISRA C++-2008 Rule 9-3-3 MISRA C++-2008 Rule 7-1-1 CID:5177511
    static StatusCode getDataAnalyzeInfo(OemVehicleCanSignalData CanSignalData, int *const startpos, int *const endpos, int *const width);// MISRA C++-2008 Rule 7-1-1 CID:5177413 5177453 5177366 5177503 MISRA C++-2008 Rule 9-3-3 CID:5177454

    // タイムアウト処理タイマー
    RecurrentTimer mRecurrentTimer;

    // 動作中のタイマー
    std::unordered_map<int32_t, std::shared_ptr<RecurrentTimer::Callback>> mActiveEvent;

    // タイマー制御用のmutex
    std::mutex mMutex;

    void startTimer(const int32_t cookie, const std::chrono::nanoseconds interval); // MISRA C++-2008 Rule 7-1-1 CID:5177399 5177480
    void stopTimer(const int32_t cookie); // MISRA C++-2008 Rule 7-1-1 CID:5177374
    void stopAllTimer();

    void handleDriverRegisterRequest();
    void handleDriverRegisterSwitchRequestStop();
    void handleDriverSwitchRequest();
    void handleDriverIdSwitchResponse();

    // CAN送信処理
    // MISRA C++-2008 Rule 7-1-1 CID:5594527 5594524 5594523 5594518 5594511 5594492 5594489 5594487
    bool sendCanData(const SendType send_type, canfd_frame &candata, const uint8_t req1, const uint8_t req2, const uint8_t req3, const uint8_t req4, const uint8_t id_switch_res);

public:
    // コピーコンストラクタと代入演算子を削除して、インスタンスのコピーを防ぐ
    CanCommunicator(const CanCommunicator&) = delete;
    CanCommunicator& operator=(const CanCommunicator&) = delete;

    // インスタンス習得するための関数
    static CanCommunicator* getInstance();

    // ドライバ登録要求送信
    int sendDriverRegisterRequest(const int registerDriverId); // MISRA C++-2008 Rule 7-1-1 CID:5177481

    // ドライバ登録要求または変更要求送信停止
    int sendDriverRegisterSwitchRequestStop();

    // ドライバ変更要求送信
    int sendDriverSwitchRequest(const int driverId);// MISRA C++-2008 Rule 7-1-1 CID:5177385

    // ID切替応答送信
    int sendDriverIdSwitchResponse(const uint8_t request_type, const bool isTimerStartRequired); // MISRA C++-2008 Rule 7-1-1 CID:5576372 5576354

    // When Personalize_Hal failed or completed (CreatUser or SwitchUser), reset sending Can Frame Data
    // Fill all Personalize data positions with initial value(0x0)
    void resetSendingCanFrame();
};

}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_CanCommunicator_H_