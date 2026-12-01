/*
 * AUTO-GENERATED — DO NOT EDIT
 * HondaQuickcontrolModule — Honda FunctionStore module for the
 * Panasonic vehicle_m VHAL, quickcontrol domain (Option B —
 * HONDA-DOMAIN-MODULES-LLD).
 *
 * Source: HAPPIDesignSpecification(QuickControl)_r1.13_JA_EN.xlsx
 * Properties: 111 (vendor, hex propIds only)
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

namespace honda {
namespace oem {
namespace modules {

class HondaQuickcontrolModule : public HondaModuleBase {
public:
  HondaQuickcontrolModule(::honda::oem::VehiclePropertyStore *propStore,
                          ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaQuickcontrolModule() override;

  std::string getName() const override { return "honda_quickcontrol"; }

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
  // AOSP WINDSHIELD_WIPERS_SWITCH (HondaQuickcontrolWiper.cpp), on the
  // wiper signals the HONDA_CUSTOMIZE_WIPER_* properties read and write.
  static bool isWiperProp(int32_t propId);
  void wiperCreated();
  // Takes the CENTER_0B45AA72 wiper signals the bindings above decode.
  void wiperObserve(const VehiclePropValue &value);
  // False for any property but WINDSHIELD_WIPERS_SWITCH.
  bool wiperGet(const VehiclePropValue &request, VehiclePropValue *out, StatusCode *status);
  StatusCode wiperWrite(const VehiclePropValue &value);
  // A write's NAVI_SW_OPR_STATUS hold, and a rear MIST, end.
  void wiperRelease(int area, uint32_t gen);
  // Caller holds mWiperMutex.
  void publishWipers();

  // One per area: 0 FRONT_WINDSHIELD, 1 REAR_WINDSHIELD.
  std::mutex mWiperMutex;
  int32_t mWiperRaw[6] = {-1, -1, -1, -1, -1, -1};  // see HondaQuickcontrolWiper.cpp
  int32_t mWiperValue[2] = {1, 1};                   // OFF until received
  int mWiperShown[2] = {-1, -1};                     // PropStatus last published
  int32_t mWiperShownValue[2] = {-1, -1};
  bool mServiceRequested = false;
  bool mWiperHeld[2] = {false, false};
  uint32_t mWiperGen[2] = {0U, 0U};
  int32_t mWiperLogged[6] = {-1, -1, -1, -1, -1, -1};
};

} // namespace modules
} // namespace oem
} // namespace honda
