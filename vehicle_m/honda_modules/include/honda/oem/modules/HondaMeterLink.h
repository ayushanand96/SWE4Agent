/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaMeterLink.h — the byte channel to the METER unit under
 * HondaMeterBridge.
 *
 * This header carries no VHAL types, so a link built against a platform
 * library (UniComm over VSOCK, for one) needs only this file and its own
 * headers.
 */
#pragma once

#include <cstdint>
#include <functional>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class IHondaMeterLink {
public:
    using Receiver = std::function<void(const std::vector<uint8_t>&)>;

    virtual ~IHondaMeterLink() = default;

    // Queue one encoded message for the Meter. False = the link is down
    // or refused the message.
    virtual bool send(const std::vector<uint8_t>& bytes) = 0;

    // Install the callback that receives each message from the Meter.
    // Called once, before the link starts delivering. The callback may
    // run on the link's own thread.
    virtual void setReceiver(Receiver receiver) = 0;
};

// Make link the path for every Transport::IPC_METER property: a module's
// write is also sent over it, and what it receives is routed to the
// owning module. The first call attaches; later calls change nothing and
// return false. link must stay alive for the life of the process.
bool attachMeterLink(IHondaMeterLink& link);

}  // namespace modules
}  // namespace oem
}  // namespace honda

// Defined by the Meter link library when the VHAL service links it.
// HondaVehicleHalIpc calls it once, after every Honda module has run
// onCreate(), so the configs an inbound value is stored against exist.
extern "C" void honda_meter_link_start() __attribute__((weak));
