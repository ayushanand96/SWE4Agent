/*
 * HondaIntLightModule.cpp — registration and routing of the INT.LIGHT
 * properties with 26M signals; their behaviour is HondaIntLightUnit.cpp.
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaIntLightModule"

#include "HondaIntLightModule.h"
#include "DefaultConfigHondaIntLight.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2140B0B0), // HONDA_LIGHTS_COLORMODE
    static_cast<int32_t>(0x2140B0BC), // HONDA_LIGHTS_FACTORY_RESET
    static_cast<int32_t>(0x2140B0C0), // HONDA_LIGHTS_MESSAGE
    static_cast<int32_t>(0x2140B0C2), // HONDA_LIGHTS_COLORMODE_VC
    static_cast<int32_t>(0x2140B0C6), // HONDA_LIGHTS_COLORMODE_RGB
    static_cast<int32_t>(0x2140B0D7), // HONDA_ROFMOD_DRIVEDROWSINESS_SET
    static_cast<int32_t>(0x2140B0D8), // HONDA_ROFMOD_AUTOJUDGE
    static_cast<int32_t>(0x2141B0B3), // HONDA_LIGHTS_RECOMMEND_COLOR
    static_cast<int32_t>(0x2141B0C1), // HONDA_LIGHTS_PERSONAL_SET
    static_cast<int32_t>(0x2141B0CD), // HONDA_ROFMOD_THEME_COLOR
    static_cast<int32_t>(0x2141B0CE), // HONDA_ROFMOD_BRI
    static_cast<int32_t>(0x2141B0CF), // HONDA_ROFMOD_SETTING_FB
    static_cast<int32_t>(0x2141B0D1), // HONDA_ROFMOD_ROOMLIGHT
    static_cast<int32_t>(0x2141B0D2), // HONDA_ROFMOD_ROOMLIGHT_SET
    static_cast<int32_t>(0x2141B0D3), // HONDA_ROFMOD_THEME_COLOR_SET
    static_cast<int32_t>(0x2141B0D4), // HONDA_ROFMOD_BRI_SET
    static_cast<int32_t>(0x2141B0D5), // HONDA_ROFMOD_SETTING_FB_SET
    static_cast<int32_t>(0x2141B0D6), // HONDA_ROFMOD_BRI_VOL_SET
    static_cast<int32_t>(0x2141B0D9), // HONDA_ROFMOD_THEME_COLOR_FADE
    static_cast<int32_t>(0x2141B0DA), // HONDA_ROFMOD_THEME_COLOR_FADE_SET
    static_cast<int32_t>(0x2141B0DB), // HONDA_ROFMOD_THEME_COLOR_COLORMODE
    static_cast<int32_t>(0x2141B0DC), // HONDA_ROFMOD_COLORMODE_FADE
    static_cast<int32_t>(0x2170B0C5), // HONDA_LIGHTS_FAIL_RGB
};
constexpr std::size_t kManagedIdCount = sizeof(kManagedIds) / sizeof(kManagedIds[0]);

const HondaBinding kBindings[] = {
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0B0);
      b.name = "HONDA_LIGHTS_COLORMODE";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0BC);
      b.name = "HONDA_LIGHTS_FACTORY_RESET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0C0);
      b.name = "HONDA_LIGHTS_MESSAGE";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0C2);
      b.name = "HONDA_LIGHTS_COLORMODE_VC";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0C6);
      b.name = "HONDA_LIGHTS_COLORMODE_RGB";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0D7);
      b.name = "HONDA_ROFMOD_DRIVEDROWSINESS_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2140B0D8);
      b.name = "HONDA_ROFMOD_AUTOJUDGE";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0B3);
      b.name = "HONDA_LIGHTS_RECOMMEND_COLOR";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0C1);
      b.name = "HONDA_LIGHTS_PERSONAL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0CD);
      b.name = "HONDA_ROFMOD_THEME_COLOR";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0CE);
      b.name = "HONDA_ROFMOD_BRI";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0CF);
      b.name = "HONDA_ROFMOD_SETTING_FB";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0D1);
      b.name = "HONDA_ROFMOD_ROOMLIGHT";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0D2);
      b.name = "HONDA_ROFMOD_ROOMLIGHT_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0D3);
      b.name = "HONDA_ROFMOD_THEME_COLOR_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0D4);
      b.name = "HONDA_ROFMOD_BRI_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0D5);
      b.name = "HONDA_ROFMOD_SETTING_FB_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0D6);
      b.name = "HONDA_ROFMOD_BRI_VOL_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0D9);
      b.name = "HONDA_ROFMOD_THEME_COLOR_FADE";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0DA);
      b.name = "HONDA_ROFMOD_THEME_COLOR_FADE_SET";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0DB);
      b.name = "HONDA_ROFMOD_THEME_COLOR_COLORMODE";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2141B0DC);
      b.name = "HONDA_ROFMOD_COLORMODE_FADE";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
    [] {
      HondaBinding b;
      b.propId = static_cast<int32_t>(0x2170B0C5);
      b.name = "HONDA_LIGHTS_FAIL_RGB";
      b.transport = Transport::CAN_SIGNAL;
      b.powerBehavior = PowerBehavior::NO_ACTION;
      b.onInputOutOfRange = ErrorAction::RETAIN_PREVIOUS;
      b.onCommunicationError = ErrorAction::RETAIN_PREVIOUS;
      b.onDeviceError = ErrorAction::IGNORE;
      return b;
    }(),
};
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

}  // namespace

bool HondaIntLightModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         isIntLightInput(propId) || isAospLight(propId);
}

void HondaIntLightModule::onCreate() {
  initStaticConfig(kHondaConfigIntLight, kHondaConfigIntLightCount);
  seedBindings(kBindings, kBindingCount);
  intLightCreated();
}

VehiclePropValuePtr HondaIntLightModule::get(const VehiclePropValue &request,
                                             StatusCode *outStatus) {
  VehiclePropValue v{};
  StatusCode status = StatusCode::OK;
  if (aospLightGet(request, &v, &status)) {
    if (outStatus) *outStatus = status;
    if (status != StatusCode::OK) {
      return nullptr;
    }
    return getValuePool()->obtain(v);
  }
  return handleGet(request, outStatus);
}

StatusCode HondaIntLightModule::set(const VehiclePropValue &value) {
  StatusCode result = StatusCode::OK;
  if (intLightWrite(value, &result)) {
    return result;
  }
  return handleSet(value);
}

bool HondaIntLightModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  // The properties computed from the module's inputs take nothing under
  // their own ids.
  if (takeIntLightInput(value) || isIntLightRead(value.prop)) {
    return true;
  }
  return handleInbound(value);
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
