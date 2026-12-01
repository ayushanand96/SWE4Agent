/*
 * HondaIntLightModule.h — VendorVehicleProperty-INT.LIGHT r4.11 on 26M: the
 * 23 properties with signals on the roof module's frames. Registered ahead
 * of honda_all_porp, which keeps the other 20.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <memory>
#include <mutex>
#include <string>

namespace honda {
namespace oem {
namespace modules {

struct HondaIntLightUnitState;

class HondaIntLightModule : public HondaModuleBase {
public:
  HondaIntLightModule(::honda::oem::VehiclePropertyStore *propStore,
                      ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaIntLightModule() override;

  std::string getName() const override { return "honda_int_light"; }

  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;

protected:
  // Stops both frames and every timer, waiting for a callback that is
  // running. A subclass whose members a callback reaches calls it from its
  // own destructor.
  void stopIntLight();

private:
  // The 23 properties with 26M signals, NAVI_10E1AA1C and NAVI_10E1AA1D
  // (HondaIntLightUnit.cpp).
  static bool isIntLightInput(int32_t propId);
  static bool isIntLightRead(int32_t propId);
  void intLightCreated();
  void intLightCycle();
  void sendLightFrame(int frame);
  bool takeIntLightInput(const VehiclePropValue &value);
  // frame 0 ROFMOD_10E1AA18, 1 ROFMOD_10E1AA19.
  void intLightLost(int frame, uint32_t gen);
  void publishIntLight();
  void endRequest(int writer);
  void intLightTimeout(int writer, uint32_t gen);
  bool intLightWrite(const VehiclePropValue &value, StatusCode *result);
  // The AOSP CABIN_LIGHTS_SWITCH and READING_LIGHTS_SWITCH on the same
  // room-light signals. Callers of the last three hold mLightMutex.
  static bool isAospLight(int32_t propId);
  // False for any other property.
  bool aospLightGet(const VehiclePropValue &request, VehiclePropValue *out, StatusCode *status);
  StatusCode aospLightWrite(const VehiclePropValue &value);
  void publishAospLights();
  // The READING target on the driver's side: 1 ROW_1_LEFT, 2 ROW_1_RIGHT.
  int driverTarget() const;
  // A READING target refusing writes while the vehicle moves.
  bool aospLightLocked(int target) const;

  // The signals, both frames, the requests and what is published, under
  // mLightMutex; every timer is armed under it too.
  std::mutex mLightMutex;
  std::unique_ptr<HondaIntLightUnitState> mUnit;
  bool mLightStopped = false;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
