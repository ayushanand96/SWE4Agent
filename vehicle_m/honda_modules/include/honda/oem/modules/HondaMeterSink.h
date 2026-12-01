/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaMeterSink.h — where a module sends a Transport::IPC_METER write.
 *
 * Those properties are the sheets' "internal communication" with the
 * METER unit, which runs in another VM. The module publishes the write to
 * the store as for any IPC property and also hands it to the sink, which
 * carries it over the inter-VM link. A value the Meter sends back enters
 * through HondaModuleBase::deliverFromMeter().
 */
#pragma once

#include <honda/oem/modules/HondaPasaBridge.h>

namespace honda {
namespace oem {
namespace modules {

class IHondaMeterSink {
public:
    virtual ~IHondaMeterSink() = default;

    // Send one value to the Meter. False = not sent (no link, or a shape
    // the message cannot hold). The store publish has already happened.
    virtual bool send(const VehiclePropValue& value) = 0;
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
