/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include <OemVehicleHalTypes.h>
#include <android-base/format.h>
#include <android-base/result.h>


#include "../../../common/EventState.h"


#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_VendorPropertiesState_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_VendorPropertiesState_H_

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

class VendorProperties;

class VendorPropertiesState : public EventState{
public:
    VendorPropertiesState(VendorProperties* VendorProperties)
        : EventState(),
          mVendorProperties(VendorProperties){};
    virtual  ~VendorPropertiesState(){};
    
    virtual void onEntry() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053680
    virtual void onExit() const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053475

    // イベント受信
    virtual Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) const override = 0; // MISRA C++-2008 Rule 7-1-2 CID:5053666

    // 紐づけ情報セット受信
    virtual Result<std::unique_ptr<VehiclePropValue>> onLink(const VehiclePropValue& propValue) const = 0;

protected:
    VendorProperties* mVendorProperties;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_VendorPropertiesState_H_
