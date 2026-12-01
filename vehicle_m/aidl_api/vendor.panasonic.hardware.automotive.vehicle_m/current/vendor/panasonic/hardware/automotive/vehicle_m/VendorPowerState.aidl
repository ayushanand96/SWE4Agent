/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/**
 * Vendor Power State.
 */
@VintfStability
@Backing(type="int")
enum VendorPowerState {
    INVALID         = -1,
    IDLE            = 0,
    FULL_OPERATION  = 1,
    SLEEP           = 2,
    DEEP_SLEEP      = 3,
    FORCE_SLEEP     = 4,
}
