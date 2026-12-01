/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle;
@JavaDerive(equals=true, toString=true) @VintfStability
parcelable VehicleExtCanGetValueResult {
    android.hardware.automotive.vehicle.StatusCode status;
    android.hardware.automotive.vehicle.VehiclePropValue[] propValues;
}