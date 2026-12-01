/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHalCar_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHalCar_H_

#include "OemVehicleHalCommon.h"
#include "OemVehicleHalCarDataParser.h"
#include "OemVehicleHalCarInfoDefine.h"
#include "OemVehicleHalCarDataConverter.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Car {

using namespace aidl::android::hardware::automotive::vehicle;

#define HAL_FUNC_ID_CAR "Car"

class OemVehicleHalCar : public OemVehicleHalCommon {
public:
    using VehiclePropValuePtr = android::hardware::automotive::vehicle::recyclable_ptr<VehiclePropValue>;
    OemVehicleHalCar(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);

    virtual ~OemVehicleHalCar();
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                            StatusCode* const outStatus);
    StatusCode set(const VehiclePropValue& propValue);
    void onCreate();
    void initCarConfig();
    bool setPropertyFromVehicle(const VehiclePropValue& propValue);
    bool isOwnedProperty(const int32_t propId) override;

    std::string getName() const {return HAL_FUNC_ID_CAR;};
    void SetVehicleSignal(const int type, const struct canfd_frame candata);

private:
    VehiclePropertyStore* mPropStore;
    OemVehicleCarDataParser *mDataParser;
    OemVehicleCarDataConverter *mDataConverter;
    std::thread acc_monitor_thread;
    std::atomic<bool> running;

    void MonitorAccStatus();
    StatusCode init_wheel_tick();
    bool Get_GCC_data(const unsigned short id, const unsigned short size, unsigned char * const data) const;
    bool Set_Gcc_PropValue(VehiclePropValue &property);
    static void callbackFunc(void* const arg, const int type, const struct canfd_frame candata);
    StatusCode checkPropValue(const VehiclePropValue& PropValue) const;
    VehiclePropValue copyVehiclePropValue(const VehiclePropValue& propValue) const;
    int checkCanData(const canfd_frame candata);
};

}  // namespace Car
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_OemVehicleHalCar_H_