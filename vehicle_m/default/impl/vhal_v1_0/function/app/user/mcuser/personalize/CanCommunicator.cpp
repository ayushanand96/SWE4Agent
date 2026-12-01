#define LOG_TAG "PersonalizeCanCommunicator"

#include "Personalize.h"
#include "CanCommunicator.h"
#include <log/log.h>
#include "../../common/CanWrapper.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{
// TODO 変数名の変更

using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl;

// 静的メンバー変数の定義
CanCommunicator* CanCommunicator::sInstance = nullptr;
std::once_flag CanCommunicator::initInstanceFlag;
const uint32_t PRSNLSYS_BCM_CMU_COMM = 0x48DU;
const uint32_t PRSNLSYS_BCM_STATUS_COMM = 0x48EU;
const uint32_t BCM_CUSTOMIZE_RES_01 = 0x481U;
const uint32_t BCM_CUSTOMIZE_STATUS_01 = 0x482U;
const uint32_t ADU_CUSTOMIZE_RES_01 = 0x491U;
const uint32_t PUSH_START_STATUS = 0x050U;

/**
 * @fn CanCommunicator::CanCommunicator()
 * @brief Constructs the CanCommunicator
 */
CanCommunicator::CanCommunicator(/*Personalize* Personalize*/) 
    : mRecurrentTimer()
{
    ALOGD("[%s:%d][%s]: #IN", GET_FILENAME, __LINE__, __func__);

    mDataParser = new OemVehicleDataParser();
    //CAN信号受信するためのコールバック登録
    CanWrapper::getInstance()->registerCallback(&CanCommunicator::callbackFunc, this);

    //タイマーカウンターの初期化
    driver_register_request_timeout_counter = 0;
    driver_register_switch_request_stop_counter = 0;
    driver_switch_request_timeout_counter = 0;
    driver_id_switch_response_counter = 0;

    ALOGD("[%s:%d][%s]: #OUT", GET_FILENAME, __LINE__, __func__);

    // 内部保持ログデータを初期化
    LastData_CMU_Charge_Info_16 = 255U; // 0xFFはCMU_Charge_Info1[16]ではとりえない値 MISRA C++-2008 Rule 5-0-4 CID:5594445
    LastData_CMU_Charge_Info_17 = 255U; // 0xFFはCMU_Charge_Info1[17]ではとりえない値 MISRA C++-2008 Rule 5-0-4 CID:5594445
    LastData_PrsnlSys_State1 = 255U; // MISRA C++-2008 Rule 5-0-4 CID:5594445
    LastData_PrsnlSys_Transition_Prohibit = 255U; // MISRA C++-2008 Rule 5-0-4 CID:5594445
}

/**
 * @fn CanCommunicator::~CanCommunicator()
 * @brief Destructs the CanCommunicator
 */
CanCommunicator::~CanCommunicator()
{
    ALOGD("[%s:%d][%s]: #IN", GET_FILENAME, __LINE__, __func__);

    //全てのタイマーを破棄
    stopAllTimer();

    ALOGD("[%s:%d][%s]: #OUT", GET_FILENAME, __LINE__, __func__);
}

void CanCommunicator::initInstance()
{
    ALOGD("[%s:%d][%s]: #IN", GET_FILENAME, __LINE__, __func__);

    sInstance = new CanCommunicator();

    ALOGD("[%s:%d][%s]: #OUT", GET_FILENAME, __LINE__, __func__);
}

// インスタンス取得
// OemVehicleHalUserで先にインスタンスを作る。その後PersonalizeでgetInstace(nullptr)でインスタンス取得
/**
 * @fn CanCommunicator::getInstance()
 * @brief  Gets the CanCommunicator instance.
 */
CanCommunicator* CanCommunicator::getInstance()
{
    std::call_once(initInstanceFlag, &CanCommunicator::initInstance);
    return sInstance;
}

/**
 * @fn CanCommunicator::callbackFunc
 * @brief CAN信号を受信するためのコールバック
 */
void CanCommunicator::callbackFunc(void* const arg, const int type, const struct canfd_frame candata)// MISRA C++-2008 Rule 7-1-1 CID:5177386 5177518 5177512
{
    // スレッドセーフの処理
    const std::lock_guard<std::mutex> lock(getGlobalMutex());// MISRA C++-2008 Rule 7-1-1 CID:5177444
    (void)type; // Unused param抑制
    std::vector<uint32_t> can_properties;
    can_properties.reserve(static_cast<size_t>(6));
    can_properties.push_back(PRSNLSYS_BCM_CMU_COMM);
    can_properties.push_back(PRSNLSYS_BCM_STATUS_COMM);
    can_properties.push_back(BCM_CUSTOMIZE_RES_01);
    can_properties.push_back(BCM_CUSTOMIZE_STATUS_01);
    can_properties.push_back(ADU_CUSTOMIZE_RES_01);
    can_properties.push_back(PUSH_START_STATUS);

    const auto it = std::find(can_properties.begin(), can_properties.end(), candata.can_id);
    if (it != can_properties.end()) {
        reinterpret_cast<CanCommunicator*>(arg)->onNotify(candata);
    }
}

/**
 * @fn CanCommunicator::onNotify
 * @brief Can信号受信時の処理
 */
void CanCommunicator::onNotify(const struct canfd_frame received_candata) // MISRA C++-2008 Rule 7-1-1 CID:5177376
{
    const std::vector<uint8_t> candata = convertCanSignalToFrameData(received_candata);
    if (candata.empty()) {
        return;
    }
    const uint32_t can_id = received_candata.can_id ;
    switch(can_id) {
        case PRSNLSYS_BCM_CMU_COMM:{
            const uint8_t PrsnlSys_Res1 = candata[PRSNLSYS_RES1];
            const uint8_t PrsnlSys_Res2 = candata[PRSNLSYS_RES2];
            const uint8_t PrsnlSys_Res3 = candata[PRSNLSYS_RES3];
            const uint8_t PrsnlSys_Res4 = candata[PRSNLSYS_RES4];
            const uint8_t RecallDpos_Res = candata[RECALL_DPOS_RES];

            ALOGI("[%s:%d][%s]: PrsnlSys_Res1[%d], PrsnlSys_Res2[%d], PrsnlSys_Res3[%d], PrsnlSys_Res4[%d] RecallDpos_Res[%d]",
                  GET_FILENAME, __LINE__, __func__, PrsnlSys_Res1, PrsnlSys_Res2, PrsnlSys_Res3, PrsnlSys_Res4, RecallDpos_Res);
            //ドライバ登録・切替応答受信
            if (PrsnlSys_Res1 == 0x3U){ // MISRA C++-2008 Rule 5-0-4 CID:5177261
                /* Res1: Regist ID
                   Res3: response_type
                */
                onDriverRegisterResponse(static_cast<int>(PrsnlSys_Res3));
            } else if (PrsnlSys_Res1 == 0x1U){ // MISRA C++-2008 Rule 5-0-4 CID:5177261
                /* Res1: Switch ID
                   Res3: response_type
                */
               onDriverSwitchResponse(static_cast<int>(PrsnlSys_Res3));
            } else {
                // No Process, PrsnlSys_Res1 is not Regist ID or Switch ID
            }
            onNotifySysRes(candata);
            break;
        }
        case PRSNLSYS_BCM_STATUS_COMM:{
            const uint8_t PrsnlSys_Switch_Id_Req = candata[PRSNLSYS_SWITCH_ID_CDC_REQ];
            const uint8_t PrsnlSys_State1 = candata[PRSNLSYS_STATE1];
            const uint8_t PrsnlSys_State2 = candata[PRSNLSYS_STATE2];
            const uint8_t PrsnlSys_State3 = candata[PRSNLSYS_STATE3];
            const uint8_t PrsnlSys_Id_State = candata[PRSNLSYS_ID_STATE];
            const uint8_t PrsnlSys_Transition_Prohibit = candata[PRSNLSYS_TRANSITION_PROHIBIT];
            const uint8_t Recall_Dpos_State = candata[RECALL_DPOS_STATE];
            const uint8_t PrsnlSys_Iddb_State = candata[PRSNLSYS_IDDB_STATE];

            ALOGI("[%s:%d][%s]: PrsnlSys_Switch_Id_Req[%d], PrsnlSys_State1[%d], PrsnlSys_State2[%d], PrsnlSys_State3[%d], PrsnlSys_Id_State[%d], PrsnlSys_Transition_Prohibit[%d], Recall_Dpos_State[%d], PrsnlSys_Iddb_State[%d]",
                     GET_FILENAME, __LINE__, __func__, PrsnlSys_Switch_Id_Req, PrsnlSys_State1, PrsnlSys_State2, PrsnlSys_State3, PrsnlSys_Id_State, PrsnlSys_Transition_Prohibit, Recall_Dpos_State, PrsnlSys_Iddb_State);
            // ID空き情報受信処理
            // ID空き情報抽出
            std::vector<int> regist_state(static_cast<size_t>(VEHICLE_DRIVER_ID_MAX_COMMON), 0);
            for (int i = 1; i < VEHICLE_DRIVER_ID_MAX_COMMON; ++i) {
                const int base_index = static_cast<int>(PRSNLSYS_ID1_REGIST_STATE);
                regist_state[i] = static_cast<int>(candata[base_index + (i - 1)]);
            }
            onDriverRegisterState(regist_state);

            // 現在選択ID受信処理
            onReceiveCurrentDriverId(static_cast<int>(PrsnlSys_Id_State));


            // ID切替要求受信処理
            if (PrsnlSys_Id_State != 0x0U) { // MISRA C++-2008 Rule 5-0-4 CID:5177261
                //PrsnlSys_Id_Stateが登録されているドライバ(Initial Value意外)
                //PrsnlSys_Switch_Id_Req : $1: Request
                onDriverIdSwitchRequest(PrsnlSys_Switch_Id_Req, static_cast<int>(PrsnlSys_Id_State));
            } else {
                // PrsnlSys_Id_Stateが登録されていないドライバ(Initial Value)
                // Initial Valueはゲストドライバ(ID:7)として扱う
                onDriverIdSwitchRequest(PrsnlSys_Switch_Id_Req, 7);
            }

            // シグナルが変化した場合のみ処理する
            if (LastData_PrsnlSys_State1 != PrsnlSys_State1) {
                    // ドライバ登録・変更状態通知
                if (PrsnlSys_State3 == 0x3U) { // PrsnlSys_State3 : $3 Regist Id  MISRA C++-2008 Rule 5-0-4 CID:5177261
                    onDriverRegisterStatus(static_cast<int>(PrsnlSys_State1));
                } else if (PrsnlSys_State3 == 0x1U) { // PrsnlSys_State3 : $1 Switch Id MISRA C++-2008 Rule 5-0-4 CID:5177261
                    onDriverSwitchStatus(static_cast<int>(PrsnlSys_State1));
                } else {
                    // No Process, PrsnlSys_State3 is not Regist Id or Switch Id
                }
            }
            LastData_PrsnlSys_State1 = PrsnlSys_State1;
            onNotifySysState(candata);
            LastData_PrsnlSys_Transition_Prohibit = PrsnlSys_Transition_Prohibit; // PrsnlSys_Transition_Prohibitの値を更新
            break;
        }
        case BCM_CUSTOMIZE_RES_01:{
            onNotifyBcmCustomizeRes(candata);
            break;
        }
        case BCM_CUSTOMIZE_STATUS_01:{
            onNotifyBcmCustomizeStatus(candata);
            break;
        }
        case ADU_CUSTOMIZE_RES_01:{
            onNotifyAduCustomizeRes(candata);
            break;
        }
        case PUSH_START_STATUS:{
            onNotifyPushStartStatus(candata);
            break;
        }
        default:{
            ALOGD("[%s:%d][%s]: NOT USE CAN DATA", GET_FILENAME, __LINE__, __func__);
            break; // MISRA C++-2008 Rule 6-4-3 CID:5644896, MISRA C++-2008 Rule 6-4-5 5177342
        }
    }
}

/**
 * @fn CanCommunicator::sendDriverRegisterRequest()
 * @brief Send driver register request to CAN
 */
int CanCommunicator::sendDriverRegisterRequest(const int registerDriverId){// MISRA C++-2008 Rule 7-1-1 CID:5177481
    // ID切替禁止区間の場合は失敗
    if(LastData_PrsnlSys_Transition_Prohibit == 0x1U) { // MISRA C++-2008 Rule 2-13-3 CID:5177092
        ALOGW("[%s:%d][%s]: Transition is prohibited[%d] , cannot send Driver Register Request", GET_FILENAME, __LINE__, __func__, LastData_PrsnlSys_Transition_Prohibit);
        return 1; // CAN通信の失敗
    }

    ALOGD("[%s:%d][%s]: registerDriverId[%d]", GET_FILENAME, __LINE__, __func__, registerDriverId);
    int ret = 1;
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame)); // MISRA C++-2008 Rule 0-1-7 CID:5177010
    const uint32_t frame_id = PRSNLSYS_REQ_CAN_ID; // MISRA C++-2008 Rule 7-1-1 CID:5177381
    const uint8_t data_dlc = PRSNLSYS_REQ_CAN_SIGNAL_LENGTH; // MISRA C++-2008 Rule 7-1-1 CID:5177516

    // 現在送信されているCAN信号取得
    const int get_data = CanWrapper::getInstance()->getCanframeData(frame_id, data_dlc, candata); // MISRA C++-2008 Rule 7-1-1 CID:5177404
    if(DATA_NG == get_data){
        ALOGE("[%s:%d][%s]: Get frame data failed", GET_FILENAME, __LINE__, __func__);
    }else if(DATA_DLC_ZERO == get_data){
        ALOGW("[%s:%d][%s]: Frame Data DLC zero", GET_FILENAME, __LINE__, __func__);
    }else{
        const uint8_t mRegisterDriverId{static_cast<uint8_t>(registerDriverId)}; // MISRA C++-2008 Rule 0-1-6 CID:5177061
        if(sendCanData(CAN_REQUEST, candata, 0x3U, mRegisterDriverId, 0x1U, 0x0U, 0x0U)) { // MISRA C++-2008 Rule 5-0-4 CID:5177197
            startTimer(DRIVER_REGISTER_REQUEST_TIMER, std::chrono::nanoseconds(TIME_OUT_NANOSECOND));
            ret = 0; // 成功
        } else {
            ret = 1; // 失敗
        }
    }
    return ret;
}

/**
 * @fn CanCommunicator::onDriverRegisterResponse(int response_type)
 * @brief ドライバ登録応答受信処理
 * @param response_type ドライバ登録応答の種類
 */
void CanCommunicator::onDriverRegisterResponse(const int response_type) { // MISRA C++-2008 Rule 7-1-1 CID:5576441
    stopTimer(DRIVER_REGISTER_REQUEST_TIMER); // TODO response_typeによってタイマー停止処理を変更する
    const int ret = Personalize::getInstance(nullptr)->onDriverRegisterResponse(response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576325
    ALOGD("[%s:%d][%s]: ret : %d", GET_FILENAME, __LINE__, __func__, ret);
}

/**
 * @fn CanCommunicator::sendDriverRegisterSwitchRequestStop
 * @brief ドライバ登録要求または変更要求の送信を停止したいときに使う関数
 * PRSNLSYS_REQ1~4を0x0で送信
 */
int CanCommunicator::sendDriverRegisterSwitchRequestStop(){
    int ret = 1;
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame)); // MISRA C++-2008 Rule 0-1-7 CID:5176986
    const uint32_t frame_id = PRSNLSYS_REQ_CAN_ID; // MISRA C++-2008 Rule 7-1-1 CID:5177508
    const uint8_t data_dlc = PRSNLSYS_REQ_CAN_SIGNAL_LENGTH;// MISRA C++-2008 Rule 7-1-1 CID:5177472

    // 現在送信されているCAN信号取得
    const int get_data = CanWrapper::getInstance()->getCanframeData(frame_id, data_dlc, candata);// MISRA C++-2008 Rule 7-1-1 CID:5177452
    if(DATA_NG == get_data){
        ALOGE("[%s:%d][%s]: Get frame data failed", GET_FILENAME, __LINE__, __func__);
    }else if(DATA_DLC_ZERO == get_data){
        ALOGW("[%s:%d][%s]: Frame Data DLC zero", GET_FILENAME, __LINE__, __func__);
    }else{
        if(sendCanData(CAN_REQUEST, candata, 0x0U, 0x0U, 0x0U, 0x0U, 0x0U)) { // MISRA C++-2008 Rule 5-0-4 CID:5177193
            startTimer(DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER, std::chrono::nanoseconds(TIME_OUT_NANOSECOND));
            ret = 0; // 成功
        } else {
            ret = 1; // 失敗
        }
    }
    return ret;
}

/**
 * @fn CanCommunicator::onReceiveCurrentDriverId
 * @brief 現在選択ID受信処理
 *        Personalizeに通知
 */
void CanCommunicator::onReceiveCurrentDriverId(const int driverId){ // MISRA C++-2008 Rule 7-1-1 CID:5177362
    Personalize::getInstance(nullptr)->onReceiveCurrentDriverId(driverId);
}

/**
 * @fn CanCommunicator::onDriverRegisterStatus
 * @brief ドライバ登録状態通知受信処理
 * @param int state_type 登録状態
 */
void CanCommunicator::onDriverRegisterStatus(const int state_type){ // MISRA C++-2008 Rule 7-1-1 CID:5576349
    if(state_type == 1){ // $1(Start/On going)は継続
        ALOGD("[%s:%d][%s]: state_type[%d] is Start/On going", GET_FILENAME, __LINE__, __func__, state_type);
    } else { // $1以外はPersonalizeに通知
        stopTimer(DRIVER_ID_SWITCH_RESPONSE_TIMER);
        // Personalizeに通知
        Personalize::getInstance(nullptr)->onDriverRegisterStatus(state_type);
    }
}

/**
 * @fn CanCommunicator::sendDriverSwitchRequest()
 * @brief CANにドライバ切り替え要求送信
 */
int CanCommunicator::sendDriverSwitchRequest(const int switchDriverId){ // MISRA C++-2008 Rule 7-1-1 CID:5177385
    // ID切替禁止区間の場合は失敗
    if(LastData_PrsnlSys_Transition_Prohibit == 0x1U) { // MISRA C++-2008 Rule 2-13-3 CID:5177108
        ALOGW("[%s:%d][%s]: Transition is prohibited[%d] , cannot send Driver Switch Request", GET_FILENAME, __LINE__, __func__, LastData_PrsnlSys_Transition_Prohibit);
        return 1; // CAN通信の失敗
    }
    ALOGD("[%s:%d][%s]: switchDriverId[%d]", GET_FILENAME, __LINE__, __func__, switchDriverId);

    int ret = 0;
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame)); // MISRA C++-2008 Rule 0-1-7 CID:5177052
    const uint32_t frame_id = PRSNLSYS_REQ_CAN_ID; // MISRA C++-2008 Rule 7-1-1 CID:5177433
    const uint8_t data_dlc = PRSNLSYS_REQ_CAN_SIGNAL_LENGTH; // MISRA C++-2008 Rule 7-1-1 CID:5177506

    // 現在送信されているCAN信号取得
    const int get_data = CanWrapper::getInstance()->getCanframeData(frame_id, data_dlc, candata);// MISRA C++-2008 Rule 7-1-1 CID:5177420
    if(DATA_NG == get_data){
        ALOGE("[%s:%d][%s]: Get frame data failed", GET_FILENAME, __LINE__, __func__);
    }else if(DATA_DLC_ZERO == get_data){
        ALOGW("[%s:%d][%s]: Frame Data DLC zero", GET_FILENAME, __LINE__, __func__);
    }else{
        const uint8_t mSwitchDriverId{static_cast<uint8_t>(switchDriverId)}; // MISRA C++-2008 Rule 0-1-6 CID:5177009
        if(sendCanData(CAN_REQUEST, candata, 0x1U, mSwitchDriverId, 0x1U, 0x0U, 0x0U)) { // MISRA C++-2008 Rule 5-0-4 CID:5177206
            startTimer(DRIVER_SWITCH_REQUEST_TIMER, std::chrono::nanoseconds(TIME_OUT_NANOSECOND));
            ret = 0; // 成功
        } else {
            ret = 1; // 失敗
        }
    }
    return ret;
}

/**
 * @fn CanCommunicator::onDriverSwitchResponse(int response_type)
 * @brief ドライバ切り替え応答受信処理
 * @param response_type ドライバ切り替え応答の種類
 */
void CanCommunicator::onDriverSwitchResponse(const int response_type){ // MISRA C++-2008 Rule 7-1-1 CID:5576367
    ALOGD("[%s:%d][%s]: Driver Switch Response Received[%d]", GET_FILENAME, __LINE__, __func__, response_type);
    const int canDataWriteResult = Personalize::getInstance(nullptr)->onDriverSwitchResponse(response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576421
    if(canDataWriteResult == 0){
        ALOGD("[%s:%d][%s]: Personalize onDriverSwitchResponse success, Timer[3] stop", GET_FILENAME, __LINE__, __func__);
        stopTimer(DRIVER_SWITCH_REQUEST_TIMER);
    } else {
        ALOGW("[%s:%d][%s]: Personalize onDriverSwitchResponse failed", GET_FILENAME, __LINE__, __func__);
    }
}

/**
 * @fn CanCommunicator::onDriverSwitchStatus
 * @brief ドライバ切替状態通知受信処理
 * @param int state_type 切替状態
 */
void CanCommunicator::onDriverSwitchStatus(const int state_type){ // MISRA C++-2008 Rule 7-1-1 CID:5576313
    if((state_type == 1) || (state_type == 2)){ // $1(Start/On going), $2(Complete)は継続
        ALOGD("[%s:%d][%s]: state_type%d is Start/On going or Complete", GET_FILENAME, __LINE__, __func__, state_type);
    } else { // $1,2以外は切替失敗終了, 待機状態または切り替え応答待ち状態の時に来る失敗通知は前回処理の残存値の可能性があるため無視する
        ALOGW("[%s:%d][%s]: state_type%d is Failure", GET_FILENAME, __LINE__, __func__, state_type);
        const bool isStopTimer = Personalize::getInstance(nullptr)->onDriverSwitchStatus(state_type); // MISRA C++-2008 Rule 7-1-1 CID:5619756
        if(isStopTimer){
            stopTimer(DRIVER_ID_SWITCH_RESPONSE_TIMER);
        }
    }
}

/**
 * @fn CanCommunicator::onDriverIdSwitchRequest
 * @brief ドライバID切替要求受信
 */
void CanCommunicator::onDriverIdSwitchRequest(const uint8_t request_type, const int driverId){ // MISRA C++-2008 Rule 7-1-1 CID:5205762 5205778
    const int canDataWriteResult = Personalize::getInstance(nullptr)->onDriverIdSwitchRequest(request_type, driverId); // MISRA C++-2008 Rule 7-1-1 CID:5205811
    if ((canDataWriteResult == 0/*success*/) && (request_type == 0x1U/*0x1: Request*/)){ // MISRA C++-2008 Rule 5-0-4 CID:5576142
        stopTimer(DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER);
    }
}

/**
 * @fn CanCommunicator::sendDriverIdSwitchResponse
 * @brief send Driver ID switch response to CAN
 */
int CanCommunicator::sendDriverIdSwitchResponse(const uint8_t response_type, const bool isTimerStartRequired){ // MISRA C++-2008 Rule 7-1-1 CID:5576372 5576354
    int ret = 1;
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame)); // MISRA C++-2008 Rule 0-1-7 CID:5576026
    const uint32_t frame_id = PRSNLSYS_REQ_CAN_ID; // MISRA C++-2008 Rule 7-1-1 CID:5576423
    const uint8_t data_dlc = PRSNLSYS_REQ_CAN_SIGNAL_LENGTH; // MISRA C++-2008 Rule 7-1-1 CID:5576394

    // 現在送信されているCAN信号取得
    const int get_data = CanWrapper::getInstance()->getCanframeData(frame_id, data_dlc, candata); // MISRA C++-2008 Rule 7-1-1 CID:5576306
    if(DATA_NG == get_data){
        ALOGE("[%s:%d][%s]: Get frame data failed", GET_FILENAME, __LINE__, __func__);
    }else if(DATA_DLC_ZERO == get_data){
        ALOGW("[%s:%d][%s]: Frame Data DLC zero", GET_FILENAME, __LINE__, __func__);
    }else{
        if(sendCanData(CAN_RESPONSE, candata, 0x0U, 0x0U, 0x0U, 0x0U, response_type)) { // MISRA C++-2008 Rule 5-0-4 CID:5594444
            if(isTimerStartRequired) {
                // タイマーの開始
                ALOGI("[%s:%d][%s]: response_type[%d], Timer Start", GET_FILENAME, __LINE__, __func__, response_type);
                startTimer(DRIVER_ID_SWITCH_RESPONSE_TIMER, std::chrono::nanoseconds(TIME_OUT_NANOSECOND));
            } else {
                ALOGD("[%s:%d][%s]: response_type[%d], Timer Start is not required, because event is not set", GET_FILENAME, __LINE__, __func__, response_type);
            }
            ret = 0; // 成功
        } else {
            ret = 1; // 失敗
        }
    }

    return ret;
}

/**
 * @fn CanCommunicator::resetSendingCanFrame
 * @brief When Personalize_Hal failed or completed (CreatUser or SwitchUser), reset sending Can Frame Data
 * Fill all Personalize data positions with initial value(0x0)
 */
void CanCommunicator::resetSendingCanFrame(){
    struct canfd_frame candata;
    (void)memset(&candata, 0x00, sizeof(canfd_frame)); // MISRA C++-2008 Rule 0-1-7 CID:5576069
    const std::uint32_t frame_id = PRSNLSYS_REQ_CAN_ID; // MISRA C++-2008 Rule 7-1-1 CID:5576300
    const uint8_t data_dlc = PRSNLSYS_REQ_CAN_SIGNAL_LENGTH; // MISRA C++-2008 Rule 7-1-1 CID:5576403

    // 現在送信されているCAN信号取得
    const int get_data = CanWrapper::getInstance()->getCanframeData(frame_id, data_dlc, candata); // MISRA C++-2008 Rule 7-1-1 CID:5576315
    if(DATA_NG == get_data){
        ALOGE("[%s:%d][%s]: Get frame data failed", GET_FILENAME, __LINE__, __func__);
    }else if(DATA_DLC_ZERO == get_data){
        ALOGW("[%s:%d][%s]: Frame Data DLC zero", GET_FILENAME, __LINE__, __func__);
    }else{
        if(sendCanData(CAN_RESET, candata, 0x0U, 0x0U, 0x0U, 0x0U, 0x0U)) { // MISRA C++-2008 Rule 5-0-4 CID:5576128
            ALOGI("[%s:%d][%s]:Reset Sending Can Frame Success", GET_FILENAME, __LINE__, __func__);
        } else {
            ALOGW("[%s:%d][%s]:Reset Sending Can Frame Failed", GET_FILENAME, __LINE__, __func__);
        }
    }
}

/**
 * @fn CanCommunicator::onDriverRegisterState
 * @brief 空きID情報をPersonalizeに通知
 */
void CanCommunicator::onDriverRegisterState(const std::vector<int>& id) {
    Personalize::getInstance(nullptr)->onDriverRegisterState(id);
}

/**
 * @brief Can信号通知 PRSNLSYS_BCM_STATUS_COMM(0x48E)
 * @param candata Canから受信したデータ
 */
void CanCommunicator::onNotifySysState(const std::vector<uint8_t> candata) {
    if (candata.size() != static_cast<size_t>(23)) {
        return;
    }
    std::vector<int> prsnlsys_state;
    prsnlsys_state.reserve(static_cast<size_t>(13));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_STATE1]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_STATE2]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_STATE3]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_ID_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_ID1_REGIST_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_ID2_REGIST_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_ID3_REGIST_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_ID4_REGIST_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_ID5_REGIST_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_ID6_REGIST_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_TRANSITION_PROHIBIT]));
    prsnlsys_state.push_back(static_cast<int>(candata[RECALL_DPOS_STATE]));
    prsnlsys_state.push_back(static_cast<int>(candata[PRSNLSYS_IDDB_STATE]));
    Personalize::getInstance(nullptr)->onNotifySysState(prsnlsys_state);
}

/**
 * @brief Can信号通知 PRSNLSYS_BCM_CMU_COMM(0x48D)
 * @param candata Canから受信したデータ
 */
void CanCommunicator::onNotifySysRes(const std::vector<uint8_t> candata) {
    if (candata.size() != static_cast<size_t>(9)) {
        return;
    }
    std::vector<int> prsnlsys_res;
    prsnlsys_res.reserve(static_cast<size_t>(5));
    prsnlsys_res.push_back(static_cast<int>(candata[PRSNLSYS_RES1]));
    prsnlsys_res.push_back(static_cast<int>(candata[PRSNLSYS_RES2]));
    prsnlsys_res.push_back(static_cast<int>(candata[PRSNLSYS_RES3]));
    prsnlsys_res.push_back(static_cast<int>(candata[PRSNLSYS_RES4]));
    prsnlsys_res.push_back(static_cast<int>(candata[RECALL_DPOS_RES]));
    Personalize::getInstance(nullptr)->onNotifySysRes(prsnlsys_res);
}

/**
 * @brief Can信号通知 BCM_Customize_Response_01(0x481)
 * @param candata Canから受信したデータ
 */
void CanCommunicator::onNotifyBcmCustomizeRes(const std::vector<uint8_t> candata) {
    if (candata.size() != static_cast<size_t>(74)) {
        return;
    }
    std::vector<int> bcm_customize_res;
    bcm_customize_res.reserve(static_cast<size_t>(2));
    bcm_customize_res.push_back(static_cast<int>(candata[CSTMZRSP_FACIAL_IDEN_ONOFF]));
    bcm_customize_res.push_back(static_cast<int>(candata[CSTMZRSP_INIT_ALL_BODY_PRSNL]));
    Personalize::getInstance(nullptr)->onNotifyBcmCustomizeRes(bcm_customize_res);
}

/**
 * @brief Can信号通知 BCM_Customize_Status_01 (0x482)
 * @param candata Canから受信したデータ
 */
void CanCommunicator::onNotifyBcmCustomizeStatus(const std::vector<uint8_t> candata) {
    if (candata.size() != static_cast<size_t>(74)) {
        return;
    }
    std::vector<int> bcm_customize_state;
    bcm_customize_state.reserve(static_cast<size_t>(1));
    bcm_customize_state.push_back(static_cast<int>(candata[CSTMZSTAT_FACIAL_IDEN_ONOFF]));
    Personalize::getInstance(nullptr)->onNotifyBcmCustomizeStatus(bcm_customize_state);
}

/**
 * @brief Can信号通知 ADU_Customize_Response_01 (0x491)
 * @param candata Canから受信したデータ
 */
void CanCommunicator::onNotifyAduCustomizeRes(const std::vector<uint8_t> candata) {
    if (candata.size() != static_cast<size_t>(78)) {
        return;
    }
    std::vector<int> adu_customize_res;
    adu_customize_res.reserve(static_cast<size_t>(1));
    adu_customize_res.push_back(static_cast<int>(candata[CSTMZRSP_INIT_ALL_ADAS_PRSNL]));
    Personalize::getInstance(nullptr)->onNotifyAduCustomizeRes(adu_customize_res);
}

/**
 * @brief Can信号通知  Push_Start_Status (0x050)
 * @param candata Canから受信したデータ
 */
void CanCommunicator::onNotifyPushStartStatus(const std::vector<uint8_t> candata) {
    if (candata.size() != static_cast<size_t>(10)) {
        return;
    }
    std::vector<int> start_status;
    start_status.reserve(static_cast<size_t>(1));
    start_status.push_back(static_cast<int>(candata[POWER_CONTROL_STATUS]));
    Personalize::getInstance(nullptr)->onNotifyPushStartStatus(start_status);
}

/**
 * @brief 送信するCAN信号の設定する関数
 * 
 * @param candata 設定したいCAN信号のアドレス
 * @param signal_num 信号のポジション
 * @param value 設定値
 */
void CanCommunicator::setSendCanData(canfd_frame &candata, const int signal_num, const uint8_t value) // MISRA C++-2008 Rule 7-1-1 CID:5177396 5177437
{
    const canid_t can_id = candata.can_id; // MISRA C++-2008 Rule 7-1-1 CID:5177521
    const uint8_t len = candata.len; // MISRA C++-2008 Rule 7-1-1 CID:5177461

    //Can信号のマップ取得
    auto tmp = CanWrapper::getInstance()->get_signal_data_map(can_id, len);
    const auto signal_info = tmp[static_cast<int32_t>(tmp.size()) - signal_num - 1]; // MISRA C++-2008 Rule 5-0-4 CID:5177230  MISRA C++-2008 Rule 7-1-1 CID:5177514

    //CAN信号の情報取得
    struct OemVehicleCanSignalData CanSignalData;
    (void)memset(&CanSignalData, 0x00, sizeof(struct OemVehicleCanSignalData)); // MISRA C++-2008 Rule 0-1-7 CID:5176993
    CanSignalData.signal_id = signal_info.signal_id;
    CanSignalData.data_start = signal_info.data_start;
    CanSignalData.data_end = signal_info.data_end;
    CanSignalData.start_bit_pos = signal_info.start_bit_pos;
    CanSignalData.end_bit_pos = signal_info.end_bit_pos;

    //信号のビット位置習得
    int get_start_pos = 0;
    int get_end_pos = 0;
    int get_width = 0;
    StatusCode ret = StatusCode::OK;
    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &get_width);
    if(StatusCode::OK != ret){
        ALOGD("[%s:%d][%s]:getDataAnalyzeInfo", GET_FILENAME, __LINE__, __func__);
    }

    // 信号のマスク作成
    string ret_val = "0";
    bitset<CAN_DATA_MAX_BIT_NUM> bit;
    (void)bit.set(); // MISRA C++-2008 Rule 0-1-7 CID:5177007
    for(int i = 0; i < get_width; i ++){
        (void)bit.reset(static_cast<uint64_t>(get_start_pos) - static_cast<uint64_t>(i)); // MISRA C++-2008 Rule 0-1-7 CID:5176989, MISRA C++-2008 Rule 5-0-3 CID:5177263
    }
    ret_val = bit.to_string();
    const bitset<CAN_DATA_MAX_BIT_NUM> ret_val_Bit(ret_val); // MISRA C++-2008 Rule 7-1-1 CID:5177460

    //Can Dataをbitsetに変換
    uint64_t temp_data = 0U; // MISRA C++-2008 Rule 5-0-4 CID:5177176
    uint8_t tmp_can_data[CAN_DATA_MAX_DATA_NUM]{};   // MISRA C++-2008 Rule 5-0-15 CID:5177180
    bitset<CAN_DATA_MAX_BIT_NUM> make_data_Bit;
    (void)memcpy(&tmp_can_data[0], &candata.data[0], sizeof(tmp_can_data));
    for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
        temp_data = (uint64_t)tmp_can_data[(CAN_DATA_MAX_DATA_NUM - 1) - i];
        bitset<CAN_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data);
        make_data_Bit |= (temp_data_Bit << (8U * static_cast<uint64_t>(i))); // MISRA C++-2008 Rule 5-0-4 CID:5177149, MISRA C++-2008 Rule 5-0-3 CID:5177252
    }

    // Drop the bit at the setting target position.
    make_data_Bit &= ret_val_Bit;
    // Shift the value to be set to the corresponding bit position.
    bitset<CAN_DATA_MAX_BIT_NUM> ul_value_Bit(value);
    ul_value_Bit = (ul_value_Bit << static_cast<uint64_t>(get_end_pos)); // MISRA C++-2008 Rule 5-0-4 CID:5177126, MISRA C++-2008 Rule 5-0-3 CID:5177289
    // Set the manipulated value.
    make_data_Bit |= ul_value_Bit;
    const uint8_t *temp = (uint8_t *)&make_data_Bit; // MISRA C++-2008 Rule 7-1-1 CID:5177485
    uint8_t can_temp[CAN_DATA_MAX_DATA_NUM];
    (void)memcpy(&can_temp[0], temp, static_cast<size_t>(CAN_DATA_MAX_DATA_NUM)); // MISRA C++-2008 Rule 0-1-7 CID:5177056, MISRA C++-2008 Rule 5-0-4 CID:5177176
    // put conversion data.
    for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
        candata.data[i] = can_temp[(CAN_DATA_MAX_DATA_NUM - 1) - i];
    }
}

/**
 * @fn convertCanSignalToFrameData
 * @brief 受信したCan信号をCan Frame Dataに変換
 * @param candata 受信したCan信号
 */
std::vector<uint8_t> CanCommunicator::convertCanSignalToFrameData(const struct canfd_frame candata) {// MISRA C++-2008 Rule 7-1-1 CID:5177478
    canid_t can_id = 0U; // MISRA C++-2008 Rule 5-0-4 CID:5177154
    uint8_t len = 0U; // MISRA C++-2008 Rule 5-0-4 CID:5177154
    can_id = candata.can_id;
    len = candata.len;
    std::vector<uint8_t> parse_candata;

    //Can信号のマップ取得
    std::vector< OemVehicleCanSignalData> tmp = mDataParser->get_signal_data_map(can_id, len);
    if(tmp.size() == 0U){ // MISRA C++-2008 Rule 5-0-4 CID:5177154
        ALOGV("[%s:%d][%s]: can_id[0x%x], len[%d]", GET_FILENAME, __LINE__, __func__, can_id, len);
        return parse_candata;
    }

    //CAN信号のデータずつ確認
    for(auto itr = tmp.rbegin(); itr != tmp.rend(); itr++){
        struct OemVehicleCanSignalData CanSignalData;
        (void)memset(&CanSignalData, 0x00, sizeof(struct OemVehicleCanSignalData)); // MISRA C++-2008 Rule 0-1-7 CID:5177025

        //CAN信号の情報取得
        CanSignalData.signal_id = itr->signal_id;
        CanSignalData.data_start = itr->data_start;
        CanSignalData.data_end = itr->data_end;
        CanSignalData.start_bit_pos = itr->start_bit_pos;
        CanSignalData.end_bit_pos = itr->end_bit_pos;

        //ターゲット信号のビット位置取得
        int get_start_pos = 0;
        int get_end_pos = 0;
        int get_width = 0;

        StatusCode ret = StatusCode::OK;
        ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &get_width);
        if(StatusCode::OK != ret){
            ALOGD("[%s:%d][%s]:getDataAnalyzeInfo", GET_FILENAME, __LINE__, __func__);
            return parse_candata;
        }

        //受信した信号をbitsetに変換
        uint64_t temp_data = 0U; // MISRA C++-2008 Rule 5-0-4 CID:5177154
        uint8_t tmp_can_data[CAN_DATA_MAX_DATA_NUM]{};   // MISRA C++-2008 Rule 5-0-15 CID:5177212
        bitset<CAN_DATA_MAX_BIT_NUM> make_data_Bit;
        (void)memcpy(&tmp_can_data[0], &candata.data[0], sizeof(tmp_can_data));
        for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
            temp_data = (uint64_t)tmp_can_data[(CAN_DATA_MAX_DATA_NUM - 1) - i];
            const bitset<CAN_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data); // MISRA C++-2008 Rule 7-1-1 CID:5177406
            make_data_Bit |= (temp_data_Bit << (8U * static_cast<uint64_t>(i))); // MISRA C++-2008 Rule 5-0-4 CID:5177186, MISRA C++-2008 Rule 5-0-3 CID:5177226
        }

        string s_mask_value;
        s_mask_value = make_bit_mask(CanSignalData);
        bitset<CAN_DATA_MAX_BIT_NUM> mask_value_Bit(s_mask_value);

        bitset<CAN_DATA_MAX_BIT_NUM> s_prop_value;
        s_prop_value = ((make_data_Bit & mask_value_Bit) >> static_cast<uint64_t>(get_end_pos)); // MISRA C++-2008 Rule 5-0-4 CID:5177130, MISRA C++-2008 Rule 5-0-3 CID:5177258
        parse_candata.push_back(static_cast<uint8_t>(s_prop_value.to_ulong()));
    }

    return parse_candata;
};

/**
 * @fn CanCommunicator::make_bit_mask
 * @brief ビットマスク作成
 */
string CanCommunicator::make_bit_mask(const OemVehicleCanSignalData CanSignalData) // MISRA C++-2008 Rule 7-1-1 CID:5177511
{
    // Calculate data acquisition bit position.
    int get_start_pos = 0;
    int get_end_pos = 0;
    int width = 0;
    StatusCode ret = StatusCode::OK;
    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &width);
    if(StatusCode::OK != ret){
        ALOGD("[%s:%d][%s]: getDataAnalyzeInfo", GET_FILENAME, __LINE__, __func__);
        return "0"; // MISRA C++-2008 Rule 4-10-2 CID:5177259
    }

    bitset<CAN_DATA_MAX_BIT_NUM> bit;
    (void)bit.reset(); // MISRA C++-2008 Rule 0-1-7 CID:5177079
    for(int i = 0; i < width; i ++){
        (void)bit.set(static_cast<uint64_t>(get_end_pos) + static_cast<uint64_t>(i)); // MISRA C++-2008 Rule 0-1-7 CID:5176994, MISRA C++-2008 Rule 5-0-3 CID:5177269
    }
    const string s_temp = bit.to_string(); // MISRA C++-2008 Rule 7-1-1 CID:5177474
    return s_temp;
}

/**
 * @fn CanCommunicator::getDataAnalyzeInfo
 * @brief 信号のstart-endビット目、長さ計算
 */
StatusCode CanCommunicator::getDataAnalyzeInfo(const OemVehicleCanSignalData CanSignalData, int *const startpos, int *const endpos, int *const width)// MISRA C++-2008 Rule 7-1-1 CID:5177413 5177453 5177366 5177503
{
    int get_start_pos = 0;
    int get_end_pos = 0;
    // CAN data is little endian.
    // Because the most significant bit position of the CAN data is 64 bits, calculate the data position by subtracting it from the top.
    // data is 0 origin.
    get_start_pos = (static_cast<int>(CAN_DATA_MAX_BIT_NUM) - ((static_cast<int>(CanSignalData.data_start) * 8) + (static_cast<int>(CAN_SIGNAL_TOP_POSITION) - static_cast<int>(CanSignalData.start_bit_pos)))) - 1; // MISRA C++-2008 Rule 5-0-3 CID:5177131
    get_end_pos = (static_cast<int>(CAN_DATA_MAX_BIT_NUM) - ((static_cast<int>(CanSignalData.data_end) * 8) + (static_cast<int>(CAN_SIGNAL_TOP_POSITION) - static_cast<int>(CanSignalData.end_bit_pos)))) - 1; // MISRA C++-2008 Rule 5-0-3 CID:5177216

    *startpos = get_start_pos;
    *endpos = get_end_pos;
    *width = get_start_pos - get_end_pos + 1;
    return StatusCode::OK;
}

/**
 * @fn CanCommunicator::startTimer
 * @brief start timer
 * @param cookie[in]: event id to start
 * @param interval[in]: timer interval
 */
void CanCommunicator::startTimer(const int32_t cookie, const std::chrono::nanoseconds interval) {// MISRA C++-2008 Rule 7-1-1 CID:5177399 5177480

    // すでにタイマーが登録されている場合は開始しない
    if (mActiveEvent.find(cookie) != mActiveEvent.end()) {
        ALOGD("[%s:%d][%s]: Timer[%d] is already STARTED", GET_FILENAME, __LINE__, __func__, cookie);
        return;
    }

    ALOGI("[%s:%d][%s]: Timer[%d] is START", GET_FILENAME, __LINE__, __func__, cookie);

    // タイマーカウンターリセット
    //RecurrentTimerに登録
    RecurrentTimer::Callback action;
    switch(cookie) {
        case DRIVER_REGISTER_REQUEST_TIMER:
            driver_register_request_timeout_counter = 0;
            action = std::bind(&CanCommunicator::handleDriverRegisterRequest, this);
            break;
        case DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER:
            driver_register_switch_request_stop_counter = 0;
            action = std::bind(&CanCommunicator::handleDriverRegisterSwitchRequestStop, this);
            break;
        case DRIVER_SWITCH_REQUEST_TIMER:
            driver_switch_request_timeout_counter = 0;
            action = std::bind(&CanCommunicator::handleDriverSwitchRequest, this);
            break;
        case DRIVER_ID_SWITCH_RESPONSE_TIMER:
            driver_id_switch_response_counter = 0;
            action = std::bind(&CanCommunicator::handleDriverIdSwitchResponse, this);
            break;
        default:
            ALOGW("[%s:%d][%s]: INVAID ARG[%d]", GET_FILENAME, __LINE__, __func__, cookie);
            return;// 無効な引数の場合は何もしない
    }

    std::shared_ptr<RecurrentTimer::Callback> callback = std::make_shared<RecurrentTimer::Callback>(action);
    mRecurrentTimer.registerTimerCallback(interval.count(), callback);

    //アクティブタイマーリストに追加
    (void)mActiveEvent.insert({cookie, callback}); // MISRA C++-2008 Rule 0-1-7 CID:5177024
}

/**
 * @fn CanCommunicator::stopTimer
 * @brief stop timer
 * @param cookie[in]: event id to stop
 */
void CanCommunicator::stopTimer(const int32_t cookie) { // MISRA C++-2008 Rule 7-1-1 CID:5177374
    if (mActiveEvent.find(cookie) == mActiveEvent.end()) {
        ALOGD("[%s:%d][%s]: Timer[%d] is already STOPPED", GET_FILENAME, __LINE__, __func__, cookie);
        return;
    }

    ALOGI("[%s:%d][%s]: Timer[%d] is STOP", GET_FILENAME, __LINE__, __func__, cookie);

    //RecurrentTimerから削除
    mRecurrentTimer.unregisterTimerCallback(mActiveEvent.at(cookie));

    //アクティブタイマーリストから削除
    (void)mActiveEvent.erase(cookie); // MISRA C++-2008 Rule 0-1-7 CID:5177071

    // タイマーカウンターリセット
    if (cookie == DRIVER_REGISTER_REQUEST_TIMER) {
        driver_register_request_timeout_counter = 0;
    } else if (cookie == DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER) {
        driver_register_switch_request_stop_counter = 0;
    } else if (cookie == DRIVER_SWITCH_REQUEST_TIMER) {
        driver_switch_request_timeout_counter = 0;
    } else if (cookie == DRIVER_ID_SWITCH_RESPONSE_TIMER) {
        driver_id_switch_response_counter = 0;
    } else {
        ALOGW("[%s:%d][%s]: INVAID ARG[%d]", GET_FILENAME, __LINE__, __func__, cookie);
    }
}

/**
 * @fn CanCommunicator::stopAllTimer
 * @brief stop all timer
 */
void CanCommunicator::stopAllTimer() {
    ALOGI("[%s:%d][%s]: #IN", GET_FILENAME, __LINE__, __func__);
    for (const auto& event : mActiveEvent) {
        mRecurrentTimer.unregisterTimerCallback(event.second);
    }
    mActiveEvent.clear();

    // タイマーカウンターリセット
    driver_register_request_timeout_counter = 0;
    driver_register_switch_request_stop_counter = 0;
    driver_switch_request_timeout_counter = 0;
    driver_id_switch_response_counter = 0;

    ALOGD("[%s:%d][%s]: #OUT", GET_FILENAME, __LINE__, __func__);
}

void CanCommunicator::handleDriverRegisterRequest(){
    // スレッドセーフの処理
    const std::lock_guard<std::mutex> lock(getGlobalMutex());
    // 1,2回目の呼び出しは即座のため, 3回目の呼び出しをタイムアウト処理を動かせる
    ALOGD("[%s:%d][%s]: Timer[%d]:counter[%d]", GET_FILENAME, __LINE__, __func__, DRIVER_REGISTER_REQUEST_TIMER, driver_register_request_timeout_counter);
    if (driver_register_request_timeout_counter < 2) {
        driver_register_request_timeout_counter++;
    } else {
        ALOGI("[%s:%d][%s]: Timer[%d] is TIMEOUT", GET_FILENAME, __LINE__, __func__, DRIVER_REGISTER_REQUEST_TIMER);
        stopTimer(DRIVER_REGISTER_REQUEST_TIMER);
        // Personalizeに通知
        Personalize::getInstance(nullptr)->onResult(ResultCode::FAILURE);
        // カウンターリセット
        driver_register_request_timeout_counter = 0;
    }
}

void CanCommunicator::handleDriverRegisterSwitchRequestStop(){
    // スレッドセーフの処理
    const std::lock_guard<std::mutex> lock(getGlobalMutex());
    // 1,2回目の呼び出しは即座のため, 3回目の呼び出しをタイムアウト処理を動かせる
    ALOGD("[%s:%d][%s]: Timer[%d]:counter[%d]", GET_FILENAME, __LINE__, __func__, DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER, driver_register_switch_request_stop_counter);
    if (driver_register_switch_request_stop_counter < 2) {
        driver_register_switch_request_stop_counter++;
    } else {
        ALOGI("[%s:%d][%s]: Timer[%d] is TIMEOUT", GET_FILENAME, __LINE__, __func__, DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER);
        stopTimer(DRIVER_REGISTER_SWITCH_REQUEST_STOP_TIMER);
        // Personalizeに通知
        Personalize::getInstance(nullptr)->onResult(ResultCode::FAILURE);
        // カウンターリセット
        driver_register_switch_request_stop_counter = 0;
    }
}

void CanCommunicator::handleDriverSwitchRequest(){
    // スレッドセーフの処理
    const std::lock_guard<std::mutex> lock(getGlobalMutex());
    // 1,2回目の呼び出しは即座のため, 3回目の呼び出しをタイムアウト処理を動かせる
    ALOGD("[%s:%d][%s]: Timer[%d]:counter[%d]", GET_FILENAME, __LINE__, __func__, DRIVER_SWITCH_REQUEST_TIMER, driver_switch_request_timeout_counter);
    if (driver_switch_request_timeout_counter < 2) {
        driver_switch_request_timeout_counter++;
    } else {
        ALOGI("[%s:%d][%s]: Timer[%d] is TIMEOUT", GET_FILENAME, __LINE__, __func__, DRIVER_SWITCH_REQUEST_TIMER);
        stopTimer(DRIVER_SWITCH_REQUEST_TIMER);
        //Personalizeに通知
        Personalize::getInstance(nullptr)->onResult(ResultCode::FAILURE);
        // カウンターリセット
        driver_switch_request_timeout_counter = 0;
    }
}

void CanCommunicator::handleDriverIdSwitchResponse(){
    // スレッドセーフの処理
    const std::lock_guard<std::mutex> lock(getGlobalMutex());
    // 1,2回目の呼び出しは即座のため, 3回目の呼び出しをタイムアウト処理を動かせる
    ALOGD("[%s:%d][%s]: Timer[%d]:counter[%d]", GET_FILENAME, __LINE__, __func__, DRIVER_ID_SWITCH_RESPONSE_TIMER, driver_id_switch_response_counter);
    if (driver_id_switch_response_counter < 2) {
        driver_id_switch_response_counter++;
    } else {
        ALOGI("[%s:%d][%s]: Timer[%d] is TIMEOUT", GET_FILENAME, __LINE__, __func__, DRIVER_ID_SWITCH_RESPONSE_TIMER);
        stopTimer(DRIVER_ID_SWITCH_RESPONSE_TIMER);
        // Personalizeに通知
        Personalize::getInstance(nullptr)->onResult(ResultCode::FAILURE);
        // カウンターリセット
        driver_id_switch_response_counter = 0;
    }
}

/**
 * @fn CanCommunicator::sendCanData
 * @brief CanDataの設定、書き込み、送信をまとめて行う
 * @param send_type 送信種別、設定するシグナルが変化する
 * @param candata 書き込み&送信するCanData
 * @param req1 PrsnlSys_Req1への設定値
 * @param req2 PrsnlSys_Req2への設定値
 * @param req3 PrsnlSys_Req3への設定値
 * @param req4 PrsnlSys_Req4への設定値
 * @param id_switch_res PrsnlSys_Switch_ID_CDC_Resへの設定値
 * @return bool CAN書き込みと送信の成否 
 */
 // MISRA C++-2008 Rule 7-1-1 CID:5594527 5594524 5594518 5594492 5594489 5594487
bool CanCommunicator::sendCanData(const SendType send_type, canfd_frame &candata, const uint8_t req1, const uint8_t req2, const uint8_t req3, const uint8_t req4, const uint8_t id_switch_res){

    switch(send_type){
        case SendType::CAN_REQUEST :
            setSendCanData(candata, PRSNLSYS_REQ1, req1);
            setSendCanData(candata, PRSNLSYS_REQ2, req2);
            setSendCanData(candata, PRSNLSYS_REQ3, req3);
            setSendCanData(candata, PRSNLSYS_REQ4, req4);
            break;

        case SendType::CAN_RESPONSE :
            setSendCanData(candata, PRSNLSYS_SWITCH_ID_CDC_RES, id_switch_res);
            break;

        case SendType::CAN_RESET :
            setSendCanData(candata, PRSNLSYS_REQ1, req1);
            setSendCanData(candata, PRSNLSYS_REQ2, req2);
            setSendCanData(candata, PRSNLSYS_REQ3, req3);
            setSendCanData(candata, PRSNLSYS_REQ4, req4);
            setSendCanData(candata, PRSNLSYS_SWITCH_ID_CDC_RES, id_switch_res);
            break;
        default :
            // No Process
            ALOGW("[%s:%d][%s]: No set SendType", GET_FILENAME, __LINE__, __func__);
            break; // MISRA C++-2008 Rule 6-4-3 CID:5594466, MISRA C++-2008 Rule 6-4-5 CID:5594464
    }

    // CMU_Charge_Info1を異なる値で書き換えたらログを出力し、送信を行う
    if((candata.data[16] != LastData_CMU_Charge_Info_16) || (candata.data[17] != LastData_CMU_Charge_Info_17)) {
        ALOGI("[%s:%d][%s]: SetCanFrame: frame_id[0x%x] dlc[%d] 16[%x] 17[%x]", GET_FILENAME, __LINE__, __func__, candata.can_id, candata.len, candata.data[16], candata.data[17]);

        // 内部で保持しているCANデータを書き換える
        LastData_CMU_Charge_Info_16 = candata.data[16];
        LastData_CMU_Charge_Info_17 = candata.data[17];

        //Send frame data to CAN
        const StatusCode can_send_result = CanWrapper::getInstance()->write_CanData(candata); // MISRA C++-2008 Rule 7-1-1 CID:5594511
        const StatusCode can_set_result = CanWrapper::getInstance()->setCanframeData(PRSNLSYS_REQ_CAN_ID, candata); // MISRA C++-2008 Rule 7-1-1 CID:5594523
        // MISRA C++-2008 Rule 0-1-6 CID:5594360
        const bool canlib_write_failed{(StatusCode::OK != can_send_result)||(StatusCode::OK != can_set_result)};
        if(canlib_write_failed){
            ALOGE("[%s:%d][%s]: failed canlib_write", GET_FILENAME, __LINE__, __func__);
            return false;
        }
    } else {
        // No Process, Can data is NOT Changed
    }

    return true;
}

}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
