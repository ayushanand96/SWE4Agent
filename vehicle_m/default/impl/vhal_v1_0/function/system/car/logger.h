/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_Car_utils_Logger_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_Car_utils_Logger_H_

#include <log/log.h>
#include <android-base/properties.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Car {

#define LOG_TAG_BASE "OemVehicleHalCar"
#ifdef LOG_TAG
#define LOG_TAG_CAR (LOG_TAG_BASE "-" LOG_TAG)
#else   // LOG_TAG
#define LOG_TAG_CAR LOG_TAG_BASE
#endif  // LOG_TAG

// ----------------------------------------------------------
// common log template
// ----------------------------------------------------------
template <typename... Args>
static inline void snprintfWithHeader(std::string& buffer, const char* const header, const char* const format, const Args... args) {

    // Buffer size for print a log line.
    // Note: following to same define of liblog (/system/logging/liblog/logger_write.cpp)
    constexpr const u_int16_t LOG_BUF_SIZE = 1024U;

    char temp_buffer[LOG_BUF_SIZE];
    const char* safe_format;
    size_t availableWriteSize;
    const std::string logHeader = header;
    availableWriteSize = LOG_BUF_SIZE - logHeader.length();
    buffer = logHeader;

    if (format == nullptr) {
        safe_format = "";
    } else if (format[0] == '\0') {
        safe_format = "";
    } else {
        safe_format = format;
    }

    if constexpr (sizeof...(Args) > 0U) {
        (void)snprintf(temp_buffer, availableWriteSize, safe_format, args...);
    } else {
        // 引数がない場合は単純にコピー
        (void)strlcpy(temp_buffer, safe_format, availableWriteSize);
    }

    buffer += temp_buffer;
}

template<typename... Args>
static inline void ACLOGV(const char* const format, const Args... args) {
    if (android::base::GetProperty("vendor.com.panasonic.oemvehiclehalcar.log.enable","") == "1" ) {
        std::string buffer;
        snprintfWithHeader(buffer, LOG_TAG_CAR, format, args...);
        ALOGV("%s", buffer.c_str());
    }
}

template<typename... Args>
static inline void ACLOGD(const char* const format, const Args... args) {
    if (android::base::GetProperty("vendor.com.panasonic.oemvehiclehalcar.log.enable","") == "1" ) {
        std::string buffer;
        snprintfWithHeader(buffer, LOG_TAG_CAR, format, args...);
        ALOGD("%s", buffer.c_str());
    }
}

template<typename... Args>
static inline void ACLOGI(const char* const format, const Args... args) {
        std::string buffer;
        snprintfWithHeader(buffer, LOG_TAG_CAR, format, args...);
        ALOGI("%s", buffer.c_str());
}

template<typename... Args>
static inline void ACLOGW(const char* const format, const Args... args) {
        std::string buffer;
        snprintfWithHeader(buffer, LOG_TAG_CAR, format, args...);
        ALOGW("%s", buffer.c_str());
}

template<typename... Args>
static inline void ACLOGE(const char* const format, const Args... args) {
        std::string buffer;
        snprintfWithHeader(buffer, LOG_TAG_CAR, format, args...);
        ALOGE("%s", buffer.c_str());
}



}  // namespace Car
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_Car_utils_Logger_H_