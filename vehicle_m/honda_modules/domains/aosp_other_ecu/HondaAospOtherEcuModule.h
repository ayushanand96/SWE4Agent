/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospOtherEcuModule — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-OthereECU) r2.26 for 26M. See
 * HondaAospOtherEcuModule.cpp.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <cstdint>
#include <deque>
#include <map>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class HondaAospOtherEcuModule : public HondaModuleBase {
public:
  // FCP_H_CAR_ENGTYPE_E as the sheets use it to decide which EV properties
  // exist. kBuildEngineType is what the module is built with until the FCP
  // can be read.
  enum class EngineType { BEV, PHEV, FHEV, OTHER };
  static constexpr EngineType kBuildEngineType = EngineType::BEV;

  HondaAospOtherEcuModule(::honda::oem::VehiclePropertyStore *propStore,
                          ::honda::oem::IVehicleHardware *vehicleHal,
                          EngineType engine = kBuildEngineType);
  ~HondaAospOtherEcuModule() override;

  std::string getName() const override { return "honda_aosp_other_ecu"; }
  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;
  void onIg1Changed(bool on) override;
  void onPowerStateChanged(bool fullPower) override;

  // Inputs the sheet takes from the hard-wired speed pulse or over CDC
  // internal communication, whose message is not defined yet. Until one
  // is called, the properties it feeds stay UNAVAILABLE.
  //
  // Vehicle speed pulses counted since the previous call
  // (PERF_VEHICLE_SPEED, WHEEL_TICK).
  void receiveSpeedPulses(uint32_t pulses);
  // The Meter's TPMS display unit as a VehicleUnit: KILOPASCAL, PSI or
  // BAR (TIRE_PRESSURE_DISPLAY_UNITS). Any other value is refused.
  bool receiveTpmsUnit(int32_t vehicleUnit);
  // ICM_POWER_METER_CHARGE (EV_REGENERATIVE_BRAKING_STATE).
  void receiveRegenMeter(float value);

protected:
  // INFO_EV_BATTERY_CAPACITY in Wh; false when the store holds none.
  virtual bool readCapacityWh(float *out) const;

  // The periodic work of the speed pulse input: PERF_VEHICLE_SPEED and
  // WHEEL_TICK every 100 ms, the VSP abnormality judgment every 500 ms.
  void speedTick();
  void vspCheck();

private:
  enum Frame {
    kFrameEps,      // EPS_14A
    kFrameSrs,      // SRS_0CD9AD2B
    kFrameTpms,     // TPMS_335
    kFrameTpmsWarn, // TPMS_333
    kFramePlug,     // ICM_10E1AA0F
    kFramePort,     // CORE_0CD9AE08
    kFrameIcm468,   // ICM_468
    kFrameEng388,   // ENG_388
    kFrameBatt215,  // BATT_215
    kFrameVsp,      // CORE_0D785042
    kFrameAt,       // CORE_11F85142
    kFrameCount
  };
  enum class FrameState { NEVER, RECEIVED, LOST };

  struct Slot {
    RawPropValues value;
    PropStatus status = PropStatus::UNAVAILABLE;
    bool shown = false;
  };
  using SlotKey = std::pair<int32_t, int32_t>;  // (property, area)

  bool registers(int32_t propId) const;
  bool isInput(int32_t propId) const;
  int32_t raw(int32_t signalId) const;
  bool fresh(Frame f) const { return mFrame[f] == FrameState::RECEIVED; }
  // The frames as not received yet, so IG1 ON or resume shows UNAVAILABLE
  // until each arrives: at IG1 OFF the frames the IG1 rule gates (all but
  // TPMS_335, TPMS_333 and CORE_0D785042), on leaving full power all of
  // them. Caller holds mMutex.
  void forgetFrames(bool ig1GatedOnly);
  // The status every [IG1-RULE] / [RX-RULE] / [COMM-RULE] property starts
  // from: UNAVAILABLE while IG1 is OFF or before the frame first arrives,
  // ERROR while it is interrupted, otherwise AVAILABLE.
  PropStatus frameStatus(Frame f, bool ig1Gated) const;
  int32_t driverArea() const;

  // Each computes the value and status of its properties from the inputs
  // held and publishes what changed. Caller holds mMutex.
  void evaluateAll();
  void evaluateEv();
  void evaluateSteering();
  void evaluateGear();
  void evaluateSeats();
  void evaluatePortOpen();
  void evaluateTires();
  void evaluateSpeed();
  void publish(int32_t propId, int32_t areaId, const RawPropValues &value, PropStatus status);
  void publishFloat(int32_t propId, int32_t areaId, float value, PropStatus status);
  void publishInt(int32_t propId, int32_t areaId, int32_t value, PropStatus status);

  void frameLost(Frame f, uint32_t gen);
  void gearHoldExpired(uint32_t gen);
  void logRaw(int32_t signalId, const char *name, int32_t value);
  void logLine(const std::string &key, const std::string &line);
  uint32_t pulsesWithin(int64_t nowMs, int64_t windowMs) const;
  bool reversing() const;

  const EngineType mEngine;
  mutable std::recursive_mutex mMutex;
  std::map<SlotKey, Slot> mSlots;
  std::map<int32_t, int32_t> mRaw;  // signal id -> last raw, absent until received
  FrameState mFrame[kFrameCount] = {};
  uint32_t mFrameGen[kFrameCount] = {};
  std::map<std::string, std::string> mLogged;

  // GEAR_SELECTION: an anomaly (no position, several, or a failure) holds
  // the previous value and status for 1 s before it takes effect.
  enum class GearAnomaly { NONE, NO_POSITION, SEVERAL, FAILURE };
  GearAnomaly mGearAnomaly = GearAnomaly::NONE;
  bool mGearHoldExpired = false;
  uint32_t mGearGen = 0;

  // Speed pulse input: (time ms, pulses) over the last 2 s.
  std::deque<std::pair<int64_t, uint32_t>> mPulses;
  bool mPulseInput = false;
  bool mVspAbnormal = false;
  int64_t mTicks = 0;        // WHEEL_TICK elements [1]..[4]
  int64_t mTickResets = 0;   // WHEEL_TICK element [0]
  bool mLowPower = false;

  bool mHaveTpmsUnit = false;
  int32_t mTpmsUnit = 0;
  bool mHaveRegen = false;
  float mRegen = 0.0f;

  // EV_CHARGE_PERCENT_LIMIT, from HONDA_CHG_CHARGE_LIMIT_AOSP_RES.
  bool mHaveLimit = false;
  float mLimit = 100.0f;
  bool mLimitError = false;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
