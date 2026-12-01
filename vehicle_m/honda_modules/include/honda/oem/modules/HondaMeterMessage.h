/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaMeterMessage.h — the message HondaMeterBridge exchanges with
 * the METER unit over the inter-VM link, and its byte encoding.
 *
 * One message carries one property value, or one CAN frame the Meter
 * transmits (kFrame). The encoding is explicit little-endian so the two
 * VMs need not share a compiler or a struct layout:
 *
 *   u16 version   (kHondaMeterMessageVersion)
 *   u16 kind      (HondaMeterKind)
 *   i32 propId
 *   i32 areaId
 *   i32 status    (VehiclePropertyStatus as an integer; 0 = AVAILABLE)
 *   i64 timestamp (CLOCK_BOOTTIME nanoseconds of the sender)
 *   u16 int32 count,  then that many i32
 *   u16 int64 count,  then that many i64
 *   u16 float count,  then that many IEEE-754 binary32 bit patterns
 *   u16 byte count,   then that many bytes
 *   u16 string length, then that many bytes of UTF-8
 *
 * decode() refuses a buffer whose version it does not know, whose counts
 * run past the end, or that carries trailing bytes.
 */
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

inline constexpr uint16_t kHondaMeterMessageVersion = 1U;

// The kUpdate that carries C_IG1METER (HAPPI Common "IG1 judgment
// processing"; for 26M "information corresponding to C_IG1METER by CDC
// internal communication"): int32Values[0] 0 = IG1 OFF, 1 = ON. The Meter
// sends it periodically; no update for kHondaIg1LossMs counts as OFF. It
// is not a VHAL property.
inline constexpr int32_t kHondaIg1MeterPropId = 0x2140EF00;
// HAPPI Common CANMsgInterruptionDef: 2000 ms.
inline constexpr int32_t kHondaIg1LossMs = 2000;

enum class HondaMeterKind : uint16_t {
    kSet = 1,     // a value written on this side, for the peer to act on
    kUpdate = 2,  // a value the peer reports, for this side to publish
    kFrame = 3,   // a CAN frame the Meter transmits, for this side to decode
                  // as one received from the bus: propId is the CAN id,
                  // byteValues the payload
};

struct HondaMeterMessage {
    HondaMeterKind kind = HondaMeterKind::kSet;
    int32_t propId = 0;
    int32_t areaId = 0;
    int32_t status = 0;
    int64_t timestamp = 0;
    std::vector<int32_t> int32Values;
    std::vector<int64_t> int64Values;
    std::vector<float> floatValues;
    std::vector<uint8_t> byteValues;
    std::string stringValue;
};

// False = a container longer than the u16 count can say.
bool encodeMeterMessage(const HondaMeterMessage& msg, std::vector<uint8_t>* out);
bool decodeMeterMessage(const std::vector<uint8_t>& in, HondaMeterMessage* out);

}  // namespace modules
}  // namespace oem
}  // namespace honda
