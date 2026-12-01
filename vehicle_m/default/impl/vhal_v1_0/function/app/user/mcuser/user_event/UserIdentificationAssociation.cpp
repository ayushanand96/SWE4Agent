/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_UserIdentificationAssociation"

#include <memory>
#include <functional>
#include <string>

#include "UserIdentificationAssociation.h"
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

constexpr int32_t USER_IDENTIFICATION_ASSOCIATION = static_cast<int32_t>(Aosp_VehicleProperty::USER_IDENTIFICATION_ASSOCIATION); 

class UserIdentificationAssociationState;

UserIdentificationAssociation::UserIdentificationAssociation(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback)
    : Event(nullptr,
            nullptr,
            callback,
            Personalize)
{
    HALLOGD("#IN");
    pCurrentState = pUnlinkDataState;
}

UserIdentificationAssociation::~UserIdentificationAssociation()
{
    HALLOGD("#IN");
    return;
}

Result<std::unique_ptr<VehiclePropValue>> UserIdentificationAssociation::onEvent(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;
    switch(propValue.prop){
        case USER_IDENTIFICATION_ASSOCIATION : // 自コンポーネントのイベントならレスポンス作成
            response = pCurrentState->onEvent(propValue);
            break;
        default :  // それ以外のイベントならエラー
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052653
            return Error(static_cast<int>(StatusCode::INVALID_ARG))
                   << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052653
    }

    fixNextState();

    return response;
}

//デフォルトレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> UserIdentificationAssociation::setDefaultResponse(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    auto requestId = getRequestId(propValue);
    if (!requestId.ok()) {
        HALLOGE("Failed to get requestId on set(USER_IDENTIFICATION_ASSOCIATION): %s",
              requestId.error().message().c_str());
        return requestId.error();
    }

    if (propValue.areaId != 0) {
        HALLOGD("set(USER_IDENTIFICATION_ASSOCIATION) called from lshal; storing it: %s",
              propValue.toString().c_str());
        mSetUserIdentificationAssociationResponseFromCmd.reset(new VehiclePropValue(propValue));
        return {};
    }
    HALLOGD("set(USER_IDENTIFICATION_ASSOCIATION) called from Android: %s", propValue.toString().c_str());

    if (mSetUserIdentificationAssociationResponseFromCmd != nullptr) {
        HALLOGI("replying USER_IDENTIFICATION_ASSOCIATION with lshal value:  %s",
              mSetUserIdentificationAssociationResponseFromCmd->toString().c_str());
        // Not moving response so it can be used on GET requests
        auto copy = std::unique_ptr<VehiclePropValue>(
                new VehiclePropValue(*mSetUserIdentificationAssociationResponseFromCmd));
        return sendUserHalResponse(std::move(copy), *requestId);
    }
    // Returns default response
    // TODO(b/159498909): return a response with NOT_ASSOCIATED_ANY_USER for all requested types
    HALLOGE("no lshal response for %s; replying with NOT_AVAILABLE", propValue.toString().c_str());
    return Error(static_cast<int>(StatusCode::NOT_AVAILABLE)) << (errno == 0 ? "not set by lshal" : ""); // MISRA C++-2008 Rule 0-3-2 CID:5052766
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
