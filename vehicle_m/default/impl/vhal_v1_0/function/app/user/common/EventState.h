/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include "State.h"

#include <OemVehicleHalTypes.h>
#include <android-base/format.h>
#include <android-base/result.h>
#include "HalLog.h"

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_EventState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_EventState_H_

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

using android::base::Error;
using android::base::Result;
using namespace aidl::android::hardware::automotive::vehicle;


constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_FIXED = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_FIXED);

class EventState : public State{
public:
    EventState():State(){};
    virtual  ~EventState(){};
    virtual void onEntry() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    virtual void onExit() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053475
    virtual Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) const = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053666

    // データリンク状態確認
    virtual bool isLinkedIdData(const VehiclePropValue& propValue) const { // MISRA C++-2008 Rule 7-1-2 CID:5053539
        bool isLinked = false;
        if(propValue.prop == VENDOR_REQUIRED_CARUSR_LINK_FIXED){
            HALLOGD("#IN");
            if(propValue.value.int32Values[0] == 0){
                HALLOGD("ID is Unlinked");
                isLinked = false;
            }else{
                HALLOGD("ID is Linked");
                isLinked = true;
            }
        }
        return isLinked;
    };
};

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_user_common_EventState_H_