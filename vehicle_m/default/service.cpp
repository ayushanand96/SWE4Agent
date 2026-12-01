/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023-2024
 */
#define LOG_TAG "vendor.automotive.vehicle_m@1.0-service"
#include <android/log.h>
#include <iostream>
#include <android/binder_process.h>
#include <android/binder_manager.h>
#include <DefaultVehicleHal.h>
#include <VehiclePropertyStore.h>
#include "impl/vhal_v1_0/OemVehicleHal.h"
#include "VehicleExtCanHalManager.h" // Add Vender Extention
#include "VehicleExtIpcHalManager.h" // Add Vender Extention
#include "VehicleExtHvacHalManager.h" // Add Vender Extention

using namespace android::hardware::automotive::vehicle;
using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0;
using vendor::panasonic::hardware::automotive::vehicle_m::V1_0::ipc::VehicleExtIpcHalManager;
using ::android::hardware::automotive::vehicle::DefaultVehicleHal;

int main(int /* argc */, char* /* argv */ []) {

    auto service = ::ndk::SharedRefBase::make<DefaultVehicleHal>(std::make_unique<impl::OemVehicleHal>());
    std::shared_ptr<impl::OemVehicleHal> mOemVehicleHal((impl::OemVehicleHal*)service->getHardware(), [](const impl::OemVehicleHal* const ptr) { (void)ptr;});

    ALOGI("Registering as service...");
    binder_exception_t err = AServiceManager_addService(
        service->asBinder().get(), "android.hardware.automotive.vehicle.IVehicle/default");
    if (err != EX_NONE) {
        ALOGE("failed to register android.hardware.automotive.vehicle service, exception: %d", err);
        return 1;
    }

    // Add Vender Extention START
    // Extention
    const auto serviceExtCan = ::ndk::SharedRefBase::make<can::VehicleExtCanHalManager>(mOemVehicleHal->getAllFunctions(), service.get());
    err = AServiceManager_addService(
        serviceExtCan->asBinder().get(), "vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtCan/default");
    if (err != EX_NONE) {
        ALOGE("failed to register vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtCan service, exception: %d", err);
        return 1;
    }
    // Add Vender Extention END
    // Add Vender Extention START
    // Extention
    const auto serviceExtIpc = ::ndk::SharedRefBase::make<VehicleExtIpcHalManager>(mOemVehicleHal->getAllFunctions());
    err = AServiceManager_addService(
        serviceExtIpc->asBinder().get(), "vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtIpc/default");
    if (err != EX_NONE) {
        ALOGE("failed to register vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtIpc service, exception: %d", err);
        return 1;
    }

    err = AServiceManager_addService(
        serviceExtIpc->getSysCmmAdapter()->asBinder().get(), "vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtIpcSysCmm/default");
    if (err != EX_NONE) {
        ALOGE("failed to register vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtIpcSysCmm service, exception: %d", err);
        return 1;
    }
    // Add Vender Extention END
    // Add Vender Extention START
    // Extention
    const auto serviceExtHvac = ::ndk::SharedRefBase::make<hvac::VehicleExtHvacHalManager>(mOemVehicleHal->getAllFunctions());
    err = AServiceManager_addService(
        serviceExtHvac->asBinder().get(), "vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtHvac/default");
    if (err != EX_NONE) {
        ALOGE("failed to register vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtHvac service, exception: %d", err);
        return 1;
    }
    // Add Vender Extention END

    if (!ABinderProcess_setThreadPoolMaxThreadCount(4)) {
        ALOGE("failed to set thread pool max thread count");
        return 1;
    }
    ABinderProcess_startThreadPool();

    ALOGI("Vehicle Service Ready");

    ABinderProcess_joinThreadPool();

    ALOGI("Vehicle Service Exiting");
    return 1;
}
