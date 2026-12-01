/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_CreateUser"

#include <memory>
#include <functional>

#include "CreateUser.h"
#include "event_state/CreateUserState.h"
#include "event_state/CreateUserUnlinkDataState.h"
#include "event_state/CreateUserLinkedDataState.h"
#include "../personalize/Personalize.h"

#include <OemVehicleHalTypes.h>
#include <android-base/format.h>
#include <android-base/result.h>
#include "UserHalHelper.h"
#include "../../common/HalLog.h"
#include <utils/SystemClock.h>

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

constexpr int32_t CREATE_USER = static_cast<int32_t>(Aosp_VehicleProperty::CREATE_USER);
constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_FIXED = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_FIXED);
constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_ID);
// constexpr int CALLBACK_ARRAY_SIZE = 4;

class CreateUserState;

CreateUser::CreateUser(Personalize* Personalize, std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback, VehiclePropertyStore* propStore)
    : Event(std::make_shared<CreateUserUnlinkDataState>(this),
            std::make_shared<CreateUserLinkedDataState>(this),
            callback,
            Personalize),
      mPropStore(propStore)
{
    HALLOGD("#IN");
    pCurrentState = pUnlinkDataState;
}

CreateUser::~CreateUser()
{
    HALLOGD("#IN");
    return;
}

Result<std::unique_ptr<VehiclePropValue>> CreateUser::onEvent(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;

    switch(propValue.prop){
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED : // 紐づけセットなら状態遷移させる
           response = pCurrentState->onLink(propValue);
           break;
        case CREATE_USER : // 自コンポーネントのイベントならレスポンス作成
            response = pCurrentState->onEvent(propValue);
            break;
        default :  // それ以外のイベントならエラー
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052689
            return Error(static_cast<int>(StatusCode::INVALID_ARG))
                   << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052689
    }

    fixNextState();
    return response;
}

//CANからのコールバック
void CreateUser::onNotify(int canResponse[CALLBACK_ARRAY_SIZE])
{
    HALLOGD("#IN");

    // CANの非同期通信結果を受け取り、コールバックレスポンスを作成
    Result<std::unique_ptr<VehiclePropValue>> createUserPropValue = setCallbackResponse(canResponse);
    // TODO LINK_IDの更新プロパティの作成
    Result<std::unique_ptr<VehiclePropValue>> linkIdPropValue = setLinkIdResponse(canResponse);

    // コンストラクタで設定されたUserのコールバック関数を使用して、Userへコールバックする
    // LINK_ID更新用のコールバック
    mCallback(std::move(linkIdPropValue));

    // CreateUserに対するコールバック
    mCallback(std::move(createUserPropValue));
}

/**
 * @fn CreateUser::setLinkIdResponse
 * @brief 紐づけ情報の更新プロパティの作成
 */
Result<std::unique_ptr<VehiclePropValue>> CreateUser::setLinkIdResponse(int canResponse[CALLBACK_ARRAY_SIZE])
{
    HALLOGD("#IN");
    auto oldPropValue = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_LINK_ID);
  
    // 更新プロパティの作成
    auto updatePropValue = std::unique_ptr<VehiclePropValue>(new VehiclePropValue());
    updatePropValue->value.int32Values.resize(7U); // MISRA C++-2008 Rule 5-0-4 CID:5177189

    // propID
    updatePropValue->prop = static_cast<int32_t>(VENDOR_REQUIRED_CARUSR_LINK_ID);

    // timestamp
    const int64_t temp_timestamp = android::elapsedRealtimeNano(); // MISRA C++-2008 Rule 7-1-1 CID:5177447
    updatePropValue->timestamp = temp_timestamp;

    // int32Values
    for(int userNum = 0; userNum < 7; userNum++){
        updatePropValue->value.int32Values[userNum] = oldPropValue.value()[0]->value.int32Values[userNum];
    }

    // CAN通信結果によって更新値を変更
    if(canResponse[1] == 0){
        HALLOGD("CAN communication success");
        updatePropValue->value.int32Values[canResponse[2]] = canResponse[3]; // canResponse[2]は車両ID, canResponse[3]はAndroidユーザID
    } else {
        HALLOGW("CAN communication failure");
    }

    HALLOGI("Update LINK_ID: ID0[%d] ID1[%d] ID2[%d] ID3[%d] ID4[%d] ID5[%d] ID6[%d]",
        updatePropValue->value.int32Values[0], updatePropValue->value.int32Values[1], updatePropValue->value.int32Values[2],
        updatePropValue->value.int32Values[3], updatePropValue->value.int32Values[4], updatePropValue->value.int32Values[5],
        updatePropValue->value.int32Values[6]);

    return updatePropValue;
}

// CAN通信要求
int CreateUser::setProperty(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    const std::function<void(int[CALLBACK_ARRAY_SIZE])> callback = std::bind(&CreateUser::onNotify, this, std::placeholders::_1); // MISRA C++-2008 Rule 7-1-1 CID:5053559
    return pPersonalize->onEvent(propValue, callback);
}

// レスポンス作成
// CAN通信を行っているため成功はない。
// 成功の場合は,成功レスポンスはコールバックレスポンスで行う
// 失敗の場合は,失敗レスポンスを返す
Result<std::unique_ptr<VehiclePropValue>> CreateUser::setResponse(const int canResponse, const VehiclePropValue& propValue) // MISRA C++-2008 Rule 7-1-1 CID:5053455
{
    HALLOGI("set(CreateUser) called from Android: %s", propValue.toString().c_str());
    VehiclePropValuePool::RecyclableType response;
    auto requestId = getRequestId(propValue);

    // CAN通信結果によるレスポンス作成
    // TODO canResの成否をenumにする
    if(canResponse == 0){
            HALLOGD("CAN communication success");
            // CAN通信成功
            // CAN通信成功したため、成功レスポンスはコールバックレスポンスで行う
            // レスポンスは失敗として、リクエストIDをマイナスにして返す
            response = toVehiclePropValue(*pPersonalize->getValuePool(), CreateUserResponse{
                .requestId = -(*requestId),
                .status = CreateUserStatus::FAILURE,
                .errorMessage = "waiting CAN communication",
            });
    }else{
        HALLOGW("CAN communication failure");
        // CAN通信失敗
        // CAN通信失敗したため、失敗レスポンス返す
        response = toVehiclePropValue(*pPersonalize->getValuePool(), CreateUserResponse{
            .requestId = *requestId,
            .status = CreateUserStatus::FAILURE,
            .errorMessage = "failed CAN communication",
        });
    }
    return std::unique_ptr<VehiclePropValue>(response.release());
}

// TODO autoでいいのか
// コールバックレスポンス作成
Result<std::unique_ptr<VehiclePropValue>> CreateUser::setCallbackResponse(int callbackFromCan[CALLBACK_ARRAY_SIZE]){
    HALLOGD("#IN");
    auto updatedValue = toVehiclePropValue(*pPersonalize->getValuePool(), CreateUserResponse{
            .requestId = callbackFromCan[0],
            .status = static_cast<CreateUserStatus>(callbackFromCan[1]+1), // CAN側の成功:0/失敗:1をCreateUserStatusの成功:1/失敗:2に変換
    });
    return std::unique_ptr<VehiclePropValue>(updatedValue.release());
}

//デフォルトレスポンス作成
//常に成功で返す
Result<std::unique_ptr<VehiclePropValue>> CreateUser::setDefaultResponse(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    auto requestId = getRequestId(propValue);
    if (!requestId.ok()) {
        HALLOGE("Failed to get requestId on set(CreateUser): %s", requestId.error().message().c_str());
        return requestId.error();
    }

    if (propValue.areaId != 0) {
        HALLOGD("set(CreateUser) called from lshal; storing it: %s", propValue.toString().c_str());
        mCreateUserResponseFromCmd.reset(new VehiclePropValue(propValue));
        return {};
    }
    HALLOGI("set(CreateUser) called from Android: %s", propValue.toString().c_str());

    if (mCreateUserResponseFromCmd != nullptr) {
        HALLOGI("replying CreateUser with lshal value:  %s", mCreateUserResponseFromCmd->toString().c_str());
        return sendUserHalResponse(std::move(mCreateUserResponseFromCmd), *requestId);
    }

    // Returns default response
    auto updatedValue = toVehiclePropValue(*pPersonalize->getValuePool(), CreateUserResponse{
            .requestId = *requestId,
            .status = CreateUserStatus::SUCCESS,
    });
    HALLOGI("no lshal response; replying with SUCCESS: %s", updatedValue->toString().c_str());
    return std::unique_ptr<VehiclePropValue>(updatedValue.release());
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
