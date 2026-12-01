/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

@VintfStability
@Backing(type="int")
enum VehiclePropertyGroup {
    /**
     * Properties declared in AOSP must use this flag.
     */
    SYSTEM      = android.hardware.automotive.vehicle.VehiclePropertyGroup.SYSTEM,

    /**
     * Properties declared by vendors must use this flag.
     */
    VENDOR      = android.hardware.automotive.vehicle.VehiclePropertyGroup.VENDOR,

    MASK        = android.hardware.automotive.vehicle.VehiclePropertyGroup.MASK,

    /**
     * Properties declared by Oem(Pana) must have this flag.
     */
    OEM = 0x40000000,
}
