#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlCreateUser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlCreateUser_H_

#include "../../common/StateContext.h"
#include "../../mcuser/personalize/state_machine/PsnlCreateUserState.h"
#include "../../mcuser/personalize/state_machine/PsnlCreateUserIdleState.h"
#include "../../mcuser/personalize/state_machine/PsnlCreateUserWaitCreateResState.h"
#include "../../mcuser/personalize/state_machine/PsnlCreateUserWaitIdSwitchReqState.h"
#include "../../mcuser/personalize/state_machine/PsnlCreateUserWaitCompleteNotifyState.h"



#include <functional>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser {

class PsnlCreateUserState;
class PsnlCreateUserIdleState;
class PsnlCreateUserWaitCreateResState;
class PsnlCreateUserWaitIdSwitchReqState;
class PsnlCreateUserWaitCompleteNotifyState;


/**
 * @brief PsnlCreateUser class
 */
class PsnlCreateUser : public StateContext<PsnlCreateUserState>
{
private:
    // Idle～ドライバ登録要求送信までのステートクラス
    std::shared_ptr<PsnlCreateUserState> pCreateUserIdleState;
    // ドライバ登録応答受信～ドライバ登録要求停止送信までのステートクラス
    std::shared_ptr<PsnlCreateUserState> pCreateUserWaitCreateResState;
    // Id切替要求受信～Id切替応答送信までのステートクラス
    std::shared_ptr<PsnlCreateUserState> pCreateUserWaitIdSwitchReqState;
    // ドライバ登録状態通知受信～PersonalizeHal_PersonalizeへのCAN通信結果コールバック実施までのステートクラス
    std::shared_ptr<PsnlCreateUserState> pCreateUserWaitCompleteNotifyState;

    //Personalizeから受けたのコールバック
    std::function<void(int, int)> mCreateUserCallback;

    //現在選択ID
    int mCurrentDriverId; // MISRA C++-2008 Rule 11-0-1 CID:5052740
public:
    PsnlCreateUser();
    ~PsnlCreateUser();
    
    /// CreateUser処理

    // ステートにドライバ登録要求送信を指示
    //  Personalize::onEventからCREATE_USER処理時に呼び出し
    int sendCreateUserRequest(const int driverId, const std::function<void(int, int)> callback); // MISRA C++-2008 Rule 7-1-1 CID:5053615 5053431

    // CANにドライバ登録要求送信を指示
    //  ステートクラス(pCreateUserIdleState)から呼び出し
    static int sendDriverRegisterRequestToCan(const int driverId); //  MISRA C++-2008 Rule 9-3-3 CID:5053481 MISRA C++-2008 Rule 7-1-1 CID:5053533

    // ドライバ登録停止応答をステートに通知
    //  Personalize::onDriverRegisterResponseから呼び出し
    //  (CANコールバック→Personalizeの順で呼び出し)
    int onDriverRegisterResponse(const int response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576387
    
    // CANにドライバ登録停止要求送信を指示
    //  ステートクラス(pCreateUserWaitIdSwitchReqState)から呼び出し
    static int sendDriverRegisterRequestStopToCan(); // MISRA C++-2008 Rule 9-3-3 CID:5053550
    
    // 現在選択ID受信処理
    //  ステートには渡さず現在選択IDをPsnlCreateUser保持
    void onReceiveCurrentDriverId(const int driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053652
    
    // ID切替要求をステートに通知
    //  Personalize::onDriverIdSwitchRequestから呼び出し
    int onDriverIdSwitchRequestComplete();
    
    // CANにID切替応答送信を指示
    //  ステートクラス(pCreateUserWaitIdSwitchReqState)から呼び出し
    static int sendDriverIdSwitchResponseToCan(); // MISRA C++-2008 Rule 9-3-3 CID:5053427

    // ドライバ変更状態通知受信処理
    void onDriverRegisterStatus(const int state_type); // MISRA C++-2008 Rule 7-1-1 CID:5576447
    
    // ドライバ登録(成功・失敗)処理
    //  Personalize::onDriverRegisterResultから呼び出し
    void onDriverRegisterResult(const int result); // MISRA C++-2008 Rule 7-1-1 CID:5576368
    
    // PersonalizeにCREATE_USER完了を通知
    int completeCreateUser(const int result); // MISRA C++-2008 Rule 7-1-1 CID:5576445

    //PsnlCreateUserIdleStateを返す
    std::shared_ptr<PsnlCreateUserState> getIdleState();

    //PsnlCreateUserWaitCreateResStateを返す
    std::shared_ptr<PsnlCreateUserState> getWaitCreateResState();

    //PsnlCreateUserWaitIdSwitchReqStateを返す
    std::shared_ptr<PsnlCreateUserState> getWaitIdSwitchReqState();
    
    //PsnlCreateUserWaitCompleteNotifyStateを返す
    std::shared_ptr<PsnlCreateUserState> getWaitCompleteNotifyState();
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

#endif ////vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlCreateUser_H_
