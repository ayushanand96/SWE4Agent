/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaMsc.h — property config declarations for
 * the Honda msc domain module (Panasonic vehicle_m VHAL).
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-MSC_Vehicle_settings)_r1.03_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
 *
 * In this tree: only the properties of integration/reports/
 * sheet-audit-20261121.md that no other module serves (honda_all_porp
 * registered them with no behaviour); the rest of the generated module is
 * left out.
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigMsc[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405800),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MEMORY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405801),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MEMORY_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405802),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405803),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405804),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405805),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405806),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405807),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405810),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_SPEED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405811),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_SPEED_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405812),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_TIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405813),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_TIME_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405814),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_INT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405815),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_INT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405816),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEAT_DIRECTION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405817),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEAT_DIRECTION_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405818),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405819),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415808),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_ALL_SETING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415809),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_ALL_SETING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141580A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_MSC_C_DPMSENTRY
};

inline constexpr std::size_t kHondaConfigMscCount =
    sizeof(kHondaConfigMsc) / sizeof(kHondaConfigMsc[0]);
} // namespace modules
} // namespace oem
} // namespace honda

