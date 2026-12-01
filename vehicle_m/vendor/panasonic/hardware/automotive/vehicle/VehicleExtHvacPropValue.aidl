/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle;

/**
 * Defines HVAC structure.
 */
@VintfStability
parcelable VehicleExtHvacPropValue {
    int propId;
    int areaId;
    int intValue;
    float floatValue;
}
