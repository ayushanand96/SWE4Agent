/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_CreateUserLinkedDataState"

#include "CreateUserLinkedDataState.h"
#include "../CreateUser.h"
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

// CreateUserのデータリンク状態
CreateUserLinkedDataState::CreateUserLinkedDataState(CreateUser* createUser)
    : CreateUserState(createUser)
{
    HALLOGD("#IN");
}

CreateUserLinkedDataState::~CreateUserLinkedDataState()
{
    HALLOGD("#IN");
    return;
}

// 状態入場処理
void CreateUserLinkedDataState::onEntry() const{ //MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

// 状態退場処理
void CreateUserLinkedDataState::onExit() const{  //MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

// CreateUser受信
Result<std::unique_ptr<VehiclePropValue>> CreateUserLinkedDataState::onEvent(const VehiclePropValue& propValue) const  //MISRA C++-2008 Rule 7-1-2 CID:5053666
{
    HALLOGI("#IN");
    const int32_t userFlag = propValue.value.int32Values[2]; // MISRA C++-2008 Rule 7-1-1 CID:5205806
    // Guestユーザの判別
    if((static_cast<std::uint32_t>(userFlag) & static_cast<std::uint32_t>(toInt(UserInfo::USER_FLAG_GUEST))) != 0U){ // MISRA C++-2008 Rule 5-0-13 CID:5205593 MISRA C++-2008 Rule 5-0-21 CID:5728375 5728357
        // Guestユーザの場合は、デフォルトレスポンスを返す
        return mCreateUser->setDefaultResponse(propValue);
    } 
    // CAN通信要求
    const int canResponse = mCreateUser->setProperty(propValue); // MISRA C++-2008 Rule 7-1-1 CID:5053581

    //  CAN通信結果でレスポンス作成
    return mCreateUser->setResponse(canResponse, propValue);


}

// 紐づけ情報セット受信
Result<std::unique_ptr<VehiclePropValue>> CreateUserLinkedDataState::onLink(const VehiclePropValue& propValue) const
{
    HALLOGD("#IN");
        if(!isLinkedIdData(propValue)){
            // データ未リンク状態なので状態遷移
            mCreateUser->setNextState(mCreateUser->getUnlinkDataState());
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
