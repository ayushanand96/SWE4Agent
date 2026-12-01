/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtCanHalManager_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtCanHalManager_H_

#include <unordered_map>
#include "VehicleExtCanHal.h"
#include "OemVehicleHalCommon.h"
#include <aidl/android/hardware/automotive/vehicle/IVehicleCallback.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/BnVehicleExtCan.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace can {

using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

#define UNUSED(x) ((void)x)

/**
 * This class is a thick proxy between IVehicle HIDL interface and vendor's implementation.
 *
 * It has some boilerplate code like batching and caching property values, checking permissions,
 * etc. Vendors must implement VehicleHal class.
 */
class VehicleExtCanHalManager : public BnVehicleExtCan {
public:
    VehicleExtCanHalManager(std::vector<impl::OemVehicleHalCommon*> halFunctions, DefaultVehicleHal* hal);
    virtual ~VehicleExtCanHalManager();
    void init();

    // ---------------------------------------------------------------------------------------------
    // Methods derived from IVehicleExtCan
    ::ndk::ScopedAStatus getAllPropConfigs(std::vector<VehiclePropConfig>* const _aidl_return) override;
    ::ndk::ScopedAStatus getPropConfigs(const std::vector<int32_t>& props, VehicleExtCanGetConfigResult* _aidl_return) override;
    ::ndk::ScopedAStatus get(const VehiclePropValue& requestedPropValue, VehicleExtCanGetValueResult* _aidl_return) override;
    ::ndk::ScopedAStatus set(const VehiclePropValue& value, StatusCode* _aidl_return) override;
    ::ndk::ScopedAStatus subscribe(const std::shared_ptr<IVehicleCallback>& callback,
                                     const std::vector<SubscribeOptions>& options, StatusCode* _aidl_return) override;
    ::ndk::ScopedAStatus unsubscribe(const std::shared_ptr<IVehicleCallback>& callback, int32_t propId, StatusCode* _aidl_return) override;
    ::ndk::ScopedAStatus debugDump(std::string* _aidl_return) override;

    ::ndk::ScopedAStatus getValues(const std::vector<VehiclePropValue>& requestedPropValue, VehicleExtCanGetValueResult* _aidl_return) override;
    ::ndk::ScopedAStatus setValues(const std::vector<VehiclePropValue>& value, StatusCode* _aidl_return) override;

private:
    bool checkWritePermission(const VehiclePropConfig &config) const;
    bool checkReadPermission(const VehiclePropConfig &config) const;
    const VehiclePropConfig* getPropConfigOrNull(const int32_t prop) const;

    VehicleExtCanHal* mHal;
    std::unordered_map<int32_t, VehiclePropConfig> mConfigsByPropId;

    std::function<::ndk::ScopedAStatus( const std::shared_ptr<IVehicleCallback>&, const std::vector<SubscribeOptions>&, int32_t)> mSubscribeFunction = nullptr;
    std::function<::ndk::ScopedAStatus( const std::shared_ptr<IVehicleCallback>&, const std::vector<int32_t>&)> mUnsubscribeFunction = nullptr;
};
}  // namespace can
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor


#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_OemVehicleHalManager_H_
