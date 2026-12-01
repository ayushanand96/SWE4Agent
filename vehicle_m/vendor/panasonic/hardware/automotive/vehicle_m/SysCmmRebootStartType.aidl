/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/**
 * Reboot start type from SysCmmService.
 */
@VintfStability
@Backing(type="int")
enum SysCmmRebootStartType {
    INVALID = -1,
    HOT = 0,
    COLD = 1,
}
