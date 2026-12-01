/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleHalTypes_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleHalTypes_H_

#include <aidl/android/hardware/automotive/vehicle/DiagnosticFloatSensorIndex.h>
#include <aidl/android/hardware/automotive/vehicle/DiagnosticIntegerSensorIndex.h>
#include <aidl/android/hardware/automotive/vehicle/EvConnectorType.h>
#include <aidl/android/hardware/automotive/vehicle/EvsServiceState.h>
#include <aidl/android/hardware/automotive/vehicle/EvsServiceType.h>
#include <aidl/android/hardware/automotive/vehicle/FuelType.h>
#include <aidl/android/hardware/automotive/vehicle/GetValueRequest.h>
#include <aidl/android/hardware/automotive/vehicle/GetValueResult.h>
#include <aidl/android/hardware/automotive/vehicle/GetValueResults.h>
#include <aidl/android/hardware/automotive/vehicle/Obd2CommonIgnitionMonitors.h>
#include <aidl/android/hardware/automotive/vehicle/Obd2FuelSystemStatus.h>
#include <aidl/android/hardware/automotive/vehicle/Obd2FuelType.h>
#include <aidl/android/hardware/automotive/vehicle/Obd2IgnitionMonitorKind.h>
#include <aidl/android/hardware/automotive/vehicle/Obd2SecondaryAirStatus.h>
#include <aidl/android/hardware/automotive/vehicle/Obd2SparkIgnitionMonitors.h>
#include <aidl/android/hardware/automotive/vehicle/PortLocationType.h>
#include <aidl/android/hardware/automotive/vehicle/SetValueRequest.h>
#include <aidl/android/hardware/automotive/vehicle/SetValueResult.h>
#include <aidl/android/hardware/automotive/vehicle/SetValueResults.h>
#include <aidl/android/hardware/automotive/vehicle/StatusCode.h>
#include <aidl/android/hardware/automotive/vehicle/SubscribeOptions.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleApPowerStateReport.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleApPowerStateReq.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleArea.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleAreaDoor.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleAreaMirror.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleAreaSeat.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleAreaWheel.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleAreaWindow.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleGear.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleHvacFanDirection.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleIgnitionState.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleLightState.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleLightSwitch.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleOilLevel.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropConfig.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropConfigs.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropError.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropValue.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleProperty.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropertyAccess.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropertyChangeMode.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropertyStatus.h>
#include <aidl/android/hardware/automotive/vehicle/VehiclePropertyType.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleSeatOccupancyState.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleTurnSignal.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleUnit.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleVendorPermission.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleApPowerStateReqIndex.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleApPowerStateShutdownParam.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleDisplay.h>
#include <aidl/android/hardware/automotive/vehicle/VehicleHwKeyInputAction.h>
#include <aidl/android/hardware/automotive/vehicle/UserInfo.h>

#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/AnimationRequest.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/AnimationResponse.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/AnimationResponseResult.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/PowerComponent.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/PowerComponentState.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmDeactivationSuppressionReason.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmEventCode.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmRebootReason.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmRebootStartType.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmRebootTargetType.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmResult.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmResultCode.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/SysCmmSystemClearType.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehicleExtCanGetConfigResult.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehicleExtCanGetValueResult.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehicleExtHvacClientState.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehicleExtHvacPropValue.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehicleExtHvacZoneId.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehicleProperty.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehicleProperty1.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VehiclePropertyGroup.h>
#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/VendorPowerState.h>

//Prevent ambiguity
using Aosp_VehicleProperty = aidl::android::hardware::automotive::vehicle::VehicleProperty;
using Pana_VehicleProperty = aidl::vendor::panasonic::hardware::automotive::vehicle_m::VehicleProperty;
using Pana_VehiclePropertyGroup = aidl::vendor::panasonic::hardware::automotive::vehicle_m::VehiclePropertyGroup;

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_VehicleHalTypes_H_
