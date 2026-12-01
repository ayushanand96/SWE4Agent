/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * DefaultConfigHondaAdasVehicleSettings.h — the property configs
 * HondaAdasVehicleSettingsModule registers
 * (Vehicle_Property-ADAS_Vehicle_settings r1.09, 26M). Ids from the sheets,
 * and from the golden AIDL where a sheet says TBD.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

#include <cstddef>

namespace honda {
namespace oem {
namespace modules {

inline const ::honda::oem::ConfigDeclaration kHondaConfigAdasVehicleSettings[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_ONOFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_RANGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_2R
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405600),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_ONOFF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405601),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_RANGE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405602),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_2R_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405603),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405606),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405607),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405608),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE_RSN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_PCDW_INH_REASON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_OP_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SIF_OP_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ACC_MODE_STT_DNY_RSN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056ED),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_BSI_FAIL_LAMP_ON
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_BSI_FSYSTEM_FAIL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_RED_FUN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_RED_FUN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_RED_FUNC_OP_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_GREEN_FUN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_GREEN_FUN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_GREEN_FUNC_OP_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADA_LON_AUTOJUDGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADA_LAT_AUTOJUDGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_CDC_INTELLIGENT_LED_CST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_OP_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DAM_EYECLOSED_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DAM_EYECLOSED_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DAM_EYECLOSED_OP_DNY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADA_ONOFF_STT_FBD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214156FE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_ADAS_BULK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_BUZZER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_BUZZER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CMBS_ALART_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_CMBS_ALART
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LKAS_BUZZER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LKAS_BUZZER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700215),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SIF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700216),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SIF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_DISP_ONOFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_DISP_ONOFF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700220),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_STATUS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700221),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_KPH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700222),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_KPH_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700223),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_MPH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700224),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_MPH_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700227),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALC_CUST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700228),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALC_CUST_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FCTW_ATT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FCTW_ATT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_CSA
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_CSA_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700237),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCA_ALC_CUST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700238),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700239),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_CUST_RESULT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_CUST_RESULT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AHD_CUST_ONOFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DIST_SETTING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700240),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DIST_SETTING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700241),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700242),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700243),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700244),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705612),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_ONE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705613),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_ONE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705614),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_TWO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705615),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_TWO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705680),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AD_MAIN_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705681),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AD_MAIN_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705682),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_CC_MODE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705683),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_CC_MODE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705684),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_LIM_MODE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705685),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_LIM_MODE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705686),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LKAS_ENABLE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705687),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_LKAS_ENABLE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705688),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_DIST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705689),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_DIST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_START_SPEED_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_START_SPEED_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IACC_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_IACC_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_MODE_WO_AUTO_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_WO_AUTO_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705690),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_MODE_W_AUTO_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705691),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_W_AUTO_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705692),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705693),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_KPH_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705694),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_MPH_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705695),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_MPH_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705696),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_BLINK_AXEL_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705697),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_BLINK_AXEL_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705698),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_RESUME_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705699),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_RESUME_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_AXELMODE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_AXELMODE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADA_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {3}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADA_FUNC_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_FUNC_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADA_LONINTENSITY_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_LONINTENSITY_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADA_LONCURVE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_LONCURVE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADA_LATINTENSITY_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_LATINTENSITY_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AES_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AES_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AILD_HANDS_OFF_ALARM_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AILD_HANDS_OFF_ALARM_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCA_GAP_SEARCH_CUST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALCA_GAP_SEARCH_CUST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCA_TURN_LEVER_CUST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALCA_TURN_LEVER_CUST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_ALC_ONOFF_CUST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALCR_ALC_ONOFF_CUST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALC_NAVI_CUST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALC_NAVI_CUST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_NAV_TIMING_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_NAV_TIMING_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_HOV_ENABLE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_HOV_ENABLE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_EXPRESS_ENABLE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_EXPRESS_ENABLE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_INTERRUPT_DISP_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_INTERRUPT_DISP_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DESS_CUST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_DESS_CUST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_FUNC_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_FUNC_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_LV1_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_LV1_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_ELATCH_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_ELATCH_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_ELATCH_SENSE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_ELATCH_SENSE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_TYPE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_TYPE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_BUZZER_VOLUME_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_BUZZER_VOLUME_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_RANGE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_RANGE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_2R_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_2R_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_TYPE_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_TYPE_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_WIDTH_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_WIDTH_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_LENGTH_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_LENGTH_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PCDW_ONOFF_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_PCDW_ONOFF_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056DA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ODSF_ONOFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056DB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ODSF_ONOFF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056DF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FCM_INFO_TSR_SRBUZ_ONOFF
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_METER_TSR_SRBUZ_ONOFF_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_IN_PERSONAL_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_SETTINGS_INITIALIZE_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_PERSONAL_STT_SEND_REQ
};

inline constexpr std::size_t kHondaConfigAdasVehicleSettingsCount =
    sizeof(kHondaConfigAdasVehicleSettings) / sizeof(kHondaConfigAdasVehicleSettings[0]);

}  // namespace modules
}  // namespace oem
}  // namespace honda
