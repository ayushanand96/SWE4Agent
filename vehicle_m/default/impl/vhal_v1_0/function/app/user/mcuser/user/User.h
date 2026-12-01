/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_User_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_User_H_

#include <memory>
#include <functional>

#include "UserState.h"
#include "UserIdleState.h"
#include "UserBusyState.h"

#include "../user_event/InitialUserInfo.h"
#include "../user_event/SwitchUser.h"
#include "../user_event/CreateUser.h"
#include "../user_event/RemoveUser.h"
#include "../user_event/UserIdentificationAssociation.h"
#include "../user_event/VendorProperties.h"
#include "../personalize/Personalize.h"

#include <OemVehicleHalTypes.h>
#include <android-base/format.h>
#include <android-base/result.h>
#include <VehiclePropertyStore.h>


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

class UserState;

class User : public StateContext<UserState>{
public:
    User(VehiclePropertyStore* propStore, std::function<bool(const VehiclePropValue&)> callback);
    virtual ~User();

    // OemVehicleHalUserからのイベント受信
    Result<std::unique_ptr<VehiclePropValue>> onSetProperty(const VehiclePropValue& propValue);

    // イベントコンポーネントに対してのイベント送信 State->Context(User)
    Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue);

    // イベントコンポーネントからのコールバック
    void onNotify(Result<std::unique_ptr<VehiclePropValue>> propValue);

    // Busy状態時にイベントを受けた際のレスポンス作成要求
    Result<std::unique_ptr<VehiclePropValue>> setDefaultResponse(const VehiclePropValue& propValue);

    // OemVehicleHalUserへのコールバック
    bool onSetPropertyFromVehicle(Result<std::unique_ptr<VehiclePropValue>> propValue);

    // プロパティをサポートしているか
    static bool isSupported(const int32_t propId); // MISRA C++-2008 Rule 9-3-3 CID:5053546 MISRA C++-2008 Rule 7-1-1 CID:5053519

    // showDumpHelp

    std::shared_ptr<UserState> getUserIdleState();
    std::shared_ptr<UserState> getUserBusyState();

private:
    std::shared_ptr<UserState> pUserIdleState;
    std::shared_ptr<UserState> pUserBusyState;
    // std::shared_ptr<Personalize> pPersonalize;

    // イベントコンポーネントに渡す自分のコールバック関数
    std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> mUserCallback;

    // OemVehicleHalUserへのコールバック関数
    std::function<bool(const VehiclePropValue&)> mCallback;

    // イベントコンポーネント
    InitialUserInfo mInitialUserInfo;
    CreateUser mCreateUser;
    SwitchUser mSwitchUser;
    RemoveUser mRemoveUser;
    UserIdentificationAssociation mUserIdentificationAssociation;
    VendorProperties mVendorProperties;

    // debug
    VehiclePropertyStore* mPropStore;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_User_H_
