/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaMeterBridge.h — carries the Transport::IPC_METER properties
 * between the module store and the METER unit.
 *
 * Outbound, a module's IPC_METER write becomes a kSet message on the
 * link. Inbound, a kUpdate message is handed to the module that manages
 * the property, which stores it and raises the change event — provided
 * that module binds the property as IPC_METER. A kSet from the Meter, or
 * a message for any other property, is refused.
 */
#pragma once

#include <honda/oem/modules/HondaMeterLink.h>
#include <honda/oem/modules/HondaMeterSink.h>

#include <cstdint>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class HondaMeterBridge final : public IHondaMeterSink {
public:
    explicit HondaMeterBridge(IHondaMeterLink& link);

    bool send(const VehiclePropValue& value) override;

    // One message from the Meter. False = refused: undecodable, not a
    // kUpdate, or no module took it as an IPC_METER value.
    bool receive(const std::vector<uint8_t>& bytes);

private:
    IHondaMeterLink& mLink;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
