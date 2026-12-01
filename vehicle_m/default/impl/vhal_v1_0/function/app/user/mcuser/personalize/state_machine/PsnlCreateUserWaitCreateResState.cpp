#define LOG_TAG "PersonalizeHal_PsnlCreateUserWaitCreateResState"

#include "PsnlCreateUserWaitCreateResState.h"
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
 * @fn CreateUserWaitCreateResState::CreateUserWaitCreateResState()
 * @brief Constructs the CreateUserWaitCreateResState
 */
PsnlCreateUserWaitCreateResState::PsnlCreateUserWaitCreateResState(PsnlCreateUser* CreateUser)
    : PsnlCreateUserState(CreateUser)
{
}

/**
 * @fn CreateUserWaitCreateResState::~CreateUserWaitCreateResState()
 * @brief Destructs the CreateUserWaitCreateResState
 */
PsnlCreateUserWaitCreateResState::~PsnlCreateUserWaitCreateResState()
{
}

/**
 * @fn PsnlCreateUserWaitCreateResState::onEntry
 * @brief ステートのEntryクラス
 */
void PsnlCreateUserWaitCreateResState::onEntry() const { //MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserWaitCreateResState::onExit
 * @brief ステートのExitクラス
 */
void PsnlCreateUserWaitCreateResState::onExit() const { //MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserWaitCreateResState::sendCreateUserRequest
 * @brief ドライバ登録要求送信
 * このステートで処理なし
 */
int PsnlCreateUserWaitCreateResState::sendCreateUserRequest(const int driverId) const { // MISRA C++-2008 Rule 7-1-1 CID:5576424, MISRA C++-2008 Rule 7-1-2 CID:5053677
    // 処理不要
    HALLOGW("Invalid state, No Process, driverId[%d]", driverId);
    return 0;
}

/**
 * @fn PsnlCreateUserWaitCreateResState::onDriverRegisterResponse
 * @brief ドライバ登録応答受信処理
 *        ドライバ登録送信停止要求送信をPsnlCreateUserに指示
 * @param int reponse_type ドライバ登録応答の種類
 * @return int ドライバ登録送信停止要求送信成功:0/失敗:1
 */
int PsnlCreateUserWaitCreateResState::onDriverRegisterResponse(const int response_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5576376, MISRA C++-2008 Rule 7-1-2 CID:5576316
    HALLOGI("#IN response_type[%d]", response_type);
    int ret = 0;
    if(response_type == 1){ // PrsnlSys_Res3:$1(Start/On going)
        ret = pCreateUser->sendDriverRegisterRequestStopToCan();
        HALLOGD("ret : %d", ret);

        //ドライバID切替応答送信結果を確認
        if (ret == 0) {
            // 成功
            // 次のステート(WaitIdSwitchReqState)へ遷移
            pCreateUser->setNextState(pCreateUser->getWaitIdSwitchReqState());
        } else {
            // 失敗
            HALLOGW("sendDriverRegisterRequestStopToCan: Failed");
            (void)pCreateUser->completeCreateUser(1/*1:失敗*/); // MISRA C++-2008 Rule 0-1-7 CID:5575951
            pCreateUser->setNextState(pCreateUser->getIdleState());
        }
    } else if(response_type == 3){ // PrsnlSys_Res3:$3(Failure)
        // CBCM側でユーザ登録失敗した場合
        HALLOGW("Create response: Failed");
        (void)pCreateUser->completeCreateUser(1/*1:失敗*/); // MISRA C++-2008 Rule 0-1-7 CID:5575951
        pCreateUser->setNextState(pCreateUser->getIdleState());
    } else {
        // TODO その他の応答の場合の考慮
        HALLOGW("Invalid response_type: %d", response_type);
    }
    
    return ret;
};

/**
 * @fn PsnlCreateUserWaitCreateResState::onDriverRegisterStatus
 * @brief ドライバ登録状態通知受信処理
 * @param int state_type 登録状態
 */
void PsnlCreateUserWaitCreateResState::onDriverRegisterStatus(const int state_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5576411, MISRA C++-2008 Rule 7-1-2 CID:5576351
    HALLOGW("Invalid state, No Process, state_type[%d]", state_type);
}

/**
 * @fn PsnlCreateUserWaitCreateResState::onDriverRegisterResult
 * @brief ドライバ登録結果(成功・失敗）受信処理
 */
void PsnlCreateUserWaitCreateResState::onDriverRegisterResult(const int result) const { // MISRA C++-2008 Rule 7-1-1 CID:5576381, MISRA C++-2008 Rule 7-1-2 CID:5576451
    HALLOGI("#IN result[%d]", result);
    if (result == 0/*成功*/) {
        // 処理不要
        HALLOGW("Invalid state, No Process");
    } else /*失敗*/{
        (void)pCreateUser->completeCreateUser(result); // MISRA C++-2008 Rule 0-1-7 CID:5576074
        pCreateUser->setNextState(pCreateUser->getIdleState());
    }
}

/**
 * @fn PsnlCreateUserWaitCreateResState::onDriverIdSwitchRequest
 * @brief ドライバID切替要求受信処理
 *        ドライバID切替応答送信をPsnlCreateUserに指示
 */
int PsnlCreateUserWaitCreateResState::onDriverIdSwitchRequest() const { //MISRA C++-2008 Rule 7-1-2 CID:5053499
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

