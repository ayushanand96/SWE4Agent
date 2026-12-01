/*
 * DefaultConfigHondaSeat.h — property config declarations for the Honda
 * seat domain module (Panasonic vehicle_m VHAL).
 *
 * Source: HAPPIDesignSpecification(VendorVehicleProperty-SEAT)_r3.05.xlsx
 *
 * Registered in onCreate() via initStaticConfig(); the base registers each
 * VehiclePropConfig with the VehiclePropertyStore and seeds its initial
 * value. Permissions are in the one SUPPORT_CUSTOMIZE_VENDOR_PERMISSION
 * config (DefaultConfigHondaVendorPermissions.h).
 *
 * The eight properties with golden AIDL ids keep area 0, the area the
 * 26M rows of the sheet leave unnamed. HONDA_SEAT_BACKREST_ANGLE_1_POS_SET,
 * _FORE_AFT_POS_SET and _HEIGHT_POS_SET carry placeholder ids until Honda
 * publishes theirs, with the sheet's SEAT_ROW_1_LEFT and SEAT_ROW_1_RIGHT.
 * HONDA_DR/AS_SEAT_STATUS, _POS_SET and _ENABLE carry the provisional ids
 * of configs/provisional_property_ids.csv, area GLOBAL as their sheets say.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h> // host shim ⇄ real vehicle_m base

#include <cstddef>

namespace honda {
namespace oem {
namespace modules {

inline const ::honda::oem::ConfigDeclaration kHondaConfigSeat[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140F244),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DR_SEAT_ENABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140F245),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_AS_SEAT_ENABLE
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141F240),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_DR_SEAT_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141F241),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_AS_SEAT_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141F242),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_DR_SEAT_POS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141F243),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_AS_SEAT_POS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x254010E1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(1)}, {static_cast<int32_t>(4)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SEAT_HEIGHT_POS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540A838),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(1)}, {static_cast<int32_t>(4)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SEAT_BACKREST_ANGLE_1_POS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B087),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SEAT_LAST_POSITION
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540D34D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(1)}, {static_cast<int32_t>(4)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SEAT_FORE_AFT_POS_SET
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B080),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_SEAT_MEMORY
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B081),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {1, 2}},
    }, // HONDA_FOB_USERID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B082),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {1, 0, 1}},
    }, // HONDA_USER_ID
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B083),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_SEAT_MEMORY_RESULT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B084),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_SEAT_FOB_RECALL_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B085),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_SEAT_MANUAL_STATUS
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B086),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_DIGIKEY_USERID
};

inline constexpr std::size_t kHondaConfigSeatCount =
    sizeof(kHondaConfigSeat) / sizeof(kHondaConfigSeat[0]);
} // namespace modules
} // namespace oem
} // namespace honda

