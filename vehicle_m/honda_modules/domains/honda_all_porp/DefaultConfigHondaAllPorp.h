#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

#include <cstddef>
#include <cstdint>

namespace honda {
namespace oem {
namespace modules {

// honda_all_porp mock fallback domain.
// BootShutdown properties are excluded because HondaBootshutdownModule is the real owner.
// Unsupported AAOS area properties were filtered before generating this file to avoid CarService crash.
// Initial value field is matched to property type:bytes/int32/int64/float/string.
inline const ::honda::oem::ConfigDeclaration kHondaConfigAllPorp[] = {
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703011),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TCU_TEL_MUTE = 0x21703011 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403012),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ECL_CANCELDISP_REQ = 0x21403012 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DAQ_NAVIINFO1 = 0x21703000 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_DAQ_NAVIINFO2 = 0x21703001 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_DAQ_NAVIFCDPOS = 0x21703002 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_DAQ_NAVIFCDPOS2 = 0x21703003 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_DAQ_NAVI_FCD_GPSTIME = 0x21703004 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_DAQ_NAVIGPSPOS = 0x21703005 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_DAQ_NAVIGPSPOS2 = 0x21703006 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_DAQ_NAVI_GPSTIME = 0x21703007 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0}},
    }, // HONDA_SRS_COLLISION = 0x21703200 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_EDR_VMAX = 0x21413201 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SRS_FAILURE = 0x21203202 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_BELT_STATUS = 0x21703203 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_SRS_PS_OCCUPIED = 0x21703204 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ADAS_APP_DATA = 0x21415000 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_SRS_G = 0x21415001 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_BRAKE_INFO = 0x21415002 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_AP_ABS_VSA_INFO = 0x21415003 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 3276700, 32767, 0, 0}},
    }, // HONDA_STR_ANGLE = 0x21415004 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 1, 1, 4095}},
    }, // HONDA_YAW1 = 0x21415005 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_SRS_G_WRITE = 0x21415007 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_TRIP_NORESET_REQ = 0x21415008 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141500A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0}},
    }, // HONDA_ADAS_STATUS = 0x2141500A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_AT = 0x2141A000 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255}},
    }, // HONDA_ESL_WHEEL = 0x2141A001 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255}},
    }, // HONDA_MAINTENANCE = 0x2141A002 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_MICU_BCM = 0x2141A003 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {65535, 255, 255, 255, 1048575}},
    }, // HONDA_VSPNE = 0x2141A004 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255, 255}},
    }, // HONDA_WIPSW_BCM = 0x2141A005 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120A006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IGNITION_STATE = 0x2120A006 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140A007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DISPLAY_UNIT = 0x2140A007 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140A008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_VEHICLE_SPEED = 0x2140A008 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 1, 4095}},
    }, // HONDA_YAW1_WRITE = 0x2141A009 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DOOR_OPEN_STATE = 0x21709100 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EBB_BRAKE_PEDAL = 0x21709101 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 4095, 4095, 4095, 4095, 4095, 4095, 4095}},
    }, // HONDA_IND_FAIL1 = 0x21419000 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IND_FAIL2 = 0x21709001 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_IDLING_STOP = 0x21709002 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095}},
    }, // HONDA_ENGINE_ATMOSPHERIC_PRESSURE = 0x21409003 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_ENGINE_COOLANT_TEMPERATURE = 0x21709004 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EV_REMAINING_BATTERY_CAPACITY = 0x21709005 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_MET_PHONE2 = 0x21419006 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095}},
    }, // HONDA_EXPECTED_CHARGING_COMPLETION_TIME = 0x21409007 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 255, 0}},
    }, // HONDA_MET_TCU2 = 0x21419008 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419010),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_METER_GW_2 = 0x21419010 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409011),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1048575}},
    }, // HONDA_METER_GW_3 = 0x21409011 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419012),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {16777215, 0}},
    }, // HONDA_ODO_TRIP = 0x21419012 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709013),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_SEATBELT = 0x21709013 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419014),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0}},
    }, // HONDA_SRS = 0x21419014 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419015),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 255, 0, 255}},
    }, // HONDA_TRICOM1 = 0x21419015 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419016),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 0, 4095, 0, 1048575}},
    }, // HONDA_TRICOM6 = 0x21419016 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419017),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_VSPNE_ECON_EV = 0x21419017 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21419018),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_IGNITION_CYCLE_COUNT = 0x21419018 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409019),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_IDS_MODE = 0x21409019 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141901A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_EVSE_INFO = 0x2141901A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21409200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_OUTSIDE_TEMPERATURE_10BIT = 0x21409200 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21709300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DSAC_STATE_GET = 0x21709300 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21411080),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HW_ROTARY_ENCODER = 0x21411080 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21201081),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DISABLE_KEYEVENT = 0x21201081 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HVAC_FAN_SPEED = 0x21410100 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_HVAC_TEMPERATURE_VALUE = 0x21410101 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_SYNC = 0x21400102 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_HVAC_MODE = 0x21410103 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400104),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_AC_ON = 0x21400104 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400105),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_RECIRC = 0x21400105 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x23400106),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_DEFROSTER = 0x23400106 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200107),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_SYSTEM_ON = 0x21200107 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200108),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_SILENTMODE = 0x21200108 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410109),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_HVAC_SEND_SUN_ANGLE = 0x21410109 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141010A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_HVAC_SUN_ANGLE = 0x2141010A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141010B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_FEEDBACK = 0x2141010B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140010C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_MAXCOOL_ON = 0x2140010C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140010D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_PERSONAL_ON = 0x2140010D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140010F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_ACVARIATION = 0x2140010F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400110),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_LHRH_DISP = 0x21400110 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141010E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_HVAC_HCS_FEEDBACK = 0x2141010E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410111),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_TEMPERATURE_UPDOWN = 0x21410111 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400112),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_FAN_UPDOWN = 0x21400112 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410113),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_AUTO_SET = 0x21410113 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700114),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_SET_TOGGLE_OPERATION = 0x21700114 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700115),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_HVAC_SET_PARAM_OPERATION = 0x21700115 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200118),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_ION = 0x21200118 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140011A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_HEATEDMIRROR_FEATURE = 0x2140011A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141011B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_SFD_RECOM_TARGET_TEMP = 0x2141011B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120011C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_AUTO_ON = 0x2120011C type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141011D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {253}},
    }, // HONDA_HVAC_CURRENT_TEMP = 0x2141011D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120011E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_REAR_LOCK = 0x2120011E type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170011F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_HVAC_SET_PARAM_RR_OPERATION = 0x2170011F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700120),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_ELT_MODE_SET_OPERATION = 0x21700120 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410121),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_RR_AUTO = 0x21410121 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400122),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_HSW_STATE = 0x21400122 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410123),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_HCS_HIP_STATE = 0x21410123 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410124),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HCS_ELT_MODE = 0x21410124 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410125),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HCS_SEAT_AUTO = 0x21410125 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410126),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HCS_RR_SEAT_STATUS = 0x21410126 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400127),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_TEMPVARIATION = 0x21400127 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410128),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1}},
    }, // HONDA_HVAC_RR_FUNC_FEATURE = 0x21410128 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410129),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HCS_EQUIP_FEATURE = 0x21410129 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140012A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_VAR_FR = 0x2140012A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140012B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_VAR_RR = 0x2140012B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141012C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_AC_STATUS = 0x2141012C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140012D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_SRS_DR_BELT_STATUS = 0x2140012D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141012E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_CALU_TAO = 0x2141012E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141012F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_TARGET_TAO = 0x2141012F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410130),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HVAC_PRED_TAO = 0x21410130 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410131),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_HVAC_FR_AUTO = 0x21410131 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400132),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ELT_FEATURE = 0x21400132 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410133),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ELT_SET_MTRACT_OFFSET = 0x21410133 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700134),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_ELT_SET_OPENCLOSE = 0x21700134 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410135),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ELT_STATE = 0x21410135 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400136),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_ACTIVE_FR = 0x21400136 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400137),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HCS_ACTIVE_RR = 0x21400137 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400138),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_LIMITDISP = 0x21400138 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400139),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_PM_FEATURE = 0x21400139 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_PM_INDENSITY = 0x2140013A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_CLEANAIR_STATE = 0x2140013B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_NAVI_STATUS = 0x2140013C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_ION_VARIATION = 0x2140013D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140013E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_LEAVINGAC_STARTUP = 0x2140013E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110013F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TMRAC_ONOFF = 0x2110013F type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400140),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_DEICER_EQUIP_INFO = 0x21400140 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400141),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_REAR_DEF_EQUIP_INFO = 0x21400141 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400142),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_GET_DEICER = 0x21400142 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400143),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_SET_DEICER_SW = 0x21400143 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_TRIP_RANGE_VALUE = 0x21410A00 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_TRIP_EV_RANGE_VALUE = 0x21410A01 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_TRIP_AVG_FUEL_CURRENT = 0x21410A02 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_TRIP_AVG_FUEL_UNIT_DISPLAY = 0x21100A03 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_AVG_FUEL_UNIT_DISPLAY = 0x21100A04 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 255, 1048575, 16777215}},
    }, // HONDA_TRIP_DISPLAY_A = 0x21410A05 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 255, 1048575, 16777215}},
    }, // HONDA_TRIP_DISPLAY_B = 0x21410A06 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_TRIP_RANGE_ACON = 0x21400A07 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_TRIP_CLIMATEOFF_RANGE = 0x21400A08 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TRIP_ACON_JUDGE = 0x21400A09 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400A0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TRIP_METER_EV_RANGE = 0x21400A0A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A1A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_CRUISING_DISTANCE_DISPLAY = 0x21100A1A type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100A1B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_CRSNGDIST_UNIT_DISPLAY = 0x21100A1B type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410A1C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_RANGE_TOTAL = 0x21410A1C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410D01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_WLC_CHARGE_INFO = 0x21410D01 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410D02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_WLC_CHARGE_INFO_SECOND = 0x21410D02 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400D03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WLC_EQUIP = 0x21400D03 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_AUTO_EPB = 0x21700E00 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_AUTO_EPB_SET = 0x21700E01 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_DETECT_SOUND = 0x21700E02 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_DETECT_SOUND_SET = 0x21700E03 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_MEMORY_DELE = 0x21700E04 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_MEMORY_DELE_SET = 0x21700E05 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_MEMORY_INVALID = 0x21700E06 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_CUSTOMIZE_VALID = 0x21700E07 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_TRAILER_CALIB_REQ = 0x21700E09 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_TRAILER_SETDISP = 0x21700E0A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_DISP_STATUS = 0x21700E0B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_LANGUAGE_SET = 0x21700E0C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_APS_RECOMMEND = 0x21700E0D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APS_START_REQ = 0x21700E0E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E0F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_FAILURE = 0x21700E0F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E10),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK_SET = 0x21700E10 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E11),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_INTERLOCK = 0x21700E11 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E12),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE_SET = 0x21700E12 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E13),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_REF_LINE = 0x21700E13 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E14),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL_SET = 0x21700E14 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E15),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_FWD_VIEW_ANGLE_SEL = 0x21700E15 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E16),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK_SET = 0x21700E16 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700E17),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_MVC_SCMS_WB_INTERLOCK = 0x21700E17 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410F00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SSSW_REQ = 0x21410F00 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_DOG_FIX_DATA_REQ = 0x2110F000 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F800),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_DOG_FIX_DATA_RES = 0x2110F800 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_DOG_ALV_MONI_REQ = 0x2110F001 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F801),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_DOG_ALV_MONI_RES = 0x2110F801 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F802),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_DOG_STATUS = 0x2110F802 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_DOG_SET_REQ = 0x2110F003 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F803),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_DOG_SET_RES = 0x2110F803 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400F01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SSSW_EQUIP = 0x21400F01 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400F02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SSSW_ACTIVE = 0x21400F02 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400F03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_SSSW_GUIDE_MANUAL_PWROFF = 0x21400F03 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400F04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_RP_MODE = 0x21400F04 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400F05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CENTER_C_RESSTA = 0x21400F05 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400F06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DOG_STARTUP = 0x21400F06 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400F07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CPD_VEHICLE_CONFIG = 0x21400F07 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410700),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 6}},
    }, // HONDA_ILLUMI_AID_STEP = 0x21410700 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200701),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ILLUMI_NIGHT_MODE = 0x21200701 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400702),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ILLUMI_AID_ENABLE = 0x21400702 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400703),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ILLUMI_AID_MASTER = 0x21400703 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410705),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_ILLUMI_METER_ILL_STEP = 0x21410705 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400706),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ILLUMI_ILSTEP_DAYTIME_MEMORY = 0x21400706 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410800),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_METER_CLOCK_DISPLAY = 0x21410800 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410801),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MVC_CLOCK_DATA = 0x21410801 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21100802),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TM_DISPLAYTIME = 0x21100802 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21202002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_DISPLAY_STATUS = 0x21202002 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21702003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DIAG_BCAN_LIST_DATA = 0x21702003 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21202004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_HARD_WIRE_BACKLT_SIGNAL = 0x21202004 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21202008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_DISPLAY_STATUS_FCAN = 0x21202008 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21702009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DIAG_FCAN_LIST_DATA = 0x21702009 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_CUSTOMIZE_REQUEST = 0x21700200 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOMCHECK = 0x21700201 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_GET_REQUEST = 0x21700202 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_SET_REQUEST = 0x21700203 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_GET_RESPONSE = 0x21700204 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_CUSTOM_SET_RESPONSE = 0x21700205 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IN_CUSTOM_MODE = 0x21700206 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DWS_INIT_REQUEST = 0x21700207 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700208),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_DWS_INIT_REQUEST_RECEIVED = 0x21700208 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_SET = 0x2170020F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700210),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255, 255}},
    }, // HONDA_CUSTOMIZE_RDMS = 0x21700210 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700213),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IACC_SETUP = 0x21700213 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700214),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IACC_SETUP_SET = 0x21700214 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700217),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_REV_MATCH = 0x21700217 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700218),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REV_MATCH_SET = 0x21700218 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700219),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HSS = 0x21700219 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HSS_ADB_SET = 0x2170021A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADB = 0x2170021B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700225),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_PEAEMG = 0x21700225 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700226),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PEAEMG_SET = 0x21700226 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_PKS_RR = 0x2170022F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700230),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PKS_RR_SET = 0x21700230 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700231),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_PH = 0x21700231 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700232),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PH_SET = 0x21700232 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700233),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_LC = 0x21700233 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700234),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EAS_LC_SET = 0x21700234 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700235),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_TSR_SRBUZ = 0x21700235 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700236),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_SRBUZ_SET = 0x21700236 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING = 0x2170023D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DROWSY_SETTING_SET = 0x2170023E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DIST_SETTING = 0x2170023F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700240),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DMC_DIST_SETTING_SET = 0x21700240 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700249),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IN_CUSTOM_MODE_F = 0x21700249 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DEFAULT_REQ = 0x2170024A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN = 0x2170024B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN_SET = 0x2170024C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WARNING_MSG = 0x2170024D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WARNING_MSG_SET = 0x2170024E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170024F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_C = 0x2170024F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700250),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_C_SET = 0x21700250 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700251),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_F = 0x21700251 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700252),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EXTEMP_DISP_F_SET = 0x21700252 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700253),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MTGEAR_DISP = 0x21700253 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700254),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MTGEAR_DISP_SET = 0x21700254 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700255),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_GAS = 0x21700255 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700256),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_GAS_SET = 0x21700256 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700257),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV = 0x21700257 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700258),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_PHEV_SET = 0x21700258 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700259),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_BEV = 0x21700259 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_BEV_SET = 0x2170025A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_FCV = 0x2170025B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPA_RESET_FCV_SET = 0x2170025C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_GAS = 0x2170025D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_GAS_SET = 0x2170025E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170025F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV = 0x2170025F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700260),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_PHEV_SET = 0x21700260 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700261),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_BEV = 0x21700261 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700262),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_BEV_SET = 0x21700262 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700263),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_FCV = 0x21700263 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700264),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRIPB_RESET_FCV_SET = 0x21700264 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700265),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_VOL = 0x21700265 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700266),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_VOL_SET = 0x21700266 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700267),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REVERSE_ALARM = 0x21700267 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700268),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REVERSE_ALARM_SET = 0x21700268 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700269),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REV_INDICATOR = 0x21700269 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REV_INDICATOR_SET = 0x2170026A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMBIENT_METER = 0x2170026B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMBIENT_METER_SET = 0x2170026C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE = 0x2170026D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDLESTOP_GUIDANCE_SET = 0x2170026E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170026F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY = 0x2170026F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700270),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_SET = 0x21700270 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700271),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REARSEAT_REMINDER = 0x21700271 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700272),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REARSEAT_REMINDER_SET = 0x21700272 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700273),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY = 0x21700273 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700274),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVERANGE_NOTIFY_SET = 0x21700274 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700275),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TIREANGLE_MONITOR = 0x21700275 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700276),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TIREANGLE_MONITOR_SET = 0x21700276 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700277),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVE_UNIT = 0x21700277 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700278),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DRIVE_UNIT_SET = 0x21700278 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700279),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM = 0x21700279 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CONSUMPTION_UNIT_KM_SET = 0x2170027A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM = 0x2170027B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SHIFTUP_TIMING_ALARM_SET = 0x2170027C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_EU = 0x2170027D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_EU_SET = 0x2170027E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170027F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_US = 0x2170027F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700280),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_US_SET = 0x21700280 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700281),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_CN = 0x21700281 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700282),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_CN_SET = 0x21700282 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700283),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_PT = 0x21700283 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700284),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_PT_SET = 0x21700284 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700285),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_KR = 0x21700285 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700286),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LANGUAGE_KR_SET = 0x21700286 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700287),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3 = 0x21700287 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700288),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_GAUGE_PATTERN_PF3_SET = 0x21700288 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700289),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD = 0x21700289 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_HUD_SET = 0x2170028A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD = 0x2170028B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_DISPLAY_HUD_SET = 0x2170028C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD = 0x2170028D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEEDTSR_DISPLAY_HUD_SET = 0x2170028E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170028F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD = 0x2170028F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700290),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPEED_DISPLAY_HUD_SET = 0x21700290 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700291),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD = 0x21700291 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700292),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DETAIL_DISPLAY_HUD_SET = 0x21700292 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700293),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRAIL_GAUGE = 0x21700293 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700294),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TRAIL_GAUGE_SET = 0x21700294 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700295),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_CONTENTS = 0x21700295 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700296),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_CONTENTS_SET = 0x21700296 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700297),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DID_CONTENTS = 0x21700297 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700298),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DID_CONTENTS_SET = 0x21700298 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700299),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_DID = 0x21700299 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TBT_DISPLAY_DID_SET = 0x2170029A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_DISPLAY_DID = 0x2170029B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AMN_DISPLAY_DID_SET = 0x2170029C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID = 0x2170029D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUDIO_DISPLAY_DID_SET = 0x2170029E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170029F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HFL_DISPLAY_DID = 0x2170029F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_MAINT_RESET_MODE = 0x21700300 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_MAINT_RESET_REQ = 0x21700301 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_MAINT_INFO = 0x21700302 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_MAINT_SUBMAINT = 0x21700304 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21410305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, 0, 0, 0, 0}},
    }, // HONDA_MAINT_TIMING = 0x21410305 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700306),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_MAINT_ITEM_APPLIED = 0x21700306 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700307),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_MAINT_RESULT = 0x21700307 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200308),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HUD_INFO = 0x21200308 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700309),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_HDS_CONNECT = 0x21700309 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_FOB_KEY = 0x2170030A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF = 0x2170030B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_OFF_SET = 0x2170030C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO = 0x2170030D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_ATNA_TWO_SET = 0x2170030E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170030F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE = 0x2170030F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700310),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_ONE_SET = 0x21700310 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700311),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO = 0x21700311 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700312),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_AT_TWO_SET = 0x21700312 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700313),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_ALL_SETING = 0x21700313 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700314),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_ALL_SETING_SET = 0x21700314 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700315),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK = 0x21700315 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700316),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_LOCK_SET = 0x21700316 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700317),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE = 0x21700317 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700318),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_ONE_SET = 0x21700318 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700319),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO = 0x21700319 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MT_TWO_SET = 0x2170031A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO = 0x2170031B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BCM_AUTO_DOOR_UNLOCK_MTNA_TWO_SET = 0x2170031C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170031F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY_ANSWER = 0x2170031F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700320),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY_ANSWER_SET = 0x21700320 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700321),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_KEYLESS_RELOCK = 0x21700321 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700322),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_KEYLESS_RELOCK_SET = 0x21700322 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700323),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_INTERIOR_LIGHT = 0x21700323 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700324),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_INTERIOR_LIGHT_SET = 0x21700324 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700325),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_AUTO = 0x21700325 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700326),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_AUTO_SET = 0x21700326 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700327),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_SPEED = 0x21700327 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700328),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_SPEED_SET = 0x21700328 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700329),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_WASHER = 0x21700329 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_WASHER_SET = 0x2170032A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_START = 0x2170032B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FRONT_START_SET = 0x2170032C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_START = 0x2170032D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_START_SET = 0x2170032E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170032F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_WASHER = 0x2170032F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700330),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_WASHER_SET = 0x21700330 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700331),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_REVERSE = 0x21700331 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700332),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REAR_REVERSE_SET = 0x21700332 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700333),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY = 0x21700333 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700334),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SECURITY_SET = 0x21700334 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700335),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL = 0x21700335 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700336),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_GENERAL_SET = 0x21700336 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700337),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA = 0x21700337 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700338),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WIND_TIMER_AUSTRALIA_SET = 0x21700338 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700339),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_POWER = 0x21700339 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_POWER_SET = 0x2170033A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RAIN_SENSOR = 0x2170033B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RAIN_SENSOR_SET = 0x2170033C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINTER_MODE = 0x2170033D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170033E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINTER_MODE_SET = 0x2170033E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140033F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIP_MAINTENANCE_MODE = 0x2140033F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400340),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIP_MAINTENANCE_MODE_SET = 0x21400340 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1, 0, 0}},
    }, // HONDA_PARKING_BRAKE = 0x2170A100 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413082),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, 65535}},
    }, // HONDA_VK_INFO = 0x21413082 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413083),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_DK_INFO = 0x21413083 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413084),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1}},
    }, // HONDA_DK_SEARCH_RES = 0x21413084 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214130FE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_DK_MANEGMENT_RES = 0x214130FE type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413085),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_DK_MANAGEMENT_RES = 0x21413085 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403086),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DK_REGISTERD_KEY_INFO = 0x21403086 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214030FF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DK_KEYID_SERACH_REQ = 0x214030FF type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403087),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DK_KEYID_SEARCH_REQ = 0x21403087 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703088),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_DK_REG_KEY_INFO = 0x21703088 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403089),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DK_USER_LINK_RES = 0x21403089 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140308A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DK_USER_UNLINK_RES = 0x2140308A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140308B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DK_MANAGEMENT_DISP_REQ = 0x2140308B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140308C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DK_INFO_REQ = 0x2140308C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141308D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_DK_MANAGEMENT_REQ = 0x2141308D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141308E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_DK_USER_UNLINK_REQ = 0x2141308E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140308F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DK_LOGIN_USERID = 0x2140308F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_OPERATION_MODE = 0x214002F1 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_DISP_SOC_SEG = 0x214002F2 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_DRIVE_MODE = 0x214002F4 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_EAWD_MODE = 0x214002F5 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_AWDTRC_SEG = 0x214002F6 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_AWDSMU_SEG = 0x214002F7 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_AWDDRIVERVS_STUTS = 0x214002F8 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002F9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ENG_EQUIP_JUDG = 0x214002F9 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002FB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_MG_ZAN_MID = 0x214002FB type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002FC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENG_DISP_SOC_SEG_COREE = 0x214002FC type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214002FA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_E4WD_FLOW_STATUS = 0x214002FA type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    }, // HONDA_CAMERA_PARKSENS = 0x21700C05 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 1, 0, 0}},
    }, // HONDA_CAMERA_BSI_CTM_STATUS = 0x21700C06 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200C23),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CAMERA_CTM_SW_STATUS = 0x21200C23 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C24),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 1, 0, 0}},
    }, // HONDA_CAMERA_FCTW_MONI = 0x21700C24 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200C25),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CAMERA_FCTW_SW_PUSH = 0x21200C25 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700C0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_CAMERA_HLSW_BCM = 0x21700C0B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21102005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_INITIAL_REGISTERED_VIN = 0x21102005 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21102006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_ADDITIONAL_REGISTERED_VIN = 0x21102006 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_00 = 0x2170EE00 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_01 = 0x2170EE01 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_02 = 0x2170EE02 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_03 = 0x2170EE03 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_04 = 0x2170EE04 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_05 = 0x2170EE05 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_06 = 0x2170EE06 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_07 = 0x2170EE07 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_08 = 0x2170EE08 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_09 = 0x2170EE09 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_0A = 0x2170EE0A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_0B = 0x2170EE0B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE0C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_0C = 0x2170EE0C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE0D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_0D = 0x2170EE0D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE0E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_0E = 0x2170EE0E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE0F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_0F = 0x2170EE0F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE10),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_10 = 0x2170EE10 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE11),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_11 = 0x2170EE11 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE12),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_12 = 0x2170EE12 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE13),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_13 = 0x2170EE13 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE14),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_14 = 0x2170EE14 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE15),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_15 = 0x2170EE15 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE16),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_16 = 0x2170EE16 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE17),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_17 = 0x2170EE17 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE18),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_18 = 0x2170EE18 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE19),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_19 = 0x2170EE19 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE1A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_1A = 0x2170EE1A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE1B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_1B = 0x2170EE1B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE1C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_1C = 0x2170EE1C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE1D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_1D = 0x2170EE1D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE1E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_1E = 0x2170EE1E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE1F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_SEND_1F = 0x2170EE1F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE20),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_00 = 0x2170EE20 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE21),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_01 = 0x2170EE21 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE22),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_02 = 0x2170EE22 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE23),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_03 = 0x2170EE23 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE24),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_04 = 0x2170EE24 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE25),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_05 = 0x2170EE25 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE26),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_06 = 0x2170EE26 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE27),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_07 = 0x2170EE27 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE28),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_08 = 0x2170EE28 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE29),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_09 = 0x2170EE29 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE2A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_0A = 0x2170EE2A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE2B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_0B = 0x2170EE2B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE2C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_0C = 0x2170EE2C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE2D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_0D = 0x2170EE2D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE2E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_0E = 0x2170EE2E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE2F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_0F = 0x2170EE2F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE30),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_10 = 0x2170EE30 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE31),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_11 = 0x2170EE31 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE32),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_12 = 0x2170EE32 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE33),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_13 = 0x2170EE33 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE34),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_14 = 0x2170EE34 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE35),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_15 = 0x2170EE35 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE36),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_16 = 0x2170EE36 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE37),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_17 = 0x2170EE37 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE38),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_18 = 0x2170EE38 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE39),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_19 = 0x2170EE39 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE3A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_1A = 0x2170EE3A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE3B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_1B = 0x2170EE3B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE3C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_1C = 0x2170EE3C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE3D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_1D = 0x2170EE3D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE3E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_1E = 0x2170EE3E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170EE3F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CANSETTING_RECV_1F = 0x2170EE3F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700500),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_BSI = 0x21700500 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700501),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_BSI = 0x21700501 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700502),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_CMBS = 0x21700502 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700503),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_CMBS = 0x21700503 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700504),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_RDM = 0x21700504 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700505),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_RDM = 0x21700505 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700506),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {2}},
    }, // HONDA_SAFETY_CONFIG_TX_PKSWB = 0x21700506 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700507),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_PKSWB = 0x21700507 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700508),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1, 0}},
    }, // HONDA_SAFETY_CONFIG_TX_PKS = 0x21700508 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700509),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_PKS = 0x21700509 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170050A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1, 0}},
    }, // HONDA_SAFETY_CONFIG_TX_VSA = 0x2170050A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170050B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255}},
    }, // HONDA_SAFETY_CONFIG_RX_VSA = 0x2170050B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141500B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_BSI_CTM_STATUS = 0x2141500B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140500C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_UI_COLOR = 0x2140500C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200C34),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CAMERA_LWC_SW = 0x21200C34 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_POWER_WINDOW_STATUS = 0x2141A200 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 255, 255, 255, 255, 255}},
    }, // HONDA_ENG_EPS_INFO = 0x2141A201 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_ATF_INDICATOR = 0x2141A203 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255}},
    }, // HONDA_BCMSW_STATUS = 0x2141A204 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_BELT_REMINDER = 0x2141A205 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_BIM_STATUS = 0x2141A206 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_BIS_STATUS = 0x2141A207 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 255}},
    }, // HONDA_CLUTCH_PEDAL = 0x2141A209 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_DOORLOCK_STATUS = 0x2141A20B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_ENGINE_HOOD = 0x2141A20C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 4095, 4095, 4095, 4095, 255, 1048575, 255}},
    }, // HONDA_ENGINE_STATUS = 0x2141A20D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 4095, 4095, 4095, 4095}},
    }, // HONDA_IND_NORMAL = 0x2141A20E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A211),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255}},
    }, // HONDA_SRS_SENSOR_STATUS = 0x2141A211 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A20F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_MODE_INFO = 0x2141A20F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A213),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {4095, 4095, 255, 255}},
    }, // HONDA_TRAFFIC_SIGN = 0x2141A213 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A215),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_ADAS_APP_COMSTATUS = 0x2141A215 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A216),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255, 255, 255}},
    }, // HONDA_HEADLIGHT_SW = 0x2141A216 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A217),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 255, 4095}},
    }, // HONDA_CRUISE_STATUS = 0x2141A217 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A218),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 4095}},
    }, // HONDA_DISTANCE_TRAVELLED = 0x2141A218 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2640A21A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DOOR_POS = 0x2640A21A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_OUTTEMP_UNIT = 0x2141A21B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_GET_BATTERY_INFO = 0x2141A21C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_ACTUAL_RPM = 0x2141A21D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_RPM_TORQUE = 0x2141A21E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A21F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ENGINE_TARGET_TORQUE = 0x2141A21F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A220),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 1}},
    }, // HONDA_GET_MOTOR_POWER_INFO = 0x2141A220 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A221),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_MOTOR_TORQUE = 0x2141A221 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A222),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_GET_SMATIC_INFO = 0x2141A222 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A223),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SINGLE_PEDAL = 0x2141A223 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A224),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_VEHICLE_STANDSTILL = 0x2141A224 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A225),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_GEAR_POSITION = 0x2141A225 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A226),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255, 255}},
    }, // HONDA_SRS_SENSOR_STATUS_WRITE = 0x2141A226 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A227),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 1}},
    }, // HONDA_GET_MOTOR_POWER_INFO_WRITE = 0x2141A227 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A228),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_MOTOR_TORQUE_WRITE = 0x2141A228 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2160A229),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_GET_REAR_MOTOR_TORQUE = 0x2160A229 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A22A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_GET_REAR_MOTOR_POWER_INFO = 0x2141A22A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A210),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_OUTTEMP = 0x2141A210 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140A300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_UXS_RR_HW_SW_GET = 0x2140A300 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A400),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_SCREEN_STATUS_WRITE = 0x2170A400 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A401),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_TRANS_REQ_READ = 0x2170A401 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A402),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_INACTIVE_STATUS_READ = 0x2170A402 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A403),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1}},
    }, // HONDA_DVR_OPERATION_RESTRICT_STATUS_WRITE = 0x2170A403 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A404),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1}},
    }, // HONDA_DVR_PLAY_RESTRICT_STATUS_WRITE = 0x2170A404 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A405),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_DVR_OPERATION_STATUS_WRITE = 0x2141A405 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A406),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_EXPORT_STATUS_READ = 0x2170A406 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A407),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_EXPORT_CANCEL_WRITE = 0x2170A407 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A408),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_LINK_STATUS_READ = 0x2170A408 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A409),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_FAILURE_READ = 0x2170A409 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A40A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_BUZZER_OPERATION_READ = 0x2170A40A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A40B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_NG_BUZZER_OPERATION_READ = 0x2170A40B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141A40C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_DVR_GPS_POS_WRITE = 0x2141A40C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A40D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_FR_RESOLUTION_WRITE = 0x2170A40D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A40E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_FR_RESOLUTION_READ = 0x2170A40E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A40F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_REC_TIME_WRITE = 0x2170A40F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A410),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_REC_TIME_READ = 0x2170A410 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A411),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_G_SENSOR_WRITE = 0x2170A411 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A412),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_G_SENSOR_READ = 0x2170A412 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A413),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_REC_ON_OFF_WRITE = 0x2170A413 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A414),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_REC_ON_OFF_READ = 0x2170A414 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A415),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_REQ_AUDIO_WRITE = 0x2170A415 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A416),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_REQ_AUDIO_READ = 0x2170A416 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A417),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_NOTICE_WRITE = 0x2170A417 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A418),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_NOTICE_READ = 0x2170A418 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A419),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_SD_INIT_WRITE = 0x2170A419 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A41A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_DVR_SD_INIT_READ = 0x2170A41A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170A41B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_DVR_FDR_WRITE = 0x2170A41B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203090),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CGW_NMFRAME = 0x21203090 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203091),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_OTA_BATT_IGOFF_OPE_REQUEST = 0x21203091 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21703092),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_ENG_BATT_IGOFF_OTA_ENABLE = 0x21703092 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403093),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EAT_TRANS_SPEED = 0x21403093 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21403094),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SEND_CANNM_OTA = 0x21403094 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21503097),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int64Values = {0}},
    }, // HONDA_DIGITAL_MARKING = 0x21503097 type=INT64
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203098),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LET_CONNECT = 0x21203098 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21413098),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_OTA_MID = 0x21413098 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21203099),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_OTA_12VBAT_CHG_REQ = 0x21203099 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141309A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::CONTINUOUS,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CGW_WUREQ_STATE = 0x2141309A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141309C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_ICM_CGW_WUACPT_STATE = 0x2141309C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120309D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_OTA_MID_STATUS = 0x2120309D type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B080),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_SEAT_MEMORY = 0x2541B080 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B081),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {1, 2}},
    }, // HONDA_FOB_USERID = 0x2541B081 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B082),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {1, 0, 0}},
    }, // HONDA_USER_ID = 0x2541B082 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B040),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {7}},
    }, // HONDA_HVAC_LASTINPUT = 0x2140B040 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B041),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {7}},
    }, // HONDA_HCS_LASTINPUT = 0x2140B041 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B042),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {7}},
    }, // HONDA_HSW_LASTINPUT = 0x2140B042 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B043),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_PERSONAL_ACSET = 0x2141B043 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B044),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_RAPID_HOT_ON = 0x2120B044 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B045),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_RECOMMEND_ON = 0x2120B045 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B046),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_FRFANAUTO = 0x2540B046 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B047),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_STATE_MODEAUTO = 0x2540B047 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B048),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_STATE_RECFRSAUTO = 0x2540B048 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B049),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_STATE_HCSAUTO = 0x2540B049 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B04A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_STATE_DR_AS_AC = 0x2541B04A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B04B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_STATE_HCSCOOPERATION = 0x2540B04B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B04C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_ACTIVE = 0x2140B04C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B04D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HCS_ACTIVE = 0x2140B04D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B04E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HSW_ACTIVE = 0x2140B04E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B04F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_HCS_FEATURE = 0x2141B04F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B050),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HSW_FEATURE = 0x2141B050 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B051),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HVAC_RAPID_COOL_ON = 0x2120B051 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B052),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_MAX_COOL_FEATURE = 0x2141B052 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B053),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_HCS_STATE_NOTIMER = 0x2540B053 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B054),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_PERSONAL_ACSET_RR = 0x2141B054 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B055),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::STATIC,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_RR_FEATURE = 0x2141B055 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B057),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_HVAC_PERSONAL_ACSET_WITH_RR = 0x2141B057 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B058),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_HVAC_STATE_DR_AS_HIP = 0x2141B058 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B059),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HVAC_ASIA_MODE = 0x2140B059 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B05A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HVAC_ASIA_MODE_FEATURE = 0x2140B05A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0A2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNROOF_TILT_MOVE = 0x2140B0A2 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0A3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNROOF_TILT_POS = 0x2140B0A3 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2320B0A4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_STATE_ANTIPINCHI = 0x2320B0A4 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0A5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNSHADE_STATE_ANTIPINCHI = 0x2120B0A5 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2320B0A6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_STATE_CONFLICT = 0x2320B0A6 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0A7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNSHADE_STATE_CONFLICT = 0x2120B0A7 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0A8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_STATE_VOICEACTOIN = 0x2120B0A8 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0A9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SUNROOF_SUNSHADE_MOVE = 0x2140B0A9 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B0AA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_WINDOW_PWTIMER = 0x2120B0AA type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B020),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_C_RAIN = 0x2140B020 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B021),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {255}},
    }, // HONDA_C_FRWIPMTR_2 = 0x2140B021 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B060),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_MID_DISPLAY_ID = 0x2141B060 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B061),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_AVERAGE_SPEED = 0x2140B061 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B062),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ELAPSED_TIME = 0x2140B062 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B063),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_MID_IND_NORMAL = 0x2141B063 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B064),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_CUSTOMIZEMODE = 0x2140B064 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B066),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_HPA_MET_MID1 = 0x2170B066 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B068),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_HPA_MET_MID_HIDESHOW = 0x2141B068 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B06B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_MET_HPA_MID1 = 0x2141B06B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B06D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW1 = 0x2141B06D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B06E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_MET_HPA_MID_HIDESHOW2 = 0x2141B06E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2160B071),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_GET_AVERAGE_FUEL = 0x2160B071 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B072),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_AVG_FUEL_SPEED_UNIT = 0x2140B072 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2160B073),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_GET_AVERAGE_FUEL_HISTORY = 0x2160B073 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2160B074),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f}},
    }, // HONDA_GET_AVERAGE_FUEL_HISTORY_1 = 0x2160B074 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B075),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_AVERAGE_FUEL_HISTORY_UNIT = 0x2140B075 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B076),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_ATTENTION_LEVEL = 0x2140B076 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120B077),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NOTIFY_PERSONAL_SETTING = 0x2120B077 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B078),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SMART_MAINT_US = 0x2140B078 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110B079),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "0"},
    }, // HONDA_GET_ITEM_CODE = 0x2110B079 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B07A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SET_MID_ILLUMI_SHIFT = 0x2140B07A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B140),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {31}},
    }, // HONDA_CUSTOMIZE_SET_HUD_CONTENTS = 0x2170B140 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B141),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_GET_HUD_CONTENTS = 0x2140B141 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B142),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0}},
    }, // HONDA_CUSTOMIZE_SET_HUD_SETTING = 0x2170B142 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B143),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_SET_HUD_HIDESHOW = 0x2141B143 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B144),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_GET_HUD_SETTING = 0x2141B144 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B145),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_GET_HUD_HIDESHOW = 0x2141B145 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B146),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SET_HUD_ILLUMI = 0x2140B146 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B147),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SET_HUD_POSITION = 0x2140B147 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B148),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_GET_SET_HUD_ROTATION = 0x2140B148 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B149),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_CUSTOMIZE_PS_MET_MID = 0x2170B149 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B14A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_CUSTOMIZE_MET_PS_MID = 0x2170B14A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B14B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_SET_DID_SETTING = 0x2170B14B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B14C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_GET_DID_SETTING = 0x2170B14C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_WACL_AUTH_STATUS = 0x2140B200 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_WACL_SW_DISP_REQ = 0x2140B201 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_DISPLAY_STATUS = 0x2140B202 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_NAVI_REG_MODE = 0x2140B203 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 1, 1, 0, 0, 0, 0}},
    }, // HONDA_BIOENT_NAVI_INTERFACE = 0x2141B204 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_BIOENT_NAVI_CONTROLLER = 0x2141B205 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_NAVI_PIN_ENABLE = 0x2140B206 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_BIOENT_NAVI_PIN_INTERFACE = 0x2141B207 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B208),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_NAVI_BIOENT_INTERFACE = 0x2141B208 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DISPLAY_STATUS_RES = 0x2140B209 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B20A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DR_WACL_SW = 0x2140B20A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B20B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DR_WACL_CANCEL_SW = 0x2140B20B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B20C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_NAVI_BIOENT_AUTH_MANAGER = 0x2141B20C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B20D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOM_MENU_BIOENT_CONTROLLER = 0x2141B20D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B20E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_BIOENT_CUSTOM_MENU_BIOENT_INTERFACE = 0x2141B20E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B20F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_BIOENT_NAVI_REG_CTRL = 0x2141B20F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B210),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_BIOENT_FACE_REG_NOTICE = 0x2140B210 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_ACC_LKAS_STRG_SW_STATUS = 0x2141B000 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LKAS_RDM_STATUS = 0x2141B001 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_BSI_STATUS = 0x2141B002 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_LSAEB_STATUS = 0x2141B003 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_PKS_STATUS = 0x2141B004 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ACC_CMBS_STATUS = 0x2141B005 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_TPMS_STATUS = 0x2141B006 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LCCM_STATUS = 0x2141B007 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ALCA_STATUS = 0x2141B008 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_FCTW_STATUS = 0x2141B009 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_INLINE_STATUS = 0x21402007 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140200A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_USBBOX_STATUS = 0x2140200A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140200B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_RADIO_MAIN_ANT_STATUS = 0x2140200B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140200C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_RADIO_DAB_ANT_STATUS = 0x2140200C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140200D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_RN_ANC_STATUS = 0x2140200D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140200E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_RWC_STATUS = 0x2140200E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140200F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_LWC_STATUS = 0x2140200F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402010),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_MVC_STATUS = 0x21402010 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402011),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_EXTAMP_STATUS = 0x21402011 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402012),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_MIC_STATUS = 0x21402012 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402013),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_ETC_STATUS = 0x21402013 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21412014),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_DIAG_DTV_ANT_STATUS = 0x21412014 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402015),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_GPS_ANT_STATUS = 0x21402015 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402016),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_CENTER_DISPLAY_STATUS = 0x21402016 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402017),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_XM_ANT_STATUS = 0x21402017 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402018),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_CANFD_STATUS = 0x21402018 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21402019),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_PID_STATUS = 0x21402019 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140201A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_AD_CAMERA_STATUS = 0x2140201A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140201B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_IC_CAMERA_STATUS = 0x2140201B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141201C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_DIAG_RID_STATUS = 0x2141201C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141201D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_DIAG_RADIO_ANT_STATUS = 0x2141201D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140201E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_DIAG_DVR_STATUS = 0x2140201E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21204200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ICB_HIGH_TEMPERATURE = 0x21204200 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21202100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1}},
    }, // HONDA_BACKUP_INITIALIZE_FLAG = 0x21202100 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21102200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_INFO_VIN = 0x21102200 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B083),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_SEAT_MEMORY_RESULT = 0x2541B083 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B084),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_SEAT_FOB_RECALL_STATUS = 0x2541B084 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B085),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_SEAT_MANUAL_STATUS = 0x2541B085 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2541B086),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
    }, // HONDA_DIGIKEY_USERID = 0x2541B086 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2540B087),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{{static_cast<int32_t>(0)}},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SEAT_LAST_POSITION = 0x2540B087 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLORMODE = 0x2140B0B0 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLORMODE_VC = 0x2140B0C2 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_THEME_COLOR = 0x2140B0B1 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_THEME_COLOR_VC = 0x2140B0B2 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0B3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LIGHTS_RECOMMEND_COLOR = 0x2141B0B3 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0B4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_LIGHTS_COLOR_RGB = 0x2141B0B4 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLOR_CHANGE = 0x2140B0B6 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLOR_NEGATIVE_FB = 0x2140B0B7 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {100}},
    }, // HONDA_LIGHTS_BRI_ACCENT = 0x2140B0B8 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0B9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {100}},
    }, // HONDA_LIGHTS_BRI_AMBIENCE = 0x2140B0B9 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0BA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_BRI_VOL_ACCENT = 0x2140B0BA type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0BB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_BRI_VOL_AMBIENCE = 0x2141B0BB type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0BC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_FACTORY_RESET = 0x2140B0BC type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0BD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_BRI_AMBIENT_REL = 0x2140B0BD type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0BE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {100}},
    }, // HONDA_LIGHTS_BRI_AMBIENT_ONOFF = 0x2140B0BE type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0BF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {100}},
    }, // HONDA_LIGHTS_BRI_AMBIENT_ABS = 0x2140B0BF type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_MESSAGE = 0x2140B0C0 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0C1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_LIGHTS_PERSONAL_SET = 0x2141B0C1 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_BRI_AMBIENT_REL_VC = 0x2140B0C3 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {100}},
    }, // HONDA_LIGHTS_BRI_AMBIENT_ABS_VC = 0x2140B0C4 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170B0C5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_LIGHTS_FAIL_RGB = 0x2170B0C5 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_COLORMODE_RGB = 0x2140B0C6 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_THEME_COLOR_RGB = 0x2140B0C7 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {100}},
    }, // HONDA_LIGHTS_BRI_ACCENT_RGB = 0x2140B0C8 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0C9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {100}},
    }, // HONDA_LIGHTS_BRI_AMBIENCE_RGB = 0x2140B0C9 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0CA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LIGHTS_ILL_LINK = 0x2140B0CA type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0CB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1}},
    }, // HONDA_LIGHTS_NAV_MENU = 0x2140B0CB type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0CC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1}},
    }, // HONDA_LIGHTS_UNIT_TYPE = 0x2140B0CC type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0CD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_THEME_COLOR = 0x2141B0CD type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0CE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_ROFMOD_BRI = 0x2141B0CE type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0CF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_SETTING_FB = 0x2141B0CF type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0D0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ROFMOD_DOOR_LINKAGE = 0x2140B0D0 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_ROOMLIGHT = 0x2141B0D1 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_ROOMLIGHT_SET = 0x2141B0D2 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_THEME_COLOR_SET = 0x2141B0D3 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_ROFMOD_BRI_SET = 0x2141B0D4 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_SETTING_FB_SET = 0x2141B0D5 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_ROFMOD_BRI_VOL_SET = 0x2141B0D6 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0D7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ROFMOD_DRIVEDROWSINESS_SET = 0x2140B0D7 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140B0D8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ROFMOD_AUTOJUDGE = 0x2140B0D8 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0D9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_THEME_COLOR_FADE = 0x2141B0D9 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0DA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_ROFMOD_THEME_COLOR_FADE_SET = 0x2141B0DA type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0DB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_THEME_COLOR_COLORMODE = 0x2141B0DB type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141B0DC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ROFMOD_COLORMODE_FADE = 0x2141B0DC type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ADAS_ALC_MESSAGE_READ = 0x2140C000 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ADAS_MAP_VERSION_READ = 0x2140C001 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120C002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_ADAS_MAP_AVAILABLE_READ = 0x2120C002 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_RESET_ELEVATION_SEND = 0x2140C100 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140C101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_RESET_ELEVATION_RECEIVE = 0x2140C101 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_VEHICLE_LOCATION_SEND = 0x2141C102 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_VEHICLE_ROTATION_SEND = 0x2141C103 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141C104),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_ELEVATION_PLOT_RECEIVE = 0x2141C104 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700400),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255}},
    }, // HONDA_IDS_REQ_ANSBACK = 0x21700400 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200401),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_RES_ANSBACK_SET = 0x21200401 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200402),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_CUSTOMIZE_SET = 0x21200402 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700403),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_REQ_DISP_CUSTOMIZE = 0x21700403 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700404),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_IDS_DISP_CUSTOMIZE_SET = 0x21700404 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700405),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255}},
    }, // HONDA_IDS_SYSTEM_STATUS = 0x21700405 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700406),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE_GAUGE = 0x21700406 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700407),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE = 0x21700407 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700408),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION = 0x21700408 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700409),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING = 0x21700409 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_GAUGE = 0x2170040A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_IDLESTOP = 0x2170040B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_REVMATCH = 0x2170040C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND = 0x2170040D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170040F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ACC = 0x2170040F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700410),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE_SET = 0x21700410 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700411),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION_SET = 0x21700411 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700412),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING_SET = 0x21700412 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700413),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_GAUGE_SET = 0x21700413 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700414),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_IDLESTOP_SET = 0x21700414 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700415),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_REVMATCH_SET = 0x21700415 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700416),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND_SET = 0x21700416 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700417),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ACC_SET = 0x21700417 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700418),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_SETTING_STATUS = 0x21700418 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700419),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE = 0x21700419 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_RESET = 0x2120041A type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170041B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_RESET_STATUS = 0x2170041B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DISP_VEH_SETTING = 0x2120041C type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DISP_SYS_SETTING = 0x2120041D type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170041E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_IDS_ALL_SET = 0x2170041E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2120041F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE_LIGHTING = 0x2120041F type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700420),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_LIGHTING = 0x21700420 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700421),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_LIGHTING_SET = 0x21700421 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700422),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_ENABLE_IDLESTOP = 0x21700422 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700423),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_REQ_MID = 0x21700423 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700424),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IDS_AROMA = 0x21700424 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700425),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AROMA_SET = 0x21700425 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21200426),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_HPA_SETTIG_REQ = 0x21200426 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700427),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_IDS_HPA_MEMMODE = 0x21700427 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700428),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_HPA_SETTING_ANSBACK = 0x21700428 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700429),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_DRVREQ_IDS_MODE = 0x21700429 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_PERSONAL_IDSMODE_SET_ACT = 0x2170042A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_CHANGE_DISABLE_REQ = 0x2170042B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_IDS_METER_BEEP = 0x2170042C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD_SET = 0x2170042E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170042F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD = 0x2170042F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400430),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SETTING_STATUS2 = 0x21400430 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400431),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_RESET2 = 0x21400431 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400432),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_RESET_STATUS2 = 0x21400432 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400433),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE2_SET = 0x21400433 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400434),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING2_SET = 0x21400434 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400435),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION2_SET = 0x21400435 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400436),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD2_SET = 0x21400436 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400437),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND2_SET = 0x21400437 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400438),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_ENGINE2 = 0x21400438 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400439),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_SUSPENSION2 = 0x21400439 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_STEERING2 = 0x2140043A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PTSOUND2 = 0x2140043B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_AWD2 = 0x2140043C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_NOTIFICATION_LIFT = 0x2140043D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SPSHIFT_EQUIPMENT = 0x2140043E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140043F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_IDS_INITMODE = 0x2140043F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400440),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_HARD_SW_STATUS = 0x21400440 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700441),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPSHIFT_BEV_EQUIP = 0x21700441 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700442),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    }, // HONDA_IDS_HPA_ALL_SET = 0x21700442 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700443),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SPORTALPHA_MODE_EQUIP = 0x21700443 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21400444),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_IDS_PDL_AVAIL_TRIM = 0x21400444 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700600),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HFL_DISPLAY_DID_SET = 0x21700600 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700601),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SR_DISPLAY_DID = 0x21700601 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700602),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SR_DISPLAY_DID_SET = 0x21700602 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700603),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SMS_DISPLAY_DID = 0x21700603 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700604),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SMS_DISPLAY_DID_SET = 0x21700604 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700605),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID = 0x21700605 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700606),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_COMPANION_DISPLAY_DID_SET = 0x21700606 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700607),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_TBT_EXST = 0x21700607 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700608),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_ADAS_EXST = 0x21700608 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700609),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_SPDTSR_EXST = 0x21700609 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_SPEED_EXST = 0x2170060A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_DETAIL_EXST = 0x2170060B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_VOL_DISPLAY_DID = 0x2170060C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_VOL_DISPLAY_DID_SET = 0x2170060D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170060E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DID_SPEED_ENABLE = 0x2170060E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21104300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_SUPPORTED_LANGUAGES_READ = 0x21104300 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21104301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_LANGUAGE_READ = 0x21104301 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21104302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_LANGUAGE_SEND_REQUEST = 0x21104302 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21204303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_LANGUAGE_RECEIVE_RESPONSE = 0x21204303 type=BOOLEAN
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0}},
    }, // HONDA_SAD_READ_DRIVER_STATUS = 0x21707000 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0}},
    }, // HONDA_SAD_READ_PASSENGER_STATUS = 0x21707001 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_MAS_WRITE_DRIVER_MODE = 0x21707100 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0}},
    }, // HONDA_MAS_READ_DRIVER_STATUS = 0x21707101 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0}},
    }, // HONDA_MAS_WRITE_PASSENGER_MODE = 0x21707102 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0, 0, 0, 0}},
    }, // HONDA_MAS_READ_PASSENGER_STATUS = 0x21707103 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_INTERLOCK = 0x21707201 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_MVC_INTERLOCK_SET = 0x21707202 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REFERLINE = 0x21707203 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REFERLINE_SET = 0x21707204 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21707205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SCMS_FAIL = 0x21707205 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_SW_STATUS_ONEP_SET = 0x21405100 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_SW_STATUS_ONEP = 0x21405101 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_CUSTOM_SNP_CRP_SET = 0x21405102 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_CUSTOM_SNP_CRP = 0x21405103 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405105),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_CUSTOM_SNP_DECPDL = 0x21405105 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405108),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_DECPDL_SETENB_IND_REQ = 0x21405108 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415109),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CORE_HPA_ESB_SET = 0x21415109 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141510A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_CORE_HPA_SNP_PREIG_STATE_SET = 0x2141510A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140510B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_ONEP_SET_REFLECT_ALLOW_PS = 0x2140510B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140510C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_ONEP_BRKWARN_IND_REQ = 0x2140510C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140510D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_SW_STATUS_BHOLD_SET = 0x2140510D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140510E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_SW_STATUS_BHOLD = 0x2140510E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140510F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_SW_STATUS_BHOLD_PAUSE_SET = 0x2140510F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405110),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_SW_STATUS_BHOLD_PAUSE = 0x21405110 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415111),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_CORE_POPUP_STATUS_BHOLD = 0x21415111 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405112),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_PS_BHOLD_SET = 0x21405112 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415113),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CORE_PS_BHOLD = 0x21415113 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405114),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_SW_STATUS_HILL_CONTROL_SET = 0x21405114 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405115),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_SW_STATUS_HILL_CONTROL = 0x21405115 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405116),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_MID_HDC_OP_GUIDE = 0x21405116 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415117),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CORE_DA_VSA_CONFIG_SET = 0x21415117 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405118),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_LAMP_STATUS_VSA_OFF = 0x21405118 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405119),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_VSA_OFF_SWITCH_DISPLAY = 0x21405119 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140511E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_STATUS_SET = 0x2140511E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140511F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_STATUS_CMBS_SET = 0x2140511F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405120),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_STATUS_CMBS = 0x21405120 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415121),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_STATUS_CMBS_DNY = 0x21415121 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405124),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_DROWSY_DNY = 0x21405124 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405127),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_DIST_DNY = 0x21405127 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140512A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_EW_FUNC_DNY = 0x2140512A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140512B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_FCTW_SET = 0x2140512B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140512C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_FCTW = 0x2140512C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140512D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_FCTW_DNY = 0x2140512D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405130),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_LCCM_DNY = 0x21405130 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405133),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_RANGE_DNY = 0x21405133 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405136),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_RDM_DNY = 0x21405136 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415137),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_FCTW_FAIL = 0x21415137 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405138),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_RDM_FAIL = 0x21405138 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405139),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_FAIL = 0x21405139 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141513A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_EW_FAIL = 0x2141513A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140513B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_CMBS_FAIL = 0x2140513B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140513C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_CUSTOM_SNP_UPDW_SET = 0x2140513C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140513E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_VSA_LAMP_STATUS_FOR_TFT = 0x2140513E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140513F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_MID_LAMP_STATUS_VSA_OFF = 0x2140513F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405140),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_VSA_BUZZER_STATUS = 0x21405140 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405141),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AD_MAIN_DNY = 0x21405141 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405142),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_CC_MODE_DNY = 0x21405142 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405143),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_LIM_MODE_DNY = 0x21405143 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405144),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_LKAS_ENABLEDNY = 0x21405144 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405145),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AILD_RANGE_DNY = 0x21405145 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405146),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AILD_ENABLE_DNY = 0x21405146 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405147),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_DIST_DNY = 0x21405147 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405148),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_CSA_DNY = 0x21405148 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405149),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_BUZZER_ONOFF_DNY = 0x21405149 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140514A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_IACC_ONOF_DNY = 0x2140514A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140514B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_BLINK_AXEL_DNY = 0x2140514B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140514C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_RESUME_ONOF_DNY = 0x2140514C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140514D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_AXELMODE_DNY = 0x2140514D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140514E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_SLA_MODE_WO_AUTO_DNY = 0x2140514E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140514F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_SLA_MODE_W_AUTO_DNY_DNY = 0x2140514F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405150),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_SLA_OFFSET_MPH_DNY = 0x21405150 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405151),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ACC_SLA_START_SPEED_DNY = 0x21405151 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415152),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_ADA_ONOFF_DNY = 0x21415152 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405153),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ADA_FUNC_DNY = 0x21405153 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405154),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ADA_LONINTENSITY_DNY = 0x21405154 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405155),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ADA_LONCURVE_DNY = 0x21405155 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405156),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ADA_LATINTENSITY_DNY = 0x21405156 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405157),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AES_ONOFF_DNY = 0x21405157 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405158),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AILD_HANDS_OFF_ALARM_DNY = 0x21405158 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415159),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_ALCA_ONOFF_CUST_DNY = 0x21415159 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140515A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ALCA_GAP_SEARCH_CUST_DNY = 0x2140515A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140515B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ALCA_TURN_LEVER_CUST_DNY = 0x2140515B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141515C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_ALCR_ONOFF_CUST_DNY = 0x2141515C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141515D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_ALCR_ALC_ONOFF_CUST_DNY = 0x2141515D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141515E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_ALC_ONOFF_CUST_DNY = 0x2141515E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140515F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ALC_PASS_CUST_DNY = 0x2140515F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405160),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ALC_NAVI_CUST_DNY = 0x21405160 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405161),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ALC_NAVI_NOTIF_START_DNY = 0x21405161 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405162),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AMN_ONOFF_DNY = 0x21405162 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405163),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AMN_NAV_TIMING_DNY = 0x21405163 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405164),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AMN_HOV_ENABLE_DNY = 0x21405164 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405165),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AMN_EXPRESS_ENABLE_DNY = 0x21405165 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405166),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AMN_INTERRUPT_DISP_DNY = 0x21405166 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405167),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ADAS_CMBS_FCW_TIMING_DNY = 0x21405167 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405168),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_DESS_CUST_DNY = 0x21405168 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405169),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_EW_LV1_ONOFF_DNY = 0x21405169 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140516A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_EW_ELATCH_ONOFF_DNY = 0x2140516A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140516B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_EW_ELATCH_SENSE_DNY = 0x2140516B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140516C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_EW_BUZZER_ONOFF_DNY = 0x2140516C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140516D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_FCTW_ATT_DNY = 0x2140516D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140516E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_LCCM_CUSTOM_DNY = 0x2140516E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405170),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_2R_DNY = 0x21405170 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405171),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_TRAILER_DNY = 0x21405171 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405172),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_TRAILER_TYPE_DNY = 0x21405172 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405173),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_TRAILER_WIDTH_DNY = 0x21405173 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405174),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_TRAILER_LENGTH_DNY = 0x21405174 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405175),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_ONOFF_DNY = 0x21405175 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405176),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_CUST_DNY = 0x21405176 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405177),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_RANGE_DNY = 0x21405177 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405178),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_2R_DNY = 0x21405178 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405179),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_DNY = 0x21405179 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140517A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_TYPE_DNY = 0x2140517A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140517B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_WIDTH_DNY = 0x2140517B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140517C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_LENGTH_DNY = 0x2140517C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140517D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_LKAS_BUZZER_DNY = 0x2140517D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140517E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_PCDW_ONOFF_DNY = 0x2140517E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140517F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_RDM_CUSTOM_WO_WARNONLY_DNY = 0x2140517F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405180),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_RDM_CUSTOM_DNY = 0x21405180 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405181),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_TSR_DISP_ONOFF_DNY = 0x21405181 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405182),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_TSR_WARN_STATUS_DNY = 0x21405182 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405183),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_TSR_WARN_KPH_DNY = 0x21405183 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405184),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_TSR_WARN_MPH_DNY = 0x21405184 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405185),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_TSR_SRBUZ_ONOFF_DNY = 0x21405185 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405186),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ADAS_AILD_FAIL = 0x21405186 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415187),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_ADAS_ACC_SPEED_FAIL = 0x21415187 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415188),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_LKAS_ALC_FAIL = 0x21415188 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415189),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOM_ADAS_PCDW_FAIL = 0x21415189 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140518A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_PKS_FAIL = 0x2140518A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140518B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_LSAEB_FAIL = 0x2140518B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140518C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_STATUS_ADA_SET = 0x2140518C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140518D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_CDC_RESET = 0x2140518D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140518E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_DAM_ALLOFF_SW_SET = 0x2140518E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140518F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_DAM_ALLOFF_SW = 0x2140518F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405190),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_BSI_TRAILER_SIZE_DISP_UNIT = 0x21405190 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405191),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_E_BSI_TRAILER_SIZE_DISP_UNIT = 0x21405191 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405192),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_PARKSR_PKS_AUTOJUDGE = 0x21405192 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405193),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_PARKSR_LSAEB_AUTOJUDGE = 0x21405193 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405194),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ACC_INFO_IND_ACCLSF_ENGAGE = 0x21405194 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405195),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_AILD_ENABLE_SET = 0x21405195 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405196),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_AILD_ENABLE = 0x21405196 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405197),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_ALC_ONOFF_CUST_SET = 0x21405197 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405198),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_ALC_ONOFF_CUST = 0x21405198 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405199),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_CUST_SET = 0x21405199 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140519A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_CUST = 0x2140519A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140519B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_PKS_SET = 0x2140519B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140519C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_PKS = 0x2140519C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140519D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_LSAEB_SET = 0x2140519D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140519E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_SAFETY_SW_STATUS_LSAEB = 0x2140519E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140519F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_PKS_RR_STATUS_SET = 0x2140519F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_PKS_RR_STATUS = 0x214051A0 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_ONOFF = 0x214051A1 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_RANGE = 0x214051A2 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_2R = 0x214051A3 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER = 0x214051A4 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_TYPE = 0x214051A5 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_WIDTH = 0x214051A6 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_TRAILER_LENGTH = 0x214051A7 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CORE_PS_ABH_SETTING_REQ = 0x214051A8 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051A9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_RDM_MID_FAIL = 0x214051A9 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051AA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_BSI_SYSTEM_FAIL = 0x214051AA type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051AB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_NOTIF_VIB_CST_OP_DNY = 0x214051AB type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051AC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_VSA_MID_REQUEST_IDS = 0x214051AC type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051AD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_PARKSR_LSAEB_STATUS_TRAILINH = 0x214051AD type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051AE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_NOA_PROFILE_STATUS_SET = 0x214051AE type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051AF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_NOA_PROFILE_STATUS = 0x214051AF type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051B0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_NOA_PROFILE_OPERATION_DENY = 0x214051B0 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214051B1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOM_ADAS_NOA_PROFILE_STATUS_DENY_REASON = 0x214051B1 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_HIGHVOLT_BATTERY_SOH = 0x21415200 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_HIGHVOLT_BATTERY_IN_CUSTOM_MODE = 0x21705201 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HIGHVOLT_BATTERY_KINDNESSCOOL_STATUS = 0x21405202 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HIGHVOLT_BATTERY_KINDNESSCOOL_REQ = 0x21405203 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HIGHVOLT_BATTERY_ENHANCEDCOOL_STATUS = 0x21405204 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HIGHVOLT_BATTERY_ENHANCEDCOOL_REQ = 0x21405205 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HIGHVOLT_BATTERY_PRECOLWRM_STATUS = 0x21405206 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_HIGHVOLT_BATTERY_PRECOLWRM_REQ = 0x21405207 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405208),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_HIGHVOLT_BATTERY_PRECOLWRM_INFO = 0x21405208 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HIGHVOLT_BATTERY_ACC2 = 0x21415209 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141520A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_HIGHVOLT_BATTERY_ENB = 0x2141520A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141520B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_HIGHVOLT_BATTERY_FAIL = 0x2141520B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110520C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_HOME_RESULT = 0x2110520C type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110520D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TMRCG_LIMIT = 0x2110520D type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110520E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TMRCG_DEPARTURE = 0x2110520E type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110520F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TMRCG_START = 0x2110520F type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21105210),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = ""},
    }, // HONDA_METER_TMRCG_MODE = 0x21105210 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21605211),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {100.0f}},
    }, // HONDA_CHG_CHARGE_LIMIT_AOSP_REQ = 0x21605211 type=FLOAT
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21615212),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.floatValues = {0.0f, 0.0f}},
    }, // HONDA_CHG_CHARGE_LIMIT_AOSP_RES = 0x21615212 type=FLOAT_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EVS_IN_CUSTOM_MODE = 0x21705300 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_ONOFF_STATUS = 0x21405301 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_ONOFF_REQ = 0x21405302 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_IDS_COLLABO_STATUS = 0x21405303 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_IDS_COLLABO_REQ = 0x21405304 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_SOUND_TYPE_STATUS = 0x21405305 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405306),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_SOUND_TYPE_REQ = 0x21405306 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405307),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_VOLUME_STATUS = 0x21405307 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405308),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_VOLUME_REQ = 0x21405308 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405309),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_ALL_STATUS = 0x21405309 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_ALL_REQ = 0x2140530A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_DR_STATUS = 0x2140530B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_DR_REQ = 0x2140530C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_FR_STATUS = 0x2140530D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_FR_REQ = 0x2140530E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140530F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_BALANCE_TYPE_RR_STATUS = 0x2140530F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405310),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_BALANCE_TYPE_RR_REQ = 0x21405310 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405311),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_RESET_REQ = 0x21405311 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415312),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_EVS_SOUND_TYPE_PRESET_STATUS = 0x21415312 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415313),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_EVS_SOUND_TYPE_PRESET_REQ = 0x21415313 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405314),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_SOUND_TYPE_DISPLAY = 0x21405314 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405315),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_WARN_REQ_METER = 0x21405315 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405316),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_DIAG_START = 0x21405316 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405317),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_EVS_DIAG_COMPLETE = 0x21405317 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405318),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_DIAG_RNANC_OFF = 0x21405318 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405319),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_SOUND_TYPE_CHANGE_FLG = 0x21405319 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140531A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_EVS_PS_INH = 0x2140531A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170531B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_EVS_BALANCE_STAT = 0x2170531B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170531C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {1}},
    }, // HONDA_EVS_BALANCE_STAT_SET = 0x2170531C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705400),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR = 0x21705400 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705401),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_DR_SET = 0x21705401 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705402),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS = 0x21705402 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705403),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTOCLIMATE_AS_SET = 0x21705403 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705404),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI = 0x21705404 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705405),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_TCFI_SET = 0x21705405 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705406),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI = 0x21705406 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705407),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_TCFI_SET = 0x21705407 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705408),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL = 0x21705408 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705409),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_FOOT_PANEL_SET = 0x21705409 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL = 0x2170540A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_DR_DOOR_PANEL_SET = 0x2170540B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST = 0x2170540C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_DR_HIP_SW_CENTER_ARMREST_SET = 0x2170540D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL = 0x2170540E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170540F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_FOOT_PANEL_SET = 0x2170540F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705410),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL = 0x21705410 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705411),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AS_HIP_SW_AS_DOOR_PANEL_SET = 0x21705411 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705412),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTO_ACL = 0x21705412 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705413),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_AUTO_ACL_SET = 0x21705413 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705414),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_CLEAN_AIR = 0x21705414 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705415),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_CLEAN_AIR_SET = 0x21705415 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705416),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR = 0x21705416 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705417),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_ELEC_OUTLET_AUTO_CONTR_SET = 0x21705417 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705418),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC = 0x21705418 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705419),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_LEARN_AUTO_FUNC_SET = 0x21705419 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE = 0x2170541A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_TEMP_CONTR_INTER_ONE_SET = 0x2170541B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER = 0x2170541C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_AC_INTER_SET = 0x2170541D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER = 0x2170541E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170541F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_AC_INTER_SET = 0x2170541F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705420),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER = 0x21705420 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705421),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_LEFT_REAR_HEAT_AC_INTER_SET = 0x21705421 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705422),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER = 0x21705422 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705423),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_RIGHT_REAR_HEAT_AC_INTER_SET = 0x21705423 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705424),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV = 0x21705424 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705425),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_CH_CUSTOM_INDIV_SET = 0x21705425 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705426),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_INTENS_CUSTOM_INDIV = 0x21705426 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705427),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_INTENS_CUSTOM_INDIV_SET = 0x21705427 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705428),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_INTENS_CUSTOM_SPORT = 0x21705428 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705429),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_ADU_INTENS_CUSTOM_SPORT_SET = 0x21705429 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170542C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_IN_CUSTOM_MODE = 0x2170542C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170542A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HVAC_ALL_SETING = 0x2170542A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170542B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HVAC_ALL_SETING_SET = 0x2170542B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705500),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HUD_HUW = 0x21705500 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705501),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_HUW_SET = 0x21705501 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705502),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_HUD_ALL_SETING = 0x21705502 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705503),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HUD_ALL_SETING_SET = 0x21705503 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405600),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_ONOFF_SET = 0x21405600 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405601),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_RANGE_SET = 0x21405601 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405602),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOM_ADAS_E_BSI_2R_SET = 0x21405602 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405603),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE = 0x21405603 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405606),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE_SET = 0x21405606 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405607),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE_DNY = 0x21405607 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405608),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MODE_RSN = 0x21405608 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CMBS_ALART_SET = 0x2170020B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_CMBS_ALART = 0x2170020C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700209),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_BUZZER_SET = 0x21700209 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_BUZZER = 0x2170020A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705604),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_BSI_ALART = 0x21705604 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705605),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_BSI_ALART_SET = 0x21705605 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_DISP_ONOFF = 0x2170021D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_DISP_ONOFF_SET = 0x2170021E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170021F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_STATUS = 0x2170021F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700220),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_STATUS_SET = 0x21700220 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700221),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_KPH = 0x21700221 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700222),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_KPH_SET = 0x21700222 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700223),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_MPH = 0x21700223 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700224),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_TSR_WARN_MPH_SET = 0x21700224 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700215),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SIF = 0x21700215 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700216),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SIF_SET = 0x21700216 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705612),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_ONE = 0x21705612 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705613),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_ONE_SET = 0x21705613 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705614),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_TWO = 0x21705614 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705615),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RDMS_TWO_SET = 0x21705615 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LKAS_BUZZER_SET = 0x2170020D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170020E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LKAS_BUZZER = 0x2170020E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700227),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALC_CUST = 0x21700227 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700228),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALC_CUST_SET = 0x21700228 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FCTW_ATT = 0x2170022B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FCTW_ATT_SET = 0x2170022C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_CSA = 0x2170022D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170022E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_CSA_SET = 0x2170022E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700239),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_CUST_RESULT = 0x21700239 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_CUST_RESULT_SET = 0x2170023A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AHD_CUST_ONOFF = 0x2170023B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170023C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AHD_CUST_ONOFF_SET = 0x2170023C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700237),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCA_ALC_CUST = 0x21700237 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700238),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCA_ALC_CUST_SET = 0x21700238 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700241),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT = 0x21700241 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700242),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_NAV_CUST_RESULT_SET = 0x21700242 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700243),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT = 0x21700243 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21700244),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALCR_PAS_CUST_RESULT_SET = 0x21700244 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170562C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_RDM = 0x2170562C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170562D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_RDM_SET = 0x2170562D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170562E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_BSI_BSISCM = 0x2170562E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170562F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_BSI_BSISCM_SET = 0x2170562F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705630),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_LSAEB = 0x21705630 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705631),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_LSAEB_SET = 0x21705631 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705632),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_PKS = 0x21705632 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705633),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_PKS_SET = 0x21705633 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705634),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_EHE_SUPPORT = 0x21705634 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705635),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_EHE_SUPPORT_SET = 0x21705635 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705636),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_PAR_STEERING = 0x21705636 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705637),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_PAR_STEERING_SET = 0x21705637 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705638),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_CURVE_ORDC_ONE = 0x21705638 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705639),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_CURVE_ORDC_ONE_SET = 0x21705639 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170563A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_CURVE_ORDC_TWO = 0x2170563A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170563B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_CURVE_ORDC_TWO_SET = 0x2170563B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170563C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_HOE_AAS_ONE = 0x2170563C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170563D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_HOE_AAS_ONE_SET = 0x2170563D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170563E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_HOE_AAS_TWO = 0x2170563E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170563F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_HOE_AAS_TWO_SET = 0x2170563F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705640),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_HOE_AAS_THREE = 0x21705640 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705641),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_HOE_AAS_THREE_SET = 0x21705641 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705642),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_RED_LIGHT_ALART = 0x21705642 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705643),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_RED_LIGHT_ALART_SET = 0x21705643 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705644),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_SIGN_RECOGNITION = 0x21705644 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705645),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_SIGN_RECOGNITION_SET = 0x21705645 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705646),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_BACKOUT_SUPPORT_ONE = 0x21705646 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705647),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_BACKOUT_SUPPORT_ONE_SET = 0x21705647 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705648),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_BACKOUT_SUPPORT_TWO = 0x21705648 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705649),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_BACKOUT_SUPPORT_TWO_SET = 0x21705649 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170564A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_RTAAPO_SONAR_GY = 0x2170564A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170564B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_RTAAPO_SONAR_GY_SET = 0x2170564B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170564C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_RTAAPO_AXEL = 0x2170564C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170564D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_RTAAPO_AXEL_SET = 0x2170564D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170564E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_SPEED_LIMIT_ONE = 0x2170564E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170564F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_SPEED_LIMIT_ONE_SET = 0x2170564F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705650),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_SPEED_LIMIT_TWO = 0x21705650 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705651),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_SPEED_LIMIT_TWO_SET = 0x21705651 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705652),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ESS_SUPPORT = 0x21705652 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705653),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ESS_SUPPORT_SET = 0x21705653 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705654),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_DRIVER_DETECTION_ONE = 0x21705654 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705655),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_DRIVER_DETECTION_ONE_SET = 0x21705655 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705656),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_DRIVER_DETECTION_TWO = 0x21705656 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705657),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_DRIVER_DETECTION_TWO_SET = 0x21705657 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705658),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_AMBIENT_SENSE = 0x21705658 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705659),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_AMBIENT_SENSE_SET = 0x21705659 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170565A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_COOP_DRIVE_SUPPORT = 0x2170565A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170565B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_COOP_DRIVE_SUPPORT_SET = 0x2170565B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170565C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_LANE_LEVEL_NAVIGATION = 0x2170565C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170565D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_LANE_LEVEL_NAVIGATION_SET = 0x2170565D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170565E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_METER_SDD = 0x2170565E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170565F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_METER_SDD_SET = 0x2170565F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705660),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_RICH_SDD = 0x21705660 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705661),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_RICH_SDD_SET = 0x21705661 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705662),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ADAS_TUTORIAN = 0x21705662 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705663),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ADAS_TUTORIAN_SET = 0x21705663 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705664),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_ONE = 0x21705664 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705665),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_ONE_SET = 0x21705665 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705666),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_TWO = 0x21705666 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705667),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_TWO_SET = 0x21705667 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705668),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_VSSS_TSR = 0x21705668 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705669),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_VSSS_TSR_SET = 0x21705669 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170566A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_AUTO_MATICRESTAT = 0x2170566A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170566B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_AUTO_MATICRESTAT_SET = 0x2170566B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170566C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_SBC = 0x2170566C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170566D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_SBC_SET = 0x2170566D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170566E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_CONFLUENT_SUPPORT = 0x2170566E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170566F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_ACC_CONFLUENT_SUPPORT_SET = 0x2170566F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705670),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_LKAS_HANDOFF_TJA = 0x21705670 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705671),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_LKAS_HANDOFF_TJA_SET = 0x21705671 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705672),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_LKAS_OFFSET_RUN = 0x21705672 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705673),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_LKAS_OFFSET_RUN_SET = 0x21705673 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705674),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_DELAY_AUTO_DRIVE = 0x21705674 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705675),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_DELAY_AUTO_DRIVE_SET = 0x21705675 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705676),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_RBLC_SUPPORT = 0x21705676 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705677),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_RBLC_SUPPORT_SET = 0x21705677 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705678),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_JOIN_SUPPORT_NOTICE = 0x21705678 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705679),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_JOIN_SUPPORT_NOTICE_SET = 0x21705679 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170567A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_PARKING_SUPPORT = 0x2170567A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170567B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_PARKING_SUPPORT_SET = 0x2170567B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170567C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_MULTIVIEW_CAMERA = 0x2170567C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170567D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_MULTIVIEW_CAMERA_SET = 0x2170567D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705680),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_AD_MAIN_STT = 0x21705680 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705681),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AD_MAIN_STT_SET = 0x21705681 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705682),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_CC_MODE_STT = 0x21705682 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705683),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_CC_MODE_STT_SET = 0x21705683 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705684),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_LIM_MODE_STT = 0x21705684 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705685),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_LIM_MODE_STT_SET = 0x21705685 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705686),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_LKAS_ENABLE_STT = 0x21705686 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705687),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_LKAS_ENABLE_STT_SET = 0x21705687 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705688),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ACC_DIST_STT = 0x21705688 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705689),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_DIST_STT_SET = 0x21705689 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_START_SPEED_STT = 0x2170568A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_START_SPEED_STT_SET = 0x2170568B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_IACC_ONOFF_STT = 0x2170568C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_IACC_ONOFF_STT_SET = 0x2170568D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_MODE_WO_AUTO_STT = 0x2170568E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170568F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_WO_AUTO_STT_SET = 0x2170568F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705690),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_MODE_W_AUTO_STT = 0x21705690 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705691),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_MODE_W_AUTO_STT_SET = 0x21705691 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705692),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_STT = 0x21705692 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705693),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_KPH_STT_SET = 0x21705693 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705694),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_MPH_STT = 0x21705694 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705695),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_SLA_OFFSET_MPH_STT_SET = 0x21705695 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705696),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_BLINK_AXEL_STT = 0x21705696 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705697),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_BLINK_AXEL_STT_SET = 0x21705697 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705698),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_RESUME_ONOFF_STT = 0x21705698 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705699),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_RESUME_ONOFF_STT_SET = 0x21705699 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ACC_AXELMODE_STT = 0x2170569A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ACC_AXELMODE_STT_SET = 0x2170569B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADA_ONOFF_STT = 0x2170569C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {3}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_ONOFF_STT_SET = 0x2170569D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADA_FUNC_STT = 0x2170569E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170569F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_FUNC_STT_SET = 0x2170569F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADA_LONINTENSITY_STT = 0x217056A0 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_LONINTENSITY_STT_SET = 0x217056A1 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADA_LONCURVE_STT = 0x217056A2 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_LONCURVE_STT_SET = 0x217056A3 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADA_LATINTENSITY_STT = 0x217056A4 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ADA_LATINTENSITY_STT_SET = 0x217056A5 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AES_ONOFF_STT = 0x217056A6 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AES_ONOFF_STT_SET = 0x217056A7 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_AILD_HANDS_OFF_ALARM_STT = 0x217056A8 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056A9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AILD_HANDS_OFF_ALARM_STT_SET = 0x217056A9 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ALCA_GAP_SEARCH_CUST_STT = 0x217056AA type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALCA_GAP_SEARCH_CUST_STT_SET = 0x217056AB type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ALCA_TURN_LEVER_CUST_STT = 0x217056AC type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALCA_TURN_LEVER_CUST_STT_SET = 0x217056AD type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ALCR_ALC_ONOFF_CUST_STT = 0x217056AE type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056AF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALCR_ALC_ONOFF_CUST_STT_SET = 0x217056AF type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ALC_NAVI_CUST_STT = 0x217056B0 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_ALC_NAVI_CUST_STT_SET = 0x217056B1 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_AMN_ONOFF_STT = 0x217056B2 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_ONOFF_STT_SET = 0x217056B3 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_AMN_NAV_TIMING_STT = 0x217056B4 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_NAV_TIMING_STT_SET = 0x217056B5 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_AMN_HOV_ENABLE_STT = 0x217056B6 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_HOV_ENABLE_STT_SET = 0x217056B7 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_AMN_EXPRESS_ENABLE_STT = 0x217056B8 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056B9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_EXPRESS_ENABLE_STT_SET = 0x217056B9 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_AMN_INTERRUPT_DISP_STT = 0x217056BA type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_AMN_INTERRUPT_DISP_STT_SET = 0x217056BB type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_DESS_CUST_STT = 0x217056BC type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_DESS_CUST_STT_SET = 0x217056BD type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_FUNC_ONOFF_STT = 0x217056BE type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056BF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_FUNC_ONOFF_STT_SET = 0x217056BF type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_LV1_ONOFF_STT = 0x217056C0 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_LV1_ONOFF_STT_SET = 0x217056C1 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_ELATCH_ONOFF_STT = 0x217056C2 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_ELATCH_ONOFF_STT_SET = 0x217056C3 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EW_ELATCH_SENSE_STT = 0x217056C4 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_EW_ELATCH_SENSE_STT_SET = 0x217056C5 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF = 0x217056C6 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSINFO_VCHANGE_BCF_SET = 0x217056C7 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_TYPE = 0x217056C8 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056C9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ALARM_TYPE_SET = 0x217056C9 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_BUZZER_VOLUME_STT = 0x217056CA type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_BUZZER_VOLUME_STT_SET = 0x217056CB type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_RANGE_STT = 0x217056CC type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_RANGE_STT_SET = 0x217056CD type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_2R_STT = 0x217056CE type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056CF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_2R_STT_SET = 0x217056CF type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_STT = 0x217056D0 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_STT_SET = 0x217056D1 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_TYPE_STT = 0x217056D2 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_TYPE_STT_SET = 0x217056D3 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_WIDTH_STT = 0x217056D4 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_WIDTH_STT_SET = 0x217056D5 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_BSI_TRAILER_LENGTH_STT = 0x217056D6 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_BSI_TRAILER_LENGTH_STT_SET = 0x217056D7 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PCDW_ONOFF_STT = 0x217056D8 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056D9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_CDC_PCDW_ONOFF_STT_SET = 0x217056D9 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056DA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ODSF_ONOFF = 0x217056DA type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056DB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ODSF_ONOFF_SET = 0x217056DB type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056DF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_FCM_INFO_TSR_SRBUZ_ONOFF = 0x217056DF type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_METER_TSR_SRBUZ_ONOFF_SET = 0x217056E0 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT = 0x217056E1 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_VIB_CST_STT_SET = 0x217056E2 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_IN_PERSONAL_MODE = 0x217056E3 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_SETTINGS_INITIALIZE_STATUS = 0x217056E4 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x217056E5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_ADAS_PERSONAL_STT_SEND_REQ = 0x217056E5 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_PCDW_INH_REASON = 0x214056E6 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT_SET = 0x214056E7 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_STT = 0x214056E8 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056E9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADAS_NOTIF_LED_CST_OP_DNY = 0x214056E9 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SIF_OP_DNY = 0x214056EA type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ACC_SLA_OFFSET_KPH_DNY = 0x214056EB type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ACC_MODE_STT_DNY_RSN = 0x214056EC type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056ED),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_BSI_FAIL_LAMP_ON = 0x214056ED type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_BSI_FSYSTEM_FAIL = 0x214056EE type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056EF),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_RED_FUN_SET = 0x214056EF type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F0),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_RED_FUN = 0x214056F0 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F1),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_RED_FUNC_OP_DNY = 0x214056F1 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F2),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_GREEN_FUN_SET = 0x214056F2 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F3),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_GREEN_FUN = 0x214056F3 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F4),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_TLI_GREEN_FUNC_OP_DNY = 0x214056F4 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F5),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADA_LON_AUTOJUDGE = 0x214056F5 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F6),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADA_LAT_AUTOJUDGE = 0x214056F6 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F7),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_CDC_INTELLIGENT_LED_CST_STT = 0x214056F7 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F8),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_STT = 0x214056F8 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056F9),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_INTELLIGENT_LED_CST_OP_DNY = 0x214056F9 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FA),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DAM_EYECLOSED_STT = 0x214056FA type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FB),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DAM_EYECLOSED_STT_SET = 0x214056FB type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FC),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DAM_EYECLOSED_OP_DNY = 0x214056FC type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214056FD),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ADA_ONOFF_STT_FBD = 0x214056FD type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x214156FE),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_ADAS_BULK_SET = 0x214156FE type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405700),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE_SET = 0x21405700 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415701),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_ELM_LIGHT_CHANGE_MODE = 0x21415701 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405702),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE_SET = 0x21405702 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405703),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_FRFOG_CHANGE_MODE = 0x21405703 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405704),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE_SET = 0x21405704 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405705),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_RRFOG_CHANGE_MODE = 0x21405705 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405706),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE_SET = 0x21405706 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405707),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRSW_CHANGE_MODE = 0x21405707 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405708),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE_SET = 0x21405708 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405709),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_RRSW_CHANGE_MODE = 0x21405709 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE_SET = 0x2140570A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRINTVOL_CHANGE_MODE = 0x2140570B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_RRWASH_CHANGE_MODE_SET = 0x2140570C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141570D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_WIPER_EQUIPMENT_CDC = 0x2141570D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140570E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_ID_SET = 0x2140570E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141570F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_SET = 0x2141570F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415710),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_SET = 0x21415710 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415711),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS = 0x21415711 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405712),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU_SET = 0x21405712 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415713),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_MENU = 0x21415713 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405714),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT_SET = 0x21405714 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415715),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_PNEU_SUPPORT = 0x21415715 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415716),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE_SET = 0x21415716 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415717),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_MODE = 0x21415717 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405718),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_STATUS = 0x21405718 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415719),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_DR_MASG_SEATSW = 0x21415719 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140571A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU_SET = 0x2140571A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_MENU = 0x2141571B type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140571C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT_SET = 0x2140571C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_PNEU_SUPPORT = 0x2141571D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE_SET = 0x2141571E type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141571F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_MODE = 0x2141571F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405720),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_STATUS = 0x21405720 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415721),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_AS_MASG_SEATSW = 0x21415721 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405722),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1_SET = 0x21405722 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405726),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_SELECT_SET = 0x21405726 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405727),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_ADJUST_SET = 0x21405727 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405728),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_RRCAMERA_EQUIPMENT_CDC = 0x21405728 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405729),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_MODE_ORDER = 0x21405729 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRMIST = 0x2140572A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE_SET = 0x2140572B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_WIPER_FRWIP_MAINTENANCE = 0x2140572C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MIRCOUNT1 = 0x2140572D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_SELECT = 0x2140572E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140572F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE_SET = 0x2140572F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405730),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MIR_REVERSE = 0x21405730 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405731),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MIR_MEM_FEATURE = 0x21405731 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415732),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_AS = 0x21415732 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405733),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_DPMS_MANUAL_STATE_AS = 0x21405733 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415734),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_CANCEL_AS_SET = 0x21415734 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415735),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_CUSTOMIZE_DPMS_ST_POS_AS_SET = 0x21415735 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405736),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_FOB1_ST_ID_SET = 0x21405736 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405737),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_FOB2_ST_ID_SET = 0x21405737 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405738),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_DR_OPCL_SW_SET = 0x21405738 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405739),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_DR_OPCL_SW = 0x21405739 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141573A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_LID_PDDR_STATUS = 0x2141573A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_AS_OPCL_SW_SET = 0x2140573B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_AS_OPCL_SW = 0x2140573C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141573D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_LID_PDAS_STATUS = 0x2141573D type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RD_OPCL_SW_SET = 0x2140573E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140573F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RD_OPCL_SW = 0x2140573F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415740),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_CUSTOMIZE_LID_PDRD_STATUS = 0x21415740 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405741),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RA_OPCL_SW_SET = 0x21405741 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405742),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RA_OPCL_SW = 0x21405742 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415743),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_CUSTOMIZE_LID_PDRA_STATUS = 0x21415743 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405744),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_DOORLOCK_SW_SET = 0x21405744 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405745),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_DOORLOCK_SW = 0x21405745 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415746),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_LID_PW_DOORLOCK_DR = 0x21415746 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415747),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_LID_PW_DOORLOCK_AS = 0x21415747 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405748),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_ACCLID_OPCL_SW_SET = 0x21405748 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405749),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_ACCLID_OPCL_SW = 0x21405749 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_DCCLID_OPCL_SW_SET = 0x2140574A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_DCCLID_OPCL_SW = 0x2140574B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_CMBCLID_OPCL_SW_SET = 0x2140574C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_CMBCLID_OPCL_SW = 0x2140574D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RD_RLS_TEMP_PERMISSION_SET = 0x2140574E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140574F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RD_RLS_TEMP_PERMISSION = 0x2140574F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405750),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_LID_RA_RLS_TEMP_PERMISSION_SET = 0x21405750 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405751),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_RA_RLS_TEMP_PERMISSION = 0x21405751 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405752),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1}},
    }, // HONDA_LID_PTG_OPCL_SW_SW_SET = 0x21405752 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405753),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_PTG_OPCL_SW_SW = 0x21405753 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405754),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_LID_PTG_STATUS = 0x21405754 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405755),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_HUD_DSPINFO = 0x21405755 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415757),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_HUD_ROTATION = 0x21415757 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415758),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0}},
    }, // HONDA_METER_HUD_HEIGHT = 0x21415758 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405759),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_SELECTSW = 0x21405759 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DIMMING_GLASS_REQ = 0x2140575A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_DIMMING_GLASS_STATE = 0x2140575B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_DID_EQUIP_INFO = 0x2140575C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_DIMMING_GLASS_REQ_PS = 0x2140575D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_NAVI_PS_DIMMING_GLASS_REQ = 0x2140575E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140575F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_PS_DIMMING_GLASS_STATE = 0x2140575F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705760),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_METER_HUD_ONOFF_SET = 0x21705760 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705761),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_METER_HUD_ONOFF = 0x21705761 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405762),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {1}},
    }, // HONDA_SCMS_SELECT_SW_REQ = 0x21405762 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405763),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SCMS_ADJUST_REQ = 0x21405763 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405764),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SCMS_ADJUST_RESET_REQ = 0x21405764 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405765),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_SCMS_EQUIP_INFO = 0x21405765 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405766),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_SCMS_FAILURE = 0x21405766 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405767),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_SCMS_SELECT_SW = 0x21405767 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405768),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MSC_DRLGTE_AREA = 0x21405768 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405769),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_MSC_TEZS_ERROR = 0x21405769 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_MSC_DR_PNEUMATIC_TYPE = 0x2140576A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_MSCAS_AS_PNEUMATIC_TYPE = 0x2140576B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141576C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0, 0}},
    }, // HONDA_LID_OPCL_SW_SET = 0x2141576C type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_METER_HUD_ILLUMI_SET = 0x2140576D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2140576E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_METER_HUD_ILLUMI = 0x2140576E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141576F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1}},
    }, // HONDA_SEAT_ADJUST_STATE_AS_GET = 0x2141576F type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405723),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE_SET = 0x21405723 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415724),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_ELEC_TILTLE = 0x21415724 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415725),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1}},
    }, // HONDA_CUSTOMIZE_DPMS_MANUAL_STATE = 0x21415725 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405800),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MEMORY = 0x21405800 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405801),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MEMORY_SET = 0x21405801 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405802),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING = 0x21405802 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405803),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_SEAT_EER_SETING_SET = 0x21405803 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405804),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP = 0x21405804 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405805),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_TILT_TELESCO_FLIP_UP_SET = 0x21405805 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405806),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA = 0x21405806 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405807),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_COLUMN_SHEET_EVEACUA_SET = 0x21405807 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415808),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_ALL_SETING = 0x21415808 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415809),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_ALL_SETING_SET = 0x21415809 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2141580A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_MSC_C_DPMSENTRY = 0x2141580A type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405810),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_SPEED = 0x21405810 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405811),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_SPEED_SET = 0x21405811 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405812),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_TIME = 0x21405812 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405813),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_TIME_SET = 0x21405813 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405814),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_INT = 0x21405814 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405815),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_MSC_MASG_INT_SET = 0x21405815 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405816),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEAT_DIRECTION = 0x21405816 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405817),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEAT_DIRECTION_SET = 0x21405817 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405818),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION = 0x21405818 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405819),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SEATCOLUMN_DIRECTION_SET = 0x21405819 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705900),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_STATUS = 0x21705900 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705901),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_STATUS = 0x21705901 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405902),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_TM_DISPLAYED_GEAR = 0x21405902 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405903),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_EAT_TRANS_SPEED = 0x21405903 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705904),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_MIR_RETRA_STATUS = 0x21705904 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705905),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_MIR_STATUS = 0x21705905 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705906),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_HDLDFM_STATUS = 0x21705906 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705907),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CORE_NAVI_SW_OPR_PTG_STATUS = 0x21705907 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405908),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CORE_TM_DISPLAYED_GEAR_EXITACTION = 0x21405908 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AHB = 0x21405A00 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_AHB_SET = 0x21405A01 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ADB = 0x21405A02 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ADB_SET = 0x21405A03 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE = 0x21405A04 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_SENSE_SET = 0x21405A05 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER = 0x21405A06 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_AUTOLT_WIPER_SET = 0x21405A07 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_DRL = 0x21405A08 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_DRL_SET = 0x21405A09 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN = 0x21405A0A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_SET = 0x21405A0B type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM = 0x21405A0C type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ONETOUCH_TURN_NUM_SET = 0x21405A0D type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN = 0x21405A0E type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A0F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ROAD_PRJ_TURN_SET = 0x21405A0F type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A10),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_SEQ_TURN = 0x21405A10 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A11),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_SEQ_TURN_SET = 0x21405A11 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A12),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_ACL_PLUS = 0x21405A12 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A13),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_ACL_PLUS_SET = 0x21405A13 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A14),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_OTHER_LAMP = 0x21405A14 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A15),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_ELM_OTHER_LAMP_SET = 0x21405A15 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405A16),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_CUSTOMIZE_ELM_AHBADB_AUTOJUDGE_STATUS = 0x21405A16 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A17),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HEADLIGHT_TIMER = 0x21705A17 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A18),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HEADLIGHT_TIMER_SET = 0x21705A18 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A19),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1 = 0x21705A19 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_SET = 0x21705A1B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_2 = 0x21705A1A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_2_SET = 0x21705A1C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2 = 0x21705A1D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705A1E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WELCOM_LIGHT_1_2_SET = 0x21705A1E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415B00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_AAS_SWITCH = 0x21415B00 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415B01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_AAS_STATE_DISP = 0x21415B01 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415B02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_AAS_CIDWARN = 0x21415B02 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415B03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1}},
    }, // HONDA_AAS_MAINTENANCEDISP = 0x21415B03 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21415B04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_AAS_MOVECOMMAND = 0x21415B04 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405B05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_AAS_EQUIP = 0x21405B05 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705C01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AVAS = 0x21705C01 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705C02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AVAS_SET = 0x21705C02 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405C03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WELCOME_SOUND = 0x21405C03 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405C04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_WELCOME_SOUND_SET = 0x21405C04 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_C_LID_AUTO = 0x21705D00 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_C_LID_AUTO_SET = 0x21705D01 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER = 0x21705D02 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EC_LID_CLOSE_TIMER_SET = 0x21705D03 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE = 0x21705D04 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EC_LID_AUTO_CLOSE_SET = 0x21705D05 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PDL_MODE = 0x21705D06 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705D07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_IDS_PDL_MODE_SET = 0x21705D07 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_AUTOJUDGE = 0x21705E01 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO = 0x21705E02 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PARKED_HEIGHT_INFO_SET = 0x21705E04 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {255}},
    }, // HONDA_CUSTOMIZE_LEVEL_CONTROL = 0x21705E05 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705E06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LEVEL_CONTROL_SET = 0x21705E06 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_WELCOME_MODE = 0x21405E07 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_WELCOME_MODE_SET = 0x21405E08 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PARK_MODE = 0x21405E09 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405E0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_EAS_PARK_MODE_SET = 0x21405E0A type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F00),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SELECTABLE = 0x21705F00 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F01),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_SELECTABLE_SET = 0x21705F01 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F02),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL = 0x21705F02 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F03),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_VOL_SET = 0x21705F03 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F04),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD = 0x21705F04 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F05),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_HAZARD_SET = 0x21705F05 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F06),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER = 0x21705F06 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F07),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_ANSWER_BACK_BUZZER_SET = 0x21705F07 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F08),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_START = 0x21705F08 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F09),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_START_SET = 0x21705F09 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK = 0x21705F0A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_AUTO_DOOR_LOCK_SET = 0x21705F0B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LOCKOUT_PROTECT = 0x21705F0C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_LOCKOUT_PROTECT_SET = 0x21705F0D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APPROACH_UNLOCK = 0x21705F0E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F0F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_APPROACH_UNLOCK_SET = 0x21705F0F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F10),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RESERVE_LOCK = 0x21705F10 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F11),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RESERVE_LOCK_SET = 0x21705F11 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F12),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS = 0x21705F12 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F13),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_HANDS_FREE_ACCESS_SET = 0x21705F13 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F14),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_PARKING = 0x21705F14 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21705F15),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_REMOTE_PARKING_SET = 0x21705F15 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405F16),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SW_TURN_MODE = 0x21405F16 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21405F17),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SW_TURN_MODE_SET = 0x21405F17 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706000),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_MAIN_SW = 0x21706000 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706001),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_MAIN_SW_SET = 0x21706001 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706002),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST = 0x21706002 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706003),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_PAUSE_ADJUST_SET = 0x21706003 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706004),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE = 0x21706004 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706005),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OUTDOOR_HANDLE_SET = 0x21706005 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706006),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_BRAKE = 0x21706006 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706007),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_BRAKE_SET = 0x21706007 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706008),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION = 0x21706008 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706009),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PHD_OBSTACLE_DETECTION_SET = 0x21706009 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170600A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_OHC_CUSTOM = 0x2170600A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170600B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_OHC_CUSTOM_SET = 0x2170600B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN = 0x21706100 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706101),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_HANDS_FREE = 0x21706101 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER = 0x21706102 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706103),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION = 0x21706103 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706104),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH = 0x21706104 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706105),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_KEYLESS_OPEN_SET = 0x21706105 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706106),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_HANDS_FREE_SET = 0x21706106 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706107),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_ANSWER_BACK_BUZZER_SET = 0x21706107 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706108),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_PROGRAMMABLE_BYTE_POSITION_SET = 0x21706108 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706109),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PTG_MAINS_SWITCH_SET = 0x21706109 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RETRACT_MIRROR = 0x2170610A type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_RETRACT_MIRROR_SET = 0x2170610B type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PW_KEYLESS = 0x2170610C type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_PW_KEYLESS_SET = 0x2170610D type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINDOW_LOCK = 0x2170610E type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2170610F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_CUSTOMIZE_WINDOW_LOCK_SET = 0x2170610F type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406110),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_PW_SW_LOCK = 0x21406110 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406111),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_PW_SW_LOCK_SET = 0x21406111 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406112),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS = 0x21406112 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406113),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_CUSTOMIZE_SUNLOOF_KEYLESS_SET = 0x21406113 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706200),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_HMI_VARIATION = 0x21706200 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706201),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_RCP_SET_STATUS = 0x21706201 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706202),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_RCP_SET_ANSWERBACK = 0x21706202 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706203),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_RESET_START = 0x21706203 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706204),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_TPMS_WARN_STATUS = 0x21706204 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21416205),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_TPMS_TIREPRESS = 0x21416205 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406206),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_TPMS_MESSAGE_DISPLAY = 0x21406206 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406207),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_TPMS_FUNC_JUDG = 0x21406207 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21416300),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1, -1}},
    }, // HONDA_ENTRY_CPD_VEHICLE_CONFIG = 0x21416300 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21706301),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.byteValues = {0}},
    }, // HONDA_ENTRY_NAVI_CHILDCHECK_REQ = 0x21706301 type=BYTES
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406302),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_VEHICLE_EQUIPMENT = 0x21406302 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406303),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_TEMP_DISPLAY_DISABLE = 0x21406303 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406304),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_OFF_CONTINUE = 0x21406304 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21406305),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {-1}},
    }, // HONDA_ENTRY_CPD_DISABLE_SETTING = 0x21406305 type=INT32
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F010),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_LT_IND_SETTING_REQ = 0x2110F010 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F810),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_LT_IND_SETTING_RES = 0x2110F810 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F011),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_AVAS_SETTING_REQ = 0x2110F011 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F811),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_AVAS_SETTING_RES = 0x2110F811 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F812),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_DISCHARGE_SETTING_LIMIT_STATUS = 0x2110F812 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F013),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_CHARGE_CURRENT_LIMIT_REQ = 0x2110F013 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F813),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_CHARGE_CURRENT_LIMIT_RES = 0x2110F813 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F014),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_HOME_AWAY_STATE = 0x2110F014 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F815),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_CANCEL_DISP_REQ = 0x2110F815 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F015),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_CANCEL_REQ = 0x2110F015 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F016),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_DISCHARGE_LIMIT_REQ = 0x2110F016 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F816),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_DISCHARGE_LIMIT_RES = 0x2110F816 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F017),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_CHARGE_LIMIT_REQ = 0x2110F017 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F817),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_CHARGE_LIMIT_RES = 0x2110F817 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F018),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_HOME_LOCATION_CDC_REQ = 0x2110F018 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F819),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_HOME_LOCATION_CORE_REQ = 0x2110F819 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F019),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_HOME_STATUS = 0x2110F019 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F81A),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_HOME_STATUS_RES = 0x2110F81A type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F01B),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_USER_SETTING_REQ = 0x2110F01B type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F81C),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_USER_SETTING_STATUS = 0x2110F81C type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F81D),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_PLAN_STATUS = 0x2110F81D type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F81E),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_NOTIFICATION_REQ = 0x2110F81E type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F81F),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_ACTIVATION_STATUS = 0x2110F81F type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F020),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_SETTING_REQ = 0x2110F020 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F820),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_SETTING_STATUS = 0x2110F820 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F021),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_SCHEDULE_TYPE_REQ = 0x2110F021 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F821),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CHG_TIMER_CHARGER_SCHEDULE_TYPE_STATUS = 0x2110F821 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F022),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_PNC_CERT_INSTALL_REQ = 0x2110F022 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F822),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_PNC_CERT_INSTALL_RES = 0x2110F822 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F823),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_PNC_CERT_INSTALL_STATUS = 0x2110F823 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F024),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_PNC_USER_SETTING_REQ = 0x2110F024 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F040),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_AC_SETTING_PCC = 0x2110F040 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F041),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_IVI_REQ_ACSETTING_PREAC = 0x2110F041 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F042),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_IVI_REQ_ACSETTING_LEAVINGAC = 0x2110F042 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F824),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_PNC_USER_SETTING_RES = 0x2110F824 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F825),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_PNC_CERT_DEADLINE_INFO = 0x2110F825 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F830),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_RUN_OUT_OF_CHARGE = 0x2110F830 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F841),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CORE_RES_ACSETTING_PREAC = 0x2110F841 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x2110F842),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ_WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.stringValue = "SomeIpStatus:UNAVAILABLE"},
    }, // HONDA_CORE_RES_ACSETTING_LEAVINGAC = 0x2110F842 type=STRING
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21414100),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0, 0, 0}},
    }, // HONDA_POWER_STATE_REQ = 0x21414100 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21414102),
            /*.access =*/::honda::oem::VehiclePropertyAccess::READ,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {128, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    }, // HONDA_ICB_NOTIFICATION = 0x21414102 type=INT32_VEC
    {
        /*.config =*/{
            /*.prop =*/static_cast<int32_t>(0x21414106),
            /*.access =*/::honda::oem::VehiclePropertyAccess::WRITE,
            /*.changeMode =*/::honda::oem::VehiclePropertyChangeMode::ON_CHANGE,
            /*.areaConfigs =*/{},
        },
        /*.initialValue =*/{.int32Values = {0}},
    }, // HONDA_INTERNAL_STATE_REQ = 0x21414106 type=INT32
};

inline constexpr std::size_t kHondaConfigAllPorpCount =
    sizeof(kHondaConfigAllPorp) / sizeof(kHondaConfigAllPorp[0]);

} // namespace modules
} // namespace oem
} // namespace honda
