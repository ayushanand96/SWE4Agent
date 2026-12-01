/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospMeterModule — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-METER) r2.08 for 26M. See
 * HondaAospMeterModule.cpp.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <cstdint>
#include <map>
#include <mutex>
#include <string>
#include <utility>

namespace honda {
namespace oem {
namespace modules {

class HondaAospMeterModule : public HondaModuleBase {
public:
  enum class EngineType { BEV, PHEV, FHEV, OTHER };
  static constexpr EngineType kBuildEngineType = EngineType::BEV;

  // The 23M Meter signals the sheet takes "by CDC internal communication"
  // on 26M, whose Meter-link message is not defined yet. Each arrives
  // through receiveMeter() with the 23M raw value; until one does, the
  // properties it feeds stay UNAVAILABLE.
  enum class MeterSignal {
    C_ODO,                  // ENGTEMP
    C_FUEL_VOLUME,          // TRICOM6
    C_FUEL_MODE,            // TRICOM6
    C_LOW_FUEL_WARN,        // TRICOM6
    C_TRICOM6_UNIT,         // TRICOM6
    C_TRICOM_RANGE,         // TRICOM3
    C_TRICOM_RANGE_UNIT,    // TRICOM3
    C_TRICOM_OUTTEMP,       // TRICOM3
    C_TRICOM_OUTTEMP_UNIT,  // TRICOM3, as a VehicleUnit (CELSIUS / FAHRENHEIT)
    C_RANGE_TOTAL,          // TRICOM_PHEV
    C_RANGE_TOTAL_UNIT,     // TRICOM_PHEV
    C_EVRANGE,              // MET_TCU2
    C_EVRANGE_UNIT,         // MET_TCU2
    C_PBRAKE,               // AT
    METER_DISPLAY_SPEED,    // METER_309
    METER_SPEED_UNIT,       // METER_309
    C_DISPLAY_UNIT,         // ODO_TRIP
    kCount
  };

  HondaAospMeterModule(::honda::oem::VehiclePropertyStore *propStore,
                       ::honda::oem::IVehicleHardware *vehicleHal,
                       EngineType engine = kBuildEngineType);
  ~HondaAospMeterModule() override;

  std::string getName() const override { return "honda_aosp_meter"; }
  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;
  void onIg1Changed(bool on) override;
  void onPowerStateChanged(bool fullPower) override;
  void resetAllProperties() override;

  void receiveMeter(MeterSignal signal, int32_t raw);

private:
  // A source frame: a 23M Meter frame on the Meter link, or a CAN frame.
  enum Source {
    kEngtemp, kTricom6, kTricom3, kTricomPhev, kMetTcu2, kAt, kMeter309, kOdoTrip,
    kCanMg341, kCanCore11F85142, kSourceCount
  };
  enum class SourceState { NEVER, RECEIVED, LOST };

  struct Slot {
    RawPropValues value;
    PropStatus status = PropStatus::UNAVAILABLE;
    bool shown = false;
  };

  bool registers(int32_t propId) const;
  void received(Source s);
  // IG1 OFF and ON for the IG1-gated properties: CENTER_C_IG1_11F81018
  // once it has been received, the base's IG1 before that.
  bool ig1IsOff() const;
  void ig1Changed(bool on);
  // Every source as not received yet. Caller holds mMutex.
  void forgetSources();
  void sourceLost(Source s, uint32_t gen);
  PropStatus sourceStatus(Source s, bool ig1Gated) const;
  bool have(MeterSignal s) const;
  int32_t meter(MeterSignal s) const;
  void logValue(const std::string &name, int32_t value);

  // Computes every property from the inputs held and publishes what
  // changed. Caller holds mMutex.
  void evaluate();
  void publish(int32_t propId, const RawPropValues &value, PropStatus status);
  void publishInt(int32_t propId, int32_t value, PropStatus status);

  const EngineType mEngine;
  mutable std::recursive_mutex mMutex;
  std::map<int32_t, Slot> mSlots;
  std::map<int, int32_t> mMeter;     // MeterSignal -> last raw
  std::map<int32_t, int32_t> mCan;   // input signal id -> last raw
  SourceState mSource[kSourceCount] = {};
  uint32_t mSourceGen[kSourceCount] = {};
  // An IG1-gated property is reflected only from a frame received since
  // the last IG1 ON: mIg1Epoch counts the IG1 ONs, mSourceEpoch holds the
  // count at each source's last reception.
  uint32_t mIg1Epoch = 0U;
  uint32_t mSourceEpoch[kSourceCount] = {};
  int32_t mCanIg1 = -1;  // CENTER_C_IG1_11F81018; -1 not received
  std::map<int32_t, RawPropValues> mInitial;
  std::map<std::string, int32_t> mLogged;
  bool mOdometerSeen = false;  // PERF_ODOMETER has been 1 or more
  bool mOdometerReset = false; // and then 0
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
