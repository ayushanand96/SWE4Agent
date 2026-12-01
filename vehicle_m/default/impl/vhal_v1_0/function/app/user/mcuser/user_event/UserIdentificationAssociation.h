/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserIdentificationAssociation_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserIdentificationAssociation_H_

#include <memory>
#include <functional>

#include "../user_event/event_state/UserIdentificationAssociationState.h"
#include "../../common/Event.h"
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
using namespace android::hardware;
using namespace aidl::android::hardware::automotive::vehicle;

class UserIdentificationAssociation : public Event<UserIdentificationAssociationState> {
public:
    UserIdentificationAssociation(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback);
    ~UserIdentificationAssociation();
    
    // Userからのイベント受信
    Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) override;

    // デフォルトレスポンス作成
    Result<std::unique_ptr<VehiclePropValue>> setDefaultResponse(const VehiclePropValue& propValue) override;

private:
    std::unique_ptr<VehiclePropValue> mSetUserIdentificationAssociationResponseFromCmd;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_UserIdentificationAssociation_H_
