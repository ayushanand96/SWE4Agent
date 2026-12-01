/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaOtherecuModule — Honda FunctionStore module for the
 * Panasonic vehicle_m VHAL, otherecu domain (Option B —
 * HONDA-DOMAIN-MODULES-LLD).
 *
 * Source: HAPPIDesignSpecification(Dealer_Diag)_r3.00_JA_EN.xlsx
 * Properties: 342 (vendor, hex propIds only)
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

class HondaOtherecuModule : public HondaModuleBase {
public:
  HondaOtherecuModule(::honda::oem::VehiclePropertyStore *propStore,
                      ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaOtherecuModule() override;

  std::string getName() const override { return "honda_otherecu"; }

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

protected:
  // The DAQ writes go out as the whole payload of their NAVI frame.
  StatusCode sendValue(const HondaBinding &b, const VehiclePropValue &value) override;

private:
  // One ENG VIN frame being collected: its nine fields as received and
  // which of them have arrived.
  struct VinFrame {
    int32_t fields[9] = {};
    uint16_t received = 0U;
  };
  bool onNmInput(int index, const VehiclePropValue &value);
  bool onVinField(int source, int field, const VehiclePropValue &value);
  // A complete frame into the VIN; true when what the property shows
  // changes, with the new value in *shown. Caller holds mVinMutex.
  bool vinFrameTaken(const VinFrame &f, std::string *shown);
  // A VIN frame not received for the loss time since reception `gen`.
  void vinLost(int source, uint32_t gen);

  std::mutex mNmMutex;
  bool mNmInputs[2] = {false, false};
  std::mutex mVinMutex;
  VinFrame mVinFrames[2];
  uint32_t mVinGen[2] = {0U, 0U};
  char mVin[17] = {};
  uint8_t mVinParts = 0U;  // bit n: the characters of counter n + 1
  std::string mVinShown;
  bool mVinLost = false;
};

} // namespace modules
} // namespace oem
} // namespace honda

