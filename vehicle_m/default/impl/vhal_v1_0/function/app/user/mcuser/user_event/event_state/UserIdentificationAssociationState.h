/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include <OemVehicleHalTypes.h>
#include "../../../common/EventState.h"
// #include "../UserIdentificationAssociation.h"

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserIdentificationAssociationState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserIdentificationAssociationState_H_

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

class UserIdentificationAssociation;

class UserIdentificationAssociationState : public EventState{
public:
    UserIdentificationAssociationState(UserIdentificationAssociation* userIdentificationAssociation);
    ~UserIdentificationAssociationState();

    virtual void onEntry() const override; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    virtual void onExit() const override; // MISRA C++-2008 Rule 7-1-2 CID:5053475

    // イベント受信
    virtual Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) const override; // MISRA C++-2008 Rule 7-1-2 CID:5053666

    // // 紐づけ情報セット受信
    // virtual Result<std::unique_ptr<VehiclePropValue>> onLink(const VehiclePropValue& propValue);

private: // MISRA C++-2008 Rule 11-0-1 CID:5052698
    UserIdentificationAssociation* mUserIdentificationAssociation;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserIdentificationAssociationState_H_
