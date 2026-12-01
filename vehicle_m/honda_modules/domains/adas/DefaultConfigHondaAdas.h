/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaAdas.h — property config declarations for
 * the Honda adas domain module (Panasonic vehicle_m VHAL).
 *
 * Source: HAPPIDesignSpecification(VehicleProperty-HPA_ADAS)_r2.04_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
 *
 * In this tree: only the properties of integration/reports/
 * sheet-audit-20261121.md, sheet-audit-20261121b.md and
 * milestone13-20261125.md that no other module serves; the rest of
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigAdas[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120C002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ADAS_MAP_AVAILABLE_READ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ADAS_MAP_VERSION_READ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_ACC_LKAS_STRG_SW_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LKAS_RDM_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_BSI_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_LSAEB_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_PKS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ACC_CMBS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_TPMS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LCCM_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ALCA_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_FCTW_STATUS
};

inline constexpr std::size_t kHondaConfigAdasCount =
    sizeof(kHondaConfigAdas) / sizeof(kHondaConfigAdas[0]);
} // namespace modules
} // namespace oem
} // namespace honda

