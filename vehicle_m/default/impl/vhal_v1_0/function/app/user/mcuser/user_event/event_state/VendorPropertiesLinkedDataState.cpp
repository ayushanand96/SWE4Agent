/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_VendorPropertiesLinkedDataState"

#include "VendorPropertiesLinkedDataState.h"
#include "../VendorProperties.h"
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

// VendorPropertiesのデータリンク状態
VendorPropertiesLinkedDataState::VendorPropertiesLinkedDataState(VendorProperties* VendorProperties)
    : VendorPropertiesState(VendorProperties)
{
    HALLOGD("#IN");
}

VendorPropertiesLinkedDataState::~VendorPropertiesLinkedDataState()
{
    HALLOGD("#IN");
    return;
}

// 状態入場処理
void VendorPropertiesLinkedDataState::onEntry() const  //MISRA C++-2008 Rule 7-1-2 CID:5053680
{
    HALLOGD("#IN");
}

// 状態退場処理
void VendorPropertiesLinkedDataState::onExit() const  //MISRA C++-2008 Rule 7-1-2 CID:5053475
{
    HALLOGD("#IN");
}

// VendorProperties受信
Result<std::unique_ptr<VehiclePropValue>> VendorPropertiesLinkedDataState::onEvent(const VehiclePropValue& propValue) const  //MISRA C++-2008 Rule 7-1-2 CID:5053666
{
    HALLOGI("#IN");
    int canResponse = 1;
    // CAN通信要求
    constexpr int32_t VENDOR_REQUIRED_CARUSR_CURRENT_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_CURRENT_ID); //MISRA C++-2008 Rule 3-4-1 CID:5727058

    if(propValue.prop == VENDOR_REQUIRED_CARUSR_CURRENT_ID){
        canResponse = mVendorProperties->setProperty(propValue); // 0:CAN通信成功　1:CAN通信失敗
    }
    //  CAN通信結果でレスポンス作成
    auto response = mVendorProperties->setResponse(canResponse, propValue);

    return response;
}

// 紐づけ情報セット受信
Result<std::unique_ptr<VehiclePropValue>> VendorPropertiesLinkedDataState::onLink(const VehiclePropValue& propValue) const
{
   HALLOGD("#IN");
        if(!isLinkedIdData(propValue)){
            // データ未リンク状態なので状態遷移
            mVendorProperties->setNextState(mVendorProperties->getUnlinkDataState());
            HALLOGW("change UnlinkData State");
        }
    return mVendorProperties->setResponse(-1, propValue);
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
