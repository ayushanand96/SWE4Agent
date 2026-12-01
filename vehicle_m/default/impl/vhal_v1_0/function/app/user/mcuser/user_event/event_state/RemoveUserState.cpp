/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_RemoveUserState"

#include "RemoveUserState.h"
#include "../RemoveUser.h"
#include "../../../common/HalLog.h"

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

// RemoveUserのデータリンク状態
RemoveUserState::RemoveUserState(RemoveUser* removeUser)
    : EventState(),
      mRemoveUser(removeUser)
{
    HALLOGD("#IN");
}

RemoveUserState::~RemoveUserState()
{
    HALLOGD("#IN");
    return;
}

// 状態入場処理
void RemoveUserState::onEntry() const  //MISRA C++-2008 Rule 7-1-2 CID:5053680
{
    HALLOGD("#IN");
}

// 状態退場処理
void RemoveUserState::onExit() const  //MISRA C++-2008 Rule 7-1-2 CID:5053475
{
    HALLOGD("#IN");
}


// RemoveUser受信
Result<std::unique_ptr<VehiclePropValue>> RemoveUserState::onEvent(const VehiclePropValue& propValue) const  //MISRA C++-2008 Rule 7-1-2 CID:5053666
{
    HALLOGD("#IN");
    // RemoveUserStateはCAN通信しないのでCAN通信要求しない。

    //  なのでデフォルトレスポンス作成
    auto response = mRemoveUser->setDefaultResponse(propValue);
    return response;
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
