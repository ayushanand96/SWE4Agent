#define LOG_TAG "PersonalizeHal_PsnlSwitchUserIdleState"

#include "PsnlSwitchUserIdleState.h"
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
 * @fn SwitchUserIdleState::SwitchUserIdleState()
 * @brief Constructs the SwitchUserIdleState
 */
PsnlSwitchUserIdleState::PsnlSwitchUserIdleState(PsnlSwitchUser* SwitchUser)
    : PsnlSwitchUserState(SwitchUser)
{
}

/**
 * @fn SwitchUserIdleState::~SwitchUserIdleState()
 * @brief Destructs the SwitchUserIdleState
 */
PsnlSwitchUserIdleState::~PsnlSwitchUserIdleState()
{
}

/**
 * @fn PsnlSwitchUserIdleState::onEntry
 * @brief ステートのEntryクラス
 */
void PsnlSwitchUserIdleState::onEntry() const { // MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

/**
 * 
 * @fn PsnlSwitchUserIdleState::onExit
 * @brief ステートのExitクラス
 */
void PsnlSwitchUserIdleState::onExit() const { // MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

/**
 * @fn PsnlSwitchUserIdleState::sendSwitchUserRequest
 * @brief ドライバ変更要求送信
 */
int PsnlSwitchUserIdleState::sendSwitchUserRequest(const int driverId) const { // MISRA C++-2008 Rule 7-1-1 CID:5053461, MISRA C++-2008 Rule 7-1-2 CID:5053408
    HALLOGI("#IN driverId : %d", driverId);

    // ドライバ変更要求送信をPsnlSwitchUserに指示する
    const int ret = pSwitchUser->sendDriverSwitchRequestToCan(driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053462

    // 変更要求送信結果を確認
    if (ret == 0) {
        // 成功
        // 次のステート(WaitSwitchResState)へ遷移
        pSwitchUser->setNextState(pSwitchUser->getWaitSwitchResState());
    } else {
        // 失敗
        HALLOGW("sendDriverSwitchRequestToCan: Failed");
    }
    return ret;
}

/**
 * @fn PsnlSwitchUserIdleState::onDriverSwitchResponse
 * @brief ドライバ変更応答受信処理
 *        このステートで処理なし
 * @param int response_type ドライバ変更応答の種類
 */
int PsnlSwitchUserIdleState::onDriverSwitchResponse(const int response_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5576304, MISRA C++-2008 Rule 7-1-2 CID:5576324
    // 処理不要
    HALLOGW("Invalid state, No Process, response_type[%d]", response_type);
    return 0;
}

/**
 * @fn PsnlSwitchUserIdleState::onDriverSwitchStatus
 * @brief ドライバ切り替え状態通知受信処理
 * @param int state_type 切替状態
 * @return bool タイマー停止条件
 *              true : タイマー停止
 *              false: タイマー続行
 */
bool PsnlSwitchUserIdleState::onDriverSwitchStatus(const int state_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5619758, MISRA C++-2008 Rule 7-1-2 CID:5619763
    // 処理不要
    HALLOGW("Invalid state, No Process, state_type[%d]", state_type);
    return false;
}

/**
 * @fn PsnlSwitchUserIdleState::onDriverSwitchResult
 * @brief ドライバ変更結果(成功・失敗）受信処理
 */
void PsnlSwitchUserIdleState::onDriverSwitchResult(const int result) const { // MISRA C++-2008 Rule 7-1-1 CID:5576303, MISRA C++-2008 Rule 7-1-2 CID:5576386
    HALLOGI("result : %d", result);
    if (result == 0/*成功*/) {
        // 処理不要
        HALLOGW("Invalid state, No Process");
    } else /*失敗*/{
        pSwitchUser->completeSwitchUser(result);
        pSwitchUser->setNextState(pSwitchUser->getIdleState());
    }
}

/**
 * @fn PsnlSwitchUserIdleState::onDriverIdSwitchRequest
 * @brief ドライバID切替要求受信処理
 *        このステートで処理なし
 * @return int
 */
int PsnlSwitchUserIdleState::onDriverIdSwitchRequest() const { // MISRA C++-2008 Rule 7-1-2 CID:5053591
    // 処理不要
    HALLOGW("Invalid state, No Process");
    // TODO 成功で返しちゃダメ　タイムアウト設定していないので、終了させる必要あり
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

