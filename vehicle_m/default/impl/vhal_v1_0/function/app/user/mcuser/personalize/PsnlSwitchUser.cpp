#define LOG_TAG "PersonalizeHal_PsnlSwitchUser"

#include "PsnlSwitchUser.h"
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
 * @fn PsnlSwitchUser::PsnlSwitchUser()
 * @brief Constructor of PsnlSwitchUser
 */
PsnlSwitchUser::PsnlSwitchUser()
    : StateContext(),
      pSwitchUserIdleState(std::make_shared<PsnlSwitchUserIdleState>(this)),
      pSwitchUserWaitSwitchResState(std::make_shared<PsnlSwitchUserWaitSwitchResState>(this)),
      pSwitchUserWaitIdSwitchReqState(std::make_shared<PsnlSwitchUserWaitIdSwitchReqState>(this)),
      mSwitchUserCallback(nullptr)
{
    HALLOGD("#IN");
    // set initial state
    pCurrentState = pSwitchUserIdleState;
    HALLOGD("#OUT");
}

/**
 * @fn PsnlSwitchUser::~PsnlSwitchUser()
 * @brief Destructor of PsnlSwitchUser
 */
PsnlSwitchUser::~PsnlSwitchUser()
{
    HALLOGD("#IN");

    HALLOGD("#OUT");
}

/**
 * @fn PsnlSwitchUser::sendSwitchUserRequest
 * @brief ステートにドライバ登録要求送信を指示
 * Personalize::onEventからSWITCH_USER処理時に呼び出し
 */
int PsnlSwitchUser::sendSwitchUserRequest(const int driverId, const std::function<void(int)> callback){ // MISRA C++-2008 Rule 7-1-1 CID:5053518 5053598
    HALLOGD("driverId : %d", driverId);
    mSwitchUserCallback = callback;
    const int ret = pCurrentState->sendSwitchUserRequest(driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053630
    fixNextState();
    return ret;
};

/**
 * @fn PsnlSwitchUser::sendDriverSwitchRequestToCan
 * @brief CANにドライバ変更要求送信を指示
 * ステートクラス(pSwitchUserIdleState)から呼び出し
 */
int PsnlSwitchUser::sendDriverSwitchRequestToCan(const int driverId) { // MISRA C++-2008 Rule 7-1-1 CID:5053588
    const int ret = CanCommunicator::getInstance()->sendDriverSwitchRequest(driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053428
    return ret;
}

/**
 * @fn PsnlSwitchUser::onDriverSwitchResponse
 * @brief ドライバ変更応答をステートに通知
 * Personalize::onDriverSwitchResponseから呼び出し
 * CANコールバック→Personalizeの順で呼び出し
 * @param response_type ドライバ切替応答の種類
 */
int PsnlSwitchUser::onDriverSwitchResponse(const int response_type){ // MISRA C++-2008 Rule 7-1-1 CID:5576402
    // 正常系はWaitSwitchResStateに入る
    const int ret = pCurrentState->onDriverSwitchResponse(response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576429
    fixNextState();
    HALLOGD("ret : %d", ret);
    return ret;
}

/**
 * @fn PsnlSwitchUser::onDriverRegisterResponse
 * @brief ドライバ変更応答をステートに通知
 * Personalize::onDriverRegisterResponse
 * CANコールバック→Personalizeの順で呼び出し
 * 引数要らない想定
 */
int PsnlSwitchUser::sendDriverSwitchRequestStopToCan(){
    const int ret = CanCommunicator::getInstance()->sendDriverRegisterSwitchRequestStop(); // MISRA C++-2008 Rule 7-1-1 CID:5053535
    HALLOGD("ret : %d", ret);
    return ret;
}

/**
 * @fn PsnlSwitchUser::onDriverIdSwitchRequestComplete
 * @brief ID切替要求をステートに通知
 * Personalize::onDriverIdSwitchRequestから呼び出し
 * 引数要らない想定
 */
int PsnlSwitchUser::onDriverIdSwitchRequestComplete() {
    // 正常系はWaitIdSwitchReqState
    const int ret = pCurrentState->onDriverIdSwitchRequest(); // MISRA C++-2008 Rule 7-1-1 CID:5177382
    HALLOGD("ret : %d", ret);
    fixNextState();
    return ret;
}

/**
 * @fn PsnlSwitchUser::sendDriverIdSwitchResponseToCan
 * @brief CANにID切替応答送信を指示
 * ステートクラス(pCreateUserWaitIdSwitchReqState)から呼び出し
 * @return 成功:0/失敗:1
 */
int PsnlSwitchUser::sendDriverIdSwitchResponseToCan() {
    const int ret = CanCommunicator::getInstance()->sendDriverIdSwitchResponse(0x1U, false); ////0x1 Complete // MISRA C++-2008 Rule 7-1-1 CID:5053604  MISRA C++-2008 Rule 5-0-4 CID:5177134
    HALLOGD("ret : %d", ret);
    return ret;
}

/**
 * @fn PsnlSwitchUser::onDriverSwitchStatus
 * @brief ドライバ変更状態通知受信処理
 * @param state_type 切替状態
 * @return タイマー停止条件
           true : タイマー停止
           false: タイマー続行
 */
bool PsnlSwitchUser::onDriverSwitchStatus(const int state_type){ // MISRA C++-2008 Rule 7-1-1 CID:5619757
    HALLOGD("state_type : %d", state_type);
    const bool isStopTimer = pCurrentState->onDriverSwitchStatus(state_type); // MISRA C++-2008 Rule 7-1-1 CID:5619761
    fixNextState();
    return isStopTimer;
}

/**
 * @fn PsnlSwitchUser::onDriverSwitchResult
 * @brief ドライバ変更状態(成功・失敗)処理
 */
void PsnlSwitchUser::onDriverSwitchResult(const int result) { // MISRA C++-2008 Rule 7-1-1 CID:5576359
    HALLOGD("result : %d", result);
    pCurrentState->onDriverSwitchResult(result);

    //状態遷移
    fixNextState();
};

/**
 * @fn PsnlSwitchUser::completeSwitchUser
 * @brief ドライバ変更状態(変更完了)受信処理
 * PsnlSwitchUserWaitCompleteNotifyState::onDriverSwitchStatusCompleteから呼び出し
 */
void PsnlSwitchUser::completeSwitchUser(const int result) { // MISRA C++-2008 Rule 7-1-1 CID:5576357
    HALLOGD("result : %d", result);

    //送信されているPersonalize CAN Frame data を初期化する
    CanCommunicator::getInstance()->resetSendingCanFrame();

    if (mSwitchUserCallback != nullptr) {
        mSwitchUserCallback(result);
    }
}

/**
 * @fn PsnlSwitchUser::getIdleState
 * @brief SwitchUserIdleStateを返す
 */
std::shared_ptr<PsnlSwitchUserState> PsnlSwitchUser::getIdleState(){
    HALLOGD("#IN");
    return pSwitchUserIdleState;
}

/**
 * @fn PsnlSwitchUser::getWaitSwitchResState
 * @brief SwitchUserWaitSwitchResStateを返す
 */
std::shared_ptr<PsnlSwitchUserState>  PsnlSwitchUser::getWaitSwitchResState(){
    HALLOGD("#IN");
    return pSwitchUserWaitSwitchResState;
}

/**
 * @fn PsnlSwitchUser::getWaitIdSwitchReqState
 * @brief SwitchUserWaitIdSwitchReqStateを返す
 */
std::shared_ptr<PsnlSwitchUserState>  PsnlSwitchUser::getWaitIdSwitchReqState(){
    HALLOGD("#IN");
    return pSwitchUserWaitIdSwitchReqState;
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
