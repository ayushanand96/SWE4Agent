/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

#include "OemVehicleHalIpcCommon.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn std::string getVendorPowerStateString(const VendorPowerState powerState)
 * @brief  Converts VendorPowerState value to a string.
 * @param  powerState[in] : Value of VendorPowerState.
 * @return String representation of VendorPowerState.
 */
std::string getVendorPowerStateString(const VendorPowerState powerState)
{
    std::string ret = "";
    switch (powerState) {
        case VendorPowerState::IDLE             : ret = "IDLE"; break;
        case VendorPowerState::FULL_OPERATION   : ret = "FULL_OPERATION"; break;
        case VendorPowerState::SLEEP            : ret = "SLEEP"; break;
        case VendorPowerState::DEEP_SLEEP       : ret = "DEEP_SLEEP"; break;
        case VendorPowerState::FORCE_SLEEP      : ret = "FORCE_SLEEP"; break;
        case VendorPowerState::INVALID          : ret = "INVALID"; break;
        default                                 : ret = "Unknown"; break;
    }
    return ret;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
