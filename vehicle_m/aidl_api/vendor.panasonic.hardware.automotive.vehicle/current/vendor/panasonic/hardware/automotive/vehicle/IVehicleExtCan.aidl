/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */
///////////////////////////////////////////////////////////////////////////////
// THIS FILE IS IMMUTABLE. DO NOT EDIT IN ANY CASE.                          //
///////////////////////////////////////////////////////////////////////////////

// This file is a snapshot of an AIDL file. Do not edit it manually. There are
// two cases:
// 1). this is a frozen version file - do not edit this in any case.
// 2). this is a 'current' file. If you make a backwards compatible change to
//     the interface (from the latest frozen version), the build system will
//     prompt you to update this file with `m <name>-update-api`.
//
// You must not make a backward incompatible change to any AIDL file built
// with the aidl_interface module type with versions property set. The module
// type is used to build AIDL files in a way that they can be used across
// independently updatable components of the system. If a device is shipped
// with such a backward incompatible change, it has a high risk of breaking
// later when a module using the interface is updated, e.g., Mainline modules.

package vendor.panasonic.hardware.automotive.vehicle;
@VintfStability
interface IVehicleExtCan {
  String debugDump();
  vendor.panasonic.hardware.automotive.vehicle.VehicleExtCanGetValueResult get(in android.hardware.automotive.vehicle.VehiclePropValue requestedPropValue);
  android.hardware.automotive.vehicle.VehiclePropConfig[] getAllPropConfigs();
  vendor.panasonic.hardware.automotive.vehicle.VehicleExtCanGetConfigResult getPropConfigs(in int[] props);
  vendor.panasonic.hardware.automotive.vehicle.VehicleExtCanGetValueResult getValues(in android.hardware.automotive.vehicle.VehiclePropValue[] requestedPropValue);
  android.hardware.automotive.vehicle.StatusCode set(in android.hardware.automotive.vehicle.VehiclePropValue propValue);
  android.hardware.automotive.vehicle.StatusCode setValues(in android.hardware.automotive.vehicle.VehiclePropValue[] propValues);
  android.hardware.automotive.vehicle.StatusCode subscribe(in android.hardware.automotive.vehicle.IVehicleCallback callback, in android.hardware.automotive.vehicle.SubscribeOptions[] options);
  android.hardware.automotive.vehicle.StatusCode unsubscribe(in android.hardware.automotive.vehicle.IVehicleCallback callback, in int propId);
}
