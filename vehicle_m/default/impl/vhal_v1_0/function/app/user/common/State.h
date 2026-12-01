/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_State_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_State_H_

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

class State{
public:
    State(){};
    virtual  ~State(){};
    virtual void onEntry() const = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    virtual void onExit() const = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053475
};

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_user_common_State_H_