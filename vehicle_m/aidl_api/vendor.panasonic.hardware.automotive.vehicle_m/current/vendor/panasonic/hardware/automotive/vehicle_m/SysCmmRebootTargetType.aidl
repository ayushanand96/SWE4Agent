/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/**
 * RESET_IF(PSDCD)
 * Reboot Reason Type from SysCmmManager.
 */
@VintfStability
@Backing(type="int")
enum SysCmmRebootTargetType {
    INVALID = -1,
    GVM = 0,
    SYSTEM = 1,
}
