/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserBusyState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserBusyState_H_

#include <memory>

#include "User.h"
#include "UserState.h"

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
using namespace aidl::android::hardware::automotive::vehicle;

class UserBusyState : public UserState {
public:
    UserBusyState(User* user);
    ~UserBusyState();
    void onEntry() const override; //MISRA C++-2008 Rule 7-1-2 CID:5053680
    void onExit() const override; //MISRA C++-2008 Rule 7-1-2 CID:5053475
    Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) const override; // MISRA C++-2008 Rule 7-1-2 CID:5053670
    bool onNotify(Result<std::unique_ptr<VehiclePropValue>> propValue) const override; // MISRA C++-2008 Rule 7-1-2 CID:5053669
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserBusyState_H_
