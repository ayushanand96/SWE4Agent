/*
 * HondaWindowModule — Honda FunctionStore module for the Panasonic vehicle_m
 * VHAL, window domain (HAPPI VendorVehicleProperty-WINDOW r2.03: the eleven
 * properties on 26M).
 *
 * Registered by makeAllHondaModules() ahead of honda_all_porp, which
 * declares the same properties with golden AIDL ids.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <memory>
#include <mutex>
#include <string>

namespace honda {
namespace oem {
namespace modules {

struct HondaWindowUnitState;

class HondaWindowModule : public HondaModuleBase {
public:
  HondaWindowModule(::honda::oem::VehiclePropertyStore *propStore,
                    ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaWindowModule() override;

  std::string getName() const override { return "honda_window"; }

  // The eleven properties and the PW inputs module_input_signals.csv wires.
  bool isManagedProperty(int32_t propId) override;

  void onCreate() override;

  VehiclePropValuePtr get(const VehiclePropValue &request,
                          StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;

  // IG1 is one of the window properties' UNAVAILABLE conditions.
  void onIg1Changed(bool on) override;

  // A SysCmm data reset: every property and area is published again from
  // the PW inputs held.
  void resetAllProperties() override;

protected:
  // Stops NAVI_0DF99A55 and every window timer, waiting for a callback that
  // is running. A subclass whose members a callback reaches calls it from
  // its own destructor.
  void stopWindow();
  // Judges a PW frame (0 PW_11F99B78, 1 PW_11F84478) from the signals
  // received; runs kSettleMs after its last signal.
  void windowSettle(int frame);

private:
  // The eleven properties on 26M, the AOSP WINDOW_LOCK / WINDOW_MOVE /
  // WINDOW_POS, NAVI_0DF99955 and NAVI_0DF99A55 (HondaWindowUnit.cpp).
  static bool isWindowInput(int32_t propId);
  static bool isAospWindow(int32_t propId);
  void windowCreated();
  void windowCycle();
  StatusCode sendPwActReq();
  StatusCode sendPwActReq1();
  StatusCode aospWindowWrite(const VehiclePropValue &value);
  // An AOSP window property's value and status as last published; false for
  // any other property.
  bool windowGet(const VehiclePropValue &request, VehiclePropValue *out, StatusCode *status);
  bool takeWindowInput(const VehiclePropValue &value);
  void windowLost(int frame, uint32_t gen);
  void windowIg1(bool on);
  bool windowUnavailable(int32_t propId, int32_t areaId) const;
  void publishWindow();
  bool windowWrite(const VehiclePropValue &value, StatusCode *result);
  void windowHoldEnded(int target, uint32_t gen);

  // The unit's inputs, NAVI_0DF99A55 and what is published, under
  // mWindowMutex; every window timer is armed under it too.
  std::mutex mWindowMutex;
  std::unique_ptr<HondaWindowUnitState> mUnit;
  bool mWindowStopped = false;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
