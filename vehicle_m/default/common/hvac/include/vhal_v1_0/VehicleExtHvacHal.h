/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtHvacHal_H
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtHvacHal_H

#include <OemVehicleHalTypes.h>
#include <VehicleObjectPool.h>

#define HAL_FUNC_ID_HVAC "hvac"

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

/**
 * This is a low-level vehicle hal interface that should be implemented by
 * Vendor.
 */
class VehicleExtHvacHal {
public:
    using ExtHalEventFunction = std::function<void(std::vector<VehiclePropValue>)>;

    virtual ~VehicleExtHvacHal() {}
    virtual void setValues(const std::vector<VehicleExtHvacPropValue> values) = 0;
    virtual void setClientState(VehicleExtHvacClientState state) = 0;

    /**
    * @fn void init(const ExtHalEventFunction& onExtHalEvent)
    * @brief  Initializes the class with a given ExtHalEventFunction.
    * @param  onExtHalEvent[in] : The ExtHalEventFunction to be set.
    */
    void init(const ExtHalEventFunction& onExtHalEvent) {
        mOnExtHalEvent = onExtHalEvent;
    }

protected:
    void doExtHalEvent(const std::vector<VehiclePropValue>& values) {
        if (mOnExtHalEvent != nullptr) {
            mOnExtHalEvent(values);
        }
    }

private:
    ExtHalEventFunction mOnExtHalEvent;
};
}  // namespace hvac
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor


#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleExtHvacHal_H
