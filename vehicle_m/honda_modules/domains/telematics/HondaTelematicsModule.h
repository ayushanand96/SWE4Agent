/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaTelematicsModule — Honda FunctionStore module for the
 * Panasonic vehicle_m VHAL, telematics domain (Option B —
 * HONDA-DOMAIN-MODULES-LLD).
 *
 * Source: HAPPIDesignSpecification(VehicleProperty)_r2.03_JA_EN.xlsx
 * Properties: 5 (vendor, hex propIds only)
 *
 * Registered by makeAllHondaModules() BEFORE Panasonic's base module.
 * Business logic only — CAN geometry lives in signalconf_honda.xml;
 * threads / transport / store are Panasonic's.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class HondaTelematicsModule : public HondaModuleBase {
public:
  HondaTelematicsModule(::honda::oem::VehiclePropertyStore *propStore,
                        ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaTelematicsModule() override;

  std::string getName() const override { return "honda_telematics"; }

  // Routing — binary search over this domain's sorted propId slice.
  bool isManagedProperty(int32_t propId) override;

  // Register kConfigs (ConfigDeclaration) + seed kBindings.
  void onCreate() override;

  // Read: served from the store, gated by PropStatus.
  VehiclePropValuePtr get(const VehiclePropValue &request,
                          StatusCode *outStatus) override;

  // Write: dependency + power gate → R08 clamp → encode via
  // Panasonic DataParser (geometry from signalconf_honda.xml).
  StatusCode set(const VehiclePropValue &value) override;

  // Inbound decoded CAN update on rx_canDaemonThread: value table →
  // judge status → writeAndNotify.
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;

private:
  // SRS_039 not received for the loss time since reception `gen`.
  void collisionLost(uint32_t gen);
  std::mutex mCollisionMutex;
  std::vector<uint8_t> mCollision;
  uint32_t mCollisionGen = 0U;
};

} // namespace modules
} // namespace oem
} // namespace honda

