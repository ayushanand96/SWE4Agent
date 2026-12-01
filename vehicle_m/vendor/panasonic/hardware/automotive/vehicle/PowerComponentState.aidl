/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle;

/*
 * Power Component State (Substitution of CarPowerPolicy)
 */
@VintfStability
@Backing(type="int")
enum PowerComponentState {
    DISABLED = 0,
    ENABLED = 1,
}
