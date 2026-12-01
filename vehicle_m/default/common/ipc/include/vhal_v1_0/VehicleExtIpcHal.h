/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_common_ipc_VehicleExtIpcHal_H
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_common_ipc_VehicleExtIpcHal_H
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/IVehicleExtIpcCallback.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/IVehicleExtIpcSysCmm.h>

#define HAL_FUNC_ID_IPC "ipc"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace ipc {

using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

/**
 * @brief BaseState class. This is a low-level vehicle hal interface that should be implemented by Vendor.
 */
class VehicleExtIpcHal {
public:
    virtual ~VehicleExtIpcHal() {}

public:
    virtual void sendBootCompleted()const = 0;
    virtual void sendUserStartingFromFirstForegroundUser()const = 0;
    virtual void notifyDisplayState(bool dispState)const = 0;
    virtual void setDebug(bool debug)const = 0;
    virtual bool isDebug()const = 0;

    // for SysCmmService
    virtual IVehicleExtIpcSysCmm* getSysCmmAdapter()const = 0;


    /**
     * @brief Dump method forwarded from HIDL's debug().
     * By default it doesn't dump anything and let caller dump its properties, but it could be
     * override to change the behavior. For example:
     * - To augment caller's dump, it should dump its state and return true.
     * - To not dump anything at all, it should just return false.
     * - To provide custom dump (like dumping just specific state or executing a custom command),
     *   it should check if options is not empty, handle the options accordingly, then return false.
     *
     * @param handle handle used to dump the contents.
     * @param options options passed to dump.
     * @return whether the caller should dump its state.
     */
    virtual bool dump(const int& handle, const std::vector<std::string>& options) = 0;

    /**
     * @brief Registers a IVehicleExtIpcCallback.
     * @param cb[in] : The callback to be registered.
     */
    void registerCallback(const std::shared_ptr<IVehicleExtIpcCallback>& cb);

protected:
    /**
     * @brief Apply CarPowerPolicy.
     * @param policy[in] : The policy id string to set.
     * @return Result.
     */
    virtual ::ndk::ScopedAStatus applyPowerPolicy(const std::string policy) const;

    /**
     * @brief Set CarPowerPolicyGroup.
     * @param policyGroup[in] : The policy group id string to set.
     * @return Result.
     */
    virtual ::ndk::ScopedAStatus setPowerPolicyGroup(const std::string policyGroup) const;

    /**
     * @brief Return whether callback is registered or not.
     * @return true: registered/ false: NOT registered.
     */
    bool hasVehicleExtIpcCallback() const;

    /**
     * @brief Notify HAL Client that Car Service is started.
     * @return Result.
     */
    virtual ::ndk::ScopedAStatus notifyCarServiceStarted();

private:
    std::shared_ptr<IVehicleExtIpcCallback> mStoredCallback;
    bool mShouldNotifyCarServiceStarted{false};
};

}  // namespace ipc
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_common_ipc_VehicleExtIpcHal_H
