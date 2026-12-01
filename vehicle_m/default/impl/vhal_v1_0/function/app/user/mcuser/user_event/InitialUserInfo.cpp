/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_InitUserInfo"

#include <memory>
#include <functional>
#include <OemVehicleHalTypes.h>

#include "InitialUserInfo.h"
#include "../personalize/Personalize.h"

#include <android-base/format.h>
#include <android-base/result.h>
#include "../../common/HalLog.h"


#include "UserHalHelper.h"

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
using namespace android::hardware::automotive::vehicle::fake::user_hal_helper;

constexpr int32_t INITIAL_USER_INFO = static_cast<int32_t>(Aosp_VehicleProperty::INITIAL_USER_INFO);

class InitialUserInfoState;

InitialUserInfo::InitialUserInfo(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback)
    : Event(nullptr,
            nullptr,
            callback,
            Personalize)
{
    HALLOGD("#IN");
    pCurrentState = std::make_shared<InitialUserInfoState>(this);
}

InitialUserInfo::~InitialUserInfo()
{
    HALLOGD("#IN");
    return;
}

Result<std::unique_ptr<VehiclePropValue>> InitialUserInfo::onEvent(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;
    switch(propValue.prop){
        case INITIAL_USER_INFO : // 自コンポーネントのイベントならレスポンス作成
            response = pCurrentState->onEvent(propValue);
            break;
        default :  // それ以外のイベントならエラー
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052809
            return Error(static_cast<int>(StatusCode::INVALID_ARG)) << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052809    
    }
    return response;
}

//デフォルトレスポンス作成
// ベースは以下
// http://10.76.101.42:8080/Honda/xref/pbr-TRI-MS2/android-platform/hardware/interfaces/automotive/vehicle/2.0/default/impl/vhal_v2_0/userhal/FakeUserHal.cpp#135
Result<std::unique_ptr<VehiclePropValue>> InitialUserInfo::setDefaultResponse(const VehiclePropValue& value)
{
    HALLOGD("#IN");
    auto requestId = getRequestId(value);
    VehiclePropValuePool::RecyclableType updatedValue = nullptr;
    
    switch(value.prop){
        case INITIAL_USER_INFO :
            
            if (!requestId.ok()) {
                HALLOGE("Failed to get requestId on set(InitialUserInfo): %s",
                    requestId.error().message().c_str());
                return requestId.error();
            }

            if (value.areaId != 0) {
                HALLOGD("set(InitialUserInfo) called from lshal; storing it: %s", value.toString().c_str());
                mInitialUserResponseFromCmd.reset(new VehiclePropValue(value));
                return {};
            }

            HALLOGD("set(InitialUserInfo) called from Android: %s", value.toString().c_str());
            if (mInitialUserResponseFromCmd != nullptr) {
                HALLOGI("replying InitialUserInfo with lshal value:  %s",
                    mInitialUserResponseFromCmd->toString().c_str());
                return sendUserHalResponse(std::move(mInitialUserResponseFromCmd), *requestId);
            }

            // Returns default response
            // auto updatedValue = user_hal_helper::toVehiclePropValue(InitialUserInfoResponse{
            updatedValue = /*android::hardware::automotive::vehicle::user_hal_helper::**/
            		   toVehiclePropValue(*pPersonalize->getValuePool(), InitialUserInfoResponse{
                .requestId = *requestId,
                .action = InitialUserInfoResponseAction::DEFAULT,
            });
            // HALLOGI("no lshal response; replying with InitialUserInfoResponseAction::DEFAULT: %s",toString(*updatedValue).c_str()**/);
            return std::unique_ptr<VehiclePropValue>(updatedValue.release());
        default :
            const std::string errorMsg = value.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052903
            return Error(static_cast<int>(StatusCode::INVALID_ARG)) << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052903
    }
}

}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
