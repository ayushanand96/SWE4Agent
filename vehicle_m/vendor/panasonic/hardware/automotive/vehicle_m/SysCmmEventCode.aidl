/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/**
 * Event code to service.
 */
@VintfStability
@Backing(type="int")
enum SysCmmEventCode {
    ACTIVATION = 600,
    DEACTIVATION = 601,
    ACC_ON = 604,
    ACC_OFF = 605,
    REFRESH = 620,
}
