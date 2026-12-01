/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/**
 * Deactivation Suppression reason params.
 */
@VintfStability
@Backing(type="int")
enum SysCmmDeactivationSuppressionReason {
    INVALID = -1,
    BACKUP_RESTORE = 0,
    SETTINGS = 1,
    GCC = 2,
    OTA = 3,
    PERSONALIZATION = 4
}
