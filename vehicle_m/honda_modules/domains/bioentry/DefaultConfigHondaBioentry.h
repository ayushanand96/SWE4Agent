/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaBioentry.h — property config declarations for
 * the Honda bioentry domain module (Panasonic vehicle_m VHAL).
 *
 * Source: HAPPIDesignSpecification(BioEntry)_r1.02_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
 *
 * In this tree: only the properties of integration/reports/
 * sheet-audit-20261121.md and sheet-audit-20261121b.md that no other module
 * serves (honda_all_porp registered them with no behaviour); the rest of
 * the generated module is left out.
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigBioentry[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_WACL_AUTH_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_WACL_SW_DISP_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_DISPLAY_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_NAVI_REG_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_NAVI_PIN_ENABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DISPLAY_STATUS_RES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B20A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DR_WACL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B20B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DR_WACL_CANCEL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_NAVI_INTERFACE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_NAVI_CONTROLLER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_NAVI_PIN_INTERFACE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B208),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_BIOENT_INTERFACE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B20C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_BIOENT_AUTH_MANAGER
};

inline constexpr std::size_t kHondaConfigBioentryCount =
    sizeof(kHondaConfigBioentry) / sizeof(kHondaConfigBioentry[0]);
} // namespace modules
} // namespace oem
} // namespace honda

