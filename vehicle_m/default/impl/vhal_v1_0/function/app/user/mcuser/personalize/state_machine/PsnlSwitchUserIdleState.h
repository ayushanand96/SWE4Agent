#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlSwitchUserIdleState_H
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlSwitchUserIdleState_H

#include "PsnlSwitchUserState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{

class PsnlSwitchUserIdleState : public PsnlSwitchUserState
{
private:
    /* data */

public:
    PsnlSwitchUserIdleState(PsnlSwitchUser* SwitchUser);
    ~PsnlSwitchUserIdleState();

    void onEntry() const override; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    void onExit() const override;  // MISRA C++-2008 Rule 7-1-2 CID:5053475

    // ドライバ変更要求送信
    int sendSwitchUserRequest(const int driverId) const override; // MISRA C++-2008 Rule 7-1-1 CID:5053461 , MISRA C++-2008 Rule 7-1-2 CID:5053408

    // ドライバ変更応答受信処理
    // このステートで処理なし
    int onDriverSwitchResponse(const int response_type) const override; // MISRA C++-2008 Rule 7-1-1 CID:5576304, MISRA C++-2008 Rule 7-1-2 CID:5576324

    // ドライバ切り替え状態通知受信処理
     bool onDriverSwitchStatus(const int state_type) const override; // MISRA C++-2008 Rule 7-1-1 CID:5619758, MISRA C++-2008 Rule 7-1-2 CID:5619763

    // ドライバ変更結果(成功・失敗）受信処理
    void onDriverSwitchResult(const int result) const override; // MISRA C++-2008 Rule 7-1-1 CID:5576303, MISRA C++-2008 Rule 7-1-2 CID:5576386

    // ドライバ切替要求受信処理
    // このステートで処理なし
    int onDriverIdSwitchRequest() const override; // MISRA C++-2008 Rule 7-1-2 CID:5053591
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

#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlSwitchUserIdleState_H
