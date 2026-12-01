/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaKeyInject.h — the VHAL debug command's key options, which feed
 * HondaKeyModule on the GVM without the VIP:
 *
 *   dumpsys android.hardware.automotive.vehicle.IVehicle/default <option>
 *
 *   --inject-key <KEY> [down|up|press]
 *       KEY is an Android keycode or a 26M key name; press (the default)
 *       is down then up. Taken as a key record (onKeyRecord()).
 *   --inject-custom <EVENT> [REPEAT]
 *       an HW_CUSTOM_INPUT event code or name (vol-up 1002, vol-down
 *       1001), repeat 1 by default (onCustomEvent()).
 *   --inject-gesture <AREA> <push|longpush|release|swipe> [COUNT] [--dynamic]
 *       a GestureJudgementResultNtf for one pad, as the VIP sends it: AREA
 *       A-J, COUNT the swipe count; the Multimedia pad unless --dynamic.
 *   --inject-gesture-raw <32 hex digits>
 *       the 16-byte GestureJudgementResultNtf payload as is.
 *
 * Injected input is live input: the first key after start or resume is
 * reported. HONDA_DISABLE_KEYEVENT, the 30 s failsafe and the log rows
 * apply as for the VIP.
 */
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

// False when args[0] is none of the options above. Otherwise true, with
// what was injected, or why nothing was, in *out.
bool hondaKeyDebugCommand(const std::vector<std::string>& args, std::string* out);

// The options' usage, for the debug command's --help.
std::string hondaKeyDebugHelp();

// The 16-byte payload --inject-gesture sends. False for an unknown area or
// gesture.
bool hondaGesturePayload(char area, const std::string& gesture, int32_t count, bool dynamic,
                         std::vector<uint8_t>* payload);

}  // namespace modules
}  // namespace oem
}  // namespace honda
