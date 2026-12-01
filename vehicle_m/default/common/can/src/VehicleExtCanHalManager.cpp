/*
 * Copyright(c) 2018 Panasonic Corporation
 */

#define LOG_TAG "automotive.vehicle@1.0-impl"
#include <errno.h>
#include <functional>
#include <sys/resource.h>
#include <android/log.h>
#include <DefaultVehicleHal.h>
#include "VehicleExtCanHalManager.h"
#include "OemVehicleHalCAN.h"


namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace can {
using namespace std::placeholders;

VehicleExtCanHalManager::VehicleExtCanHalManager(std::vector<impl::OemVehicleHalCommon*> halFunctions, DefaultVehicleHal* hal)
{
    ALOGI("VehicleExtCanHalManager::ctor");
    impl::can::OemVehicleHalCAN* canHal = nullptr;

    for(impl::OemVehicleHalCommon* const halFunction : halFunctions) {
        if (halFunction->getName() == HAL_FUNC_ID_CAN) {
            canHal = static_cast<impl::can::OemVehicleHalCAN*>(halFunction);
        }
    }
    mHal = static_cast<VehicleExtCanHal*>(canHal);
    mSubscribeFunction = std::bind(&DefaultVehicleHal::subscribe, hal, _1, _2, _3);
    mUnsubscribeFunction = std::bind(&DefaultVehicleHal::unsubscribe, hal, _1, _2);

    init();
}

::ndk::ScopedAStatus VehicleExtCanHalManager::getAllPropConfigs(std::vector<VehiclePropConfig>* const _aidl_return)
{
    ALOGI("getAllPropConfigs called");
    for (const auto& [_, config] : mConfigsByPropId) {
        _aidl_return->push_back(config);
    }
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtCanHalManager::getPropConfigs(const std::vector<int32_t>& properties,
    VehicleExtCanGetConfigResult* _aidl_return)
{
    _aidl_return->status = StatusCode::OK;
    _aidl_return->propConfigs = std::vector<VehiclePropConfig>{};
    for(size_t i = 0U; i < properties.size(); i++){
        const auto prop = properties[i];
        const auto* const config = getPropConfigOrNull(prop);
        if(config != nullptr){
            _aidl_return->propConfigs.push_back(*config);
        }else{
            ALOGW("Requested config for undefined property: 0x%x", prop);
            _aidl_return->status = StatusCode::INVALID_ARG;
            _aidl_return->propConfigs.clear();
            return ::ndk::ScopedAStatus::ok();
        }
    }

    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtCanHalManager::get(const VehiclePropValue& requestedPropValue, VehicleExtCanGetValueResult* _aidl_return)
{
    _aidl_return->status = StatusCode::INVALID_ARG;
    _aidl_return->propValues = std::vector<VehiclePropValue>{};
    const auto* const config = getPropConfigOrNull(requestedPropValue.prop);
    if(config == nullptr){
        ALOGE("Failed to get value: config not found, property: 0x%x",
              requestedPropValue.prop);
        return ::ndk::ScopedAStatus::ok();
    }

    if(!checkReadPermission(*config)){
        return ::ndk::ScopedAStatus::ok();
    }

    const auto value = mHal->get(requestedPropValue, &(_aidl_return->status));
    if (value.get() != nullptr) {
        _aidl_return->propValues.push_back(*value);
    }

    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtCanHalManager::set(const VehiclePropValue& value, StatusCode* _aidl_return)
{
    const auto* const config = getPropConfigOrNull(value.prop);
    if(config == nullptr){
        ALOGE("Failed to set value: config not found, property: 0x%x", value.prop);
        *_aidl_return = StatusCode::INVALID_ARG;
        return ::ndk::ScopedAStatus::ok();
    }

    if(!checkWritePermission(*config)){
        *_aidl_return = StatusCode::ACCESS_DENIED;
        return ::ndk::ScopedAStatus::ok();
    }

    *_aidl_return = mHal->set(value);

    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtCanHalManager::debugDump(std::string* _aidl_return)
{
    *_aidl_return = "";
    return ::ndk::ScopedAStatus::ok();
}

void VehicleExtCanHalManager::init()
{
    int ret = 0;
    char errmsg[256];
    ALOGI("VehicleExtCanHalManager::init");

    errno = 0;
    ret = setpriority(PRIO_PROCESS, 0U, -9);
    if (0 != ret) {
        (void)strerror_r(errno, errmsg, sizeof(errmsg));
        ALOGE("%s setpriority() failed. (%d, %s)", __FUNCTION__, errno, errmsg);
    }

    // Initialize index with vehicle configurations received from VehicleHal.
    const auto supportedPropConfigs = mHal->listProperties();
    for (const auto& config : supportedPropConfigs) {
        mConfigsByPropId[config.prop] = config;
    }
}


VehicleExtCanHalManager::~VehicleExtCanHalManager()
{
    ALOGI("VehicleExtCanHalManager::dtor");
}

::ndk::ScopedAStatus VehicleExtCanHalManager::getValues(const std::vector<VehiclePropValue>& requestedPropValue,
    VehicleExtCanGetValueResult* _aidl_return)
{
    _aidl_return->status = StatusCode::INVALID_ARG;
    _aidl_return->propValues = std::vector<VehiclePropValue>{};
    for(auto itr = requestedPropValue.begin(); itr != requestedPropValue.end(); itr++){
        const auto* const config = getPropConfigOrNull(itr->prop);
        if(config == nullptr){
            ALOGE("Failed to get value: config not found, property: 0x%x",itr->prop);
            return ::ndk::ScopedAStatus::ok();
        }
        if(!checkReadPermission(*config)){
            return ::ndk::ScopedAStatus::ok();
        }
    }
    StatusCode status;
    const auto PropValue = mHal->getValues(requestedPropValue, &status);
    if(StatusCode::OK == status){
        _aidl_return->status = StatusCode::OK;
        _aidl_return->propValues = PropValue;
    }

    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtCanHalManager::setValues(const std::vector<VehiclePropValue>& value, StatusCode* _aidl_return)
{
    for(auto itr = value.begin(); itr != value.end(); itr++){
        const auto prop = itr->prop;
        const auto* const config = getPropConfigOrNull(prop);
        if(config == nullptr){
            ALOGE("Failed to set value: config not found, property: 0x%x", prop);
            *_aidl_return = StatusCode::INVALID_ARG;
            return ::ndk::ScopedAStatus::ok();
        }

        if(!checkWritePermission(*config)){
            *_aidl_return = StatusCode::ACCESS_DENIED;
            return ::ndk::ScopedAStatus::ok();
        }
    }
    *_aidl_return = mHal->setValues(value);

    return ::ndk::ScopedAStatus::ok();
}

bool VehicleExtCanHalManager::checkWritePermission(const VehiclePropConfig &config) const
{
    if ((config.access != VehiclePropertyAccess::WRITE) &&
        (config.access != VehiclePropertyAccess::READ_WRITE)) {
        ALOGW("Property 0%x has no write access", config.prop);
        return false;
    }else{
        return true;
    }
}

bool VehicleExtCanHalManager::checkReadPermission(const VehiclePropConfig &config) const
{
    if ((config.access != VehiclePropertyAccess::READ) &&
        (config.access != VehiclePropertyAccess::READ_WRITE)) {
        ALOGW("Property 0%x has no read access", config.prop);
        return false;
    }else{
        return true;
    }
}

const VehiclePropConfig* VehicleExtCanHalManager::getPropConfigOrNull(const int32_t prop) const
{
    const auto it = mConfigsByPropId.find(prop);
    if (it == mConfigsByPropId.end()) {
        return nullptr;
    }
    return &(it->second);
}

::ndk::ScopedAStatus VehicleExtCanHalManager::subscribe(const std::shared_ptr<IVehicleCallback>& callback,
                                     const std::vector<SubscribeOptions>& options, StatusCode* _aidl_return)
{
    ::ndk::ScopedAStatus result;
    result = mSubscribeFunction(callback, options, 2 /*maxSharedMemoryFileCount, currently unused*/);
    *_aidl_return = result.isOk()? StatusCode::OK:StatusCode::INTERNAL_ERROR;
    return result;
}

::ndk::ScopedAStatus VehicleExtCanHalManager::unsubscribe(const std::shared_ptr<IVehicleCallback>& callback, int32_t propId, StatusCode* _aidl_return)
{
    ::ndk::ScopedAStatus result;
    result = mUnsubscribeFunction(callback, std::vector<int32_t>{propId});
    *_aidl_return = result.isOk()? StatusCode::OK:StatusCode::INTERNAL_ERROR;
    return result;
}

}  // namespace can
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

