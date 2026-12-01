#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlSwitchUser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlSwitchUser_H_

#include "../../mcuser/personalize/state_machine/PsnlSwitchUserState.h"
#include "../../mcuser/personalize/state_machine/PsnlSwitchUserIdleState.h"
#include "../../mcuser/personalize/state_machine/PsnlSwitchUserWaitSwitchResState.h"
#include "../../mcuser/personalize/state_machine/PsnlSwitchUserWaitIdSwitchReqState.h"
#include "../../common/StateContext.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser {

class PsnlSwitchUserState;
class PsnlSwitchUserIdleState;
class PsnlSwitchUserWaitSwitchResState;
class PsnlSwitchUserWaitIdSwitchReqState;

/**
 * @brief PsnlSwitchUser class
 */
class PsnlSwitchUser : public StateContext<PsnlSwitchUserState>
{
private:
    // Idle～ドライバ変更要求送信までのステートクラス
    std::shared_ptr<PsnlSwitchUserState> pSwitchUserIdleState;
    // ドライバ変更要求送信成功～ドライバ登録要求停止までのステートクラス
    std::shared_ptr<PsnlSwitchUserState> pSwitchUserWaitSwitchResState;
    // ドライバ変更要求停止送信成功～Id切替応答送信までのステートクラス
    std::shared_ptr<PsnlSwitchUserState> pSwitchUserWaitIdSwitchReqState;

    //Personalizeから受けたのコールバック
    std::function<void(int)> mSwitchUserCallback;
    
public:
    PsnlSwitchUser();
    ~PsnlSwitchUser();

    /// Switch Userの処理

    // ステートにドライバ変更要求送信を指示
    //  Personalize::onEventからSWITCH_USER処理時に呼び出し
    int sendSwitchUserRequest(const int driverId, const std::function<void(int)> callback); // MISRA C++-2008 Rule 7-1-1 CID:5053518 5053598

    // CANにドライバ変更要求送信を指示
    //  ステートクラス(pSwitchUserIdleState)から呼び出し
    static int sendDriverSwitchRequestToCan(const int driverId);// MISRA C++-2008 Rule 9-3-3 CID:5053643 MISRA C++-2008 Rule 7-1-1 CID:5053588

    // ドライバ変更応答をステートに通知
    //  Personalize::onDriverSwitchResponseから呼び出し
    //  (CANコールバック→Personalizeの順で呼び出し)
    int onDriverSwitchResponse(const int response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576402

    // CANにドライバ変更停止要求送信を指示
    //  ステートクラス(pSwitchUserWaitIdSwitchReqState)から呼び出し
    static int sendDriverSwitchRequestStopToCan(); // MISRA C++-2008 Rule 9-3-3 CID:5177441

    // ID切替要求をステートに通知
    // Personalize::handleDriverIdSwitchRequestから呼び出し
    int onDriverIdSwitchRequestComplete();

    // CANにID切替応答送信を指示
    //  ステートクラス(pSwitchUserWaitIdSwitchReqState)から呼び出し
    static int sendDriverIdSwitchResponseToCan(); // MISRA C++-2008 Rule 9-3-3 CID:5053674

    // ドライバ変更状態通知受信処理
    bool onDriverSwitchStatus(const int state_type); // MISRA C++-2008 Rule 7-1-1 CID:5619757

    // ドライバ登録(成功・失敗)処理
    //  Personalize::onDriverSwitchResultから呼び出し
    void onDriverSwitchResult(const int result); // MISRA C++-2008 Rule 7-1-1 CID:5576359

    // PersonalizeにSWITCH_USER完了を通知
    void completeSwitchUser(const int result); // MISRA C++-2008 Rule 7-1-1 CID:5576357

    //PsnlSwitchUserIdleStateを返す
    std::shared_ptr<PsnlSwitchUserState> getIdleState();

    //PsnlSwitchUserWaitSwitchResStateを返す
    std::shared_ptr<PsnlSwitchUserState> getWaitSwitchResState();

    //PsnlSwitchUserWaitIdSwitchReqStateを返す
    std::shared_ptr<PsnlSwitchUserState> getWaitIdSwitchReqState();

};
    
}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif ////vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlSwitchUser_H_
