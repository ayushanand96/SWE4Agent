package vendor.panasonic.hardware.automotive.vehicle_m;
//import android.hardware.automotive.vehicle.property.VehicleAreaWindow;
//import android.hardware.automotive.vehicle.property.VehicleAreaSeat;
/*
 * Added HVAC definitions START
 *
 *
 * Zone ID
 */
@VintfStability
@Backing(type="int")
enum VehicleExtHvacZoneId {
    FRONT_WINDOW = android.hardware.automotive.vehicle.VehicleAreaWindow.FRONT_WINDSHIELD,
    REAR_WINDOW = android.hardware.automotive.vehicle.VehicleAreaWindow.REAR_WINDSHIELD,
    LEFT = (android.hardware.automotive.vehicle.VehicleAreaSeat.ROW_1_LEFT | android.hardware.automotive.vehicle.VehicleAreaSeat.ROW_2_LEFT | android.hardware.automotive.vehicle.VehicleAreaSeat.ROW_2_CENTER),
    RIGHT = (android.hardware.automotive.vehicle.VehicleAreaSeat.ROW_1_RIGHT | android.hardware.automotive.vehicle.VehicleAreaSeat.ROW_2_RIGHT),
    ALL = (LEFT | RIGHT),
}
