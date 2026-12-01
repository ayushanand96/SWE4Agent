#define LOG_TAG "PersonalizeHal_PsnlCreateUserWaitCompleteNotifyState"

#include "PsnlCreateUserWaitCompleteNotifyState.h"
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
 * @fn CreateUserWaitCompleteNotifyState::CreateUserWaitCompleteNotifyState()
 * @brief Constructs the CreateUserWaitCompleteNotifyState
 */
PsnlCreateUserWaitCompleteNotifyState::PsnlCreateUserWaitCompleteNotifyState(PsnlCreateUser* CreateUser)
    : PsnlCreateUserState(CreateUser)
{
}

/**
 * @fn CreateUserWaitCompleteNotifyState::~CreateUserWaitCompleteNotifyState()
 * @brief Destructs the CreateUserWaitCompleteNotifyState
 */
PsnlCreateUserWaitCompleteNotifyState::~PsnlCreateUserWaitCompleteNotifyState()
{
}

/**
 * @fn PsnlCreateUserWaitCompleteNotifyState::onEntry
 * @brief ステートのEntryクラス
 */
void PsnlCreateUserWaitCompleteNotifyState::onEntry() const { //MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserWaitCompleteNotifyState::onExit
 * @brief ステートのExitクラス
 */
void PsnlCreateUserWaitCompleteNotifyState::onExit() const { //MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

/**
 * @fn PsnlCreateUserWaitCompleteNotifyState::sendCreateUserRequest
 * @brief ドライバ登録要求送信
 * このステートで処理なし
 */
int PsnlCreateUserWaitCompleteNotifyState::sendCreateUserRequest(const int driverId) const { // MISRA C++-2008 Rule 7-1-1 CID:5601381, MISRA C++-2008 Rule 7-1-2 CID:5053677
    // 処理不要
    HALLOGW("Invalid state, No Process, driverId[%d]", driverId);
    return 0;
}

/**
 * @fn PsnlCreateUserWaitCompleteNotifyState::onDriverRegisterResponse
 * @brief ドライバ登録応答受信処理
 * @param int response_type ドライバ登録応答の種類
 * このステートで処理なし
 */
int PsnlCreateUserWaitCompleteNotifyState::onDriverRegisterResponse(const int response_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5601279, MISRA C++-2008 Rule 7-1-2 CID:5576316
    // 処理不要
    HALLOGW("Invalid state, No Process, reponse_type[%d]", response_type);
    return 0;
};

/**
 * @fn PsnlCreateUserWaitCompleteNotifyState::onDriverSwitchStatus
 * @brief ドライバ登録状態通知受信処理
 * @param int state_type 登録状態
 */
void PsnlCreateUserWaitCompleteNotifyState::onDriverRegisterStatus(const int state_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5601303, MISRA C++-2008 Rule 7-1-2 CID:5576351
    if(state_type == 2) // $2(Complete)は成功終了
    {
        // Personalizeに通知
        HALLOGI("Create response: Success");
        (void)pCreateUser->completeCreateUser(0); // 0:成功  // MISRA C++-2008 Rule 0-1-7 CID:5599849
        //CreateUserIdleStateにセット
        pCreateUser->setNextState(pCreateUser->getIdleState());
    }
    else {// $0,3,4,5,6,7は失敗終了
        // Personalizeに通知
        HALLOGW("Create response: Failed");
        (void)pCreateUser->completeCreateUser(1); // 1:失敗  // MISRA C++-2008 Rule 0-1-7 CID:5599849
        //CreateUserIdleStateにセット
        pCreateUser->setNextState(pCreateUser->getIdleState());
    }
}

/**
 * @fn PsnlCreateUserWaitCompleteNotifyState::onDriverRegisterStatusComplete
 * @brief ドライバ登録結果(成功・失敗）受信処理
 */
void PsnlCreateUserWaitCompleteNotifyState::onDriverRegisterResult(const int result) const { // MISRA C++-2008 Rule 7-1-1 CID:5601346, MISRA C++-2008 Rule 7-1-2 CID:5576451
    HALLOGI("#IN result[%d]", result);
    // ドライバ登録成功の場合
    (void)pCreateUser->completeCreateUser(result); // MISRA C++-2008 Rule 0-1-7 CID:5600018
    
    //CreateUserIdleStateにセット
    pCreateUser->setNextState(pCreateUser->getIdleState());
}


/**
 * @fn PsnlCreateUserWaitCompleteNotifyState::onDriverIdSwitchRequest
 * @brief ドライバ切替要求受信処理
 * このステートで処理なし
 * 引数要らない想定
 */
int PsnlCreateUserWaitCompleteNotifyState::onDriverIdSwitchRequest() const { //MISRA C++-2008 Rule 7-1-2 CID:5053499
    // 処理不要
    HALLOGW("Invalid state, No process");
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

