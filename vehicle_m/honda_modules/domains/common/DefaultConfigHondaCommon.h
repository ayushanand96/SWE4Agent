/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaCommon.h — property config declarations for
 * the Honda common domain module (Panasonic vehicle_m VHAL).
 *
 * Source:
 * HAPPIDesignSpecification(VendorVehicleProperty-Common(HPA))_r2.04_JA_EN.xlsx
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigCommon[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B020),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_C_RAIN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B021),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_C_FRWIPMTR_2
};

inline constexpr std::size_t kHondaConfigCommonCount =
    sizeof(kHondaConfigCommon) / sizeof(kHondaConfigCommon[0]);
} // namespace modules
} // namespace oem
} // namespace honda

