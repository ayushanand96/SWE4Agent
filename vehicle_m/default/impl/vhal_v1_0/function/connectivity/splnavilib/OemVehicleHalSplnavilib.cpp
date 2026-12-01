/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "OemVehicleHalSplnavilib"
#include <utils/SystemClock.h>
#include <android-base/macros.h>
#include <log/log.h>
#include "OemVehicleHalSplnavilib.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace splnavilib {

OemVehicleHalSplnavilib::OemVehicleHalSplnavilib(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal)
{
    // 管轄するVehiclePropertyのconfigと初期値をVehiclePropertyStoreに登録
    constexpr size_t kVehiclePropertiesSplnavilibSize = sizeof(kVehiclePropertiesSplnavilib) / sizeof(kVehiclePropertiesSplnavilib[0]);
    initStaticConfig(kVehiclePropertiesSplnavilib, kVehiclePropertiesSplnavilibSize);
}

OemVehicleHalSplnavilib::~OemVehicleHalSplnavilib()
{
}

// // 管轄するVehiclePropertyに対してアプリからgetされた際にコールされるメソッド
// //   -> 基底クラスの実装(空関数)をそのまま利用するため、override不要
// void OemVehicleHalSampleIpc::onCreate()
// {
// }

// 自クラスの管轄するVehicleProperty Idかどうかを判定するメソッド
bool OemVehicleHalSplnavilib::isOwnedProperty(int32_t propId)
{
    bool isOwned = false;

    switch (propId){
        case toInt(Pana_VehicleProperty::VENDOR_SPL_CURRENTNAVI):
        case toInt(Pana_VehicleProperty::VENDOR_SPL_LASTMAP):
            isOwned = true;
            break;
        default:
            isOwned = false;
            break;
    }
    return isOwned;
}

// // 管轄するVehiclePropertyに対してアプリからgetされた際にコールされるメソッド
// //   -> 基底クラスの実装をそのまま利用するため、override不要
// VehiclePropValuePtr OemVehicleHalSampleIpc::get(
//         const VehiclePropValue& requestedPropValue,
//         StatusCode* outStatus)
// {
// }

// // VechicleHAL基点でVehiclePropertyを更新するためのメソッド
// //   -> 基底クラスの実装をそのまま利用するため、override不要
// bool OemVehicleHalSampleIpc::setPropertyFromVehicle(const VehiclePropValue& propValue)
// {
// }

// // 管轄するVehiclePropertyに対してアプリからsetされた際にコールされるメソッド
// //   -> 基底クラスの実装をそのまま利用するため、override不要
// StatusCode OemVehicleHalSampleIpc::set(const VehiclePropValue& propValue)
// {
// }

// // INT32型のVehiclePropertyを生成するメソッド
// // 参考実装: /hardware/interfaces/automotive/vehicle/2.0/default/impl/vhal_v2_0/DefaultVehicleHalServer.cpp
// VehiclePropValuePtr OemVehicleHalSplnavilib::createIntPropertyValue(
//         const VehicleProperty propId,
//         const int32_t value
// ) {
// }

}  // namespace splnavilib
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
