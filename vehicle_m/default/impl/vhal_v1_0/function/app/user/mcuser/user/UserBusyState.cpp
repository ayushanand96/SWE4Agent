/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_UserBusyState"

#include "UserBusyState.h"

#include "User.h"

#include "../../common/HalLog.h"
#include <android-base/format.h>
#include <android-base/result.h>
#include <OemVehicleHalTypes.h>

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

UserBusyState::UserBusyState(User* user)
    :UserState(user)
{
    HALLOGD("#IN");
}

UserBusyState::~UserBusyState()
{
    HALLOGD("#IN");
    return;
}

void UserBusyState::onEntry() const  //MISRA C++-2008 Rule 7-1-2 CID:5053680
{
    HALLOGD("#IN");
}

void UserBusyState::onExit() const  //MISRA C++-2008 Rule 7-1-2 CID:5053475
{
    HALLOGD("#IN");
}

Result<std::unique_ptr<VehiclePropValue>> UserBusyState::onEvent(const VehiclePropValue& propValue) const // MISRA C++-2008 Rule 7-1-2 CID:5053670
{
    HALLOGI("#IN");
    auto response = pUser->setDefaultResponse(propValue);
    
    // Busy状態で受けたイベントはデフォルトレスポンスで返すため状態遷移しない
    
    return response;
}

bool UserBusyState::onNotify(Result<std::unique_ptr<VehiclePropValue>> propValue) const // MISRA C++-2008 Rule 7-1-2 CID:5053669
{
    HALLOGI("#IN");
    // Userに対して、OemVehicleHalUserへのコールバック要求をする
    const bool isSuccessOfCallback = pUser->onSetPropertyFromVehicle(std::move(propValue)); // MISRA C++-2008 Rule 7-1-1 CID:5053407
    pUser->setNextState(pUser->getUserIdleState());
    return isSuccessOfCallback;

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
