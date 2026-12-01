#define LOG_TAG "PersonalizeHal_PsnlCreateUser"

#include "PsnlCreateUser.h"
#include "CanCommunicator.h"
#include "../../common/HalLog.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{

/**
 * @fn PsnlCreateUser::PsnlCreateUser
 * @brief Constructor of PsnlCreateUser
 */
PsnlCreateUser::PsnlCreateUser()
    : StateContext(),
      pCreateUserIdleState(std::make_shared<PsnlCreateUserIdleState>(this)),
      pCreateUserWaitCreateResState(std::make_shared<PsnlCreateUserWaitCreateResState>(this)),
      pCreateUserWaitIdSwitchReqState(std::make_shared<PsnlCreateUserWaitIdSwitchReqState>(this)),
      pCreateUserWaitCompleteNotifyState(std::make_shared<PsnlCreateUserWaitCompleteNotifyState>(this)),
      mCreateUserCallback(nullptr)
{
    HALLOGD("#IN");
    // set initial state
    pCurrentState = pCreateUserIdleState;
    mCurrentDriverId = 0;
    HALLOGD("#OUT");

}

/**
 * @fn PsnlCreateUser::~PsnlCreateUser
 * @brief Destructor of PsnlCreateUser
 */
PsnlCreateUser::~PsnlCreateUser()
{
    HALLOGD("#IN");

    HALLOGD("#OUT");
}


/**
 * @fn PsnlCreateUser::sendCreateUserRequest
 * @brief ステートにドライバ登録要求送信を指示
 * Personalize::onEventからCREATE_USER処理時に呼び出し
 */
int PsnlCreateUser::sendCreateUserRequest(const int driverId, const std::function<void(int, int)> callback){// MISRA C++-2008 Rule 7-1-1 CID:5053615 5053431
    HALLOGD("driverId : %d", driverId);
    mCreateUserCallback = callback;
    const int ret = pCurrentState->sendCreateUserRequest(driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053634
    fixNextState();
    return ret;
};

/**
 * @fn PsnlCreateUser::onDriverRegisterResponse
 * @brief ドライバ登録応答をステートに通知
 * @param response_type ドライバ登録応答の種類
 * Personalize::onDriverRegisterResponseから呼び出し
 * CANコールバック→Personalizeの順で呼び出し
 */
int PsnlCreateUser::onDriverRegisterResponse(const int response_type){ // MISRA C++-2008 Rule 7-1-1 CID:5576387
    const int ret = pCurrentState->onDriverRegisterResponse(response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576399
    HALLOGD("ret : %d", ret);
    fixNextState();
    return ret;
}

/**
 * @fn PsnlCreateUser::sendDriverRegisterRequestToCan
 * @brief CANにドライバ登録要求送信を指示
 * ステートクラス(pCreateUserIdleState)から呼び出し
 */
int PsnlCreateUser::sendDriverRegisterRequestToCan(const int driverId) { // MISRA C++-2008 Rule 7-1-1 CID:5053533
    HALLOGD("driverId : %d", driverId);
    const int ret = CanCommunicator::getInstance()->sendDriverRegisterRequest(driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053632
    HALLOGD("ret : %d", ret);
    return ret;
}

/**
 * @fn PsnlCreateUser::sendDriverRegisterRequestStopToCan
 * @brief CANにドライバ登録要求送信停止
 * ステートPsnlSwitchUserWaitIdSwitchReqStateから呼び
 */
int PsnlCreateUser::sendDriverRegisterRequestStopToCan() {
    const int ret = CanCommunicator::getInstance()->sendDriverRegisterSwitchRequestStop(); // MISRA C++-2008 Rule 7-1-1 CID:5053480
    HALLOGD("ret : %d", ret);
    return ret;
};

/**
 * @fn PsnlCreateUser::onReceiveCurrentDriverId
 * @brief 現在選択ID受信処理
 * ステートには渡さず現在選択IDをPsnlCreateUser保持
 */
void PsnlCreateUser::onReceiveCurrentDriverId(const int driverId) { // MISRA C++-2008 Rule 7-1-1 CID:5053652
    // 受信した現在選択IDをPsnlCreateUserで保持する
    HALLOGD("driverId : %d", driverId);
    mCurrentDriverId = driverId;
}

/**
 * @fn PsnlCreateUser::onDriverIdSwitchRequestComplete
 * @brief ID切替要求をステートに通知
 * 引数要らない想定
 */
int PsnlCreateUser::onDriverIdSwitchRequestComplete() {
    HALLOGD("#IN");
    const int ret = pCurrentState->onDriverIdSwitchRequest();// MISRA C++-2008 Rule 7-1-1 CID:5177528
    HALLOGD("ret : %d", ret);
    fixNextState();
    return ret;
}

/**
 * @fn PsnlCreateUser::sendDriverIdSwitchResponseToCan
 * @brief CANにID切替応答送信を指示
 * ステートクラス(pCreateUserWaitIdSwitchReqState)から呼び出し
 * @return 成功:0/失敗:1
 */
int PsnlCreateUser::sendDriverIdSwitchResponseToCan() {
    const int ret = CanCommunicator::getInstance()->sendDriverIdSwitchResponse(0x1U, true); //0x1 Request MISRA C++-2008 Rule 5-0-4 CID:5177143  MISRA C++-2008 Rule 7-1-1 CID:5053490
    HALLOGD("ret : %d", ret);
    return ret;
}

/**
 * @fn PsnlCreateUser::onDriverRegisterStatus
 * @brief ドライバ切替状態通知受信処理
 * @param int state_type 切替状態
 */
void PsnlCreateUser::onDriverRegisterStatus(const int state_type) { // MISRA C++-2008 Rule 7-1-1 CID:5576447
    HALLOGD("state_type : %d", state_type);
    pCurrentState->onDriverRegisterStatus(state_type);
    fixNextState();
}


/**
 * @fn PsnlCreateUser::onDriverRegisterResult
 * @brief ドライバ登録状態成功・失敗処理
 * Personalize::onDriverRegisterResultから呼び出し
 */
void PsnlCreateUser::onDriverRegisterResult(const int result) { // MISRA C++-2008 Rule 7-1-1 CID:5576368
    HALLOGD("result : %d", result);
    pCurrentState->onDriverRegisterResult(result);

    //状態遷移
    fixNextState();
};

/**
 * @fn PsnlCreateUser::completeCreateUser
 * @brief ドライバ登録状態成功・失敗Personalize.cppに返す
 */
int PsnlCreateUser::completeCreateUser(const int result) { // MISRA C++-2008 Rule 7-1-1 CID:5576445
    HALLOGD("mCurrentDriverId: %d", mCurrentDriverId);

    //送信されているPersonalize CAN Frame data を初期化する
    CanCommunicator::getInstance()->resetSendingCanFrame();
    
    if (mCreateUserCallback != nullptr) {
        mCreateUserCallback(result, mCurrentDriverId);
    }
    return 0;
}

/**
 * @fn PsnlCreateUser::getIdleState
 * @brief PsnlCreateUserIdleStateを返す
 */
std::shared_ptr<PsnlCreateUserState> PsnlCreateUser::getIdleState(){
    HALLOGD("#IN");
    return pCreateUserIdleState;
}

/**
 * @fn PsnlCreateUser::getWaitCreateResState
 * @brief PsnlCreateUserWaitCreateResStateを返す
 */
std::shared_ptr<PsnlCreateUserState>  PsnlCreateUser::getWaitCreateResState(){
    HALLOGD("#IN");
    return pCreateUserWaitCreateResState;
}

/**
 * @fn PsnlCreateUser::getWaitIdSwitchReqState
 * @brief PsnlCreateUserWaitIdSwitchReqStateを返す
 */
std::shared_ptr<PsnlCreateUserState>  PsnlCreateUser::getWaitIdSwitchReqState(){
    HALLOGD("#IN");
    return pCreateUserWaitIdSwitchReqState;
}

/**
 * @fn PsnlCreateUser::getWaitCompleteNotifyState
 * @brief PsnlCreateUserWaitCompleteNotifyStateを返す
 */
std::shared_ptr<PsnlCreateUserState>  PsnlCreateUser::getWaitCompleteNotifyState(){
    HALLOGD("#IN");
    return pCreateUserWaitCompleteNotifyState;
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
