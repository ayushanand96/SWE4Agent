/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAdasVehicleSettingsModule — the 26M properties of
 * Vehicle_Property-ADAS_Vehicle_settings r1.09. See
 * HondaAdasVehicleSettingsModule.cpp.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class HondaAdasVehicleSettingsModule : public HondaModuleBase {
public:
  HondaAdasVehicleSettingsModule(::honda::oem::VehiclePropertyStore *propStore,
                                 ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaAdasVehicleSettingsModule() override;

  std::string getName() const override { return "honda_adas_vehicle_settings"; }
  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;
  // Resume: FBD back to 0 (display operation disabled), and the Seq 4
  // counts start again.
  void onPowerStateChanged(bool fullPower) override;

protected:
  StatusCode sendValue(const HondaBinding &b, const VehiclePropValue &value) override;

private:
  StatusCode setFbd(const VehiclePropValue &value);
  StatusCode setBulk(const VehiclePropValue &value);

  // A Seq 4 read: the last raw and how many times in a row it arrived;
  // recount is set once the read has been found lost, so the count starts
  // again once per loss.
  struct Repeat {
    int32_t raw = 0;
    int count = 0;
    bool recount = false;
  };

  // HONDA_CUSTOMIZE_ADA_ONOFF_STT_FBD, 0 = display operation disabled.
  // Changed under the base's request lock, which sendValue() runs with,
  // so a send and a change of FBD cannot interleave.
  std::atomic<int32_t> mFbd{0};
  std::mutex mMutex;
  int32_t mAdaRead = -1;  // ADA_ONOFF_STT as last received; -1 = not yet
  Repeat mRepeat[2];
  std::vector<int32_t> mBulk = std::vector<int32_t>(41, -1);
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
