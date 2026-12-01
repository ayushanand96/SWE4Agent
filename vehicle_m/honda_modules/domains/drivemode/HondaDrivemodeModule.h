/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaDrivemodeModule — the properties of
 * HAPPIDesignSpecifications(DriveMode) r1.10 that 26M has. See
 * HondaDrivemodeModule.cpp.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <mutex>
#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaDrivemodeModule : public HondaModuleBase {
public:
  HondaDrivemodeModule(::honda::oem::VehiclePropertyStore *propStore,
                       ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaDrivemodeModule() override;

  std::string getName() const override { return "honda_drivemode"; }
  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;
  // This module's input signals as elements of the properties they feed.
  bool signalTarget(int32_t signalId, SignalTarget *out) override;
  // r1.10: HONDA_CUSTOM_STATUS_SET and HONDA_CUSTOM_CDC_RESET send their
  // InitialValue when the SoC stops other than by suspend (D4): at
  // CarService's SHUTDOWN_START and at a SysCmm reset.
  void onShutdownStart() override;
  void resetAllProperties() override;

protected:
  // HPA_ESB_SET and HPA_SNP_PREIG_STATE_SET field by field;
  // EPB_ONLYMODE_STATUS_SET on its own output signal; a PS_BHOLD_SET write
  // from set() with NAVI_ABH_SETTING_REQ 1 in the same frame.
  StatusCode sendValue(const HondaBinding &b, const VehiclePropValue &value) override;

private:
  // NAVI_ABH_SETTING_REQ back to 0 one NAVI_0B45BA58 cycle after the
  // PS_BHOLD_SET write raised it (<-Seq PS_BHOLD@U48).
  void endSettingRequestAfterOneCycle();
  void sendInitialFlags();
  // CUSTOM_STATUS_ADA_SET drives NAVI_SW_OPR_STATUS_RES_SW_ADA, which the
  // ADAS vehicle-settings module raises as its CID operable signal while a
  // request is pending. A write of 1 is this module's hold on that signal
  // and 0 lets it go, so the bit is 1 while either needs it.
  // mStatusAdaMutex is taken after mRequestMutex and before mTxMutex.
  StatusCode sendStatusAda(const HondaBinding &b, const VehiclePropValue &value);
  std::mutex mStatusAdaMutex;
  bool mStatusAdaHeld = false;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
