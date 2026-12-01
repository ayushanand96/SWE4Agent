/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

@VintfStability
interface IVehicleExtIpcCallback {
    oneway void onApplyPowerPolicy(in String policy);

    oneway void onSetPowerPolicyGroup(in String policyGroup);

    oneway void onCarServiceStarted();
}
