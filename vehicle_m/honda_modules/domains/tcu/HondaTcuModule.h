/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaTcuModule — Honda FunctionStore module for the
 * Panasonic Honda VHAL, tcu domain (Option B —
 * HONDA-DOMAIN-MODULES-LLD).
 *
 * Source: HAPPIDesignSpecification(TCU)_r4.00_JA_EN.xlsx
 * Properties: 2 (vendor, hex propIds only)
 *
 * Registered by makeAllHondaModules() BEFORE Panasonic's base module.
 * Business logic only — CAN geometry lives in signalconf_honda.xml;
 * threads / transport / store are Panasonic's.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaTcuModule : public HondaModuleBase {
public:
  HondaTcuModule(::honda::oem::VehiclePropertyStore *propStore,
                 ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaTcuModule() override;

  std::string getName() const override { return "honda_tcu"; }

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
};

} // namespace modules
} // namespace oem
} // namespace honda
