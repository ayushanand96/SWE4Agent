/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "OemVehicleHalUser"
#include <android-base/macros.h>

#include "OemVehicleHalUser.h"
#include "mcuser/user/User.h"
#include "common/CanWrapper.h"
#include "common/HalLog.h"

#include <functional>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

constexpr int32_t INITIAL_USER_INFO               = static_cast<int32_t>(Aosp_VehicleProperty::INITIAL_USER_INFO);
constexpr int32_t SWITCH_USER                     = static_cast<int32_t>(Aosp_VehicleProperty::SWITCH_USER);
constexpr int32_t CREATE_USER                     = static_cast<int32_t>(Aosp_VehicleProperty::CREATE_USER);
constexpr int32_t REMOVE_USER                     = static_cast<int32_t>(Aosp_VehicleProperty::REMOVE_USER);
constexpr int32_t USER_IDENTIFICATION_ASSOCIATION = static_cast<int32_t>(Aosp_VehicleProperty::USER_IDENTIFICATION_ASSOCIATION); 
constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_ID);
constexpr int32_t VENDOR_REQUIRED_CARUSR_CURRENT_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_CURRENT_ID);

OemVehicleHalUser::OemVehicleHalUser(VehiclePropertyStore* propStore, IVehicleHardware* VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal),
      mPropStore(propStore),
      pCanWrapper(CanWrapper::getInstance()),
      mUserHal(propStore, std::bind(&OemVehicleHalUser::setPropertyFromVehicle, this, _1))
{
    initStaticConfig();
    pCanWrapper->registerWrapperSource(this);
}

OemVehicleHalUser::~OemVehicleHalUser()
{
    return;
}

void OemVehicleHalUser::onCreate()
{
    for(auto& it : kVehiclePropertiesUser){
        VehiclePropConfig cfg = it.config;
        int32_t numAreas = static_cast<int32_t>(cfg.areaConfigs.size()); // MISRA C++-2008 Rule 5-0-4 CID:713458, MISRA C++-2008 Rule 5-0-6 CID:712554

        //  A global property will have single area
        if(isGlobalProp(cfg.prop)) {
            HALLOGV("VehicleArea(0x%x) is GLOBAL", cfg.prop);
            numAreas = 1;
        }

        for (int i = 0; i < numAreas; i++) {
            int32_t curArea;

            if (isGlobalProp(cfg.prop)) {
                curArea = 0;
            } else {
                curArea = cfg.areaConfigs[i].areaId;
            }

            // Create a separate instance for each individual zone
            VehiclePropValue prop{}; // MISRA C++-2008 Rule 8-5-2 CID:703535
            prop.prop = cfg.prop;
            prop.areaId = curArea;

            if (it.initialAreaValues.size() > 0U) { // MISRA C++-2008 Rule 5-0-4 CID:706933
                const auto valueForAreaIt = it.initialAreaValues.find(curArea);// MISRA C++-2008 Rule 7-1-1 CID:707202
                if (valueForAreaIt != it.initialAreaValues.end()) {
                    prop.value = valueForAreaIt->second;
                } else {
                    HALLOGW("failed to get default value for prop 0x%x area 0x%x", cfg.prop, curArea);
                }
            } else {
                if (it.initialValue == RawPropValues{}) {
                    // Skip empty initial values.
                    continue;
                }
                prop.value = it.initialValue;
            }

            const auto result = mPropStore->writeValue(getValuePool()->obtain(prop), false, VehiclePropertyStore::EventMode::NEVER);
            if (!result.ok()) {
                HALLOGE("failed to write default config value, error: %s, status: %d",
                    getErrorMsg(result).c_str(), getIntErrorCode(result));
            }
        }
    }
    HALLOGD("Registering callback");
    OemVehicleHalCommon::registerCallback(&OemVehicleHalUser::callbackFunc, this);
}

void OemVehicleHalUser::initStaticConfig()
{
    for (auto& cfg : kVehiclePropertiesUser) { // MISRA C++-2008 Rule 5-0-15 CID:716808, MISRA C++-2008 Rule 6-5-5 CID:711110
        HALLOGD("registering property: %d", static_cast<int32_t>(cfg.config.prop));
        const VehiclePropertyStore::TokenFunction tokenFunction = nullptr; // MISRA C++-2008 Rule 7-1-1 CID:714058
        mPropStore->registerProperty(cfg.config, tokenFunction);
    }
}

bool OemVehicleHalUser::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    const int32_t prop = static_cast<int32_t>(propValue.prop);

    constexpr int32_t VENDOR_PRSNLSYSBCM_STATUS_COMM = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_STATUS_COMM);
    constexpr int32_t VENDOR_PRSNLSYSBCM_CMU_COMM = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_CMU_COMM);
    constexpr int32_t VENDOR_BCM_CUSTOMIZE_RES_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_RES_01);
    constexpr int32_t VENDOR_BCM_CUSTOMIZE_STATUS_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_STATUS_01);
    constexpr int32_t VENDOR_ADU_CUSTOMIZE_RES_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_ADU_CUSTOMIZE_RES_01);
    constexpr int32_t VENDOR_PUSH_START_STATUS = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PUSH_START_STATUS);
    bool result = false;
    switch (prop) {
        case VENDOR_REQUIRED_CARUSR_LINK_ID:
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID:
        case VENDOR_PRSNLSYSBCM_STATUS_COMM:
        case VENDOR_PRSNLSYSBCM_CMU_COMM:
        case VENDOR_BCM_CUSTOMIZE_RES_01:
        case VENDOR_BCM_CUSTOMIZE_STATUS_01:
        case VENDOR_ADU_CUSTOMIZE_RES_01:
        case VENDOR_PUSH_START_STATUS: {
            if (mPropStore->writeValue(getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER).ok()) {
                doHalEvent(propValue);
                HALLOGD("result true");
                result = true;
            } else {
                HALLOGW("result false");
                result = false;
            }
            break;
        }
        default: {
            doHalEvent(propValue);
            HALLOGD("result true, only doHalEvent");
            result = true;
            break;
        }
    }
    return result;
}

bool OemVehicleHalUser::isOwnedProperty(const int32_t propId) // MISRA C++-2008 Rule 7-1-1 CID:716293
{
    bool isOwned = false;
    // Refers to the value registered by kVehicleProperties.
    // (Owned property MUST be included in kVehicleProperties)
     for (auto& it : kVehiclePropertiesUser) {
        const VehiclePropConfig cfg = it.config; // MISRA C++-2008 Rule 7-1-1 CID:712493
        if (cfg.prop == propId) {
            HALLOGD("%d is User Property", propId);
            isOwned = true;
            break;
        }
    }
    return isOwned;
}

VehiclePropValuePtr OemVehicleHalUser::get(
        const VehiclePropValue& requestedPropValue,
        StatusCode* outStatus)
{
    HALLOGI("Get .prop =%d", requestedPropValue.prop);
    VehiclePropValuePtr v = nullptr;

    if (mUserHal.isSupported(requestedPropValue.prop)) {
        switch(requestedPropValue.prop) {
            case INITIAL_USER_INFO :
            case SWITCH_USER :
            case CREATE_USER :
            case REMOVE_USER :
            case VENDOR_REQUIRED_CARUSR_LINK_FIXED :
            case VENDOR_REQUIRED_CARUSR_CURRENT_ID : {
                auto internalPropValue = mPropStore->readValue(requestedPropValue);
                if (internalPropValue.ok()) {
                    v = std::move(internalPropValue.value());
                }
                *outStatus = StatusCode::INVALID_ARG;
                HALLOGE("Not Supported for GetProp:%d", requestedPropValue.prop);
                break;
            }
            case USER_IDENTIFICATION_ASSOCIATION : {
                auto internalPropValue = mPropStore->readValue(requestedPropValue);
                if (internalPropValue.ok()) {
                    v = std::move(internalPropValue.value());
                } else {
                    // Storeに値が保存されていない場合は新規に値を作成して、プールに割り当てる
                    const auto value = std::unique_ptr<VehiclePropValue>(new VehiclePropValue()); // MISRA C++-2008 Rule 7-1-1 CID:708246
                    v = getValuePool()->obtain(*(value.get()));
                }
                *outStatus = StatusCode::OK;
                break;
            }
            case VENDOR_REQUIRED_CARUSR_LINK_ID : {
                auto internalPropValue = mPropStore->readValue(requestedPropValue);
                if (internalPropValue.ok()) {
                    v = std::move(internalPropValue.value());
                }
                *outStatus = v != nullptr ? StatusCode::OK : StatusCode::INVALID_ARG;
                HALLOGD("Supported for GetProp:%d", requestedPropValue.prop);
                break;
            }
            default :
                *outStatus = StatusCode::NOT_AVAILABLE;
                break; // MISRA C++-2008 Rule 6-4-3 CID:5594465, MISRA C++-2008 Rule 6-4-5 5594467

        }
    } else {
        HALLOGD("Not supported prop =%d", requestedPropValue.prop);
        *outStatus = StatusCode::NOT_AVAILABLE;
    }

    if (v.get() != nullptr) { // MISRA C++-2008 Rule 5-0-13 CID:706632
        v->timestamp = elapsedRealtimeNano();
    }
    return v;
}

StatusCode OemVehicleHalUser::set(const VehiclePropValue& propValue)
{
    // スレッドセーフの処理
    const std::lock_guard<std::mutex> lock(getGlobalMutex()); // MISRA C++-2008 Rule 7-1-1 CID:5177484

    VehiclePropValue mutablePropValue = propValue;
    mutablePropValue.timestamp = elapsedRealtimeNano();

    // CURRENT_IDの場合は、プロパティの値を保存しない。
    if(propValue.prop != VENDOR_REQUIRED_CARUSR_CURRENT_ID){
        // プロパティの値を保存する
        // EventMode::NEVERを指定した後、doHalEvent経由でコールバックをトリガーする
        if(!mPropStore->writeValue(getValuePool()->obtain(mutablePropValue), false,
                VehiclePropertyStore::EventMode::NEVER).ok()){
            return StatusCode::INVALID_ARG;
        }
    }

    const auto ret = mUserHal.onSetProperty(propValue);
    if (!ret.ok()) {
        HALLOGE("onSetProperty(): HAL returned error: %s", ret.error().message().c_str());
        return StatusCode(ret.error().code());
    }

    if (ret.value()) {
        // CAN通信成功した場合(リクエストIDがマイナス)はdoHalEventを行わない(CarServiceへ結果通知を行わない)。
        if(ret.value()->value.int32Values[0] >= 0){
            HALLOGI("requestId[%d] is plus, execute doHalEvent", ret.value()->value.int32Values[0]);
            doHalEvent(*ret.value());
        }else{
            HALLOGI("requestId[%d] is minus, do not execute doHalEvent", ret.value()->value.int32Values[0]);
        }
        HALLOGI("return OK");
        return StatusCode::OK;
    } else {
        HALLOGW("return ERROR");
        return StatusCode::INTERNAL_ERROR;
    }

}

void OemVehicleHalUser::callbackFunc(void* const arg, const int type, const struct canfd_frame candata)// MISRA C++-2008 Rule 7-1-1 CID:5177497 5177428 5177490
{
    reinterpret_cast<OemVehicleHalUser*>(arg)->callbackToCanWrapper(type, candata);
}

void OemVehicleHalUser::callbackToCanWrapper(const int type, const struct canfd_frame candata) // MISRA C++-2008 Rule 7-1-1 CID:5177422 5177377
{
    pCanWrapper->canCallback(type, candata);
}

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
