#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlCreateUserState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlCreateUserState_H_

#include "../../../common/EventState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{

class PsnlCreateUser;

class PsnlCreateUserState : public State
{
private:
protected:
    PsnlCreateUser* pCreateUser;
public:
    // Constructor
    PsnlCreateUserState(PsnlCreateUser* CreateUser)
        : State(),
          pCreateUser(CreateUser){};

    // Destructor
    ~PsnlCreateUserState(){};

    virtual void onEntry() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    
    virtual void onExit() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053475

    // ドライバ登録要求送信
    virtual int sendCreateUserRequest(const int driverId) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5601381, 5601230, MISRA C++-2008 Rule 7-1-2 CID:5053677

    // ドライバ登録応答受信処理
    virtual int onDriverRegisterResponse(const int response_type) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5601279, 5601073, MISRA C++-2008 Rule 7-1-2 CID:5576316

    // ドライバ登録状態通知受信処理
    virtual void onDriverRegisterStatus(const int state_type) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5601301, MISRA C++-2008 Rule 7-1-2 CID:5576351

    // ドライバ登録結果(成功・失敗）受信処理
    virtual void onDriverRegisterResult(const int result) const = 0; // MISRA C++-2008 Rule 7-1-1 CID:5601352, MISRA C++-2008 Rule 7-1-2 CID:5576451
    
    // ドライバ切替要求受信処理
    virtual int onDriverIdSwitchRequest() const = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053499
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

#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_state_machine_PsnlCreateUserState_H_
