/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPasaBridge.h — the Panasonic vehicle_m base types, aliased into
 * the honda::oem namespace so HondaModuleBase and the generated domain
 * modules bind to the actual OemVehicleHalCommon
 * (vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl)
 * without touching any per-domain source.
 *
 * The real headers ship in the vehicle_m tree
 * (pasa-cdc-unified-a16-rel1.0); this file only forwards to them —
 * it does not vendor Panasonic source.
 */
#pragma once


// Real Panasonic base + AIDL vehicle types (resolved from the vehicle_m
// build; see Android.bp static_libs).
#include "OemVehicleHalCommon.h"     // OemVehicleHalCommon
#include <VehiclePropertyStore.h>                      // VehiclePropertyStore
#include <IVehicleHardware.h>                          // IVehicleHardware

namespace honda {
namespace oem {

namespace pasa =
    ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl;

using OemVehicleHalCommon = pasa::OemVehicleHalCommon;

using ::aidl::android::hardware::automotive::vehicle::StatusCode;
using ::aidl::android::hardware::automotive::vehicle::VehiclePropValue;
using VehiclePropValuePtr = pasa::VehiclePropValuePtr;

using ::android::hardware::automotive::vehicle::VehiclePropertyStore;
using ::android::hardware::automotive::vehicle::IVehicleHardware;

// Config types (ConfigDeclaration is the AOSP DefaultVehicleHal helper;
// the rest are the AIDL vehicle types) — used by the generated
// DefaultConfigHonda<Domain>.h arrays.
using ::android::hardware::automotive::vehicle::ConfigDeclaration;
using ::aidl::android::hardware::automotive::vehicle::RawPropValues;
using ::aidl::android::hardware::automotive::vehicle::VehicleAreaConfig;
using ::aidl::android::hardware::automotive::vehicle::VehiclePropConfig;
using ::aidl::android::hardware::automotive::vehicle::VehiclePropertyAccess;
using ::aidl::android::hardware::automotive::vehicle::VehiclePropertyChangeMode;
using ::aidl::android::hardware::automotive::vehicle::VehiclePropertyStatus;
using ::aidl::android::hardware::automotive::vehicle::VehicleVendorPermission;

}  // namespace oem
}  // namespace honda

