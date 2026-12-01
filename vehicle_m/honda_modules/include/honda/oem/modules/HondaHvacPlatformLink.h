/*
 * HondaHvacPlatformLink.h — what HondaHvacModule uses of the HVAC platform
 * (OemVehicleHalHvacPlatform), which decodes and encodes the frames of the
 * HVAC properties signalconf_hvac_platform.xml wires. The FunctionStore
 * installs it once both exist.
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

struct HondaHvacPlatformLink {
  // The frames a property's transmit signals span; 0 = not wired there.
  std::function<std::size_t(int32_t propId)> txFrames;
  // Sends frame `index` of the property, from value, or with every field 0
  // when zero is set.
  std::function<StatusCode(const VehiclePropValue &value, bool zero, std::size_t index)>
      transmit;
  // The next copy of the frame is decoded in full.
  std::function<void(uint32_t frameId)> forgetFrame;
  // The TX frame a signal id is defined in; 0 = not wired there.
  std::function<uint32_t(int32_t signalId)> frameOfSignal;
  // Sends the frame with each (signal id, raw) of fields written into it
  // as given; the frame's other fields keep what was last sent.
  std::function<StatusCode(uint32_t frameId,
                           const std::vector<std::pair<int32_t, int32_t>> &fields)>
      transmitSignals;
};

// An empty link detaches.
void attachHvacPlatform(const HondaHvacPlatformLink &link);

// Every frame the platform accepts, changed or not.
void hvacFrameReceived(uint32_t frameId);

} // namespace modules
} // namespace oem
} // namespace honda
