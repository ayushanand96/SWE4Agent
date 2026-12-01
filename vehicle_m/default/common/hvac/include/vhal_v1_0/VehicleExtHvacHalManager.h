/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtHvacHalManager_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtHvacHalManager_H_

#include <inttypes.h>
#include <stdint.h>
#include <sys/types.h>

#include <list>
#include <map>
#include <memory>
#include <set>
#include <system_error>

#include "VehicleExtHvacHal.h"
#include "OemVehicleHalCommon.h"
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/BnVehicleExtHvac.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace hvac {

using namespace android;
using namespace android::hardware;
using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;
using ::android::sp;

/**
 * @brief VehicleExtHvacHalManager class.
 * This class is a thick proxy between IVehicle HIDL interface and vendor's implementation.
 *
 * It has some boilerplate code like batching and caching property values, checking permissions,
 * etc. Vendors must implement VehicleHal class.
 */
class VehicleExtHvacHalManager : public BnVehicleExtHvac {
public:
    VehicleExtHvacHalManager(std::vector<impl::OemVehicleHalCommon*> halFunctions);
    virtual ~VehicleExtHvacHalManager();
    void init();

    // ---------------------------------------------------------------------------------------------
    // Methods derived from IVehicleExtHvac
    ::ndk::ScopedAStatus registerCallback(const std::shared_ptr<IVehicleExtHvacCallback>& callback) override;
    ::ndk::ScopedAStatus unregisterCallback() override;
    ::ndk::ScopedAStatus setValues(const std::vector<VehicleExtHvacPropValue>& values) override;
    ::ndk::ScopedAStatus setClientState(VehicleExtHvacClientState state) override;

private:
    // Events received from VehicleHal
    void onHalEvent(std::vector<VehiclePropValue> values);

private:
    VehicleExtHvacHal* mHal;
    std::shared_ptr<IVehicleExtHvacCallback> mCallback;
    int mRequestId;
};
}  // namespace hvac
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor


#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtHvacHalManager_H_
