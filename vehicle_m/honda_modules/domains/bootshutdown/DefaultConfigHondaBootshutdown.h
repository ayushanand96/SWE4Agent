/*
 * Maintained by hand from the generator's output: it also carries
 * HONDA_BACKUP_INITIALIZE_FLAG (Backup r2.01), which the generator places
 * in the OtherECU module.
 *
 * DefaultConfigHondaBootshutdown.h — property config declarations for
 * the Honda bootshutdown domain module (Panasonic Honda VHAL).
 *
 * Source: HAPPIDesignSpecification(Boot_Shutdown)_r4.09_JA_EN.xlsx
 * Generated: 2026-09-10T15:36:36.603721+00:00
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigBootshutdown[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21202100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1}},
    }, // HONDA_BACKUP_INITIALIZE_FLAG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21414103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_POWER_TIMER_EVENT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21414104),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_POWER_GUIDE_DISP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21414105),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_POWER_GUIDE_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21414107),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_INTERNAL_STATE_REPORT
};

inline constexpr std::size_t kHondaConfigBootshutdownCount =
    sizeof(kHondaConfigBootshutdown) / sizeof(kHondaConfigBootshutdown[0]);

} // namespace modules
} // namespace oem
} // namespace honda
