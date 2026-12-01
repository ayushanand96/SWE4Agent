/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */

#define LOG_TAG "automotive.vehicle@1.0-impl"

#include "VehicleExtHvacHalManager.h"

#include <cmath>
#include <errno.h>
#include <fstream>
#include <mutex>
#include <sys/resource.h>

#include <android/log.h>
#include <VehicleUtils.h>
#include "OemVehicleHalHvac.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace hvac {
using namespace std::placeholders;

VehicleExtHvacHalManager::VehicleExtHvacHalManager(std::vector<impl::OemVehicleHalCommon*> halFunctions)
    : mRequestId(0) {
    ALOGI("HVAC VehicleExtHvacHalManager:Start");

    impl::hvac::OemVehicleHalHvac* hvacHal = nullptr;

    for(impl::OemVehicleHalCommon* const halFunction : halFunctions) {
        if (halFunction->getName() == HAL_FUNC_ID_HVAC) {
            hvacHal = static_cast<impl::hvac::OemVehicleHalHvac*>(halFunction);
        }
    }
    mHal = dynamic_cast<VehicleExtHvacHal*>(hvacHal);
    if (nullptr == mHal) {
        ALOGE("hvacHal cast error");
    }
    init();
    ALOGI("HVAC VehicleExtHvacHalManager:End");
}

/**
 * @fn VehicleExtHvacHalManager::~VehicleExtHvacHalManager()
 * @brief  Destructor for the VehicleExtHvacHalManager.
 */
VehicleExtHvacHalManager::~VehicleExtHvacHalManager()
{
    ALOGI("HVAC ~VehicleExtHvacHalManager");
}

void VehicleExtHvacHalManager::init()
{
    ALOGI("HVAC init:Start");
    if (nullptr != mHal) {
        mHal->init(std::bind(&VehicleExtHvacHalManager::onHalEvent, this, _1));
    }
    ALOGI("HVAC init:End");
}

void VehicleExtHvacHalManager::onHalEvent(std::vector<VehiclePropValue> values)
{
    ALOGI("HVAC onHalEvent:Start");
    if (mCallback != nullptr) {
        const size_t size = values.size();
        if (0U < size) {
            std::vector<VehicleExtHvacPropValue> vec;
            vec.resize(size);
            for (size_t i = 0U; i < size; i++) {
                vec[i].propId = values[i].prop;
                vec[i].areaId = values[i].areaId;
                if (0U < values[i].value.int32Values.size()) {
                    vec[i].intValue = values[i].value.int32Values[0];
                } else {
                    vec[i].intValue = 0;
                }
                if (0U < values[i].value.floatValues.size()) {
                    vec[i].floatValue = values[i].value.floatValues[0];
                } else {
                    vec[i].floatValue = 0.0F;
                }
            }
            mRequestId++;
            ALOGI("HVAC onHalEvent:onChanged");
            (void)mCallback->onChanged(mRequestId, vec);
        }
    }
    ALOGI("HVAC onHalEvent:End");
}

::ndk::ScopedAStatus VehicleExtHvacHalManager::registerCallback(const std::shared_ptr<IVehicleExtHvacCallback>& callback)
{
    mCallback = callback;
    ALOGI("HVAC %s(%d)", __FUNCTION__, __LINE__);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtHvacHalManager::unregisterCallback()
{
    mCallback = nullptr;
    ALOGI("HVAC %s(%d):HVAC", __FUNCTION__, __LINE__);
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtHvacHalManager::setValues(const std::vector<VehicleExtHvacPropValue>& values)
{
    if (nullptr != mHal) {
        mHal->setValues(values);
    }
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus VehicleExtHvacHalManager::setClientState(VehicleExtHvacClientState state)
{
    if (nullptr != mHal) {
        mHal->setClientState(state);
    }
    return ::ndk::ScopedAStatus::ok();
}
}  // namespace hvac
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
