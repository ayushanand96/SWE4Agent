#define LOG_TAG "PersonalizeHal_PsnlSwitchUserWaitSwitchResState"

#include "PsnlSwitchUserWaitSwitchResState.h"
#include "mcuser/personalize/PsnlSwitchUser.h"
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
 * @fn SwitchUserWaitSwitchResState::SwitchUserWaitSwitchResState()
 * @brief Constructs the SwitchUserWaitSwitchResState
 */
PsnlSwitchUserWaitSwitchResState::PsnlSwitchUserWaitSwitchResState(PsnlSwitchUser* SwitchUser)
    : PsnlSwitchUserState(SwitchUser)
{
}

/**
 * @fn SwitchUserWaitSwitchResState::~SwitchUserWaitSwitchResState()
 * @brief Destructs the SwitchUserWaitSwitchResState
 */
PsnlSwitchUserWaitSwitchResState::~PsnlSwitchUserWaitSwitchResState()
{
}

/**
 * @fn PsnlSwitchUserWaitSwitchResState::onEntry
 * @brief ステートのEntryクラス
 */
void PsnlSwitchUserWaitSwitchResState::onEntry() const { // MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

/**
 * @fn PsnlSwitchUserWaitSwitchResState::onExit
 * @brief ステートのExitクラス
 */
void PsnlSwitchUserWaitSwitchResState::onExit() const { // MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

/**
 * @fn PsnlSwitchUserWaitSwitchResState::sendSwitchUserRequest
 * @brief ドライバ変更要求送信
 *        このステートで処理なし
 */
int PsnlSwitchUserWaitSwitchResState::sendSwitchUserRequest(const int driverId) const { // MISRA C++-2008 Rule 7-1-1 CID:5576432, MISRA C++-2008 Rule 7-1-2 CID:5053408
    // 処理不要
    HALLOGW("Invalid state, No Process, driverId[%d]", driverId);
    return 0;
}
/**
 * @fn PsnlSwitchUserWaitSwitchResState::onDriverSwitchResponse
 * @brief ドライバ変更応答受信処理
 *        このステートで処理なし
 */
int PsnlSwitchUserWaitSwitchResState::onDriverSwitchResponse(const int response_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5576391, MISRA C++-2008 Rule 7-1-2 CID:5576324
    HALLOGI("#IN reponse_type[%d]", response_type);
    int ret = 0;
    if(response_type == 1){ // PrsnlSys_Res3:$1(Start/On going)
        ret = pSwitchUser->sendDriverSwitchRequestStopToCan();
        //ドライバID切替応答送信結果を確認
        if (ret == 0) {
            // 成功
            // 次のステート(WaitIdSwitchReqState)へ遷移
            pSwitchUser->setNextState(pSwitchUser->getWaitIdSwitchReqState());
        } else {
            // 失敗
            HALLOGW("sendDriverSwitchRequestStopToCan: Failed"); 
            pSwitchUser->completeSwitchUser(1/*1:失敗*/);
            pSwitchUser->setNextState(pSwitchUser->getIdleState());
        }
    } else if(response_type == 3){ // PrsnlSys_Res3:$3(Failure)
        // CBCM側でユーザ登録失敗した場合
        HALLOGW("Switch response: Failed");
        pSwitchUser->completeSwitchUser(1/*1:失敗*/);
        pSwitchUser->setNextState(pSwitchUser->getIdleState());
    } else {
        // TODO その他の応答の場合の考慮
        HALLOGW("Invalid response_type: %d", response_type);
    }

    return ret;
};

/**
 * @fn PsnlSwitchUserWaitSwitchResState::onDriverSwitchStatus
 * @brief ドライバ切り替え状態通知受信処理
 * @param int state_type 切替状態
 * @return bool タイマー停止条件
 *              true : タイマー停止
 *              false: タイマー続行
 */
 bool PsnlSwitchUserWaitSwitchResState::onDriverSwitchStatus(const int state_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5619760, MISRA C++-2008 Rule 7-1-2 CID:5619763
    // 切り替え応答待ち状態の時に来る失敗通知は前回処理の残存値の可能性があるため無視する
    HALLOGW("Invalid state, No Process, state_type[%d]", state_type);
    return false;
}

/**
 * @fn PsnlSwitchUserWaitSwitchResState::onDriverSwitchResult
 * @brief ドライバ変更結果(成功・失敗）受信処理
 */
void PsnlSwitchUserWaitSwitchResState::onDriverSwitchResult(const int result) const { // MISRA C++-2008 Rule 7-1-1 CID:5576366, MISRA C++-2008 Rule 7-1-2 CID:5576386
    HALLOGI("#IN result[%d]", result);
    if (result == 0/*成功*/) {
        // 処理不要
        HALLOGW("Invalid state, No Process");
    } else /*失敗*/{
        pSwitchUser->completeSwitchUser(1/*1:失敗*/);
        pSwitchUser->setNextState(pSwitchUser->getIdleState());
    }
}

/**
 * @fn PsnlSwitchUserWaitSwitchResState::onDriverIdSwitchRequest
 * @brief ドライバID切替要求受信処理
 *        ドライバID切替応答送信をPsnlSwitchUserに指示
 */
int PsnlSwitchUserWaitSwitchResState::onDriverIdSwitchRequest() const { // MISRA C++-2008 Rule 7-1-2 CID:5053591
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

