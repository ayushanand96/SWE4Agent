/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_splnavilib_OemVehicleHalSplnavilib_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_splnavilib_OemVehicleHalSplnavilib_H_

#include <VehiclePropertyStore.h>
#include "OemVehicleHalCommon.h"
#include "DefaultConfigSplnavilib.h"
#include <VehicleObjectPool.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace splnavilib {

using namespace android::hardware::automotive::vehicle;

class OemVehicleHalSplnavilib : public OemVehicleHalCommon {
// 基底クラスをoverrideするメンバ
public:
    using VehiclePropValuePtr = recyclable_ptr<VehiclePropValue>;
    OemVehicleHalSplnavilib(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);
    ~OemVehicleHalSplnavilib();
    bool isOwnedProperty(int32_t propId) override;
    std::string getName() const override {return "splnavilib";};

    // 以下のメンバは、基底クラスの実装をそのまま利用できるか使用しないため、override不要
    // void onCreate() override;
    // VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
    //                         StatusCode* outStatus) override;
    // StatusCode set(const VehiclePropValue& propValue) override
    // bool setPropertyFromVehicle(const VehiclePropValue& propValue) override;

// 機能毎のクラス独自のメンバ
private:
};

}  // namespace splnavilib
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_splnavilib_OemVehicleHalSplnavilib_H_
