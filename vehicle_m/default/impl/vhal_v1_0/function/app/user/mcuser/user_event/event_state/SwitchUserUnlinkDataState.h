/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include <memory>
#include <OemVehicleHalTypes.h>

#include "SwitchUserState.h"

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_SwitchUserUnlinkDataState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_use_mcuser_SwitchUserUnlinkDataState_H_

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

class SwitchUserUnlinkDataState : public SwitchUserState{
public:
    SwitchUserUnlinkDataState(SwitchUser* switchUser);
    virtual  ~SwitchUserUnlinkDataState();
    void onEntry() const override; //MISRA C++-2008 Rule 7-1-2 CID:5053680
    void onExit() const override; //MISRA C++-2008 Rule 7-1-2 CID:5053475
    Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) const override; //MISRA C++-2008 Rule 7-1-2 CID:5053666
    Result<std::unique_ptr<VehiclePropValue>> onLink(const VehiclePropValue& propValue) const override;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_SwitchUserUnlinkDataState_H_
