/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle;

/**
 * Animation request to service.
 */
@VintfStability
@Backing(type="int")
enum AnimationRequest {
    ENDING_START_REQ = 700,
    ENDING_CANCEL_REQ = 701,
}
