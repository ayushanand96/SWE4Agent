/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_StringUtils_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_StringUtils_H_

#include <string>
#include <vector>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {
namespace StringUtils {

// Maximum length of acceptable byte array or vector
constexpr uint32_t MAX_BYTE_ARRAY_LENGTH = 1024U;

// ----------------------------------------------------------
// global functions
// ----------------------------------------------------------
std::string formatByteArrayToHexArrayString(const uint8_t* const pData, const uint32_t length);
std::string formatByteVectorToHexArrayString(const std::vector<uint8_t>& data);
std::vector<std::string> splitString(const std::string& str, const char delimiter);

}  // namespace StringUtils
}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_StringUtils_H_