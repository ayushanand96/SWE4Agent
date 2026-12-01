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
enum SysCmmRebootReason {
    INVALID = -1,
    DIAG = 0,
    GCC = 1,
    CAMERA_DIAG = 2,
    FAILURE_RECOVERY = 3,
    FACTORY_RESET = 100,
    RECOVERY_MODE = 101,
}
