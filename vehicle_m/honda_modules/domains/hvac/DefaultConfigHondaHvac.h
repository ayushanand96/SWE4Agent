/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaHvac.h — property config declarations for
 * the Honda hvac domain module (Panasonic Honda VHAL).
 *
 * Source: HAPPIDesignSpecification(VendorVehicleProperty-HVAC)_r4.07_JA_EN.xlsx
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigHvac[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110013F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TMRAC_ONOFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200107),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_SYSTEM_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200108),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_SILENTMODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200118),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_ION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120011C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_AUTO_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120011E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_REAR_LOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B044),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_RAPID_HOT_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B045),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_RECOMMEND_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B051),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_RAPID_COOL_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_SYNC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400104),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_AC_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400105),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_RECIRC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140010C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_MAXCOOL_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140010D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_PERSONAL_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140010F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_ACVARIATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400110),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_LHRH_DISP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400112),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_FAN_UPDOWN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400116),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_SETTING_OPERATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140011A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_HEATEDMIRROR_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400122),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_HSW_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400127),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_TEMPVARIATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140012A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_VAR_FR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140012B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_VAR_RR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140012D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_SRS_DR_BELT_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400132),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ELT_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400136),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_ACTIVE_FR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400137),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_ACTIVE_RR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400138),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_LIMITDISP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400139),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_PM_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_PM_INDENSITY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_CLEANAIR_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_NAVI_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_ION_VARIATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_LEAVINGAC_STARTUP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400140),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_DEICER_EQUIP_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400141),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_REAR_DEF_EQUIP_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400142),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_GET_DEICER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400143),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_SET_DEICER_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B040),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {7}},
    }, // HONDA_HVAC_LASTINPUT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B041),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {7}},
    }, // HONDA_HCS_LASTINPUT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B042),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {7}},
    }, // HONDA_HSW_LASTINPUT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B04C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_ACTIVE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B04D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HCS_ACTIVE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B04E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HSW_ACTIVE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B059),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_ASIA_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B05A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_ASIA_MODE_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HVAC_FAN_SPEED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_HVAC_TEMPERATURE_VALUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_HVAC_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410109),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_HVAC_SEND_SUN_ANGLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141010A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_HVAC_SUN_ANGLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141010B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_FEEDBACK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141010E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_HVAC_HCS_FEEDBACK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410111),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_TEMPERATURE_UPDOWN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410113),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_AUTO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141011B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_SFD_RECOM_TARGET_TEMP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141011D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {253}},
    }, // HONDA_HVAC_CURRENT_TEMP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410121),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_RR_AUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410123),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_HCS_HIP_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410124),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HCS_ELT_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410125),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HCS_SEAT_AUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410126),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HCS_RR_SEAT_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410128),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1}},
    }, // HONDA_HVAC_RR_FUNC_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410129),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_EQUIP_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141012C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_AC_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141012E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_CALU_TAO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141012F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_TARGET_TAO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410130),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_PRED_TAO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410131),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_HVAC_FR_AUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410133),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ELT_SET_MTRACT_OFFSET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410135),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                         -1, -1, -1, -1, -1}},
    }, // HONDA_ELT_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B043),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_PERSONAL_ACSET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B04F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_HCS_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B050),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HSW_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B052),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_MAX_COOL_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B054),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_PERSONAL_ACSET_RR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B055),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_RR_FEATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B057),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_PERSONAL_ACSET_WITH_RR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B058),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_STATE_DR_AS_HIP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700114),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_SET_TOGGLE_OPERATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700115),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_HVAC_SET_PARAM_OPERATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170011F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_HVAC_SET_PARAM_RR_OPERATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700120),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_ELT_MODE_SET_OPERATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700134),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_ELT_SET_OPENCLOSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705400),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705401),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705402),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705403),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705404),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705405),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705406),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705407),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705408),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705409),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705410),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705411),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705412),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTO_ACL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705413),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705414),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_CLEAN_AIR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705415),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705416),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705417),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705418),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705419),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705420),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705421),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705422),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705423),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705424),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705425),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170542C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x23400106),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(1)}, {static_cast<int32_t>(2)}},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_DEFROSTER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2520B056),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(117)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_RRLOCK_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B046),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(117)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_FRFANAUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B047),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(1)}, {static_cast<int32_t>(4)}, {static_cast<int32_t>(112)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_MODEAUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B048),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(117)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_RECFRSAUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B049),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(1)}, {static_cast<int32_t>(4)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_HCSAUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B04B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(1)}, {static_cast<int32_t>(4)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_HCSCOOPERATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B053),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(1)}, {static_cast<int32_t>(4)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HCS_STATE_NOTIMER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B04A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(49)}, {static_cast<int32_t>(68)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_DR_AS_AC
};

inline constexpr std::size_t kHondaConfigHvacCount =
    sizeof(kHondaConfigHvac) / sizeof(kHondaConfigHvac[0]);
} // namespace modules
} // namespace oem
} // namespace honda
