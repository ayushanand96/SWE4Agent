/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

import vendor.panasonic.hardware.automotive.vehicle_m.VehicleExtHvacPropValue;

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
