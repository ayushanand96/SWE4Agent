/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaMeterBridge.cpp — see HondaMeterBridge.h.
 */
#include <honda/oem/modules/HondaMeterBridge.h>

#include <honda/oem/modules/HondaMeterMessage.h>
#include <honda/oem/modules/HondaModuleBase.h>

#include <mutex>

namespace honda {
namespace oem {
namespace modules {

HondaMeterBridge::HondaMeterBridge(IHondaMeterLink& link) : mLink(link) {}

bool HondaMeterBridge::send(const VehiclePropValue& value) {
    HondaMeterMessage msg;
    std::vector<uint8_t> bytes;

    msg.kind = HondaMeterKind::kSet;
    msg.propId = value.prop;
    msg.areaId = value.areaId;
    msg.timestamp = value.timestamp;
    msg.int32Values = value.value.int32Values;
    msg.int64Values = value.value.int64Values;
    msg.floatValues = value.value.floatValues;
    msg.byteValues = value.value.byteValues;
    msg.stringValue = value.value.stringValue;
    if (!encodeMeterMessage(msg, &bytes)) {
        return false;
    }
    return mLink.send(bytes);
}

bool HondaMeterBridge::receive(const std::vector<uint8_t>& bytes) {
    HondaMeterMessage msg;

    if (!decodeMeterMessage(bytes, &msg)) {
        return false;
    }
    if (msg.kind == HondaMeterKind::kFrame) {
        return HondaModuleBase::deliverFrameFromMeter(static_cast<uint32_t>(msg.propId),
                                                      msg.byteValues);
    }
    if (msg.kind != HondaMeterKind::kUpdate) {
        return false;
    }

    // The sender's timestamp is another VM's boot clock. Left at 0, the
    // module stamps the value with this VM's clock as it stores it.
    VehiclePropValue value;

    value.prop = msg.propId;
    value.areaId = msg.areaId;
    value.timestamp = 0;
    value.value.int32Values = std::move(msg.int32Values);
    value.value.int64Values = std::move(msg.int64Values);
    value.value.floatValues = std::move(msg.floatValues);
    value.value.byteValues = std::move(msg.byteValues);
    value.value.stringValue = std::move(msg.stringValue);
    return HondaModuleBase::deliverFromMeter(value);
}

bool attachMeterLink(IHondaMeterLink& link) {
    static std::mutex sLock;
    static HondaMeterBridge* sBridge = nullptr;
    std::lock_guard<std::mutex> guard(sLock);

    if (sBridge != nullptr) {
        return false;
    }
    // Never destroyed: a module may send through it from any thread until
    // the process exits.
    sBridge = new HondaMeterBridge(link);
    HondaMeterBridge* bridge = sBridge;

    link.setReceiver([bridge](const std::vector<uint8_t>& bytes) {
        (void)bridge->receive(bytes);
    });
    HondaModuleBase::setMeterSink(bridge);
    return true;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
