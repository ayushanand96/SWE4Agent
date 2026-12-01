/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_SwitchUser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_SwitchUser_H_

#include <memory>
#include <functional>

#include "event_state/SwitchUserState.h"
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

class SwitchUser : public Event<SwitchUserState> {
public:
    SwitchUser(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback);
    ~SwitchUser();
    
    // Userからのイベント受信
    Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) override;

    // Userへのコールバック関数
    void onNotify(int canResponse[CALLBACK_ARRAY_SIZE]);

    //CAN通信要求
    int setProperty(const VehiclePropValue& propValue);

    // レスポンス作成
    Result<std::unique_ptr<VehiclePropValue>> setResponse(const int canResponse, const VehiclePropValue& propValue);

    // コールバックレスポンス作成
    Result<std::unique_ptr<VehiclePropValue>> setCallbackResponse(int callbackFromCan[CALLBACK_ARRAY_SIZE]);

    // デフォルトレスポンス作成
    Result<std::unique_ptr<VehiclePropValue>> setDefaultResponse(const VehiclePropValue& propValue) override;

    // VehiclePropValueからメッセージタイプ取得
    static Result<SwitchUserMessageType> getSwitchUserMessageType(const VehiclePropValue& value); // MISRA C++-2008 Rule 9-3-3 CID:5053592

private:
    static constexpr int32_t PROPERTY_VALUE_SWITCH_USER = static_cast<int32_t>(Aosp_VehicleProperty::SWITCH_USER); // MISRA C++-2008 Rule 2-10-4 CID:5052963

    std::unique_ptr<VehiclePropValue> mSwitchUserResponseFromCmd;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_SwitchUser_H_
