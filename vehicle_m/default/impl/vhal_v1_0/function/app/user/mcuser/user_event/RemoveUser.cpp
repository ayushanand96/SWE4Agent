/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_RemoveUser"

#include <memory>
#include <functional>
#include <string>

#include "RemoveUser.h"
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

constexpr int32_t REMOVE_USER = static_cast<int32_t>(Aosp_VehicleProperty::REMOVE_USER);

class RemoveUserState;

RemoveUser::RemoveUser(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback)
    : Event(nullptr,
            nullptr,
            callback,
            Personalize)
{
    HALLOGD("#IN");
    pCurrentState = std::make_shared<RemoveUserState>(this);
}

RemoveUser::~RemoveUser()
{
    return;
}

Result<std::unique_ptr<VehiclePropValue>> RemoveUser::onEvent(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;
    switch(propValue.prop){
        case REMOVE_USER : // 自コンポーネントのイベントならレスポンス作成
            response = pCurrentState->onEvent(propValue);
            break;
        default :  // それ以外のイベントならエラー
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052790
            return Error(static_cast<int>(StatusCode::INVALID_ARG))
                   << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052790
    }
    return response;
}

//デフォルトレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> RemoveUser::setDefaultResponse(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");

    switch(propValue.prop){
        case REMOVE_USER : 
            return {};
        default :
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052799
            return Error(static_cast<int>(StatusCode::INVALID_ARG))
                   << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052799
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
