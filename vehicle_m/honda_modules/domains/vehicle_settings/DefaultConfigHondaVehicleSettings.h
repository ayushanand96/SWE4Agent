/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * DefaultConfigHondaVehicleSettings.h — the property configs the vehicle
 * settings module registers: the properties of the ELM, PHDDR, AVAS,
 * ENTRY, PTG, COREE, SCMS and TPMS workbooks in
 * 21_Vehicle_Property-Other_ECU/6-8_Vehicle_Settings that it implements
 * (integration/reports/other-ecu-vs-audit.csv, the rows it does not mark
 * blocked or out of scope). Taken from the generator's Other_ECU output for
 * those workbooks. The COREE reads carry both listed signals, so they hold
 * two bytes (decision D3c).
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

#include <cstddef>

namespace honda {
namespace oem {
namespace modules {

inline const ::honda::oem::ConfigDeclaration kHondaConfigVehicleSettings[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AHB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_AHB_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ADB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ADB_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_DRL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_DRL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A10),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_SEQ_TURN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A11),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A12),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ACL_PLUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A13),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A14),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_OTHER_LAMP
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A15),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A16),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405C03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WELCOME_SOUND
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405C04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WELCOME_SOUND_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405F16),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SW_TURN_MODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405F17),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SW_TURN_MODE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406110),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_PW_SW_LOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406111),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_PW_SW_LOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406112),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406113),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A17),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HEADLIGHT_TIMER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A18),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A19),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705C01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AVAS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705C02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AVAS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_CUSTOMIZE_C_LID_AUTO
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_C_LID_AUTO_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SELECTABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SELECTABLE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_START
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_START_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LOCKOUT_PROTECT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APPROACH_UNLOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F10),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RESERVE_LOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F11),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RESERVE_LOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F12),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F13),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F14),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_PARKING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F15),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_PARKING_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_MAIN_SW
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_MAIN_SW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_BRAKE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_BRAKE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170600A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_OHC_CUSTOM
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170600B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_OHC_CUSTOM_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_HANDS_FREE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706104),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706105),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706106),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706107),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706108),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706109),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RETRACT_MIRROR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RETRACT_MIRROR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PW_KEYLESS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PW_KEYLESS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINDOW_LOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINDOW_LOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_HMI_VARIATION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_RCP_SET_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_RCP_SET_ANSWERBACK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_RESET_START
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_WARN_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_INTERLOCK
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_INTERLOCK_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REFERLINE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REFERLINE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SCMS_FAIL
};

inline constexpr std::size_t kHondaConfigVehicleSettingsCount =
    sizeof(kHondaConfigVehicleSettings) / sizeof(kHondaConfigVehicleSettings[0]);
} // namespace modules
} // namespace oem
} // namespace honda
