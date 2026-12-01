/*
 * HondaHvacModule — Honda FunctionStore module for the
 * Panasonic Honda VHAL, hvac domain (Option B —
 * HONDA-DOMAIN-MODULES-LLD).
 *
 * Source: HAPPIDesignSpecification(VendorVehicleProperty-HVAC)_r4.07_JA_EN.xlsx
 * Properties: 137 (vendor, hex propIds only)
 *
 * Registered by makeAllHondaModules() BEFORE Panasonic's base module.
 * Generated, then kept by hand: the VendorVehicleProperty-HVAC rules
 * (HondaHvacPlatformLink.cpp) add the members below the generated ones.
 * Every write but IN_CUSTOM_MODE is encoded by the HVAC platform from
 * signalconf_hvac_platform.xml; IN_CUSTOM_MODE by the main encoder
 * (signalconf_honda.xml). Threads / transport / store are Panasonic's.
 */
#pragma once

#include <honda/oem/modules/HondaHvacPlatformLink.h>
#include <honda/oem/modules/HondaModuleBase.h>

#include <atomic>
#include <cstddef>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaHvacModule : public HondaModuleBase {
public:
  HondaHvacModule(::honda::oem::VehiclePropertyStore *propStore,
                  ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaHvacModule() override;

  std::string getName() const override { return "honda_hvac"; }

  // Routing — binary search over this domain's sorted propId slice.
  bool isManagedProperty(int32_t propId) override;

  // Register kConfigs (ConfigDeclaration) + seed kBindings.
  void onCreate() override;

  // Read: served from the store, gated by PropStatus.
  VehiclePropValuePtr get(const VehiclePropValue &request,
                          StatusCode *outStatus) override;

  // Write: dependency + power gate → R08 clamp → encoded by the HVAC
  // platform (signalconf_hvac_platform.xml); IN_CUSTOM_MODE by the main
  // encoder.
  StatusCode set(const VehiclePropValue &value) override;

  // Inbound decoded CAN update on rx_canDaemonThread: value table →
  // judge status → writeAndNotify.
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;

  // A frame the HVAC platform accepted (hvacFrameReceived()).
  void onFrame(uint32_t frameId);

protected:
  // The VendorVehicleProperty-HVAC writes the platform wires for transmit
  // go out through it, encoded from the property value.
  StatusCode sendValue(const HondaBinding &b,
                       const VehiclePropValue &value) override;
  // Every other write is planned here and sent by signal id: the platform
  // encodes a signal signalconf_hvac_platform.xml defines, the main encoder
  // any other.
  StatusCode transmit(const VehiclePropValue &rawValue) override;
  StatusCode transmitMulti(const HondaWritePlan &plan) override;
  // UNAVAILABLE for a value whose gate is closed, so its first event says so.
  PropStatus inboundStatus(const VehiclePropValue &value) const override;

  // Registers the AOSP HVAC configs; the host test records them.
  virtual void registerAospConfigs(const ConfigDeclaration *configs, std::size_t count);

private:
  // VendorVehicleProperty-HVAC rules (HondaHvacPlatformLink.cpp).
  // This instance receives hvacFrameReceived(); called from onCreate()
  // and the destructor.
  void linkCreated();
  void linkDestroyed();
  bool takeInput(const VehiclePropValue &value);
  void swapDriverSide(VehiclePropValue *value);
  void afterInbound(const VehiclePropValue &value);
  bool gateOpen(int32_t propId) const;
  void applyGate(int32_t propId);
  // withTimer / noTimer: C_*HCS and C_*HCS_NOTIMER, -1 while not received.
  void publishNoTimer(int32_t areaId, int32_t withTimer, int32_t noTimer);
  void frameLost(uint32_t frameId, uint32_t gen);
  StatusCode checkWrite(const VehiclePropValue &value) const;
  // A frame carrying one of the property's gate inputs is lost.
  bool gateFrameLost(int32_t propId) const;
  void publishWithStatus(const HondaBinding &b, int32_t areaId,
                         PropStatus status, bool initial);

  // Guards the maps below; never held across a publish.
  mutable std::mutex mInputMutex;
  // Gate input -> its last raw value; absent while not received.
  std::map<int32_t, int32_t> mGateRaw;
  // HONDA_HCS_STATE_NOTIMER inputs by area: {with timer, without timer},
  // -1 while not received.
  std::map<int32_t, std::pair<int32_t, int32_t>> mHcsInputs;
  std::map<uint32_t, uint32_t> mFrameGen;
  // Frames missing for their loss time, until their next copy.
  std::set<uint32_t> mLostFrames;
  // statusKey of the (property, area) values received, and of those a
  // closed gate holds UNAVAILABLE.
  std::set<int64_t> mReceived;
  std::set<int64_t> mGated;
  // The side (1 left-hand, 2 right-hand drive, 0 unknown) the last DR / AS
  // value was routed for; -1 before any.
  int32_t mRoutedSide = -1;
  // Bumped by every ACCOM write, so a return to 0 armed before it is not
  // sent.
  std::atomic<uint32_t> mAccomGen{0U};

  // The AOSP HVAC properties (HondaHvacAosp.cpp). isAospHvac: one of the
  // fifteen; aospRegistered: also registered for the car's variation.
  static bool isAospHvac(int32_t propId);
  bool aospRegistered(int32_t propId) const;
  // The *_AVAIL_INFO and variation inputs of HondaHvacAosp.cpp.
  static bool isAospHvacInput(int32_t propId);
  // The installed HVAC platform link (HondaHvacPlatformLink.cpp).
  static HondaHvacPlatformLink hvacLink();
  bool rightHandDrive() const;
  void aospCreated();
  // Value received for an AOSP HVAC property, already converted.
  void aospInbound(const VehiclePropValue &value);
  // One of this unit's *_AVAIL_INFO or variation inputs.
  void aospInput(const VehiclePropValue &value);
  // Keeps a variation value (or the driver side) in the persistent store
  // when it differs from the one kept; the configs follow at the next start.
  void aospKeep(int32_t id, int32_t value);
  // A gate input of the vendor rules changed (C_ACTIVE_*, C_HCS_AVAIL_INFO).
  void aospGatesChanged();
  void aospFrame(uint32_t frameId);
  void aospFrameLost(uint32_t frameId, uint32_t gen);
  // False for any other property.
  bool aospGet(const VehiclePropValue &request, VehiclePropValue *out, StatusCode *status);
  StatusCode aospSet(const VehiclePropValue &value);
  void aospSend(const VehiclePropValue &command, std::size_t frames, uint32_t frame);
  // The last raw of a gate input, -1 while not received. Caller holds
  // mAospMutex; takes mInputMutex for the vendor inputs.
  int32_t aospGate(int32_t input) const;
  // Publishes each (property, area) whose value or status changed. Caller
  // holds mAospMutex.
  void aospPublish();

  struct AospShown {
    VehiclePropValue value;
    int shown = -1;  // PropStatus last published
    RawPropValues shownValue;
  };
  // The properties, areas and ranges registered, built once from the
  // variation values kept at the previous start (HondaHvacAosp.cpp).
  struct AospTable;
  const AospTable &aospTable() const;
  mutable std::once_flag mAospTableOnce;
  mutable std::shared_ptr<const AospTable> mAospTable;
  // The variation values and driver side as kept; under mAospMutex.
  std::map<int32_t, int32_t> mAospKept;
  // Lock order: mAospMutex, then mInputMutex.
  std::mutex mAospMutex;
  std::map<int64_t, AospShown> mAosp;  // by statusKey(property, area)
  std::map<int32_t, int32_t> mAospRaw;
  std::map<uint32_t, uint32_t> mAospFrameGen;
  std::set<uint32_t> mAospLost;
  std::map<uint32_t, uint32_t> mAospZeroGen;  // HCS / HSW command frames
  int64_t mAospNextSendMs = 0;
  int mAospQueued = 0;
  uint32_t mAospSendSeq = 0U;
};

} // namespace modules
} // namespace oem
} // namespace honda
