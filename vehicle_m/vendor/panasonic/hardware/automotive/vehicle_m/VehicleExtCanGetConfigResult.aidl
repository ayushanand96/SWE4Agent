/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;
@JavaDerive(equals=true, toString=true) @VintfStability
parcelable VehicleExtCanGetConfigResult {
    android.hardware.automotive.vehicle.StatusCode status;
    android.hardware.automotive.vehicle.VehiclePropConfig[] propConfigs;
}