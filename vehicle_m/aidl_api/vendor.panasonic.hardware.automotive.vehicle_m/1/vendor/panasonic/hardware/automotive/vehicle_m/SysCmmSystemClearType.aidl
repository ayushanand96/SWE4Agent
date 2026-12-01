/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/**
 * System clear type from service.
 */
@VintfStability
@Backing(type="int")
enum SysCmmSystemClearType {
    INVALID = -1,
    FACTORY = 0,
    DIAG = 1,
    USER_DATA = 2,
    /*
     * After RecoveryMode, update status. Not used in SysCmm.
     */
    FACTORY_AFTER_RECOVERY_MODE = 100,
    DIAG_AFTER_RECOVERY_MODE = 101,
}
