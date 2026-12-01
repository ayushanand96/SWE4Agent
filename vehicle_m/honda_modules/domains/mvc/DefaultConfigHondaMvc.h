/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaMvc.h — property config declarations for
 * the Honda mvc domain module (Panasonic vehicle_m VHAL).
 *
 * Source:
 * HAPPIDesignSpecification(Vehicle_Property-MVC_Vehicle_settings)_r1.05_JA_EN.xlsx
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigMvc[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_AUTO_EPB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_AUTO_EPB_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_DETECT_SOUND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_DETECT_SOUND_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_MEMORY_DELE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_MEMORY_DELE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_MEMORY_INVALID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_CUSTOMIZE_VALID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_TRAILER_CALIB_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_TRAILER_SETDISP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_DISP_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_LANGUAGE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_RECOMMEND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_START_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_FAILURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E10),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E11),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E12),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E13),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E14),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E15),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E16),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E17),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK
};

inline constexpr std::size_t kHondaConfigMvcCount =
    sizeof(kHondaConfigMvc) / sizeof(kHondaConfigMvc[0]);
} // namespace modules
} // namespace oem
} // namespace honda

