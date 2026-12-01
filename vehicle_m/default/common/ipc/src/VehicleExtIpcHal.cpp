
/*
* Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
*/
#define LOG_TAG "VehicleExtIpcHal"
#include <log/log.h>
#include "VehicleExtIpcHal.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace ipc {

using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

/**
 * @brief Registers a IVehicleExtIpcCallback.
 * @param cb[in] : The callback to be registered.
 */
void VehicleExtIpcHal::registerCallback(const std::shared_ptr<IVehicleExtIpcCallback>& cb) {
    if (cb == nullptr) {
        ALOGE("Callback is NULL");
        return;
    }

    mStoredCallback = cb;

    if (mShouldNotifyCarServiceStarted) {
        ALOGI("VhalCompanionService started late. Sending Car Service Started notification");
        mStoredCallback->onCarServiceStarted();
        mShouldNotifyCarServiceStarted = false;
    }
}

::ndk::ScopedAStatus VehicleExtIpcHal::applyPowerPolicy(const std::string policy) const {
    ::ndk::ScopedAStatus status;
    if (mStoredCallback == nullptr) {
        status = ::ndk::ScopedAStatus::fromExceptionCodeWithMessage(EX_ILLEGAL_STATE, "Callback is not registered");
    } else if (policy.empty()) {
        status = ::ndk::ScopedAStatus::fromExceptionCodeWithMessage(EX_ILLEGAL_ARGUMENT, "Policy is empty");
    } else {
        status = mStoredCallback->onApplyPowerPolicy(policy.c_str());
    }
    return status;
}

/**
 * @brief Set CarPowerPolicyGroup.
 * @param policyGroup[in] : The policy group id string to set.
 * @return Result.
 */
::ndk::ScopedAStatus VehicleExtIpcHal::setPowerPolicyGroup(const std::string policyGroup) const {
    ::ndk::ScopedAStatus status;
    if (mStoredCallback == nullptr) {
        status = ::ndk::ScopedAStatus::fromExceptionCodeWithMessage(EX_ILLEGAL_STATE, "Callback is not registered");
    } else if (policyGroup.empty()) {
        status = ::ndk::ScopedAStatus::fromExceptionCodeWithMessage(EX_ILLEGAL_ARGUMENT, "PolicyGroup is empty");
    } else {
        status = mStoredCallback->onSetPowerPolicyGroup(policyGroup.c_str());
    }
    return status;
}

/**
 * @brief Return whether callback is registered or not.
 * @return true: registered/ false: NOT registered.
 */
bool VehicleExtIpcHal::hasVehicleExtIpcCallback() const {
    return (mStoredCallback != nullptr);
}

/**
 * @brief Notify HAL Client that Car Service is started.
 * @return Result.
 */
::ndk::ScopedAStatus VehicleExtIpcHal::notifyCarServiceStarted() {
    ::ndk::ScopedAStatus status;
    if (mStoredCallback == nullptr) {
        status = ::ndk::ScopedAStatus::fromExceptionCodeWithMessage(EX_ILLEGAL_STATE, "Callback is not registered");
        mShouldNotifyCarServiceStarted = true;
    } else {
        status = mStoredCallback->onCarServiceStarted();
    }
    return status;
}

}  // namespace ipc
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
