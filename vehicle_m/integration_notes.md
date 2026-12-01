# Integration notes for MCDC Vehicle HAL

## Android 16 adaptations

- Dependency updated V2 -> V4: android.hardware.automotive.vehicle-V4-ndk
- Dependency updated V2 -> V4: android.hardware.automotive.vehicle-V4-ndk-source
- Missing dependencies added in `Android.bp`
- Compilation errors fixed; most of the errors results from stricter warning treatment in A16
- User for usrcmmd added: system
- Vehicle property `VEHICLE_MAP_SERVICE` removed from code and `DefaultProperties.json` due to VmsService crash; to be investigated
- property `persist.vendor.vhal_init_value_override` set to true to read overriden `DefaultProperties.json`
- property `persist.vendor.vhal_init_value_skip_default` set to true to skip loading properties from the default location
- `ANDROID_EPOCH_TIME` (0x11500606) write handled in `OemVehicleHalBase::set()` by returning `OK` immediately to prevent CarService `TimeHalService::init()` to crash on first set
