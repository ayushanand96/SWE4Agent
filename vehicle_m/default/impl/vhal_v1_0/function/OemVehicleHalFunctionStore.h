/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_common_OemVehicleHalFunctionStore_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_common_OemVehicleHalFunctionStore_H_

#include "OemVehicleHalCommon.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {


class OemVehicleHalFunctionStore : public OemVehicleHalCommon {
public:
    OemVehicleHalFunctionStore(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);
    ~OemVehicleHalFunctionStore();
    void initialize();
    std::vector<OemVehicleHalCommon*> getAllFunctions();

protected:
    void addFunction(OemVehicleHalCommon* halFunction);

private:
    VehiclePropertyStore* mPropStore;
    IVehicleHardware* mOemVehicleHal;
    std::vector<OemVehicleHalCommon*> mHalFunctions;

private:
    std::string getPropertyManagingFunctionNameFromAllFunctions(int32_t propId);
};

// Queues a frame on the CAN receive thread of the OemVehicleHal behind
// vehicleHal, decoded there with the frames from vehiclehald. Defined in
// OemVehicleHal.cpp: OemVehicleHal.h cannot be included next to
// OemVehicleHalKey.h, which defines the same macros and enumerators.
void queueCanFrameOn(IVehicleHardware* vehicleHal, int type, const canfd_frame& candata);

}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_common_OemVehicleHalFunctionStore_H_
