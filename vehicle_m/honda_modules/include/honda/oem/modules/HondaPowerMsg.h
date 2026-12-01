/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPowerMsg.h — maps HONDA_POWER_STATE_REQ onto the SYS3
 * OemPowerModeChangeInd inter-VM message (GVM → Power Manager).
 *
 * SYS3 (TKCDC_SYS3_H_StartupShutdown): a HondaPF power-state request is
 * carried to the PVM/VIP as the OEM power-mode-change indication
 * `eOemPowerModeChangeInd`. That message rides the SAME inter-VM channel
 * the ipc module already owns — IpcWrapper's dm::DomainManagerClient — so
 * this file ONLY builds the message content; it does NOT open a transport.
 * The ipc module forwards it via the client it already uses for
 * PowerModeChangeResponse / StartupNotification (see HondaPowerDispatcher
 * registerPowerMngrMsgSender + INTEGRATION.md §3). Reuse, not a parallel
 * path.
 *
 * Message layout — verified against the virtualized_power_manager tree
 * (inc/intervm.hpp: virt::PowerMngrMsgId::eOemPowerModeChangeInd and the
 * PowerMngrMsgData::oemPowerModeChangeInd union member; inc/messages.hpp:
 * virt::msg::OemPowerModeChangeInd):
 *
 *   struct OemPowerModeChangeInd {
 *     uint8_t  transitionState;  // HondaPF-requested destination state
 *     uint8_t  reserved;         // 0x00
 *     uint8_t  rebootType;       // valid when transitionState == SystemReset
 *     uint32_t garageModeTimer;  // valid when transitionState == PrepareSuspend
 *   };
 *
 * HONDA_POWER_STATE_REQ (HAPPI Boot_Shutdown, INT32_VEC) decodes onto it:
 *   vec[0] VehicleHondaPowerStateReq       NORMAL_RUNNING/PREPARE_SUSPEND/PREPARE_OFF
 *   vec[1] VehicleHondaPowerStateReqParam  SHUTDOWN/REBOOT   (when PREPARE_OFF)
 *   vec[2] VehicleHondaRebootParam         OTA/REFRESH/ICB_RESET (when REBOOT)
 *   vec[3] GarageModeTimer (seconds)       (when PREPARE_SUSPEND)
 */
#pragma once

#include <cstddef>
#include <cstdint>

#include <honda/oem/modules/HondaPowerReq.h>

// Real inter-VM headers (virtualized_power_manager include path).
#include "intervm.hpp"   // virt::PowerMngrMsg, virt::PowerMngrMsgId, PowerMngrMsgData
#include "messages.hpp"  // virt::msg::OemPowerModeChangeInd

namespace honda {
namespace oem {
namespace modules {

using OemPowerModeChangeInd = ::virt::msg::OemPowerModeChangeInd;
using PowerMngrMsg = ::virt::PowerMngrMsg;
using PowerMngrMsgId = ::virt::PowerMngrMsgId;

// HAPPI Boot_Shutdown property ids owned by HondaVehicleHalIpc.
// The two requests (INT32_VEC) map to OemPowerModeChangeInd; the ICB report is
// the inbound SystemOperating_Conditions target (READ).
constexpr std::int32_t kHondaPowerStateReqPropId = 0x21414100;
constexpr std::int32_t kHondaInternalStateReqPropId = 0x21414106;
constexpr std::int32_t kHondaIcbNotificationPropId = 0x21414102;

// OemPowerModeChangeInd.transitionState codes (SYS3 StartupShutdown).
namespace transition {
constexpr std::uint8_t FULL_OPERATION = 0x00;            // NORMAL_RUNNING
constexpr std::uint8_t IDLE_PRE_OPERATION = 0x11;        // PREPARE_RUNNING (INTERNAL_STATE_REQ)
constexpr std::uint8_t IDLE_POWER_SAVING = 0x12;         // POWER_SAVING (INTERNAL_STATE_REQ)
constexpr std::uint8_t STANDBY_START_COLDBOOT = 0x21;    // StandbyStart ColdBoot
constexpr std::uint8_t STANDBY_START_WARMBOOT = 0x22;    // StandbyStart WarmBoot
constexpr std::uint8_t STANDBY_START_SHUTDOWN_CANCELLED = 0x23; // StandbyStart ShutdownCancelled
constexpr std::uint8_t STANDBY_START_GVM_RESTART = 0x24; // StandbyStart GVMRestart
constexpr std::uint8_t STANDBY_SHUTDOWN_GVM_SHUTDOWN = 0x31; // StandbyShutdown GVMShutdown
constexpr std::uint8_t STANDBY_SHUTDOWN_GVM_SLEEP = 0x32;    // StandbyShutdown GVMSleep
constexpr std::uint8_t STANDBY_SYSTEM_RESET = 0x33;      // PREPARE_OFF / REBOOT / OTA or ICB_RESET
constexpr std::uint8_t STANDBY_SHUTDOWN_PREPARE_SHUTDOWN = 0x34; // StandbyShutdown PrepareShutdown
constexpr std::uint8_t STANDBY_SHUTDOWN_PREPARE_SUSPEND = 0x35;  // StandbyShutdown PrepareSuspend
constexpr std::uint8_t STANDBY_SHUTDOWN_SYSTEM_SHUTDOWN = 0x36;  // StandbyShutdown SystemShutdown
constexpr std::uint8_t STANDBY_SHUTDOWN_SYSTEM_SLEEP = 0x37;     // StandbyShutdown SystemSleep
constexpr std::uint8_t DEEP_SLEEP = 0x40;
constexpr std::uint8_t SUSPEND_TO_RAM = 0x50;
}  // namespace transition

// OemPowerModeChangeInd third byte when transitionState is PrepareShutdown
// (SoC-SYS Command Specification 0x0F, Shutdown factor).
constexpr std::uint8_t kShutdownFactorNormal = 0;
constexpr std::uint8_t kShutdownFactorRefresh = 1;

// vec[1] (VehicleHondaPowerStateReqParam) when PREPARE_OFF.
enum class OffParam : std::int32_t {
    SHUTDOWN = 0,
    REBOOT = 1,
};
// vec[2] (VehicleHondaRebootParam) when PREPARE_OFF + REBOOT. AIDL enum
// ordinals in the HAPPI Boot_Shutdown listed order. Carried unchanged into
// OemPowerModeChangeInd.rebootType and forwarded as-is by the PVM to the VIP.
enum class RebootParam : std::int32_t {
    OTA = 0,        // OTA restart
    REFRESH = 1,    // reboot with Refresh (cancellable on wakeup factor)
    ICB_RESET = 2,  // ICB system restart
};

struct HondaPowerMsg {
    // True for the two Boot_Shutdown power-request properties whose set()
    // emits an OemPowerModeChangeInd. This gates the outbound send.
    static bool isPowerRequestProp(std::int32_t propId) {
        return propId == kHondaPowerStateReqPropId ||
               propId == kHondaInternalStateReqPropId;
    }

    // True for every Boot_Shutdown property HondaVehicleHalIpc owns (dispatch
    // + config): the two requests plus the HONDA_ICB_NOTIFICATION report it
    // fills inbound from SystemOperating_Conditions. NOT the send-gate — that
    // is isPowerRequestProp().
    static bool isOwnedByHondaIpc(std::int32_t propId) {
        return isPowerRequestProp(propId) ||
               propId == kHondaIcbNotificationPropId;
    }

    // Decode a Honda power-request property (HONDA_POWER_STATE_REQ or
    // HONDA_INTERNAL_STATE_REQ, INT32_VEC) → OemPowerModeChangeInd. Returns
    // false if `propId` is not a power-request property or the state is unknown.
    static bool oemIndForRequest(std::int32_t propId, const std::int32_t* vec,
                                 std::size_t n, OemPowerModeChangeInd& out) {
        if (vec == nullptr || n == 0) {
            return false;
        }
        if (propId == kHondaInternalStateReqPropId) {
            out = OemPowerModeChangeInd{};
            switch (static_cast<InternalStateReq>(vec[0])) {
                case InternalStateReq::PREPARE_RUNNING:
                    out.transitionState = transition::IDLE_PRE_OPERATION;
                    return true;
                case InternalStateReq::POWER_SAVING:
                    out.transitionState = transition::IDLE_POWER_SAVING;
                    return true;
                default:
                    return false;
            }
        }
        if (propId != kHondaPowerStateReqPropId) {
            return false;
        }
        out = OemPowerModeChangeInd{};
        switch (static_cast<PowerStateReq>(vec[0])) {
            case PowerStateReq::NORMAL_RUNNING:
                out.transitionState = transition::FULL_OPERATION;
                return true;
            case PowerStateReq::PREPARE_SUSPEND:
                // SYS3 Pattern 12 (FullOp->PrepareSuspend): uses 0x35 (STANDBY_SHUTDOWN_PREPARE_SUSPEND)
                out.transitionState = transition::STANDBY_SHUTDOWN_PREPARE_SUSPEND;
                out.garageModeTimer =
                    (n > 3) ? static_cast<std::uint32_t>(vec[3]) : 0u;
                return true;
            case PowerStateReq::PREPARE_OFF: {
                const std::int32_t param = (n > 1) ? vec[1] : 0;
                if (static_cast<OffParam>(param) == OffParam::REBOOT) {
                    // vec[2] = VehicleHondaRebootParam, OTA(0) if omitted.
                    // OTA and ICB_RESET are a SystemReset carrying it as
                    // rebootType; REFRESH is a PrepareShutdown with
                    // rebootType 0.
                    const RebootParam reboot =
                        (n > 2) ? static_cast<RebootParam>(vec[2])
                                : RebootParam::OTA;
                    if (reboot == RebootParam::REFRESH) {
                        // PrepareShutdown with shutdown factor Refresh.
                        // The third byte of OemPowerModeChangeInd (0x0F) is
                        // the shutdown factor, 0 Normal / 1 Refresh, which
                        // the struct names rebootType; the PVM forwards it
                        // unchanged.
                        out.transitionState = transition::STANDBY_SHUTDOWN_PREPARE_SHUTDOWN;
                        out.rebootType = kShutdownFactorRefresh;
                    } else {
                        out.transitionState = transition::STANDBY_SYSTEM_RESET;
                        out.rebootType = static_cast<std::uint8_t>(reboot);
                    }
                } else {
                    // SHUTDOWN → shutdown-ready; rebootType stays 0 (unused).
                    // SYS3 Pattern 11 (FullOp->PrepareShutdown): uses 0x34 (STANDBY_SHUTDOWN_PREPARE_SHUTDOWN)
                    out.transitionState = transition::STANDBY_SHUTDOWN_PREPARE_SHUTDOWN;
                }
                return true;
            }
            default:
                return false;
        }
    }

    // Wrap OEM content in the inter-VM envelope the PVM reads. The ipc
    // module sends the result through the DomainManagerClient it already
    // owns (see HondaPowerDispatcher::sendToDomainManager).
    static PowerMngrMsg wrap(const OemPowerModeChangeInd& ind) {
        PowerMngrMsg m{};
        m.id = PowerMngrMsgId::eOemPowerModeChangeInd;
        m.data.oemPowerModeChangeInd = ind;
        return m;
    }
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
