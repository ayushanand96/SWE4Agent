/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle;

import vendor.panasonic.hardware.automotive.vehicle.IVehicleExtHvacCallback;
import vendor.panasonic.hardware.automotive.vehicle.VehicleExtHvacClientState;
import vendor.panasonic.hardware.automotive.vehicle.VehicleExtHvacPropValue;

@VintfStability
interface IVehicleExtHvac {
    /**
     * Register Callback of IOemVehicleHvacCallback class.
     *
     * @param callback the instance of VehicleExtHvacCallback
     */
    void registerCallback(in IVehicleExtHvacCallback callback);

    /**
     * Set client state.
     *
     * @param state
     */
    void setClientState(in VehicleExtHvacClientState state);

    /**
     * Set VehiclePropValue.
     *
     * @param values Array of VehiclePropValue
     */
    void setValues(in VehicleExtHvacPropValue[] values);

    /**
     * Unregister Callback of IHvacInfoCallback class.
     */
    void unregisterCallback();
}
