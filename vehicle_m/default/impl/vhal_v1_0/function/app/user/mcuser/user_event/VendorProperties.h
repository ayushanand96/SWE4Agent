/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_VendorProperties_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_VendorProperties_H_

#include <memory>
#include <functional>

#include "event_state/VendorPropertiesState.h"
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

class VendorProperties : public Event<VendorPropertiesState> {
public:
    VendorProperties(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback, VehiclePropertyStore* propStore);
    ~VendorProperties();
    
    // Userからのイベント受信
    Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) override;

    // Userへのコールバック関数
    void onNotify(int canResponse[CALLBACK_ARRAY_SIZE]);
    void onPersistantNotify(const std::vector<int>& canResponse, const int32_t propID);

    //CAN通信要求
    int setProperty(const VehiclePropValue& propValue);

    // レスポンス作成
    Result<std::unique_ptr<VehiclePropValue>> setResponse(const int canResponse, const VehiclePropValue& propValue); // MISRA C++-2008 Rule 7-1-1 CID:5177442

    // コールバックレスポンス作成
    static Result<std::unique_ptr<VehiclePropValue>> setCallbackResponse(int callbackFromCan[CALLBACK_ARRAY_SIZE]); // MISRA C++-2008 Rule 9-3-3 CID:5177519
    static Result<std::unique_ptr<VehiclePropValue>> createVehiclePropValue(const std::vector<int>& canResponse, const int32_t propID);

    // デフォルトレスポンス作成
    Result<std::unique_ptr<VehiclePropValue>> setDefaultResponse(const VehiclePropValue& propValue) override;

private:

    // LINK_FIXEDのレスポンス作成
    static Result<std::unique_ptr<VehiclePropValue>> setLinkFixedResponse(const VehiclePropValue& propValue); // MISRA C++-2008 Rule 9-3-3 CID:5177455

    // LINK_IDのレスポンス作成
    static Result<std::unique_ptr<VehiclePropValue>> setLinkIdResponse(const VehiclePropValue& propValue); // MISRA C++-2008 Rule 9-3-3 CID:5177494

    // CURRENT_IDのレスポンス作成
    // MISRA C++-2008 Rule 7-1-1 CID:5177491
    Result<std::unique_ptr<VehiclePropValue>> setCurrentIdResponse(const VehiclePropValue& propValue, const int canResponse); // MISRA C++-2008 Rule 7-1-1 CID:5177491

    // PropStore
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_VendorProperties_H_
