/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaTelematics.h — property config declarations for
 * the Honda telematics domain module (Panasonic vehicle_m VHAL).
 *
 * Source: HAPPIDesignSpecification(VehicleProperty)_r2.03_JA_EN.xlsx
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigTelematics[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SRS_FAILURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_EDR_VMAX
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0}},
    }, // HONDA_SRS_COLLISION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_BELT_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_SRS_PS_OCCUPIED
};

inline constexpr std::size_t kHondaConfigTelematicsCount =
    sizeof(kHondaConfigTelematics) / sizeof(kHondaConfigTelematics[0]);
} // namespace modules
} // namespace oem
} // namespace honda

