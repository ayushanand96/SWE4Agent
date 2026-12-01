/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_common_ipc_VehicleExtIpcHalManager_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_common_ipc_VehicleExtIpcHalManager_H_

#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/BnVehicleExtIpc.h>
#include "VehicleExtIpcHal.h"
#include "OemVehicleHalCommon.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace ipc {

using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

/**
 * @brief VehicleExtIpcHalManager class.
 * This class is a thick proxy between IVehicle HIDL interface and vendor's implementation.
 *
 * It has some boilerplate code like batching and caching property values, checking permissions,
 * etc. Vendors must implement VehicleHal class.
 */
class VehicleExtIpcHalManager : public BnVehicleExtIpc {
public:
    VehicleExtIpcHalManager(std::vector<impl::OemVehicleHalCommon*> halFunctions);
    virtual ~VehicleExtIpcHalManager();
    void init() const;
    IVehicleExtIpcSysCmm* getSysCmmAdapter() const {return mHal->getSysCmmAdapter();};

    // ---------------------------------------------------------------------------------------------
    // Methods derived from IVehicleExtIpc
    ::ndk::ScopedAStatus registerCallback(const std::shared_ptr<IVehicleExtIpcCallback>& cb) override;
    ::ndk::ScopedAStatus sendBootCompleted() override;
    ::ndk::ScopedAStatus sendUserStartingFromFirstForegroundUser() override;
    ::ndk::ScopedAStatus notifyDisplayState(const bool dispState) override;
    ::ndk::ScopedAStatus setDebug(const bool debug) override;
    ::ndk::ScopedAStatus isDebug(bool* _aidl_return) override;

    binder_status_t dump(int fd, const char** args, uint32_t numArgs) override;
  private:
    VehicleExtIpcHal* mHal;

#ifdef VHAL_IPC_TEST
public:
    friend class VehicleExtIpcManagerTest;
#endif // VHAL_IPC_TEST
};

}  // namespace ipc
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_common_ipc_VehicleExtIpcHalManager_H_
