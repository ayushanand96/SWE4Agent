/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaTcu.h — property config declarations for
 * the Honda tcu domain module (Panasonic Honda VHAL).
 *
 * Source: HAPPIDesignSpecification(TCU)_r4.00_JA_EN.xlsx
 * Generated: 2026-09-14T06:22:27.458508+00:00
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigTcu[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403012),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ECL_CANCELDISP_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703011),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TCU_TEL_MUTE
};

inline constexpr std::size_t kHondaConfigTcuCount =
    sizeof(kHondaConfigTcu) / sizeof(kHondaConfigTcu[0]);
} // namespace modules
} // namespace oem
} // namespace honda
