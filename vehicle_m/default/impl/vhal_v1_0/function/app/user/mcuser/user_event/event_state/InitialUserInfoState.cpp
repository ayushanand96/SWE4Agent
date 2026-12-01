/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_InitialUserInfoState"

#include "InitialUserInfoState.h"
#include "../InitialUserInfo.h"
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

// InitialUserInfoのデータリンク状態
InitialUserInfoState::InitialUserInfoState(InitialUserInfo* initialUserInfo)
    : EventState(),
      mInitialUserInfo(initialUserInfo)
{
    HALLOGD("#IN");
}

InitialUserInfoState::~InitialUserInfoState()
{
    HALLOGD("#IN");
    return;
}

// 状態入場処理
void InitialUserInfoState::onEntry() const  //MISRA C++-2008 Rule 7-1-2 CID:5053680
{
    HALLOGD("#IN");
}

// 状態退場処理
void InitialUserInfoState::onExit() const  //MISRA C++-2008 Rule 7-1-2 CID:5053475
{
    HALLOGD("#IN");
}


// InitialUserInfo受信
Result<std::unique_ptr<VehiclePropValue>> InitialUserInfoState::onEvent(const VehiclePropValue& propValue) const  //MISRA C++-2008 Rule 7-1-2 CID:5053666
{
    HALLOGD("#IN");
    // InitialUserInfoStateはCAN通信しないのでCAN通信要求しない。

    //  なのでデフォルトレスポンス作成
    auto response = mInitialUserInfo->setDefaultResponse(propValue);
    return response;
}

// Result<std::unique_ptr<VehiclePropValue>> InitialUserInfoState::onLink(const VehiclePropValue& propValue)
// {
//     // onLink通知は来ない
//     HALLOGD("#IN");
//     // デフォルトレスポンス作成
//     auto response = mInitialUserInfo->setDefaultResponse(propValue);

//     //すでにデータリンク状態なので状態遷移しない
//     return response;
// }

}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
