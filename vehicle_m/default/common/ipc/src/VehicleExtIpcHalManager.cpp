/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "automotive.vehicle@1.0-impl"
#include <algorithm>
#include <log/log.h>
#include "VehicleExtIpcHalManager.h"
#include "OemVehicleHalIpc.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace ipc {

/**
 * @fn impl::ipc::OemVehicleHalIpc* findIpcHal(const std::vector<impl::OemVehicleHalCommon*> halFunctions)
 * @brief  Find the IPC HAL in the provided HAL functions.
 */
static impl::ipc::OemVehicleHalIpc* findIpcHal(const std::vector<impl::OemVehicleHalCommon*> halFunctions) {
    impl::ipc::OemVehicleHalIpc* ipcHal = nullptr;

    for(impl::OemVehicleHalCommon* const halFunction : halFunctions) {
        if (halFunction->getName() == HAL_FUNC_ID_IPC) {
            ipcHal = static_cast<impl::ipc::OemVehicleHalIpc*>(halFunction);
            break;
        }
    }

    return ipcHal;
}

/**
 * @fn VehicleExtIpcHalManager::VehicleExtIpcHalManager()
 * @brief  Constructor for the VehicleExtIpcHalManager.
 */
VehicleExtIpcHalManager::VehicleExtIpcHalManager(const std::vector<impl::OemVehicleHalCommon*> halFunctions) {
    ALOGI("VehicleExtIpcHalManager::ctor");

    impl::ipc::OemVehicleHalIpc* const ipcHal = findIpcHal(halFunctions);
    if (ipcHal == nullptr) {
        ALOGE("Failed to find IPC HAL in the provided HAL functions.");
        mHal = nullptr;
    } else {
        mHal = static_cast<VehicleExtIpcHal*>(ipcHal);
        init();
    }
}

/**
 * @fn VehicleExtIpcHalManager::~VehicleExtIpcHalManager()
 * @brief  Destructor for the VehicleExtIpcHalManager.
 */
VehicleExtIpcHalManager::~VehicleExtIpcHalManager() {
    ALOGI("VehicleExtIpcHalManager::dtor");
}

/**
 * @fn void VehicleExtIpcHalManager::init()
 * @brief  Initializes the VehicleExtIpcHalManager.
 */
void VehicleExtIpcHalManager::init() const {
    ALOGI("VehicleExtIpcHalManager::init");
}

/**
 * @fn ::ndk::ScopedAStatus VehicleExtIpcHalManager::registerCallback(const std::shared_ptr<::aidl::vendor::panasonic::hardware::automotive::vehicle_m::IVehicleExtIpcCallback>& cb)
 * @brief  Registers a callback to the VehicleExtIpcHal.
 * @param  cb[in] : The callback to be registered.
 * @return Void.
 */
::ndk::ScopedAStatus VehicleExtIpcHalManager::registerCallback(const std::shared_ptr<IVehicleExtIpcCallback>& cb) {
    mHal->registerCallback(cb);

    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn ::ndk::ScopedAStatus VehicleExtIpcHalManager::sendBootCompleted()
 * @brief  Sends a boot completed signal to the HAL.
 * @return Void.
 */
::ndk::ScopedAStatus VehicleExtIpcHalManager::sendBootCompleted()
{
    ALOGI("VehicleExtIpcHalManager::sendBootCompleted");

    mHal->sendBootCompleted();
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn Return<void> VehicleExtIpcHalManager::sendUserStartingFromFirstForegroundUser()
 * @brief  Sends a onUserStaring signal from VhalCompanionService to the HAL.
 * @return Void.
*/
::ndk::ScopedAStatus VehicleExtIpcHalManager::sendUserStartingFromFirstForegroundUser()
{
    ALOGI("VehicleExtIpcHalManager::sendUserStartingFromFirstForegroundUser");

    mHal->sendUserStartingFromFirstForegroundUser();
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn ::ndk::ScopedAStatus VehicleExtIpcHalManager::notifyDisplayState(const bool dispState)
 * @brief Send a display on/off ready event.
 * @param  dispState[in] : display on is true, display off is false.
 * @return Void.
 */
::ndk::ScopedAStatus VehicleExtIpcHalManager::notifyDisplayState(const bool dispState) {
    ALOGI("VehicleExtIpcHalManager::notifyDisplayState");

    mHal->notifyDisplayState(dispState);
    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn binder_status_t VehicleExtIpcHalManager::dump(int fd, const char** args,uint32_t numArgs)
 * @brief  Executes debug operations.
 * @param  fd[in] : File descriptor handle.
 * @param  options[in] : Vector of debug options.
 * @return Void.
 */
 binder_status_t VehicleExtIpcHalManager::dump(const int fd, const char** args,uint32_t numArgs) {
    std::vector<std::string> options(numArgs);
    (void)std::copy_n(args, numArgs, options.data());

    const bool shouldContinue = mHal->dump(fd, options);
    if (!shouldContinue) {
        ALOGI("Dumped HAL only");
        return STATUS_OK;
    }

    // // Do our dump
    // cmdDump(fd->data[0], options);
    return STATUS_OK;
}

/**
 * @fn ::ndk::ScopedAStatus VehicleExtIpcHalManager::setDebug(const bool debug)
 * @brief  Sets the debug mode for the HAL.
 * @param  debug[in] : The boolean value to set the debug mode to.
 * @return Void.
 */
::ndk::ScopedAStatus VehicleExtIpcHalManager::setDebug(const bool debug)
{
    mHal->setDebug(debug);

    return ::ndk::ScopedAStatus::ok();
}

/**
 * @fn ::ndk::ScopedAStatus VehicleExtIpcHalManager::isDebug(bool* _aidl_return)
 * @brief  Checks if the HAL is in debug mode.
 * @return True if the HAL is in debug mode, false otherwise.
 */
::ndk::ScopedAStatus VehicleExtIpcHalManager::isDebug(bool* _aidl_return)
{
    *_aidl_return = mHal->isDebug();
    return ndk::ScopedAStatus::ok();
}

}  // namespace ipc
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
