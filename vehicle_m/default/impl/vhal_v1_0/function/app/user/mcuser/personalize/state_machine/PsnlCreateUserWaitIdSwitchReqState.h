#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlCreateUserWaitIdSwitchReqState_H
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlCreateUserWaitIdSwitchReqState_H

#include "PsnlCreateUserState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{

class PsnlCreateUserWaitIdSwitchReqState : public PsnlCreateUserState
{
private:
    /* data */

public:
    PsnlCreateUserWaitIdSwitchReqState(PsnlCreateUser* CreateUser);
    ~PsnlCreateUserWaitIdSwitchReqState();

    void onEntry() const override; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    void onExit() const override; // MISRA C++-2008 Rule 7-1-2 CID:5053475
    
    // ドライバ登録要求送信
    // このステートで処理なし
    int sendCreateUserRequest(const int driverId) const override; // MISRA C++-2008 Rule 7-1-1 CID:5601230, MISRA C++-2008 Rule 7-1-2 CID:5053677

    // ドライバ登録応答受信処理
    // ドライバ登録送信停止要求送信をPsnlCreateUserに指示       
    int onDriverRegisterResponse(const int response_type) const override; // MISRA C++-2008 Rule 7-1-1 CID:5601073, MISRA C++-2008 Rule 7-1-2 CID:5576316

    // ドライバ変更状態通知受信処理
    // このステートで処理なし
    void onDriverRegisterStatus(const int state_type) const override; // MISRA C++-2008 Rule 7-1-1 CID:5601301, MISRA C++-2008 Rule 7-1-2 CID:5576351

    // ドライバ登録結果成功・失敗）受信処理
    void onDriverRegisterResult(const int result) const override; // MISRA C++-2008 Rule 7-1-1 CID:5601352, MISRA C++-2008 Rule 7-1-2 CID:5576451

    // ドライバID切替要求受信処理
    // このステートで処理なし
    int onDriverIdSwitchRequest() const override; // MISRA C++-2008 Rule 7-1-2 CID:5053499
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

#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlCreateUserWaitIdSwitchReqState_H
