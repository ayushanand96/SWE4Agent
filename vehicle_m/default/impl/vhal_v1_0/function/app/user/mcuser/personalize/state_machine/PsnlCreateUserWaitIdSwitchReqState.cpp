#define LOG_TAG "PersonalizeHal_PsnlCreateUserWaitIdSwitchReqState"

#include "PsnlCreateUserWaitIdSwitchReqState.h"
#include "mcuser/personalize/PsnlCreateUser.h"
#include "../../../common/HalLog.h"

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
 * @fn CreateUserWaitIdSwitchReqState::CreateUserWaitIdSwitchReqState()
 * @brief Constructs the CreateUserWaitIdSwitchReqState
 */
PsnlCreateUserWaitIdSwitchReqState::PsnlCreateUserWaitIdSwitchReqState(PsnlCreateUser* CreateUser)
    : PsnlCreateUserState(CreateUser)
{
}

/**
 * @fn CreateUserWaitIdSwitchReqState::~CreateUserWaitIdSwitchReqState()
 * @brief Destructs the CreateUserWaitIdSwitchReqState
 */
PsnlCreateUserWaitIdSwitchReqState::~PsnlCreateUserWaitIdSwitchReqState()
{
}

/**
 * @fn PsnlCreateUserWaitIdSwitchReqState::onEntry
 * @brief ステートのEntryクラス
 */
void PsnlCreateUserWaitIdSwitchReqState::onEntry() const { //MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserWaitIdSwitchReqState::onExit
 * @brief ステートのExitクラス
 */
void PsnlCreateUserWaitIdSwitchReqState::onExit() const { //MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserWaitIdSwitchReqState::sendCreateUserRequest
 * @brief ドライバ登録要求送信
 *        このステートで処理なし
 */
int PsnlCreateUserWaitIdSwitchReqState::sendCreateUserRequest(const int driverId) const { // MISRA C++-2008 Rule 7-1-1 CID:5601230, MISRA C++-2008 Rule 7-1-2 CID:5053677
    // 処理不要
    HALLOGW("Invalid state, No Process, driverId[%d]", driverId);
    return 0;
}

/**
 * @fn PsnlCreateUserWaitIdSwitchReqState::onDriverRegisterResponse
 * @brief ドライバ登録応答受信処理
 * ドライバ登録送信停止要求送信をPsnlCreateUserに指示
 * @param int reponse_type ドライバ登録応答の種類
 * @return int ドライバ登録送信停止要求送信成功:0/失敗:1
 */
int PsnlCreateUserWaitIdSwitchReqState::onDriverRegisterResponse(const int response_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5601073, MISRA C++-2008 Rule 7-1-2 CID:5576316
    // 処理不要
    HALLOGW("Invalid state, No Process, reponse_type[%d]", response_type);
    return 0;
};
 
/**
 * @fn PsnlCreateUserWaitIdSwitchReqState::onDriverSwitchStatus
 * @brief ドライバ登録状態通知受信処理
 * @param int state_type 登録状態
 */
void PsnlCreateUserWaitIdSwitchReqState::onDriverRegisterStatus(const int state_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5601301, MISRA C++-2008 Rule 7-1-2 CID:5576351,
    HALLOGW("Invalid state, No Process, state_type[%d]", state_type);
}

/**
 * @fn PsnlCreateUserWaitIdSwitchReqState::onDriverRegisterResult
 * @brief ドライバ登録結果(成功・失敗）受信処理
 */
void PsnlCreateUserWaitIdSwitchReqState::onDriverRegisterResult(const int result) const { // MISRA C++-2008 Rule 7-1-1 CID:5601352, MISRA C++-2008 Rule 7-1-2 CID:5576451
    HALLOGI("#IN result[%d]", result);
    if (result == 0/*成功*/) {
        // 処理不要
        HALLOGW("Invalid state, No Process");
    } else /*失敗*/{
        (void)pCreateUser->completeCreateUser(result); // MISRA C++-2008 Rule 0-1-7 CID:5599999
        pCreateUser->setNextState(pCreateUser->getIdleState());
    }
}

/**
 * @fn PsnlCreateUserWaitIdSwitchReqState::onDriverIdSwitchRequest
 * @brief ドライバID切替要求受信処理
 *        ドライバID切替応答送信をPsnlCreateUserに指示
 */
int PsnlCreateUserWaitIdSwitchReqState::onDriverIdSwitchRequest() const { // MISRA C++-2008 Rule 7-1-2 CID:5053499
    HALLOGI("#IN");
    // ドライバID切替応答送信
    const int ret = pCreateUser->sendDriverIdSwitchResponseToCan(); // MISRA C++-2008 Rule 7-1-1 CID:5601331

    //ドライバID切替応答送信結果を確認
    if (ret == 0) {
        // 成功
        pCreateUser->setNextState(pCreateUser->getWaitCompleteNotifyState());
    } else {
        // 失敗
        HALLOGW("sendDriverIdSwitchResponseToCan: Failed");
        (void)pCreateUser->completeCreateUser(1/*1:失敗*/); // MISRA C++-2008 Rule 0-1-7 CID:5600112
        pCreateUser->setNextState(pCreateUser->getIdleState());
    }
    
    HALLOGD("ret: %d", ret);
    return ret;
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

