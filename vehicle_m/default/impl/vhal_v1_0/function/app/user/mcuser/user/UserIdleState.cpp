/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include "User.h"
#include "UserIdleState.h"
#include "../../common/HalLog.h"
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

UserIdleState::UserIdleState(User* user)
    :UserState(user)
{
    HALLOGD("#IN");
}

UserIdleState::~UserIdleState()
{
    HALLOGD("#IN");
    return;
}

void UserIdleState::onEntry() const  //MISRA C++-2008 Rule 7-1-2 CID:5053680
{
    HALLOGD("#IN");
}

void UserIdleState::onExit() const  //MISRA C++-2008 Rule 7-1-2 CID:5053475
{
    HALLOGD("#IN");
}

Result<std::unique_ptr<VehiclePropValue>> UserIdleState::onEvent(const VehiclePropValue& propValue) const // MISRA C++-2008 Rule 7-1-2 CID:5053670
{
    HALLOGI("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response = pUser->onEvent(propValue);
    
    // エラーなら即座にリターン
    if(!response.ok()){
        HALLOGW("Return ERROR response");
        return response;
    }

    const auto updatedValue = response.value().get(); // MISRA C++-2008 Rule 7-1-1 CID:5177384

    if(updatedValue == nullptr){
        HALLOGI("Response is null");
    }else{
        // CAN通信が成功した時はBusyに状態遷移
        // レスポンスのリクエストID確認して、マイナスの場合(CAN通信成功)は状態遷移する
        if(updatedValue->value.int32Values[0] < 0){ // リクエストIDがマイナスの場合
            HALLOGI("requestId:[%d] is waiting Can response", updatedValue->value.int32Values[0]);
            pUser->setNextState(pUser->getUserBusyState());
        }else{
            // リクエストIDがプラスの場合は状態遷移しない
            HALLOGI("requestId:[%d] is NOT waiting Can response", updatedValue->value.int32Values[0]);
        }
    }
    HALLOGD("#OUT");
    return response;
}

bool UserIdleState::onNotify(const Result<std::unique_ptr<VehiclePropValue>> propValue) const // MISRA C++-2008 Rule 7-1-2 CID:5053669
{
    HALLOGW("#IN Invalid state");
    // Idle状態でコールバックが来ることは想定してない
    //unuse parameter
    (void)propValue;
    // TODO 異常系なので検討
    // tmp エラーを返す
    return false;
}

} // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
