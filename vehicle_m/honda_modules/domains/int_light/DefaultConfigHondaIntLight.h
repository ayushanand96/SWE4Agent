/*
 * DefaultConfigHondaIntLight.h — the property configs HondaIntLightModule
 * registers: the 23 VendorVehicleProperty-INT.LIGHT r4.11 properties with
 * 26M signals, with their 26M initial values.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

#include <cstddef>

namespace honda {
namespace oem {
namespace modules {

inline const ::honda::oem::ConfigDeclaration kHondaConfigIntLight[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLORMODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0BC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_FACTORY_RESET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_MESSAGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLORMODE_VC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLORMODE_RGB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0D7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ROFMOD_DRIVEDROWSINESS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0D8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ROFMOD_AUTOJUDGE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0B3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LIGHTS_RECOMMEND_COLOR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0C1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LIGHTS_PERSONAL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0CD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_THEME_COLOR
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0CE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_ROFMOD_BRI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0CF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_SETTING_FB
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_ROOMLIGHT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_ROOMLIGHT_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_THEME_COLOR_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_ROFMOD_BRI_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_SETTING_FB_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_ROFMOD_BRI_VOL_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_THEME_COLOR_FADE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0DA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_THEME_COLOR_FADE_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0DB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_THEME_COLOR_COLORMODE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0DC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_COLORMODE_FADE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B0C5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_LIGHTS_FAIL_RGB
};

inline constexpr std::size_t kHondaConfigIntLightCount =
    sizeof(kHondaConfigIntLight) / sizeof(kHondaConfigIntLight[0]);

}  // namespace modules
}  // namespace oem
}  // namespace honda
