/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaVehicleSettingsModule — the Other_ECU vehicle settings of the ELM,
 * PHDDR, AVAS, ENTRY, PTG, COREE, SCMS and TPMS workbooks. See
 * HondaVehicleSettingsModule.cpp.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <mutex>
#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaVehicleSettingsModule : public HondaModuleBase {
public:
  HondaVehicleSettingsModule(::honda::oem::VehiclePropertyStore *propStore,
                             ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaVehicleSettingsModule() override;

  std::string getName() const override { return "honda_vehicle_settings"; }
  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;

protected:
  StatusCode sendValue(const HondaBinding &b, const VehiclePropValue &value) override;

private:
  // One of the two WELCOM_LIGHT_1_2 signals: the read takes the value the
  // pair stands for once both have been received.
  bool receiveWelcomSignal(const VehiclePropValue &value);
  bool receiveHmiVariation(const VehiclePropValue &value);
  StatusCode sendWelcom(const HondaBinding &b, const VehiclePropValue &value);

  std::mutex mInputMutex;
  // LT1, LT2 of the frame being received, and whether each has arrived
  // since the last derivation: the value is derived once per frame, from
  // both of its signals.
  int32_t mWelcom[2] = {-1, -1};
  bool mWelcomFresh[2] = {false, false};
  int32_t mHmiState = -1;         // last TPMS_HMI_VARIATION received
  int32_t mHmiCount = 0;          // times in a row it has been received
  // Set when a reception finds HMI_VARIATION lost: the count starts again,
  // once per loss.
  bool mHmiRecount = false;
};

} // namespace modules
} // namespace oem
} // namespace honda
