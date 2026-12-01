/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle;

import vendor.panasonic.hardware.automotive.vehicle.VehicleExtHvacPropValue;

@VintfStability
interface IVehicleExtHvacCallback {
    /**
     * Signals a change in HVAC VehicleExtPropValues.
     *
     * @param requestId the request ID
     * @param values    the array of modified VehicleExtPropValues
     */
    oneway void onChanged(in int requestId, in VehicleExtHvacPropValue[] values);
}
