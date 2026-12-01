#define LOG_TAG "PersonalizeHal_PsnlSwitchUserWaitIdSwitchReqState"

#include "PsnlSwitchUserWaitIdSwitchReqState.h"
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
 * @fn SwitchUserWaitIdSwitchReqState::SwitchUserWaitIdSwitchReqState()
 * @brief Constructs the SwitchUserWaitIdSwitchReqState
 */
PsnlSwitchUserWaitIdSwitchReqState::PsnlSwitchUserWaitIdSwitchReqState(PsnlSwitchUser* SwitchUser)
    : PsnlSwitchUserState(SwitchUser)
{
}

/**
 * @fn SwitchUserWaitIdSwitchReqState::~SwitchUserWaitIdSwitchReqState()
 * @brief Destructs the SwitchUserWaitIdSwitchReqState
 */
PsnlSwitchUserWaitIdSwitchReqState::~PsnlSwitchUserWaitIdSwitchReqState()
{
}

/**
 * @fn PsnlSwitchUserWaitIdSwitchReqState::onEntry
 * @brief ステートのEntryクラス
 */
void PsnlSwitchUserWaitIdSwitchReqState::onEntry() const { // MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

/**
 * @fn PsnlSwitchUserWaitIdSwitchReqState::onExit
 * @brief ステートのExitクラス
 */
void PsnlSwitchUserWaitIdSwitchReqState::onExit() const { // MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

/**
 * @fn PsnlSwitchUserWaitIdSwitchReqState::sendSwitchUserRequest
 * @brief ドライバ変更要求送信
 *        このステートで処理なし
 */
int PsnlSwitchUserWaitIdSwitchReqState::sendSwitchUserRequest(const int driverId) const { // MISRA C++-2008 Rule 7-1-1 CID:5601363, MISRA C++-2008 Rule 7-1-2 CID:5053408
    // 処理不要
    HALLOGW("Invalid state, No Process, driverId[%d]", driverId);
    return 0;
}
/**
 * @fn PsnlSwitchUserWaitIdSwitchReqState::onDriverSwitchResponse
 * @brief ドライバ変更応答受信処理
 *        このステートで処理なし
 */
int PsnlSwitchUserWaitIdSwitchReqState::onDriverSwitchResponse(const int response_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5601115,, MISRA C++-2008 Rule 7-1-2 CID:5576324
    // 処理不要
    HALLOGW("Invalid state, No Process, reponse_type[%d]", response_type);
    return 0;
};

/**
 * @fn PsnlSwitchUserWaitIdSwitchReqState::onDriverSwitchStatus
 * @brief ドライバ切り替え状態通知受信処理
 * @param int state_type 切替状態
 * @return bool タイマー停止条件
 *              true : タイマー停止
 *              false: タイマー続行
 */
 bool PsnlSwitchUserWaitIdSwitchReqState::onDriverSwitchStatus(const int state_type) const { // MISRA C++-2008 Rule 7-1-1 CID:5619764, MISRA C++-2008 Rule 7-1-2 CID:5619763
    HALLOGI("#IN state_type[%d]", state_type);
    // 失敗状態のみ通知されるため、切り替え結果を失敗とし、タイマーを停止させる
    pSwitchUser->completeSwitchUser(1/*1:失敗*/);
    pSwitchUser->setNextState(pSwitchUser->getIdleState());
    return true; // タイマー停止
}

/**
 * @fn PsnlSwitchUserWaitIdSwitchReqState::onDriverSwitchResult
 * @brief ドライバ変更結果(成功・失敗）受信処理
 */
void PsnlSwitchUserWaitIdSwitchReqState::onDriverSwitchResult(const int result) const { // MISRA C++-2008 Rule 7-1-1 CID:5601182, MISRA C++-2008 Rule 7-1-2 CID:5576386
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
 * @fn PsnlSwitchUserWaitIdSwitchReqState::onDriverIdSwitchRequest
 * @brief ドライバID切替要求受信処理
 *        ドライバID切替応答送信をPsnlSwitchUserに指示
 */
int PsnlSwitchUserWaitIdSwitchReqState::onDriverIdSwitchRequest() const { // MISRA C++-2008 Rule 7-1-2 CID:5053591
    HALLOGI("#IN");
    // ドライバID切替応答送信
    const int ret = pSwitchUser->sendDriverIdSwitchResponseToCan(); // MISRA C++-2008 Rule 7-1-1 CID:5601336

    //ドライバID切替応答送信結果を確認
    if (ret == 0) {
        // 成功
        HALLOGI("sendDriverIdSwitchResponseToCan: Success");
        pSwitchUser->completeSwitchUser(0/*0:成功*/);
        pSwitchUser->setNextState(pSwitchUser->getIdleState());
    } else {
        // 失敗
        HALLOGW("sendDriverIdSwitchResponseToCan: Failed");
        pSwitchUser->completeSwitchUser(1/*1:失敗*/);
        pSwitchUser->setNextState(pSwitchUser->getIdleState());
    }

    HALLOGD("ret : %d", ret);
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
