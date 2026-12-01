/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaModules.cpp — instantiates the Honda domain-module block for the
 * Panasonic Honda VHAL FunctionStore (HONDA-DOMAIN-MODULES-LLD §8).
 *
 * Generated: 2026-07-17T09:46:30.260144+00:00
 * Domains: 25
 *
 * Registration (in OemVehicleHalFunctionStore::initialize(), after the
 * Panasonic modules and BEFORE base):
 *
 *     for (auto& m : honda::oem::modules::makeAllHondaModules()) {
 *         addFunction(m.release());          // ★ Honda block
 *     }
 *     addFunction(new base::OemVehicleHalBase(...));  // MUST stay last
 *
 * Ordering inside the Honda block is irrelevant — the propId slices are
 * disjoint by construction.
 * The block leads with honda_vendor_permissions, which owns no
 * properties and exists to register the single
 * SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config. Panasonic declare that
 * same property in kVehiclePropertiesCommon[] and registration is
 * first-writer-wins, so THEIR entry must be removed — otherwise
 * whichever registers first silently discards the other's whole
 * configArray. See HondaVendorPermissionsModule.h.
 */
#include <honda/oem/modules/HondaModules.h>
#include <honda/oem/modules/HondaModuleBase.h>
#include <honda/oem/modules/HondaPersistentStore.h>
#include "../domains/adas_assistant/HondaAdasAssistantModule.h"
#include "../domains/adas_vehicle_settings/HondaAdasVehicleSettingsModule.h"
#include "../domains/drivemode/HondaDrivemodeModule.h"
#include "../domains/aosp_bcm/HondaAospBcmModule.h"
#include "../domains/aosp_icb/HondaAospIcbModule.h"
#include "../domains/aosp_meter/HondaAospMeterModule.h"
#include "../domains/aosp_other_ecu/HondaAospOtherEcuModule.h"
#include "../domains/bcm/HondaBcmModule.h"
#include "../domains/bootshutdown/HondaBootshutdownModule.h"
#include "../domains/adas/HondaAdasModule.h"
#include "../domains/mvc/HondaMvcModule.h"
#include "../domains/msc/HondaMscModule.h"
#include "../domains/otherecu/HondaOtherecuModule.h"
#include "../domains/bioentry/HondaBioentryModule.h"
#include "../domains/telematics/HondaTelematicsModule.h"
#include "../domains/common/HondaCommonModule.h"
#include "../domains/honda_all_porp/HondaAllPorpModule.h"
#include "../domains/core/HondaCoreModule.h"
#include "../domains/hvac/HondaHvacModule.h"
#include "../domains/int_light/HondaIntLightModule.h"
#include "../domains/meter/HondaMeterModule.h"
#include "../domains/quickcontrol/HondaQuickcontrolModule.h"
#include "../domains/seat/HondaSeatModule.h"
#include "../domains/tcu/HondaTcuModule.h"  
#include "../domains/window/HondaWindowModule.h"
#include "../domains/vehicle_settings/HondaVehicleSettingsModule.h"
#include <honda/oem/modules/HondaKeyModule.h>
#include "../include/honda/oem/modules/HondaVendorPermissionsModule.h"
namespace honda {
namespace oem {
namespace modules {


  std::vector<std::unique_ptr<::honda::oem::OemVehicleHalCommon>>
  makeAllHondaModules(
      ::android::hardware::automotive::vehicle::VehiclePropertyStore* propStore,
      ::android::hardware::automotive::vehicle::IVehicleHardware* vehicleHal) {
      std::vector<std::unique_ptr<::honda::oem::OemVehicleHalCommon>> modules;
      // Where values kept across +B off live
      // (configs/persisted_properties.csv).
      static HondaFilePersistentStore sPersistentStore("/data/vendor/vehicle/honda");
      HondaModuleBase::setPersistentStore(&sPersistentStore);
      // Pass propStore + vehicleHal to each module (they need it via HondaModuleBase)
      // First: the SUPPORT_CUSTOMIZE_VENDOR_PERMISSION config. Owns no
      // properties — it registers the permissions covering all of them.
      modules.emplace_back(std::make_unique<HondaVendorPermissionsModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaCoreModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaBootshutdownModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaAdasAssistantModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaHvacModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaMeterModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaQuickcontrolModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaIntLightModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaBcmModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaSeatModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaWindowModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaKeyModule>(propStore, vehicleHal));
      //modules.emplace_back(std::make_unique<HondaTcuModule>(propStore,vehicleHal));
      modules.emplace_back(std::make_unique<HondaVehicleSettingsModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaAospBcmModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaAospIcbModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaAospMeterModule>(propStore, vehicleHal));
      // Before honda_all_porp, which also lists HONDA_CHG_CHARGE_LIMIT_AOSP_RES:
      // the first module to claim a property serves it.
      modules.emplace_back(std::make_unique<HondaAdasVehicleSettingsModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaDrivemodeModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaAospOtherEcuModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaAdasModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaMvcModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaMscModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaOtherecuModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaBioentryModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaTelematicsModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaCommonModule>(propStore, vehicleHal));
      modules.emplace_back(std::make_unique<HondaAllPorpModule>(propStore, vehicleHal));
      // ... add other domain modules here as they get integrated
      return modules;
  }

} // namespace modules
} // namespace oem
} // namespace honda
