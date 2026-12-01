/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaIpcWrapper.cpp — see HondaIpcWrapper.h.
 */
#include <honda/oem/ipc/HondaIpcWrapper.h>

namespace honda {
namespace oem {
namespace ipc {

bool HondaIpcWrapper::sendOemPowerModeChangeInd(
    const ::honda::oem::modules::OemPowerModeChangeInd& ind) {
    // wrap() builds virt::PowerMngrMsg{ id = eOemPowerModeChangeInd, ... }.
    // sendPowerMessage() takes a non-const reference, so keep a local.
    ::virt::PowerMngrMsg msg = ::honda::oem::modules::HondaPowerMsg::wrap(ind);
    ALOGV("[FLOW] sendOemPowerModeChangeInd:"
        " msg.id=%u"
        " transitionState=%u"
        " rebootType=%u",
        msg.id,
        ind.transitionState,
        ind.rebootType);
  
    return mDomainManagerClient.sendPowerMessage(msg);
}

void HondaIpcWrapper::setSystemOperatingConditionsHandler(
    std::function<void(const ::SS::OperatingConditionData&)> handler) {
    // Reuses the same DomainManagerClient (protected in the base) — no new
    // client, no new socket. The DM invokes this on eSystemOperatingConditionsNtf.
    mDomainManagerClient.setSystemOperatingConditionsCallback(std::move(handler));
}

void HondaIpcWrapper::setDeepSleepTimerExpiryHandler(
    std::function<void(const ::SS::DeepSleepTimerExpiryNotificationStatus&)> handler) {
    mDomainManagerClient.setDeepSleepTimerExpiryCallback(std::move(handler));
}

void HondaIpcWrapper::setRefreshTimerExpiryHandler(
    std::function<void(const ::SS::RefreshTimerExpiryNotificationStatus&)> handler) {
    mDomainManagerClient.setRefreshTimerExpiryCallback(std::move(handler));
}

}  // namespace ipc
}  // namespace oem
}  // namespace honda
