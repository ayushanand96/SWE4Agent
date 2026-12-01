/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospBcmModule — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-BCM) r1.06 that 26M has. See
 * HondaAospBcmModule.cpp.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <cstdint>
#include <map>
#include <mutex>
#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaAospBcmModule : public HondaModuleBase {
public:
  HondaAospBcmModule(::honda::oem::VehiclePropertyStore *propStore,
                     ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaAospBcmModule() override;

  std::string getName() const override { return "honda_aosp_bcm"; }
  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;
  void onIg1Changed(bool on) override;
  void onPowerStateChanged(bool fullPower) override;

private:
  enum Frame {
    kFrameLamp,  // CENTER_0D781140
    kFrameTurn,  // CENTER_0D787040
    kFrameMicu,  // CENTER_11F81040
    kFrameCount
  };
  enum class FrameState { NEVER, RECEIVED, LOST };

  struct Slot {
    int32_t value = 0;
    PropStatus status = PropStatus::UNAVAILABLE;
    bool shown = false;
  };

  int32_t raw(int32_t signalId) const;
  // UNAVAILABLE before the frame first arrives (and, for an IG1-gated
  // property, while IG1 is OFF), ERROR while it is interrupted, otherwise
  // AVAILABLE. Caller holds mMutex.
  PropStatus frameStatus(Frame f, bool ig1Gated) const;
  // Caller holds mMutex.
  void forgetFrames(bool turnOnly);
  void evaluateAll();
  void publish(int32_t propId, int32_t value, PropStatus status);
  void frameLost(Frame f, uint32_t gen);
  void logRaw(const char *name, int32_t value);

  mutable std::recursive_mutex mMutex;
  std::map<int32_t, Slot> mSlots;
  std::map<int32_t, int32_t> mRaw;  // signal id -> last raw, absent until received
  FrameState mFrame[kFrameCount] = {};
  uint32_t mFrameGen[kFrameCount] = {};
  std::map<std::string, int32_t> mLogged;
  int32_t mIgnition = 4;  // IGNITION_STATE held, VehicleIgnitionState ON
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
