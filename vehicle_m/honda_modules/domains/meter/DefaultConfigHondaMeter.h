/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaMeter.h — property config declarations for
 * the Honda meter domain module (Panasonic Honda VHAL).
 *
 * Source:
 * HAPPIDesignSpecification(VendorVehicleProperty-METER(HPA))_r3.05_JA_EN.xlsx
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigMeter[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x11200407),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // NIGHT_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100802),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TM_DISPLAYTIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_TRIP_AVG_FUEL_UNIT_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_AVG_FUEL_UNIT_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21104300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_SUPPORTED_LANGUAGES_READ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21104301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_LANGUAGE_READ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21104302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_LANGUAGE_SEND_REQUEST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110B079),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_GET_ITEM_CODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200308),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HUD_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200401),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_RES_ANSBACK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200402),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_CUSTOMIZE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_RESET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DISP_VEH_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DISP_SYS_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE_LIGHTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200426),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_HPA_SETTIG_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21204303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_LANGUAGE_RECEIVE_RESPONSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B077),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NOTIFY_PERSONAL_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_OPERATION_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_DISP_SOC_SEG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_DRIVE_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_EAWD_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_AWDTRC_SEG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_AWDSMU_SEG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_AWDDRIVERVS_STUTS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_EQUIP_JUDG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002FA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_E4WD_FLOW_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002FB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_MG_ZAN_MID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002FC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_DISP_SOC_SEG_COREE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400430),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SETTING_STATUS2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400431),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_RESET2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400432),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_RESET_STATUS2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400433),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE2_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400434),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING2_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400435),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400436),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD2_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400437),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND2_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400438),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400439),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_INITMODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400440),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_HARD_SW_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400444),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_PDL_AVAIL_TRIM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400702),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ILLUMI_AID_ENABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400703),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ILLUMI_AID_MASTER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400706),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140500C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_UI_COLOR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095}},
    }, // HONDA_ENGINE_ATMOSPHERIC_PRESSURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095}},
    }, // HONDA_EXPECTED_CHARGING_COMPLETION_TIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409011),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1048575}},
    }, // HONDA_METER_GW_3
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409019),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_IDS_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140A007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DISPLAY_UNIT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140A008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_VEHICLE_SPEED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B061),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_AVERAGE_SPEED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B062),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ELAPSED_TIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B064),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_CUSTOMIZEMODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B072),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_AVG_FUEL_SPEED_UNIT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B075),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_AVERAGE_FUEL_HISTORY_UNIT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B076),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ATTENTION_LEVEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B078),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SMART_MAINT_US
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B07A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SET_MID_ILLUMI_SHIFT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B141),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_GET_HUD_CONTENTS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B146),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SET_HUD_ILLUMI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B147),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SET_HUD_POSITION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B148),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SET_HUD_ROTATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_RESET_ELEVATION_SEND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_RESET_ELEVATION_RECEIVE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_MAXG_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_METERLAP_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C20E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_ABS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C20F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {102}},
    }, // HONDA_LOGR_BRAKE_PRESS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BLINKER_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1, 0, 0, 0, 0}},
    }, // HONDA_MAINT_TIMING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410700),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 6}},
    }, // HONDA_ILLUMI_AID_STEP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410704),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_ILLUMI_METER_ILL_STATUS_CANCEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410705),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_ILLUMI_METER_ILL_STEP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410800),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_METER_CLOCK_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410801),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MVC_CLOCK_DATA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TRIP_AVG_FUEL_CURRENT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1048575, 16777215}},
    }, // HONDA_TRIP_DISPLAY_A
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1048575, 16777215}},
    }, // HONDA_TRIP_DISPLAY_B
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ADAS_APP_DATA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_SRS_G
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_BRAKE_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_AP_ABS_VSA_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 3276700, 32767, 0, 0}},
    }, // HONDA_STR_ANGLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 1, 1, 4095}},
    }, // HONDA_YAW1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_SRS_G_WRITE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TRIP_NORESET_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141500A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0}},
    }, // HONDA_ADAS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141500B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_BSI_CTM_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {4095, 4095, 4095, 4095, 4095, 4095, 4095, 4095}},
    }, // HONDA_IND_FAIL1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {15, 15, 15, 15}},
    }, // HONDA_MET_PHONE2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {2046, 2046, 2046, 2046, 2046}},
    }, // HONDA_MET_TCU2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095}},
    }, // HONDA_METER_GW_1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419010),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_METER_GW_2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419012),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {16777215, 16777215}},
    }, // HONDA_ODO_TRIP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419014),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {15, 15, 15, 15, 15, 15}},
    }, // HONDA_SRS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419015),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {15, 15, 15, 15}},
    }, // HONDA_TRICOM1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419016),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 4095, 4095, 4095, 4095}},
    }, // HONDA_TRICOM6
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419017),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {15}},
    }, // HONDA_VSPNE_ECON_EV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419018),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {2147483647, 2147483647}},
    }, // HONDA_IGNITION_CYCLE_COUNT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141901A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_GET_EVSE_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
                         255, 255}},
    }, // HONDA_AT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255}},
    }, // HONDA_ESL_WHEEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255}},
    }, // HONDA_MAINTENANCE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {65535, 255, 255, 255, 1048575}},
    }, // HONDA_VSPNE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 1, 4095}},
    }, // HONDA_YAW1_WRITE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_POWER_WINDOW_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 255, 255, 255, 255, 255}},
    }, // HONDA_ENG_EPS_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_ATF_INDICATOR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255}},
    }, // HONDA_BCMSW_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
                         255, 255, 255, 255}},
    }, // HONDA_BELT_REMINDER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_BIM_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_BIS_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 255}},
    }, // HONDA_CLUTCH_PEDAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_DOORLOCK_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_ENGINE_HOOD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.int32Values = {0, 4095, 4095, 4095, 4095, 255, 1048575, 255}},
    }, // HONDA_ENGINE_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 4095, 4095, 4095, 4095}},
    }, // HONDA_IND_NORMAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A210),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_OUTTEMP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A211),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255}},
    }, // HONDA_SRS_SENSOR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A213),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 4095, 255, 255}},
    }, // HONDA_TRAFFIC_SIGN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A216),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255}},
    }, // HONDA_HEADLIGHT_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A217),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 255, 4095}},
    }, // HONDA_CRUISE_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A218),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 4095}},
    }, // HONDA_DISTANCE_TRAVELLED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_OUTTEMP_UNIT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A224),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_VEHICLE_STANDSTILL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A225),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_GEAR_POSITION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A226),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_SRS_SENSOR_STATUS_WRITE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B060),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_MID_DISPLAY_ID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B063),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1,
                                            -1, -1, -1, -1, -1, -1, -1, -1,
                                            -1, -1, -1, -1, -1, -1, -1, -1,
                                            -1, -1, -1, -1, -1, -1, -1, -1,
                                            -1, -1, -1, -1, -1, -1, -1, -1,
                                            -1, -1, -1, -1, -1, -1, -1, -1,
                                            -1, -1, -1, -1, -1, -1, -1, -1,
                                            -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_MID_IND_NORMAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B068),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_HPA_MET_MID_HIDESHOW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B06B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    }, // HONDA_CUSTOMIZE_MET_HPA_MID1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B06D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                            1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    }, // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B06E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    }, // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B143),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_SET_HUD_HIDESHOW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B144),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1, 1, 1, 1, 1, 1, 1}},
    }, // HONDA_CUSTOMIZE_GET_HUD_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B145),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                            1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    }, // HONDA_CUSTOMIZE_GET_HUD_HIDESHOW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_METER_VEHICLE_LOCATION_SEND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_VEHICLE_ROTATION_SEND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C104),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_ELEVATION_PLOT_RECEIVE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_NAVILAP_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_CONTENT_LAYOUT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_SIDE_G_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_BRAKE_LAMP_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_CI_INFO1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_CI_INFO2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C208),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_LAP_TIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_BESTLAP_TIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C20A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_G_INFO1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C20B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_LIMITER_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C20C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_LIMITER_CUSTOM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C20D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_STEERING_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C210),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_SRS_CULHPDL_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C212),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LOGR_GPS_POSITION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2150C211),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int64Values = {0}},
    }, // HONDA_LOGR_GPS_TIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2160B071),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_GET_AVERAGE_FUEL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2160B073),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_GET_AVERAGE_FUEL_HISTORY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2160B074),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_GET_AVERAGE_FUEL_HISTORY_1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IN_CUSTOM_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DWS_INIT_REQUEST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700208),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_DWS_INIT_REQUEST_RECEIVED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700210),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255, 255}},
    }, // HONDA_CUSTOMIZE_RDMS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700213),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IACC_SETUP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700214),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IACC_SETUP_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700217),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_REV_MATCH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700218),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REV_MATCH_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700219),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HSS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HSS_ADB_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700225),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_PEAEMG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700226),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PEAEMG_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_PKS_RR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700230),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PKS_RR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700231),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_PH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700232),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PH_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700233),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_LC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700234),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EAS_LC_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700235),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_TSR_SRBUZ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700236),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_SRBUZ_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700249),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IN_CUSTOM_MODE_F
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DEFAULT_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WARNING_MSG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WARNING_MSG_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_C
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700250),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700251),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_F
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700252),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700253),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MTGEAR_DISP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700254),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MTGEAR_DISP_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700255),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_GAS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700256),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700257),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700258),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700259),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_BEV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_FCV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_GAS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700260),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700261),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_BEV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700262),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700263),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_FCV
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700264),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700265),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_VOL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700266),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_VOL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700267),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REVERSE_ALARM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700268),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REVERSE_ALARM_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700269),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REV_INDICATOR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REV_INDICATOR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMBIENT_METER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMBIENT_METER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700270),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700271),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REARSEAT_REMINDER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700272),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700273),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700274),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700275),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TIREANGLE_MONITOR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700276),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700277),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVE_UNIT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700278),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVE_UNIT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700279),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_EU
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_EU_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_US
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700280),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_US_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700281),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_CN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700282),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_CN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700283),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_PT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700284),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_PT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700285),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_KR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700286),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_KR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700287),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700288),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700289),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700290),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700291),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700292),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700293),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRAIL_GAUGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700294),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRAIL_GAUGE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700295),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_CONTENTS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700296),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_CONTENTS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700297),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DID_CONTENTS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700298),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DID_CONTENTS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700299),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HFL_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_MAINT_RESET_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_MAINT_RESET_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_MAINT_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_MAINT_OIL_LIFE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_MAINT_SUBMAINT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700306),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_MAINT_ITEM_APPLIED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700307),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_MAINT_RESULT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700400),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255}},
    }, // HONDA_IDS_REQ_ANSBACK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700403),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_REQ_DISP_CUSTOMIZE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700404),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_IDS_DISP_CUSTOMIZE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700405),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_IDS_SYSTEM_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700406),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700407),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700408),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700409),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_GAUGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_IDLESTOP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_REVMATCH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ACC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700410),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700411),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700412),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700413),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_GAUGE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700414),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_IDLESTOP_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700415),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_REVMATCH_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700416),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700417),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ACC_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700418),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_SETTING_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700419),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.byteValues = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
                        255, 255}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170041B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_RESET_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170041E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_IDS_ALL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700420),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_LIGHTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700421),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_LIGHTING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700422),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700423),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_IDS_REQ_MID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700424),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_AROMA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700425),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AROMA_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700427),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_IDS_HPA_MEMMODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700428),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_HPA_SETTING_ANSBACK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700429),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_DRVREQ_IDS_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_PERSONAL_IDSMODE_SET_ACT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_CHANGE_DISABLE_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_METER_BEEP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700441),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700442),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_IDS_HPA_ALL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700443),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPORTALPHA_MODE_EQUIP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700500),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_BSI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700501),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_BSI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700502),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_CMBS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700503),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_CMBS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700504),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_RDM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700505),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_RDM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700506),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_PKSWB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700507),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_PKSWB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700508),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1, 0}},
    }, // HONDA_SAFETY_CONFIG_TX_PKS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700509),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_PKS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170050A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1, 0}},
    }, // HONDA_SAFETY_CONFIG_TX_VSA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170050B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_VSA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700600),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700601),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SR_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700602),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700603),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SMS_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700604),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700605),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700606),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700607),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_TBT_EXST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700608),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_ADAS_EXST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700609),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_SPDTSR_EXST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_SPEED_EXST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_DETAIL_EXST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_VOL_DISPLAY_DID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DID_SPEED_ENABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705500),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HUD_HUW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705501),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_HUW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705502),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HUD_ALL_SETING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705503),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_ALL_SETING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_IND_FAIL2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {15}},
    }, // HONDA_IDLING_STOP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {254}},
    }, // HONDA_ENGINE_COOLANT_TEMPERATURE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {254}},
    }, // HONDA_EV_REMAINING_BATTERY_CAPACITY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709013),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {15}},
    }, // HONDA_SEATBELT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B066),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_HPA_MET_MID1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B140),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SET_HUD_CONTENTS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B142),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0}},
    }, // HONDA_CUSTOMIZE_SET_HUD_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B149),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_CUSTOMIZE_PS_MET_MID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B14A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/
        {.byteValues = {255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_CUSTOMIZE_MET_PS_MID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B14B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_SET_DID_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B14C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_GET_DID_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2640A21A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(1)},
             {static_cast<int32_t>(4)},
             {static_cast<int32_t>(16)},
             {static_cast<int32_t>(64)},
             {static_cast<int32_t>(536870912)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DOOR_POS
};

inline constexpr std::size_t kHondaConfigMeterCount =
    sizeof(kHondaConfigMeter) / sizeof(kHondaConfigMeter[0]);
} // namespace modules
} // namespace oem
} // namespace honda
