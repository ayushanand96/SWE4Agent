/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_SwitchUser"

#include <memory>
#include <functional>
#include <string>

#include "SwitchUser.h"
#include "event_state/SwitchUserUnlinkDataState.h"
#include "event_state/SwitchUserLinkedDataState.h"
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
using namespace android::hardware::automotive::vehicle::fake::user_hal_helper;

constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_FIXED = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_FIXED);
// constexpr int CALLBACK_ARRAY_SIZE = 4;

class SwitchUserState;

SwitchUser::SwitchUser(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback)
    : Event(std::make_shared<SwitchUserUnlinkDataState>(this),
            std::make_shared<SwitchUserLinkedDataState>(this),
            callback,
            Personalize)
{
    HALLOGD("#IN");
    pCurrentState = pUnlinkDataState;
}

SwitchUser::~SwitchUser()
{
    HALLOGD("#IN");
    return;
}

Result<std::unique_ptr<VehiclePropValue>> SwitchUser::onEvent(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;
    
    switch(propValue.prop){
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED : // 紐づけセットなら状態遷移させる
           response = pCurrentState->onLink(propValue);
           break;
        case PROPERTY_VALUE_SWITCH_USER :{ // 自コンポーネントのイベントならレスポンス作成 MISRA C++-2008 Rule 2-10-4 CID:5052963
            auto messageType = getSwitchUserMessageType(propValue);
            if (!messageType.ok()) {
                HALLOGE("Failed to get messageType on set(SwitchUser): %s",
                    messageType.error().message().c_str());
                return messageType.error();
            }

            if ((*messageType == SwitchUserMessageType::LEGACY_ANDROID_SWITCH) ||
                (*messageType == SwitchUserMessageType::ANDROID_POST_SWITCH)) { // MISRA C++-2008 Rule 5-2-1 CID:5205546
                HALLOGI("request is %s; ignoring it", toString(*messageType).c_str());
                return {};
            }
            response = pCurrentState->onEvent(propValue);
            break;
        }
        default :  // それ以外のイベントならエラー
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052643
            return Error(static_cast<int>(StatusCode::INVALID_ARG))
                   << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052643
    }

    fixNextState();
    return response;
}

//CANからのコールバック
void SwitchUser::onNotify(int canResponse[CALLBACK_ARRAY_SIZE])
{
    HALLOGI("#IN");

    // CANの非同期通信結果を受け取り、コールバックレスポンスを作成
    Result<std::unique_ptr<VehiclePropValue>> propValue = setCallbackResponse(canResponse);

    // コンストラクタで設定されたUserのコールバック関数を使用して、Userへコールバックする
    // SwitchUserイベントのレスポンスコールバック
    mCallback(std::move(propValue));
}

// CAN通信要求
int SwitchUser::setProperty(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    const std::function<void(int[CALLBACK_ARRAY_SIZE])> callback = std::bind(&SwitchUser::onNotify, this, std::placeholders::_1); // MISRA C++-2008 Rule 7-1-1 CID:5053637
    return pPersonalize->onEvent(propValue, callback);
}

// レスポンス作成
// CAN通信を行っているため成功はない。
// 成功の場合は,成功レスポンスはコールバックレスポンスで行う
// 失敗の場合は,失敗レスポンスを返す
Result<std::unique_ptr<VehiclePropValue>> SwitchUser::setResponse(const int canResponse, const VehiclePropValue& propValue) // MISRA C++-2008 Rule 7-1-1 CID:5053489
{
    VehiclePropValuePool::RecyclableType response;
    auto requestId = getRequestId(propValue);

    // CAN通信結果によるレスポンス作成
    if(canResponse == 0){
        // CAN通信成功
        // CAN通信成功したため、成功レスポンスはコールバックレスポンスで行う
        // レスポンスは失敗として、リクエストIDをマイナスにして返す
        HALLOGI("requestId:[%d] is waiting Can response", *requestId);
        response = toVehiclePropValue(*pPersonalize->getValuePool(), SwitchUserResponse{
            .requestId = -(*requestId), // リクエストID
            .messageType = SwitchUserMessageType::VEHICLE_RESPONSE, // メッセージタイプ　VEHICLE_RESPONSEで固定
            .status = SwitchUserStatus::FAILURE, 
            .errorMessage = "waiting CAN communication",
        });
    }else if (canResponse == 1){
        // CAN通信失敗
        // CAN通信失敗したため、失敗レスポンス返す
        HALLOGW("requestId:[%d] is NOT waiting Can response", *requestId);
        response = toVehiclePropValue(*pPersonalize->getValuePool(), SwitchUserResponse{
            .requestId = *requestId,
            .messageType = SwitchUserMessageType::VEHICLE_RESPONSE, // メッセージタイプ　VEHICLE_RESPONSEで固定
            .status = SwitchUserStatus::FAILURE, // CAN通信失敗
            .errorMessage = "failed CAN communication",
        });  
    } else if(canResponse == 2){
        // CAN通信未実施(通信する必要なし)
        // CAN通信未実施のため成功レスポンスを返す
        HALLOGI("requestId:[%d], Can communication is NOT performed", *requestId);
        response = toVehiclePropValue(*pPersonalize->getValuePool(), SwitchUserResponse{
            .requestId = *requestId,
            .messageType = SwitchUserMessageType::VEHICLE_RESPONSE, // メッセージタイプ　VEHICLE_RESPONSEで固定
            .status = SwitchUserStatus::SUCCESS, // CAN通信未実施のため成功

        });  
    } else {
         // Do nothing. MISRA C++-2008 Rule 6-4-2 CID:5177321
    }
    return std::unique_ptr<VehiclePropValue>(response.release());
}

// コールバックレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> SwitchUser::setCallbackResponse(int callbackFromCan[CALLBACK_ARRAY_SIZE])
{
    HALLOGI("#IN");
    // TODO autoでいいか確認
    auto updatedValue = toVehiclePropValue(*pPersonalize->getValuePool(), SwitchUserResponse{
            .requestId = callbackFromCan[0],
            .messageType = SwitchUserMessageType::VEHICLE_RESPONSE, // メッセージタイプ　VEHICLE_RESPONSEで固定
            .status = static_cast<SwitchUserStatus>(callbackFromCan[1]+1), // CAN側の成功:0/失敗:1をSwitchUserStatusの成功:1/失敗:2に変換
    });
    return std::unique_ptr<VehiclePropValue>(updatedValue.release());
}

//デフォルトレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> SwitchUser::setDefaultResponse(const VehiclePropValue& value)
{
    HALLOGD("#IN");
    auto requestId = getRequestId(value);
    if (!requestId.ok()) {
        HALLOGE("Failed to get requestId on set(SwitchUser): %s", requestId.error().message().c_str());
        return requestId.error();
    }

    auto messageType = getSwitchUserMessageType(value);
    if (!messageType.ok()) {
        HALLOGE("Failed to get messageType on set(SwitchUser): %s",
              messageType.error().message().c_str());
        return messageType.error();
    }

    if (value.areaId != 0) {
        if (*messageType == SwitchUserMessageType::VEHICLE_REQUEST) {
            // User HAL can also request a user switch, so we need to check it first
            HALLOGI("set(SwitchUser) called from lshal to emulate a vehicle request: %s", value.toString().c_str());
            return std::make_unique<VehiclePropValue>(value);
        }
        // Otherwise, we store it
        HALLOGI("set(SwitchUser) called from lshal; storing it: %s", value.toString().c_str());
        mSwitchUserResponseFromCmd.reset(new VehiclePropValue(value));
        return {};
    }
    HALLOGD("set(SwitchUser) called from Android: %s", value.toString().c_str());

    if (mSwitchUserResponseFromCmd != nullptr) {
        HALLOGI("replying SwitchUser with lshal value:  %s",
              mSwitchUserResponseFromCmd->toString().c_str());
        return sendUserHalResponse(std::move(mSwitchUserResponseFromCmd), *requestId);
    }

    if ((*messageType == SwitchUserMessageType::LEGACY_ANDROID_SWITCH) ||
        (*messageType == SwitchUserMessageType::ANDROID_POST_SWITCH)) { // MISRA C++-2008 Rule 5-2-1 CID:5053270
        HALLOGI("request is %s; ignoring it", toString(*messageType).c_str());
        return {};
    }

    // Returns default response
    auto updatedValue = toVehiclePropValue(*pPersonalize->getValuePool(), SwitchUserResponse{
            .requestId = *requestId,
            .messageType = SwitchUserMessageType::VEHICLE_RESPONSE,
            .status = SwitchUserStatus::SUCCESS,
    });
    HALLOGI("no lshal response; replying with VEHICLE_RESPONSE / SUCCESS: %s", updatedValue->toString().c_str());
    return std::unique_ptr<VehiclePropValue>(updatedValue.release());
}

/**
 * Retrieves the switch user message type from the given VehiclePropValue.
 * 
 * @param value The VehiclePropValue containing the switch user message type.
 * @return A Result object containing the switch user message type if successful, otherwise an Error object.
 */
Result<SwitchUserMessageType> SwitchUser::getSwitchUserMessageType(const VehiclePropValue& value)
{
    HALLOGD("#IN");
    if (value.value.int32Values.size() < 2U) { // MISRA C++-2008 Rule 5-0-4 CID:5053129
        const std::string errorMsg = value.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052896
        return Error(static_cast<int>(StatusCode::INVALID_ARG))
               << "missing switch user message type " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052896
    }
    return verifyAndCast<SwitchUserMessageType>(value.value.int32Values[1]);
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