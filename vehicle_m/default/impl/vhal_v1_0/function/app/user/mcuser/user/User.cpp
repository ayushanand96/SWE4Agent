/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */


#include "User.h"
#include "UserState.h"
#include "UserIdleState.h"
#include "UserBusyState.h"

#include "../../common/HalLog.h"
#include "../../common/StateContext.h"
#include "../user_event/InitialUserInfo.h"
#include "../user_event/CreateUser.h"
#include "../user_event/SwitchUser.h"
#include "../user_event/RemoveUser.h"
#include "../user_event/UserIdentificationAssociation.h"
#include "../user_event/VendorProperties.h"
#include "../personalize/Personalize.h"

#include <OemVehicleHalTypes.h>
#include "UserHalHelper.h"
#include <android-base/format.h>
#include <android-base/result.h>
#include <VehiclePropertyStore.h>
#include <utils/SystemClock.h>

#include <functional>
#include <vector>
#include <string>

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

constexpr int32_t INITIAL_USER_INFO               = static_cast<int32_t>(Aosp_VehicleProperty::INITIAL_USER_INFO);
constexpr int32_t PROPERTY_VALUE_SWITCH_USER      = static_cast<int32_t>(Aosp_VehicleProperty::SWITCH_USER); // MISRA C++-2008 Rule 2-10-4 CID:5052931
constexpr int32_t CREATE_USER                     = static_cast<int32_t>(Aosp_VehicleProperty::CREATE_USER);
constexpr int32_t REMOVE_USER                     = static_cast<int32_t>(Aosp_VehicleProperty::REMOVE_USER);
constexpr int32_t USER_IDENTIFICATION_ASSOCIATION = static_cast<int32_t>(Aosp_VehicleProperty::USER_IDENTIFICATION_ASSOCIATION); 
constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_FIXED = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_FIXED);
constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_ID);
constexpr int32_t VENDOR_REQUIRED_CARUSR_CURRENT_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_CURRENT_ID);

User::User(VehiclePropertyStore* propStore, std::function<bool(const VehiclePropValue&)> callback)
    : StateContext(),
      pUserIdleState(std::make_shared<UserIdleState>(this)),
      pUserBusyState(std::make_shared<UserBusyState>(this)),
    //   pPersonalize(Personalize::getInstance(propStore)),
      mUserCallback(std::bind(&User::onNotify, this, std::placeholders::_1)),
      mCallback(callback),
      mInitialUserInfo(InitialUserInfo(Personalize::getInstance(propStore), mUserCallback)),
      mCreateUser(CreateUser(Personalize::getInstance(propStore), mUserCallback, propStore)),
      mSwitchUser(SwitchUser(Personalize::getInstance(propStore), mUserCallback)),
      mRemoveUser(RemoveUser(Personalize::getInstance(propStore), mUserCallback)),
      mUserIdentificationAssociation(UserIdentificationAssociation(Personalize::getInstance(propStore), mUserCallback)),
      mVendorProperties(VendorProperties(Personalize::getInstance(propStore), mUserCallback, propStore)),
      mPropStore(propStore) // test
{
    // 現在状態の初期化
    HALLOGD("#IN");
    pCurrentState = pUserIdleState;
}

User::~User()
{
    return;
}

Result<std::unique_ptr<VehiclePropValue>> User::onSetProperty(const VehiclePropValue& propValue)
{
    HALLOGI("#IN PropValue:%s", propValue.toString().c_str());
    
    Result<std::unique_ptr<VehiclePropValue>> response;

    switch (propValue.prop){
        case INITIAL_USER_INFO:
        case PROPERTY_VALUE_SWITCH_USER: // MISRA C++-2008 Rule 2-10-4 CID:5052931
        case CREATE_USER:
        case REMOVE_USER:
        case USER_IDENTIFICATION_ASSOCIATION:
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED:
        case VENDOR_REQUIRED_CARUSR_LINK_ID:
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID:
            response = pCurrentState->onEvent(propValue);
            break;
        default:
            HALLOGW("return Error");
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052831
            response = Error(static_cast<int>(StatusCode::INVALID_ARG))<< "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052831
            break; // MISRA C++-2008 Rule 6-4-5 CID:5053349
    }
    fixNextState();
    HALLOGD("#OUT");
    return response;
}

Result<std::unique_ptr<VehiclePropValue>> User::onEvent(const VehiclePropValue& propValue)
{
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;
    VehiclePropertyStore::ValuesResultType debug = {};

    // PropertyのIDで分岐
    switch (propValue.prop){
        // VendorPropertyに関係があるのはSwitchUserとCreateUserのみ
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED:
            // TODO レスポンス2つ返ってくるけど無視でいいのか
            response = mSwitchUser.onEvent(propValue);
            response = mCreateUser.onEvent(propValue);
            response = mVendorProperties.onEvent(propValue);
            break;
        case VENDOR_REQUIRED_CARUSR_LINK_ID:{
            debug = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_LINK_ID);
            for (int i = 0; i < 7; i++) {
                HALLOGD("debug[0][%d]: %d", i, debug.value()[0]->value.int32Values[i]);
            }
            response = mVendorProperties.onEvent(propValue);
            break;
        }
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID:
            response = mVendorProperties.onEvent(propValue);
            break;
        case INITIAL_USER_INFO:
            response = mInitialUserInfo.onEvent(propValue);
            break;
        case PROPERTY_VALUE_SWITCH_USER: // MISRA C++-2008 Rule 2-10-4 CID:5052931
            response = mSwitchUser.onEvent(propValue);
            break;
        case CREATE_USER:
            response = mCreateUser.onEvent(propValue);
            break;
        case REMOVE_USER:
            response = mRemoveUser.onEvent(propValue);
            break;
        case USER_IDENTIFICATION_ASSOCIATION:
            response = mUserIdentificationAssociation.onEvent(propValue);
            break;
        default:
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052922
            return Error(static_cast<int>(StatusCode::INVALID_ARG))<< "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052922
    }

    HALLOGD("#OUT");
    return response;
}

// イベントコンポーネントからのコールバック
void User::onNotify(Result<std::unique_ptr<VehiclePropValue>> propValue) {
    constexpr int32_t VENDOR_PRSNLSYSBCM_STATUS_COMM = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_STATUS_COMM);
    constexpr int32_t VENDOR_PRSNLSYSBCM_CMU_COMM = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_CMU_COMM);
    constexpr int32_t VENDOR_BCM_CUSTOMIZE_RES_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_RES_01);
    constexpr int32_t VENDOR_BCM_CUSTOMIZE_STATUS_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_STATUS_01);
    constexpr int32_t VENDOR_ADU_CUSTOMIZE_RES_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_ADU_CUSTOMIZE_RES_01);
    constexpr int32_t VENDOR_PUSH_START_STATUS = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PUSH_START_STATUS);

    const int32_t prop = propValue.value().get()->prop;
    switch (prop) {
        case VENDOR_REQUIRED_CARUSR_LINK_ID:
        case VENDOR_PRSNLSYSBCM_STATUS_COMM:
        case VENDOR_PRSNLSYSBCM_CMU_COMM:
        case VENDOR_BCM_CUSTOMIZE_RES_01:
        case VENDOR_BCM_CUSTOMIZE_STATUS_01:
        case VENDOR_ADU_CUSTOMIZE_RES_01:
        case VENDOR_PUSH_START_STATUS: {
            HALLOGD("update propID: %d", prop);
            const bool ret = onSetPropertyFromVehicle(std::move(propValue));
            if (ret) {
                HALLOGD("Success Update");
            } else {
                HALLOGW("Failed Update");
            }
            break;
        }
        default: {
            HALLOGD("callback propID: %d", prop);
            const bool isSuccessOfCallback = pCurrentState->onNotify(std::move(propValue));
            // OemVehcleHalUserへのコールバックが成功したら状態変化
            // TODO 状態遷移トリガーの確認
            if (isSuccessOfCallback) {
                HALLOGD("Success event callback");
                fixNextState();
            } else {
                HALLOGW("Failed event callback");
            }
            break;
        }
    }
}

// Busy状態時にイベントを受けた際のレスポンス作成要求
/**
 * Sets the default response for a given VehiclePropValue.
 *
 * @param propValue The VehiclePropValue object containing the property value.
 * @return The response code indicating the success or failure of setting the default response.
 */
Result<std::unique_ptr<VehiclePropValue>> User::setDefaultResponse(const VehiclePropValue& propValue){
    HALLOGD("#IN");
    Result<std::unique_ptr<VehiclePropValue>> response;
    VehiclePropertyStore::ValuesResultType debug = {};

    // PropertyのIDで分岐
    switch (propValue.prop){
        // VendorPropertyに関係があるのはSwitchUserとCreateUserのみ
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED:
            // TODO レスポンス2つ返ってくるけど無視でいいのか
            response = mSwitchUser.onEvent(propValue);
            response = mCreateUser.onEvent(propValue);
            response = mVendorProperties.setDefaultResponse(propValue);
            break;
        case VENDOR_REQUIRED_CARUSR_LINK_ID:
            // debug
            debug = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_LINK_ID);
            for (int i = 0; i < 7; i++) {
                HALLOGD("debug[0][%d]: %d", i, debug.value()[0]->value.int32Values[i]);
            }
            response = mVendorProperties.setDefaultResponse(propValue);
            break;
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID:
            response = mVendorProperties.setDefaultResponse(propValue);
            break;
        case INITIAL_USER_INFO:
            response = mInitialUserInfo.setDefaultResponse(propValue);
            break;
        case PROPERTY_VALUE_SWITCH_USER: // MISRA C++-2008 Rule 2-10-4 CID:5052931
            response = mSwitchUser.setDefaultResponse(propValue);
            break;
        case CREATE_USER:
            response = mCreateUser.setDefaultResponse(propValue);
            break;
        case REMOVE_USER:
            response = mRemoveUser.setDefaultResponse(propValue);
            break;
        case USER_IDENTIFICATION_ASSOCIATION:
            response = mUserIdentificationAssociation.setDefaultResponse(propValue);
            break;          
        default:
            const std::string errorMsg = propValue.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052860
            return Error(static_cast<int>(StatusCode::INVALID_ARG)) << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052860
    }
    HALLOGD("#OUT");
    return response;
}

// OemVehicleHalUserへのコールバック
/**
 * Sets the property from the vehicle.
 *
 * Callback to OemVehicleHalUser
 *
 * @param value The value to set.
 * @return True if the property was set successfully, false otherwise.
 */
bool User::onSetPropertyFromVehicle(Result<std::unique_ptr<VehiclePropValue>> propValue){
    HALLOGD("#IN");

    const std::unique_ptr<VehiclePropValue> rawValue = std::move(propValue.value()); // MISRA C++-2008 Rule 7-1-1 CID:5053574

    // OemVehicleHalUser::setPropertyFromVehicleを叩いてる
    // 本当は<bool(const VehiclePropValue& propValue)>
    const bool response = mCallback(*rawValue); // MISRA C++-2008 Rule 7-1-1 CID:5053528
    return response;
}

/**
 * Checks if the specified property is supported.
 *
 * @param propId The ID of the property to check.
 * @return true if the property is supported, false otherwise.
 */
bool User::isSupported(const int32_t propId){ // MISRA C++-2008 Rule 7-1-1 CID:5053519
    HALLOGD("#IN");

    switch (propId) {
        case INITIAL_USER_INFO:
        case PROPERTY_VALUE_SWITCH_USER: // MISRA C++-2008 Rule 2-10-4 CID:5052931
        case CREATE_USER:
        case REMOVE_USER:
        case USER_IDENTIFICATION_ASSOCIATION:
        case VENDOR_REQUIRED_CARUSR_LINK_FIXED:
        case VENDOR_REQUIRED_CARUSR_LINK_ID:
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID:
        HALLOGD("propId: %d is Supported", propId);
            return true;
        default:
        HALLOGD("propId: %d is not Supported", propId);
            return false;
    }
}

std::shared_ptr<UserState> User::getUserIdleState()
{
    HALLOGD("#IN");
    return pUserIdleState;
}

std::shared_ptr<UserState> User::getUserBusyState()
{
    HALLOGD("#IN");
    return pUserBusyState;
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
