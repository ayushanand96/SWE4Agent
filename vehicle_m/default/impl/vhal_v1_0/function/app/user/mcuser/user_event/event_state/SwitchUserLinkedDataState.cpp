/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_SwitchUserLinkedDataState"

#include "SwitchUserLinkedDataState.h"
#include "../SwitchUser.h"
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

// SwitchUserのデータリンク状態
SwitchUserLinkedDataState::SwitchUserLinkedDataState(SwitchUser* switchUser)
    : SwitchUserState(switchUser)
{
    HALLOGD("#IN");
}

SwitchUserLinkedDataState::~SwitchUserLinkedDataState()
{
    HALLOGD("#IN");
    return;
}

// 状態入場処理
void SwitchUserLinkedDataState::onEntry() const  //MISRA C++-2008 Rule 7-1-2 CID:5053680
{
    HALLOGD("#IN");
}

// 状態退場処理
void SwitchUserLinkedDataState::onExit() const  //MISRA C++-2008 Rule 7-1-2 CID:5053475
{
    HALLOGD("#IN");
}

// SwitchUser受信
Result<std::unique_ptr<VehiclePropValue>> SwitchUserLinkedDataState::onEvent(const VehiclePropValue& propValue) const  //MISRA C++-2008 Rule 7-1-2 CID:5053666
{
    HALLOGI("#IN");
    // CAN通信要求
    const int canResponse = mSwitchUser->setProperty(propValue); // MISRA C++-2008 Rule 7-1-1 CID:5053402

    //  CAN通信結果でレスポンス作成
    auto response = mSwitchUser->setResponse(canResponse, propValue);

    return response;
}

// 紐づけ情報セット受信
Result<std::unique_ptr<VehiclePropValue>> SwitchUserLinkedDataState::onLink(const VehiclePropValue& propValue) const
{
   HALLOGD("#IN");
        if(!isLinkedIdData(propValue)){
            // データ未リンク状態なので状態遷移
            mSwitchUser->setNextState(mSwitchUser->getUnlinkDataState());
            HALLOGW("change UnlinkData State");
        }
    return {};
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
