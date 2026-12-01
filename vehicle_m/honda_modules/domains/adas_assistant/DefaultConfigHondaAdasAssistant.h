/*
 * DefaultConfigHondaAdasAssistant.h — the property configs
 * HondaAdasAssistantModule registers (Vehicle_Property-ADAS_Assistant r1.00).
 * The sheets give no property ids; these are provisional until Honda
 * assigns them.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

#include <cstddef>

namespace honda {
namespace oem {
namespace modules {

inline const ::honda::oem::ConfigDeclaration kHondaConfigAdasAssistant[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120F200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MVC_VIEW_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140F201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MVC_VIEW_CHANGE_SET
};

inline constexpr std::size_t kHondaConfigAdasAssistantCount =
    sizeof(kHondaConfigAdasAssistant) / sizeof(kHondaConfigAdasAssistant[0]);

}  // namespace modules
}  // namespace oem
}  // namespace honda
