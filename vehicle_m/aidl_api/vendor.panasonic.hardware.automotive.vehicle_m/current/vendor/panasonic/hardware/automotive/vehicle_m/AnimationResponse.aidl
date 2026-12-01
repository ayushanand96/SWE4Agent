/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

/**
 * Animation response to HAL.
 */
@VintfStability
@Backing(type="int")
enum AnimationResponse {
    ENDING_START_RES = 0,
    ENDING_CANCEL_RES,
    ENDING_FINISH_RES,
}
