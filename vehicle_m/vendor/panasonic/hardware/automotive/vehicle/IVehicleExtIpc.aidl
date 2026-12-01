/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle;

import vendor.panasonic.hardware.automotive.vehicle.IVehicleExtIpcCallback;
import vendor.panasonic.hardware.automotive.vehicle.IVehicleExtIpcSysCmmCallback;

// Interface inherits from vendor.panasonic.hardware.automotive.vehicle@1.0::IVehicleExtIpcSysCmm but AIDL does not support interface inheritance.
@VintfStability
interface IVehicleExtIpc {
    // Adding return type to method instead of out param boolean debug since there is only one return value.
    boolean isDebug();

    oneway void notifyDisplayState(in boolean dispState);

    void registerCallback(in IVehicleExtIpcCallback cb);

    oneway void sendBootCompleted();

    oneway void sendUserStartingFromFirstForegroundUser();

    oneway void setDebug(in boolean debug);
}
