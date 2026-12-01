/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHalUser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHalUser_H_

#include <map>
#include <vector>
#include <memory>
#include <unordered_set>
#include <utils/SystemClock.h>
#include <VehiclePropertyStore.h>
#include <VehicleObjectPool.h>
#include "OemVehicleHalCommon.h"
#include "DefaultConfigUser.h"

#include "common/CanWrapper.h"
#include "mcuser/user/User.h"
#include "common/GlobalMutex.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

class CanWrapper;

using namespace android;
using namespace android::hardware;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace std::placeholders;

class OemVehicleHalUser : public OemVehicleHalCommon {
public:
    using VehiclePropValuePtr = recyclable_ptr<VehiclePropValue>;
    OemVehicleHalUser(VehiclePropertyStore* propStore, IVehicleHardware* VehicleHal);

    virtual ~OemVehicleHalUser();
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                            StatusCode* outStatus);
    StatusCode set(const VehiclePropValue& propValue);
    void onCreate();
    void initStaticConfig();
    bool setPropertyFromVehicle(const VehiclePropValue& propValue);
    bool isOwnedProperty(const int32_t propId) override; // MISRA C++-2008 Rule 7-1-1 CID:716293

private:
    VehiclePropertyStore* mPropStore;
    CanWrapper* pCanWrapper;
    mcuser::User mUserHal;

    static void callbackFunc( void* const arg, const int type, const struct canfd_frame candata); // MISRA C++-2008 Rule 7-1-1 CID:5177497 5177428 5177490
    void callbackToCanWrapper(const int type, const struct canfd_frame candata); // MISRA C++-2008 Rule 7-1-1 CID:5177422 5177377
};

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_OemVehicleHalUser_H_
