#define LOG_TAG "PersonalizeHal_PsnlCreateUserIdleState"

#include "PsnlCreateUserIdleState.h"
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
 * @fn CreateUserIdleState::CreateUserIdleState()
 * @brief Constructs the CreateUserIdleState
 */
PsnlCreateUserIdleState::PsnlCreateUserIdleState(PsnlCreateUser* CreateUser)
    : PsnlCreateUserState(CreateUser)
{
}

/**
 * @fn CreateUserIdleState::~CreateUserIdleState()
 * @brief Destructs the CreateUserIdleState
 */
PsnlCreateUserIdleState::~PsnlCreateUserIdleState()
{
}

/**
 * @fn PsnlCreateUserIdleState::onEntry
 * @brief ステートのEntryクラス
 */
void PsnlCreateUserIdleState::onEntry() const { //MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserIdleState::onExit
 * @brief ステートのExitクラス
 */
void PsnlCreateUserIdleState::onExit() const { //MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserIdleState::sendCreateUserRequest
 * @brief ドライバ登録要求送信
 */
int PsnlCreateUserIdleState::sendCreateUserRequest(const int driverId) const { // MISRA C++-2008 Rule 7-1-1 CID:5053403, MISRA C++-2008 Rule 7-1-2 CID:5053677
    HALLOGI("#IN driverId : %d", driverId);

    // ドライバ登録要求送信をPsnlCreateUserに指示
    const int ret = pCreateUser->sendDriverRegisterRequestToCan(driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053508

    // 登録要求送信結果を確認
    if (ret == 0) {
        // 成功
        // 次のステート(WaitCreateResState)へ遷移
        pCreateUser->setNextState(pCreateUser->getWaitCreateResState());
    } else {
        // 失敗
        HALLOGW("sendCreateUserRequest: Failed ");
        // CAN書き込みに失敗した場合、CAN通信を失敗として終了し、UserHalへ通信結果を通知する。またPersonalizeHalの状態を待機状態に戻す(IdleState)
        pCreateUser->setNextState(pCreateUser->getIdleState());
    }
    return ret;
}

/**
 * @fn PsnlCreateUserIdleState::onDriverRegisterResponse
 * @brief ドライバ登録応答受信処理
 * @param int response_type ドライバ登録応答の種類
 *        このステートで処理なし
 */
int PsnlCreateUserIdleState::onDriverRegisterResponse(const int response_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5576385, MISRA C++-2008 Rule 7-1-2 CID:5576316
    // 処理不要
    HALLOGW("Invalid state, No Process, reponse_type[%d]", response_type);
    return 0;
};

/**
 * @fn PsnlCreateUserIdleState::onDriverRegisterStatus
 * @brief ドライバ登録状態通知受信処理
 * @param int state_type 登録状態
 */
void PsnlCreateUserIdleState::onDriverRegisterStatus(const int state_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5576323, MISRA C++-2008 Rule 7-1-2 CID:5576351
    HALLOGW("Invalid state, No Process, state_type[%d]", state_type);
}

/**
 * @fn PsnlCreateUserIdleState::onDriverRegisterResult
 * @brief ドライバ登録結果(成功・失敗）受信処理
 */
void PsnlCreateUserIdleState::onDriverRegisterResult(const int result) const { // MISRA C++-2008 Rule 7-1-1 CID:5576392, MISRA C++-2008 Rule 7-1-2 CID:5576451
    HALLOGI("result : %d", result);
    if (result == 0/*成功*/) {
        // 処理不要
        HALLOGW("Invalid state, No Process");
    } else /*失敗*/{
        // CAN書き込みに失敗した場合、CAN通信を失敗として終了し、UserHalへ通信結果を通知する。またPersonalizeHalの状態を待機状態に戻す(IdleState)
        (void)pCreateUser->completeCreateUser(1/*1:失敗*/); // MISRA C++-2008 Rule 0-1-7 CID:5575920
        pCreateUser->setNextState(pCreateUser->getIdleState());
    }
}

/**
 * @fn PsnlCreateUserIdleState::onDriverIdSwitchRequest
 * @brief ドライバID切替要求受信処理
 *        このステートで処理なし
 * @return int
 */
int PsnlCreateUserIdleState::onDriverIdSwitchRequest() const { //MISRA C++-2008 Rule 7-1-2 CID:5053499
    // 処理不要
    HALLOGW("Invalid state, No Process");
    return 0;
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

