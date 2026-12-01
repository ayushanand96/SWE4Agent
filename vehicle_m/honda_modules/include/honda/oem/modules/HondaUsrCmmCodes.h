/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaUsrCmmCodes.h — usrcmm (VIP↔SoC) message codes for the Honda
 * boot/shutdown (IPC_OTHER transport) path.
 *
 * These properties do not ride CAN or GCC; they exchange framed messages
 * with the VIP over the usrcmm bus (IUsrCmmService.send /
 * IUsrCmmCallback.onReceive — category, opc, opcExt, data). The two
 * boot/shutdown messages and their assigned codes:
 *
 *   OemPowerModeChangeInd        category 0x00, opc 0x0F   (SoC → VIP)
 *       Honda-originated power-mode change indication. An app write to a
 *       HONDA_*_REQ boot/shutdown property is forwarded to the VIP as
 *       send(category=0x00, opc=0x0F, opcExt, payload).
 *
 *   SystemOperating_Conditions_Ntf  category 0x00, opc 0x26   (VIP → SoC)
 *       VIP notification carrying the HAPPI system-operating conditions
 *       (ACC / IG / door / CAN-bus / power state …). Received via
 *       onReceive(category=0x00, opc=0x26, opcExt, payload) and decoded
 *       into the HONDA_*_REPORT boot/shutdown properties.
 *
 * The per-field payload layout of each message is defined by the SYS3
 * inter-microcomputer communication specification (still the pending
 * external input); these constants pin only the routing codes.
 */
#pragma once

#include <cstdint>

namespace honda {
namespace oem {
namespace modules {
namespace usrcmm {

// Category shared by both boot/shutdown messages.
constexpr int32_t CATEGORY_SYSTEM = 0x00;

// OEM power-mode change indication — outbound (SoC → VIP), carries a
// Honda power-state request.
constexpr int32_t OPC_OEM_POWER_MODE_CHANGE_IND = 0x0F;

// System operating conditions notification — inbound (VIP → SoC), carries
// the HAPPI ACC/IG/door/power operating conditions.
constexpr int32_t OPC_SYSTEM_OPERATING_CONDITIONS_NTF = 0x26;

}  // namespace usrcmm
}  // namespace modules
}  // namespace oem
}  // namespace honda
