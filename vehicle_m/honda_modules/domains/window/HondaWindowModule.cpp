/*
 * HondaWindowModule.cpp — registration and routing of the window domain;
 * the properties' behaviour is HondaWindowUnit.cpp.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaWindowModule"

#include "HondaWindowModule.h"
#include "DefaultConfigHondaWindow.h"

#include <algorithm>
#include <memory>

namespace honda {
namespace oem {
namespace modules {

namespace {

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2120B0A5), // HONDA_SUNSHADE_STATE_ANTIPINCHI
    static_cast<int32_t>(0x2120B0A7), // HONDA_SUNSHADE_STATE_CONFLICT
    static_cast<int32_t>(0x2120B0A8), // HONDA_WINDOW_STATE_VOICEACTOIN
    static_cast<int32_t>(0x2120B0AA), // HONDA_WINDOW_PWTIMER
    static_cast<int32_t>(0x2140B0A2), // HONDA_SUNROOF_TILT_MOVE
    static_cast<int32_t>(0x2140B0A3), // HONDA_SUNROOF_TILT_POS
    static_cast<int32_t>(0x2140B0A9), // HONDA_SUNROOF_SUNSHADE_MOVE
    static_cast<int32_t>(0x2320B0A4), // HONDA_WINDOW_STATE_ANTIPINCHI
    static_cast<int32_t>(0x2320B0A6), // HONDA_WINDOW_STATE_CONFLICT
    static_cast<int32_t>(0x2340F248), // HONDA_SUNSHADE_ACT
    static_cast<int32_t>(0x2340F249), // HONDA_SUNSHADE_LOC
};
constexpr std::size_t kManagedIdCount = sizeof(kManagedIds) / sizeof(kManagedIds[0]);

const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2340F248);
      b.name = "HONDA_SUNSHADE_ACT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2340F249);
      b.name = "HONDA_SUNSHADE_LOC";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0A2);
      b.name = "HONDA_SUNROOF_TILT_MOVE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0A3);
      b.name = "HONDA_SUNROOF_TILT_POS";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0A9);
      b.name = "HONDA_SUNROOF_SUNSHADE_MOVE";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B0A5);
      b.name = "HONDA_SUNSHADE_STATE_ANTIPINCHI";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B0A7);
      b.name = "HONDA_SUNSHADE_STATE_CONFLICT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B0A8);
      b.name = "HONDA_WINDOW_STATE_VOICEACTOIN";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2120B0AA);
      b.name = "HONDA_WINDOW_PWTIMER";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2320B0A4);
      b.name = "HONDA_WINDOW_STATE_ANTIPINCHI";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2320B0A6);
      b.name = "HONDA_WINDOW_STATE_CONFLICT";
      b.transport = Transport::CAN_SIGNAL;
      b.initialValue = 0;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
};
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

}  // namespace

bool HondaWindowModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         isWindowInput(propId) || isAospWindow(propId);
}

void HondaWindowModule::onCreate() {
  initStaticConfig(kHondaConfigWindow, kHondaConfigWindowCount);
  seedBindings(kBindings, kBindingCount);
  windowCreated();
}

VehiclePropValuePtr HondaWindowModule::get(const VehiclePropValue &request,
                                           StatusCode *outStatus) {
  VehiclePropValue v{};
  StatusCode status = StatusCode::OK;
  if (windowGet(request, &v, &status)) {
    if (outStatus) *outStatus = status;
    if (status != StatusCode::OK) {
      return nullptr;
    }
    return getValuePool()->obtain(v);
  }
  return handleGet(request, outStatus);
}

StatusCode HondaWindowModule::set(const VehiclePropValue &value) {
  StatusCode result = StatusCode::OK;
  if (windowWrite(value, &result)) {
    return result;
  }
  return handleSet(value);
}

bool HondaWindowModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  if (takeWindowInput(value)) {
    return true;
  }
  return handleInbound(value);
}

void HondaWindowModule::onIg1Changed(bool on) {
  HondaModuleBase::onIg1Changed(on);
  windowIg1(on);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
