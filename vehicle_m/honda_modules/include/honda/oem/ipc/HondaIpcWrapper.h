/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaIpcWrapper — subclass of Panasonic's ipc-module IpcWrapper that adds
 * the SYS3 Honda power command (OemPowerModeChangeInd) WITHOUT copying any
 * Panasonic source. It reuses the dm::DomainManagerClient the base owns —
 * the same client the base sends PowerModeChangeResponse /
 * StartupNotification on — so there is exactly one power channel.
 *
 * Integration-only: builds against the real vehicle_m ipc headers on
 * target, and against tests/ipc_contract_stubs/ in CI. Not part of the
 * host (shim) build.
 *
 * Required (mechanical) Panasonic change: IpcWrapper::mDomainManagerClient
 * private → protected. No logic is added to IpcWrapper.
 */
#pragma once

#include "IpcWrapper.h"  // vendor::panasonic::…::impl::ipc::IpcWrapper

#include <honda/oem/modules/HondaPowerMsg.h>  // OemPowerModeChangeInd, wrap()

#include <power/ss_power_modes.h>   // SS::OperatingConditionData

#include <functional>

namespace honda {
namespace oem {
namespace ipc {

namespace pasa_ipc =
    ::vendor::panasonic::hardware::automotive::vehicle_m::V1_0::impl::ipc;

    class HondaIpcWrapper : public pasa_ipc::IpcWrapper {
        public:
            using pasa_ipc::IpcWrapper::IpcWrapper;  // inherit base ctor
        
            // Outbound: send Honda power request to PVM via the base's DomainManagerClient
            bool sendOemPowerModeChangeInd(const honda::oem::modules::OemPowerModeChangeInd& ind);
        
            // Inbound: register a handler for SystemOperating_Conditions_Ntf (routes to the DM client)
            void setSystemOperatingConditionsHandler(
                std::function<void(const SS::OperatingConditionData&)> handler);

            // Inbound: DeepSleepTimerExpiryNtf and RefreshTimerExpiryNtf
            // from the PVM, through the same DM client.
            void setDeepSleepTimerExpiryHandler(
                std::function<void(const SS::DeepSleepTimerExpiryNotificationStatus&)> handler);
            void setRefreshTimerExpiryHandler(
                std::function<void(const SS::RefreshTimerExpiryNotificationStatus&)> handler);
        };

}  // namespace ipc
}  // namespace oem
}  // namespace honda
