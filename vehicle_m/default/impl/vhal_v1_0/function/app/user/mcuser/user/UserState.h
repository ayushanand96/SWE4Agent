
/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserState_H_

#include "User.h"
#include "../../common/State.h"

#include <OemVehicleHalTypes.h>
#include <android-base/format.h>
#include <android-base/result.h>


namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser {

using android::base::Error;
using android::base::Result;
using android::base::ResultError;
using namespace aidl::android::hardware::automotive::vehicle;

class User;

class UserState : public State {
public:
    UserState(User* user)
        : State(),
          pUser(user) {};
    virtual ~UserState() {};
    virtual void onEntry() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    virtual void onExit() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053475
    virtual Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) const = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053670
    virtual bool onNotify(Result<std::unique_ptr<VehiclePropValue>> propValue) const = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053669

protected:
    User* pUser;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserState_H_
