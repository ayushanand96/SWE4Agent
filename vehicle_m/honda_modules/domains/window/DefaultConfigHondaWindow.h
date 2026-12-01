/*
 * DefaultConfigHondaWindow.h — the property configs HondaWindowModule
 * registers (VendorVehicleProperty-WINDOW r2.03; golden AIDL ids, and
 * placeholder ids for HONDA_SUNSHADE_ACT / _LOC; the WINDOW-area properties
 * with their sheets' areas).
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

#include <cstddef>

namespace honda {
namespace oem {
namespace modules {

inline const ::honda::oem::ConfigDeclaration kHondaConfigWindow[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0A5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNSHADE_STATE_ANTIPINCHI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0A7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNSHADE_STATE_CONFLICT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0A8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_STATE_VOICEACTOIN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0AA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_PWTIMER
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2340F248),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(65536), -1, 1}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNSHADE_ACT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2340F249),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(65536), 0, 20}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNSHADE_LOC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0A2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNROOF_TILT_MOVE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0A3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNROOF_TILT_POS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0A9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNROOF_SUNSHADE_MOVE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2320B0A4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(16)},
             {static_cast<int32_t>(64)},
             {static_cast<int32_t>(256)},
             {static_cast<int32_t>(1024)},
             {static_cast<int32_t>(65536)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_STATE_ANTIPINCHI
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2320B0A6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/
            {{static_cast<int32_t>(16)},
             {static_cast<int32_t>(64)},
             {static_cast<int32_t>(256)},
             {static_cast<int32_t>(1024)},
             {static_cast<int32_t>(65536)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_STATE_CONFLICT
};

inline constexpr std::size_t kHondaConfigWindowCount =
    sizeof(kHondaConfigWindow) / sizeof(kHondaConfigWindow[0]);

}  // namespace modules
}  // namespace oem
}  // namespace honda
