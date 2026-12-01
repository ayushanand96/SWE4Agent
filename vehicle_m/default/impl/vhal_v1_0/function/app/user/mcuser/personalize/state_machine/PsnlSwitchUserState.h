#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlSwitchUserState_H
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlSwitchUserState_H

#include "../../../common/EventState.h"
// #include "mcuser/personalize/PsnlSwitchUser.h"
// #include "../PsnlSwitchUser.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{

class PsnlSwitchUser;

class PsnlSwitchUserState : public State
{
private:
protected:
    PsnlSwitchUser* pSwitchUser;
public:
    PsnlSwitchUserState(PsnlSwitchUser* SwitchUser)
        : State(),
          pSwitchUser(SwitchUser){
    };

    ~PsnlSwitchUserState(){
    };

    virtual void onEntry() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    virtual void onExit() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053475

    // ドライバ変更要求送信
    virtual int sendSwitchUserRequest(const int driverId) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5601363, MISRA C++-2008 Rule 7-1-2 CID:5053408

    // ドライバ変更応答受信処理
    virtual int onDriverSwitchResponse(const int response_type) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5601115, MISRA C++-2008 Rule 7-1-2 CID:5576324

    // ドライバ切り替え状態通知受信処理
    virtual bool onDriverSwitchStatus(const int state_type) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5619764, MISRA C++-2008 Rule 7-1-2 CID:5619763

    // ドライバ変更結果(成功・失敗）受信処理
    virtual void onDriverSwitchResult(const int result) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5601182, MISRA C++-2008 Rule 7-1-2 CID:5576386

    // ドライバ切替要求受信処理
    virtual int onDriverIdSwitchRequest() const = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053591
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

#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlSwitchUserState_H
