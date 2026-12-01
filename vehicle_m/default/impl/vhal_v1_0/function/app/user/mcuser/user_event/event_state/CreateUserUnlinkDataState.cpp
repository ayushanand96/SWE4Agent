/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_CreateUserUnlinkDataState"

#include "CreateUserUnlinkDataState.h"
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

// USER_CREATEのデータ未リンク状態
CreateUserUnlinkDataState::CreateUserUnlinkDataState(CreateUser* createUser)
    : CreateUserState(createUser)
{
    HALLOGD("#IN");
}

CreateUserUnlinkDataState::~CreateUserUnlinkDataState()
{
    HALLOGD("#IN");
    return;
}

// 状態入場処理
void CreateUserUnlinkDataState::onEntry() const{ //MISRA C++-2008 Rule 7-1-2 CID:5053680
    HALLOGD("#IN");
}

// 状態退場処理
void CreateUserUnlinkDataState::onExit() const{  //MISRA C++-2008 Rule 7-1-2 CID:5053475
    HALLOGD("#IN");
}

// CreateUser受信
Result<std::unique_ptr<VehiclePropValue>> CreateUserUnlinkDataState::onEvent(const VehiclePropValue& propValue) const  //MISRA C++-2008 Rule 7-1-2 CID:5053666
{
    HALLOGI("#IN");
    //  データ未リンクなのでデフォルトレスポンス作成
    auto response = mCreateUser->setDefaultResponse(propValue);
    return response;
}

// 紐づけ情報セット受信
Result<std::unique_ptr<VehiclePropValue>> CreateUserUnlinkDataState::onLink(const VehiclePropValue& propValue) const
{
    HALLOGD("#IN");
        if(isLinkedIdData(propValue)){
            // データリンク状態なので状態遷移
            mCreateUser->setNextState(mCreateUser->getLinkedDataState());
            HALLOGI("change LinkData State");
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
