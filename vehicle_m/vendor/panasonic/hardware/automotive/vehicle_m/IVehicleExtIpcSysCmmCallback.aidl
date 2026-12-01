/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;
import vendor.panasonic.hardware.automotive.vehicle_m.VendorPowerState;

@VintfStability
interface IVehicleExtIpcSysCmmCallback {
    void onReceiveAnimationRequest(in int req);

    void onReceiveCommand(in int code, in String cmd);

    void onReceiveDataResetPrepareComplete(in int result, in int type);

    void onReceiveDataResetPrepareResponse(in int result, in int type);

    void onReceiveDeactivationSuppressionKeepAliveRequest(in int suppressionReason);

    void onReceiveFactoryResetRequest();

    void onPowerStateChangeRequest( VendorPowerState powerState );
}
