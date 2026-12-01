/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

import vendor.panasonic.hardware.automotive.vehicle_m.IVehicleExtIpcSysCmmCallback;

@VintfStability
interface IVehicleExtIpcSysCmm {
    void registerSysCmmCallback(in IVehicleExtIpcSysCmmCallback callback);

    // Adding return type to method instead of out param int responseCode since there is only one return value.
    int requestDataReset(in int type);

    // Adding return type to method instead of out param int responseCode since there is only one return value.
    int requestDataResetPrepare(in int type);

    // Adding return type to method instead of out param int responseCode since there is only one return value.
    int requestReboot(in int reason, in int type, in int startType);

    // Adding return type to method instead of out param int responseCode since there is only one return value.
    int sendAnimationResponse(in int res, in int result);

    // Adding return type to method instead of out param int responseCode since there is only one return value.
    int sendCommand(in String cmd);

    // Adding return type to method instead of out param int result since there is only one return value.
    int sendDeactivationSuppressionEvent(in int suppressionReason, in boolean isKeepScreen,
        in boolean isEnable);

    oneway void sendDeactivationSuppressionKeepAliveResponse(in int suppressionReason);
}
