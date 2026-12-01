/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaQuickcontrol.h — property config declarations for
 * the Honda quickcontrol domain module (Panasonic vehicle_m VHAL).
 *
 * Source: HAPPIDesignSpecification(QuickControl)_r1.13_JA_EN.xlsx
 * Generated: 2026-10-01T09:13:03.302940+00:00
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigQuickcontrol[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405700),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405702),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405703),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405704),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405705),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405706),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405707),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405708),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405709),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_ID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405712),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405714),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405718),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140571A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140571C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405720),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405722),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405723),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405726),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405727),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405728),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405729),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_MODE_ORDER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRMIST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_SELECT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405730),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405731),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MIR_MEM_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405733),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405736),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405737),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405738),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_DR_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405739),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_DR_OPCL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_AS_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_AS_OPCL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RD_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RD_OPCL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405741),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RA_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405742),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RA_OPCL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405744),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_DOORLOCK_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405745),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_DOORLOCK_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405748),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_ACCLID_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405749),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_ACCLID_OPCL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_DCCLID_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_DCCLID_OPCL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_CMBCLID_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_CMBCLID_OPCL_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RD_RLS_TEMP_PERMISSION_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RD_RLS_TEMP_PERMISSION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405750),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RA_RLS_TEMP_PERMISSION_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405751),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RA_RLS_TEMP_PERMISSION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405752),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_PTG_OPCL_SW_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405753),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_PTG_OPCL_SW_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405754),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_PTG_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405755),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_HUD_DSPINFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405759),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_SELECTSW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DIMMING_GLASS_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DIMMING_GLASS_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_DID_EQUIP_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DIMMING_GLASS_REQ_PS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_PS_DIMMING_GLASS_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_PS_DIMMING_GLASS_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405762),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SCMS_SELECT_SW_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405763),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SCMS_ADJUST_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405764),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SCMS_ADJUST_RESET_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405765),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_SCMS_EQUIP_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405766),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SCMS_FAILURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405767),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_SCMS_SELECT_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405768),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MSC_DRLGTE_AREA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405769),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MSC_TEZS_ERROR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_MSC_DR_PNEUMATIC_TYPE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_MSCAS_AS_PNEUMATIC_TYPE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_HUD_ILLUMI_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_METER_HUD_ILLUMI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415701),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141570D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141570F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415710),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415711),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415713),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415715),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415716),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415717),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415719),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415721),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415724),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415725),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_MANUAL_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415732),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_AS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415734),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415735),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141573A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_LID_PDDR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141573D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_LID_PDAS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415740),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_CUSTOMIZE_LID_PDRD_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415743),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_CUSTOMIZE_LID_PDRA_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415746),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_LID_PW_DOORLOCK_DR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415747),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_LID_PW_DOORLOCK_AS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415757),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_HUD_ROTATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415758),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_HUD_HEIGHT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141576C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_LID_OPCL_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141576F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_SEAT_ADJUST_STATE_AS_GET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705760),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_METER_HUD_ONOFF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705761),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_METER_HUD_ONOFF
};

inline constexpr std::size_t kHondaConfigQuickcontrolCount =
    sizeof(kHondaConfigQuickcontrol) / sizeof(kHondaConfigQuickcontrol[0]);
} // namespace modules
} // namespace oem
} // namespace honda
