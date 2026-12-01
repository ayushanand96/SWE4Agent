/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_VendorProperties"

#include <memory>
#include <functional>
#include <string>

#include "VendorProperties.h"
#include "event_state/VendorPropertiesUnlinkDataState.h"
#include "event_state/VendorPropertiesLinkedDataState.h"
#include "../personalize/Personalize.h"
#include <android-base/format.h>
#include <android-base/result.h>
#include <utils/SystemClock.h>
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
using namespace android::hardware::automotive::vehicle::fake::user_hal_helper;

constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_FIXED = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_FIXED);
constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_ID);
constexpr int32_t VENDOR_REQUIRED_CARUSR_CURRENT_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_CURRENT_ID);

class VendorPropertiesState;

VendorProperties::VendorProperties(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback, VehiclePropertyStore* propStore)
    : Event(std::make_shared<VendorPropertiesUnlinkDataState>(this),
            std::make_shared<VendorPropertiesLinkedDataState>(this),
            callback,
            Personalize),
      mPropStore(propStore)
{
    HALLOGD("#IN");
    pCurrentState = pUnlinkDataState;
    const std::function<void(const std::vector<int>&, const int32_t)> localcallback = std::bind(&VendorProperties::onPersistantNotify, this, std::placeholders::_1, std::placeholders::_2);
    pPersonalize->setPersistantCallback(localcallback);
}

VendorProperties::~VendorProperties()
{
    HALLOGD("#IN");
    return;
}

Result<std::unique_ptr<VehiclePropValue>> VendorProperties::onEvent(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;
    
    switch(propValue.prop){
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED : // 紐づけセットなら状態遷移させる
            HALLOGD("VENDOR_REQUIRED_CARUSR_LINK_FIXED #IN");
            response = pCurrentState->onLink(propValue);
            break;
        case VENDOR_REQUIRED_CARUSR_LINK_ID : // 自コンポーネントのイベントならレスポンス作成
            HALLOGD("VENDOR_REQUIRED_CARUSR_LINK_ID #IN");
            response = pCurrentState->onEvent(propValue);
            break;
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID :
            HALLOGD("VENDOR_REQUIRED_CARUSR_CURRENT_ID #IN");
            response = pCurrentState->onEvent(propValue);
            break;
        default :  // それ以外のイベントならエラー
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5176992
            return Error(static_cast<int>(StatusCode::INVALID_ARG))
                   << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5176992
    }

    fixNextState();
    return response;
}

//CANからのコールバック
void VendorProperties::onNotify(int canResponse[CALLBACK_ARRAY_SIZE])
{
    HALLOGI("#IN");

    // CANの非同期通信結果を受け取り、コールバックレスポンスを作成
    Result<std::unique_ptr<VehiclePropValue>> propValue = setCallbackResponse(canResponse);

    // コンストラクタで設定されたUserのコールバック関数を使用して、Userへコールバックする
    // VendorPropertiesイベントのレスポンスコールバック
    mCallback(std::move(propValue));

    // TODO CURRENT_IDの更新コールバック 
}

void VendorProperties::onPersistantNotify(const std::vector<int>& canResponse, const int32_t propID)
{
    Result<std::unique_ptr<VehiclePropValue>> propValue = createVehiclePropValue(canResponse, propID);
    mCallback(std::move(propValue));
}

// CAN通信要求
int VendorProperties::setProperty(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    (void)propValue;
    const std::function<void(int[CALLBACK_ARRAY_SIZE])> callback = std::bind(&VendorProperties::onNotify, this, std::placeholders::_1); // MISRA C++-2008 Rule 7-1-1 CID：5177359
    return pPersonalize->onEvent(propValue, callback); 
}

// リンク時の処理
// レスポンス作成
Result<std::unique_ptr<VehiclePropValue>> VendorProperties::setResponse(const int canResponse, const VehiclePropValue& propValue) // MISRA C++-2008 Rule 7-1-1 CID：5177442
{
    HALLOGD("#IN");

    switch(propValue.prop){
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED :
            // リンク→未リンクへの状態遷移は起こりえない
            return setLinkFixedResponse(propValue);
        case VENDOR_REQUIRED_CARUSR_LINK_ID :
            return setLinkIdResponse(propValue);
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID :
            return setCurrentIdResponse(propValue, canResponse);
        default:
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5177082
            return Error(static_cast<int>(StatusCode::INVALID_ARG))
                << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5177082
    }
}

// コールバックレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> VendorProperties::setCallbackResponse(int callbackFromCan[CALLBACK_ARRAY_SIZE])
{
    HALLOGD("#IN");
    auto updatePropValue = std::unique_ptr<VehiclePropValue>(new VehiclePropValue());
    updatePropValue->value.int32Values.resize(1U); // MISRA C++-2008 Rule 5-0-4 CID:5177142

    // propID
    updatePropValue->prop = static_cast<int32_t>(VENDOR_REQUIRED_CARUSR_CURRENT_ID);

    // timestamp
    const int64_t temp_timestamp = android::elapsedRealtimeNano(); // MISRA C++-2008 Rule 7-1-1 CID：5177416
    updatePropValue->timestamp = temp_timestamp;

    // int32Values
    if(callbackFromCan[1] == 0){
        HALLOGI("CAN communication success");
        updatePropValue->value.int32Values[0] = callbackFromCan[0];
    } else {
        HALLOGE("CAN communication failure");
        // 失敗した場合は、切り替え前の値を返す。
        updatePropValue->value.int32Values[0] = callbackFromCan[2];
    }

    HALLOGD("#OUT");
    return updatePropValue;

}

Result<std::unique_ptr<VehiclePropValue>> VendorProperties::createVehiclePropValue(const std::vector<int>& canResponse, const int32_t propID)
{
    HALLOGD("#IN");
    auto vehicleProp = std::make_unique<VehiclePropValue>();
    vehicleProp->value.int32Values.resize(canResponse.size());
    vehicleProp->prop = propID;
    const int64_t temp_timestamp = android::elapsedRealtimeNano();
    vehicleProp->timestamp = temp_timestamp;
    for (size_t i = static_cast<size_t>(0); i < canResponse.size(); ++i) {
         vehicleProp->value.int32Values[i] = canResponse[i];
    }
    HALLOGD("#OUT");
    return vehicleProp;
}

// 未リンク状態の処理
//デフォルトレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> VendorProperties::setDefaultResponse(const VehiclePropValue& value)
{
    HALLOGD("#IN");
    const std::string errorMsg = value.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5177081
    switch(value.prop){
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED :
            return setLinkFixedResponse(value);
        case VENDOR_REQUIRED_CARUSR_LINK_ID :
            return setLinkIdResponse(value);
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID :
            // 未リンクの時にCURRENT_IDは処理できないためエラー
            return Error(static_cast<int>(StatusCode::NOT_AVAILABLE)) << "CAN is Unlink: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5177081
        default :
            return Error(static_cast<int>(StatusCode::INVALID_ARG)) << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5177081
    }

    HALLOGD("#OUT");
}

// LINK_FIXEDのレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> VendorProperties::setLinkFixedResponse(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    auto updatePropValue = std::unique_ptr<VehiclePropValue>(new VehiclePropValue());
    updatePropValue->value.int32Values.resize(1U); // MISRA C++-2008 Rule 5-0-4 CID:5177182

    // propID
    updatePropValue->prop = static_cast<int32_t>(VENDOR_REQUIRED_CARUSR_LINK_FIXED);

    // timestamp
    const int64_t temp_timestamp = android::elapsedRealtimeNano(); // MISRA C++-2008 Rule 7-1-1 CID：5177500
    updatePropValue->timestamp = temp_timestamp;

    // int32Values
    updatePropValue->value.int32Values[0] = propValue.value.int32Values[0];

    //debug
    if(updatePropValue->value.int32Values[0] == 0){
        HALLOGW("VENDOR_REQUIRED_CARUSR_LINK_FIXED.int32values[0]:%d Changed unlink state", updatePropValue->value.int32Values[0]);
    } else {
        HALLOGI("VENDOR_REQUIRED_CARUSR_LINK_FIXED.int32values[0]:%d Changed linked state", updatePropValue->value.int32Values[0]);
    }

    HALLOGD("#OUT");
    return updatePropValue;
}

// LINK_IDのレスポンス作成
// 未リンク/リンク状態かかわらず成功レスポンス返却
Result<std::unique_ptr<VehiclePropValue>> VendorProperties::setLinkIdResponse(const VehiclePropValue& propValue)
{
    HALLOGI("#IN");
    
    auto updatePropValue = std::unique_ptr<VehiclePropValue>(new VehiclePropValue());
    updatePropValue->value.int32Values.resize(7U); // MISRA C++-2008 Rule 5-0-4 CID:5177231

    // propID
    updatePropValue->prop = static_cast<int32_t>(VENDOR_REQUIRED_CARUSR_LINK_ID);

    // timestamp
    const int64_t temp_timestamp = android::elapsedRealtimeNano(); // MISRA C++-2008 Rule 7-1-1 CID：5177524
    updatePropValue->timestamp = temp_timestamp;

    // int32Values
    for(int userNum = 0; userNum < 7; userNum++){
        updatePropValue->value.int32Values[userNum] = propValue.value.int32Values[userNum];
    }

    HALLOGD("#OUT");
    return updatePropValue;
}

// CURRENT_IDのレスポンス作成
// リンク状態の時しか処理しない
// CAN通信結果によってレスポンス作成
// CURRENT_IDはここでPropStoreへの値保存を行う
Result<std::unique_ptr<VehiclePropValue>> VendorProperties::setCurrentIdResponse(const VehiclePropValue& propValue, const int canResponse) // MISRA C++-2008 Rule 7-1-1 CID:5177491
{
    HALLOGD("#IN canResponse: %d", canResponse);
    auto updatePropValue = std::unique_ptr<VehiclePropValue>(new VehiclePropValue());
    updatePropValue->value.int32Values.resize(1U); // MISRA C++-2008 Rule 5-0-4 CID:5177208

    // propID
    updatePropValue->prop = static_cast<int32_t>(VENDOR_REQUIRED_CARUSR_CURRENT_ID);

    // timestamp
    const int64_t temp_timestamp = android::elapsedRealtimeNano(); // MISRA C++-2008 Rule 7-1-1 CID:5177522
    updatePropValue->timestamp = temp_timestamp;

    // int32Values
    if(canResponse == 0){ // CAN通信成功
        HALLOGI("canResponse:%d Waiting CAN callback.", canResponse);
        updatePropValue->value.int32Values[0] = -(propValue.value.int32Values[0]); // マイナス値でCAN通信中を示す
        // マイナス値 = CAN通信中のため、PropStoreへの値保存は行わない
        return updatePropValue;
    } else if(canResponse == 1) { // CAN通信失敗
        HALLOGE("canResponse:%d CAN communication Failed.", canResponse);
        // MISRA C++-2008 Rule 5-0-1 CID:5658657
        const std::string errorMsg{propValue.toString()};
        return Error(static_cast<int>(StatusCode::INTERNAL_ERROR))<< "Can Communication Failed: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5657111
    } else if (canResponse == 2) { // CAN通信実施しない
        HALLOGI("canResponse:%d CAN communication not executed.", canResponse);
        updatePropValue->value.int32Values[0] = propValue.value.int32Values[0]; // 未実施はsetされた値をそのまま返す
        // 値の保存を行う
        if(mPropStore != nullptr) {
            (void)mPropStore->writeValue(mPropStore->getValuePool()->obtain(*updatePropValue), false, VehiclePropertyStore::EventMode::NEVER); // MISRA C++-2008 Rule 0-1-7 CID:5657192
            return updatePropValue;
        } else {
            HALLOGE("mPropStore is nullptr.");
            // MISRA C++-2008 Rule 5-0-1 CID:5658657
            const std::string errorMsg{propValue.toString()};
            return Error(static_cast<int>(StatusCode::INTERNAL_ERROR))<< "mPropStore is nullptr: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5657111
        }
    } else {
        HALLOGW("canResponse:%d Invalid canResponse.", canResponse);
        // MISRA C++-2008 Rule 5-0-1 CID:5658657
        const std::string errorMsg{propValue.toString()};
        return Error(static_cast<int>(StatusCode::INVALID_ARG))<< "Invalid canResponse: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5657111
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