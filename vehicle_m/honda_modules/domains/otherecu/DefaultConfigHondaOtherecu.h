/*
 * AUTO-GENERATED — DO NOT EDIT
 * DefaultConfigHondaOtherecu.h — property config declarations for
 * the Honda otherecu domain module (Panasonic vehicle_m VHAL).
 *
 * Source: HAPPIDesignSpecification(Dealer_Diag)_r3.00_JA_EN.xlsx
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

inline const ::honda::oem::ConfigDeclaration kHondaConfigOtherecu[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A1A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_CRUISING_DISTANCE_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A1B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_CRSNGDIST_UNIT_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21102200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_INFO_VIN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200C23),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CAMERA_CTM_SW_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200C25),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CAMERA_FCTW_SW_PUSH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203090),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CGW_NMFRAME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203091),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_PWRINH_OTA_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203094),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SHFT_IN_PARKING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203095),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_PCDNESS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203096),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_PWRINH_OTA_SSS_OPERATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203098),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LET_CONNECT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203099),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_OTA_12VBAT_CHG_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120309D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_OTA_MID_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120309E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TSU_DTC_CLEAR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_TRIP_RANGE_ACON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_TRIP_CLIMATEOFF_RANGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TRIP_ACON_JUDGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TRIP_METER_EV_RANGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400D03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WLC_EQUIP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403093),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EAT_TRANS_SPEED
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403094),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SEND_CANNM_OTA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_ONOFF_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_ONOFF_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_IDS_COLLABO_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_IDS_COLLABO_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_SOUND_TYPE_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405307),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_VOLUME_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405308),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_VOLUME_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405309),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_ALL_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_ALL_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_DR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_DR_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_FR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_FR_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_RR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405310),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_RR_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405311),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_RESET_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405314),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_SOUND_TYPE_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405315),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_WARN_REQ_METER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405316),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_DIAG_START
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405317),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_DIAG_COMPLETE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405318),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_DIAG_RNANC_OFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405319),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_SOUND_TYPE_CHANGE_FLG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140531A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_PS_INH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_ONOFF_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_ONOFF_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_IDS_COLLABO_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_IDS_COLLABO_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_SOUND_TYPE_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405307),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_VOLUME_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405308),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_VOLUME_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405309),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_ALL_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_ALL_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_DR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_DR_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_FR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_FR_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_RR_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405310),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_RR_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405311),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_RESET_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405314),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_SOUND_TYPE_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405315),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_WARN_REQ_METER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405316),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_DIAG_START
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405317),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_DIAG_COMPLETE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405318),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_DIAG_RNANC_OFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405319),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_SOUND_TYPE_CHANGE_FLG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140531A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_PS_INH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_WELCOME_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_WELCOME_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PARK_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PARK_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_TPMS_MESSAGE_DISPLAY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TPMS_FUNC_JUDG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_VEHICLE_EQUIPMENT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_TEMP_DISPLAY_DISABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_OFF_CONTINUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_DISABLE_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_VEHICLE_EQUIPMENT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_TEMP_DISPLAY_DISABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_OFF_CONTINUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_DISABLE_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {2047, 2}},
    }, // HONDA_TRIP_RANGE_VALUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {2047, 2}},
    }, // HONDA_TRIP_EV_RANGE_VALUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A1C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {2047, 2}},
    }, // HONDA_METER_RANGE_TOTAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410D01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_WLC_CHARGE_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410D02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_WLC_CHARGE_INFO_SECOND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413092),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_OTA_PWRINH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413096),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DAQ_INHIBIT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413098),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_OTA_MID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141309A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CGW_WUREQ_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141309C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ICM_CGW_WUACPT_STATE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415312),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_EVS_SOUND_TYPE_PRESET_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415313),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_EVS_SOUND_TYPE_PRESET_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415312),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_EVS_SOUND_TYPE_PRESET_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415313),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_EVS_SOUND_TYPE_PRESET_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21416205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1, 1, 1, 1, 1, 1, 1, 1, 1}},
    }, // HONDA_TPMS_TIREPRESS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21416300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENTRY_CPD_VEHICLE_CONFIG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_GET_BATTERY_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_ACTUAL_RPM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_RPM_TORQUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_TARGET_TORQUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A222),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_GET_SMATIC_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A223),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SINGLE_PEDAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21416300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENTRY_CPD_VEHICLE_CONFIG
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_GET_BATTERY_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_ACTUAL_RPM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_RPM_TORQUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_TARGET_TORQUE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A222),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_GET_SMATIC_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A223),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SINGLE_PEDAL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21503097),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int64Values = {0}},
    }, // HONDA_DIGITAL_MARKING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_CUSTOMIZE_REQUEST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOMCHECK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_GET_REQUEST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_SET_REQUEST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_GET_RESPONSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_SET_RESPONSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CAMERA_PARKSENS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CAMERA_BSI_CTM_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C24),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0}},
    }, // HONDA_CAMERA_FCTW_MONI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0}},
    }, // HONDA_DAQ_NAVIINFO1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255, 255, 255, 9, 1, 129}},
    }, // HONDA_DAQ_NAVIINFO2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {245, 69, 106, 255, 250, 162, 181, 127}},
    }, // HONDA_DAQ_NAVIFCDPOS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {128, 255, 255, 128, 0, 255}},
    }, // HONDA_DAQ_NAVIFCDPOS2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_DAQ_NAVI_FCD_GPSTIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {245, 69, 106, 255, 250, 162, 181, 127}},
    }, // HONDA_DAQ_NAVIGPSPOS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {128, 255, 255, 128, 0, 255, 255}},
    }, // HONDA_DAQ_NAVIGPSPOS2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/
            ::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_DAQ_NAVI_GPSTIME
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703092),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_BATT_IGOFF_OTA_ENABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EVS_IN_CUSTOM_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170531B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EVS_BALANCE_STAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170531C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1}},
    }, // HONDA_EVS_BALANCE_STAT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EVS_IN_CUSTOM_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170531B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EVS_BALANCE_STAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170531C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1}},
    }, // HONDA_EVS_BALANCE_STAT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PDL_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PDL_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_AUTOJUDGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_LEVEL_CONTROL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LEVEL_CONTROL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_ENTRY_NAVI_CHILDCHECK_REQ
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DSAC_STATE_GET
};

inline constexpr std::size_t kHondaConfigOtherecuCount =
    sizeof(kHondaConfigOtherecu) / sizeof(kHondaConfigOtherecu[0]);
} // namespace modules
} // namespace oem
} // namespace honda

