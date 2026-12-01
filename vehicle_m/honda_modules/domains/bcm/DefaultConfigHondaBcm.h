/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaBcm.h — property config declarations for
 * the Honda bcm domain module (Panasonic vehicle_m VHAL).
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-BCM_Vehicle_settings)_r3.06_JA_EN.xlsx
 * Generated: 2026-10-16T21:24:02.395096+00:00
 *
 * The ConfigDeclaration array is registered in onCreate() via
 * initStaticConfig(); the base then registers each VehiclePropConfig with
 * the VehiclePropertyStore and seeds its initial value. Same role as
 * Panasonic's DefaultConfig<Domain>.h (e.g. kVehiclePropertiesHvac[]).
 * Vendor hex-propId properties only — geometry stays in
 * signalconf_honda.xml, semantics in kBindings, and PERMISSIONS in the
 * one SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config
 * (DefaultConfigHondaVendorPermissions.h). A VehiclePropConfig has no
 * permission field; CarService reads vendor permissions only from that
 * one property's configArray, so there is nothing per-domain to carry.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h> // host shim ⇄ real vehicle_m base

#include <cstddef>

namespace honda {
namespace oem {
namespace modules {

inline const ::honda::oem::ConfigDeclaration kHondaConfigBcm[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120A006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1}},
    }, // HONDA_IGNITION_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
                         255}},
    }, // HONDA_MICU_BCM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255, 255}},
    }, // HONDA_WIPSW_BCM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700309),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_HDS_CONNECT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_FOB_KEY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700310),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700311),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700312),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700315),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700316),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700317),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700318),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700319),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY_ANSWER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700320),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY_ANSWER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700321),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_KEYLESS_RELOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700322),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700323),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_INTERIOR_LIGHT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700324),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700325),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_AUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700326),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_AUTO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700327),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_SPEED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700328),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_SPEED_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700329),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_WASHER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_WASHER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_START
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_START_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_START
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_START_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_WASHER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700330),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_WASHER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700331),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_REVERSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700332),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_REVERSE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700333),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700334),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700335),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700336),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700337),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700338),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700339),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_POWER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_POWER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RAIN_SENSOR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RAIN_SENSOR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINTER_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINTER_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_CAMERA_HLSW_BCM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {15}},
    }, // HONDA_DOOR_OPEN_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {15}},
    }, // HONDA_EBB_BRAKE_PEDAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1, 0, 0}},
    }, // HONDA_PARKING_BRAKE
};

inline constexpr std::size_t kHondaConfigBcmCount =
    sizeof(kHondaConfigBcm) / sizeof(kHondaConfigBcm[0]);
} // namespace modules
} // namespace oem
} // namespace honda
