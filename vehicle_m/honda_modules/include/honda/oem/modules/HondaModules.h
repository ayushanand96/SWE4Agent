/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaModules.h — single registration seam for Panasonic's
 * FunctionStore (HONDA-DOMAIN-MODULES-LLD §8).
 *
 * In OemVehicleHalFunctionStore::initialize(), after the Panasonic
 * modules and BEFORE base:
 *
 *     for (auto& m : honda::oem::modules::makeAllHondaModules()) {
 *         addFunction(m.release());          // ★ Honda block
 *     }
 *     addFunction(new base::OemVehicleHalBase(...));  // MUST stay last
 *
 * Ordering inside the Honda block is irrelevant — the propId slices are
 * disjoint by construction.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>  // host shim ⇄ real vehicle_m base

#include <memory>
#include <vector>

namespace honda {
namespace oem {
namespace modules {


// Real tree: every module is constructed with the shared store + HAL,
// then registered into the FunctionStore before the base module.
std::vector<std::unique_ptr<::honda::oem::OemVehicleHalCommon>> makeAllHondaModules(
    ::honda::oem::VehiclePropertyStore* propStore,
    ::honda::oem::IVehicleHardware* vehicleHal);

}  // namespace modules
}  // namespace oem
}  // namespace honda
