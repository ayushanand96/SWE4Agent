/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef android_hardware_automotive_vehicle_V2_0_impl_DefaultConfigCar_H_
#define android_hardware_automotive_vehicle_V2_0_impl_DefaultConfigCar_H_

#include <VehicleUtils.h>
#include "OemPropertyUtils.h"
#include "OemVehicleHalCarInfoDefine.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Car {

using namespace android::hardware::automotive::vehicle;

const ConfigDeclaration kVehiclePropertiesCar[]{
        {.config =
                 {
                         .prop = toInt(Aosp_VehicleProperty::FUEL_DOOR_OPEN),
                         .access = VehiclePropertyAccess::READ,
                         .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                 },
         .initialValue = {.int32Values = {0}}},
        // INFO_MAKE, INFO_MODEL, INFO_MODEL_YEAR, INFO_FUEL_*, INFO_DRIVER_SEAT and
        // INFO_EXTERIOR_DIMENSIONS are honda_aosp_icb's (from the FCP).
        // IGNITION_STATE is honda_aosp_bcm's.
        {.config =
                 {
                         .prop = toInt(Aosp_VehicleProperty::PARKING_BRAKE_AUTO_APPLY),
                         .access = VehiclePropertyAccess::READ,
                         .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                 },
         .initialValue = {.int32Values = {0}}},
        // FUEL_LEVEL, FUEL_LEVEL_LOW, RANGE_REMAINING, ENV_OUTSIDE_TEMPERATURE,
        // PARKING_BRAKE_ON and PERF_VEHICLE_SPEED_DISPLAY are honda_aosp_meter's.
        // PERF_VEHICLE_SPEED, PERF_STEERING_ANGLE, GEAR_SELECTION and
        // WHEEL_TICK are honda_aosp_other_ecu's; CURRENT_GEAR is not
        // registered on 26M.
        // DOOR_LOCK is not declared: the HAPPI DOOR sheet keeps it out of
        // the property configuration, so no app can read or write it.
        {.config = {.prop = toInt(Aosp_VehicleProperty::DOOR_POS),
                    .access = VehiclePropertyAccess::READ_WRITE,
                    .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
                    .areaConfigs =
                            {VehicleAreaConfig{.areaId = DOOR_1_LEFT,
                                                .minInt32Value = 0,
                                                .maxInt32Value = 1},
                             VehicleAreaConfig{.areaId = DOOR_1_RIGHT,
                                               .minInt32Value = 0,
                                               .maxInt32Value = 1},
                             VehicleAreaConfig{.areaId = DOOR_2_LEFT,
                                                .minInt32Value = 0,
                                                .maxInt32Value = 1},
                             VehicleAreaConfig{.areaId = DOOR_2_RIGHT,
                                               .minInt32Value = 0,
                                               .maxInt32Value = 1},
                             VehicleAreaConfig{.areaId = DOOR_REAR,
                                                .minInt32Value = 0,
                                                .maxInt32Value = 1},
                             VehicleAreaConfig{.areaId = DOOR_HOOD,
                                                .minInt32Value = 0,
                                                .maxInt32Value = 1}}},
         .initialValue = {.int32Values = {0}}},
        // A16: TBC: temporary fix to avoid VmsHalService crash
        // {.config = {.prop = VEHICLE_MAP_SERVICE,
        //             .access = VehiclePropertyAccess::READ_WRITE,
        //             .changeMode = VehiclePropertyChangeMode::ON_CHANGE},
        //  .initialValue = {.int32Values = {0}}},
};

}  // namespace Car
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfig_H_