/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarDataConverter_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarDataConverter_H_

#include <VehicleUtils.h>
#include <VehicleObjectPool.h>
#include <OemVehicleHalCarDataParser.h>
#include <OemVehicleHalTypes.h>

#define SENDTOCAN     1
#define READFROMCAN   2

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Car {
extern float g_fuel_capacity;
extern float s_accumulated_distance[4];
extern uint32_t s_sample_count;
extern int64_t s_wheel_ticks[4];
using namespace android;
using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;

using VehiclePropValuePtr = recyclable_ptr<VehiclePropValue>;
using VehiclePropData = V1_0::impl::Car::OemVehicleCarDataParser::VehiclePropData;

class OemVehicleCarDataConverter{
public:
    OemVehicleCarDataConverter();
    ~OemVehicleCarDataConverter();
    StatusCode Write_main_proc(VehiclePropValue &inValue);
    StatusCode Read_main_proc(OemVehicleCarDataParser::VehiclePropData &inValue, const uint32_t canid);
    int32_t getbufferdata(const int32_t Property_ID) const;
private:
    int32_t get_Propertyinfo(const int32_t Property_ID,int &changemode,int &access) const;
    int32_t get_configArray(const int32_t Property_ID,std::vector<int32_t> &configArray) const;
    StatusCode Mode_static_send_proc(const VehiclePropValue &inValue) const;
    StatusCode Mode_onchange_send_proc(VehiclePropValue &inValue) const;
    StatusCode Mode_continus_send_proc(VehiclePropValue &inValue) const;
    StatusCode Mode_static_read_proc(OemVehicleCarDataParser::VehiclePropData &inValue) const;
    StatusCode Mode_onchange_read_proc(OemVehicleCarDataParser::VehiclePropData &inValue, const uint32_t canid);
    StatusCode Mode_continus_read_proc(OemVehicleCarDataParser::VehiclePropData &inValue, const uint32_t canid);
    int32_t setbufferdata(const int32_t Property_ID, const int32_t value);

    int32_t g_parkingbreak_value = 0;
    int32_t g_car_direction = 0;
    int32_t g_car_speed = 0;
    int32_t g_pressure = toInt(VehicleUnit::PSI);
    int32_t g_wheel_tick = 0;
};

}  // Car
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif