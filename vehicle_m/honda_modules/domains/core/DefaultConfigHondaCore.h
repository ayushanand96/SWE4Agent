/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaCore.h — property config declarations for
 * the Honda core domain module (Panasonic vehicle_m VHAL).
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-CORE_Common)_r1.01_JA_EN.xlsx
 * Generated: 2026-09-17T21:49:24.839926+00:00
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigCore[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405902),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_TM_DISPLAYED_GEAR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405903),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_EAT_TRANS_SPEED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405908),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705900),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705901),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705904),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705905),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_MIR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705906),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705907),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_PTG_STATUS
};

inline constexpr std::size_t kHondaConfigCoreCount =
    sizeof(kHondaConfigCore) / sizeof(kHondaConfigCore[0]);
} // namespace modules
} // namespace oem
} // namespace honda
