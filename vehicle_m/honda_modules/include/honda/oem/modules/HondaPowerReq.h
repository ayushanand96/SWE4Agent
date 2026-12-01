/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaPowerReq.h — the request values of HONDA_POWER_STATE_REQ and
 * HONDA_INTERNAL_STATE_REQ vec[0].
 *
 * Kept free of the Panasonic inter-VM headers, so code that only needs the
 * request values (HondaPowerTimerManager) builds without their include
 * paths. HondaPowerMsg.h maps them onto OemPowerModeChangeInd.
 */
#pragma once

#include <cstdint>

namespace honda {
namespace oem {
namespace modules {

// HONDA_POWER_STATE_REQ vec[0] (VehicleHondaPowerStateReq). AIDL enum
// ordinals in the HAPPI Boot_Shutdown listed order.
enum class PowerStateReq : std::int32_t {
    NORMAL_RUNNING = 0,
    PREPARE_SUSPEND = 1,
    PREPARE_OFF = 2,
};
// HONDA_INTERNAL_STATE_REQ vec[0] (VehicleHondaInternalStateReq). AIDL enum
// ordinals in the HAPPI Boot_Shutdown listed order.
enum class InternalStateReq : std::int32_t {
    PREPARE_RUNNING = 0,
    POWER_SAVING = 1,
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
