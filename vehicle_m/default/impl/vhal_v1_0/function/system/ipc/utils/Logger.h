/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_Logger_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_Logger_H_

#include <cstring>
#include <cstdio>
#include <string>
#include <stdio.h>
#include <stdarg.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

// log output target (bit assign)
constexpr u_int8_t TARGET_LOGCAT_MAIN    = 0x01U;
constexpr u_int8_t TARGET_PANALOG        = 0x02U;
constexpr u_int8_t TARGET_SYSTEM_HISTORY = 0x04U;

// ----------------------------------------------------------
// global functions
// ----------------------------------------------------------
void setIpcDebugEnable(const bool debug);
bool isIpcDebugEnable(void);
void ipcWriteLogV(const u_int8_t target, const char* const msg);
void ipcWriteLogD(const u_int8_t target, const char* const msg);
void ipcWriteLogI(const u_int8_t target, const char* const msg);
void ipcWriteLogW(const u_int8_t target, const char* const msg);
void ipcWriteLogE(const u_int8_t target, const char* const msg);
void ipcWriteLogC(const u_int8_t target, const char* const msg);

// ----------------------------------------------------------
// template functions
// ----------------------------------------------------------
// Buffer size for print a log line.
// Note: following to same define of liblog (/system/logging/liblog/logger_write.cpp)
inline u_int16_t LOG_BUF_SIZE = 1024U;

// Log Header
// Note: internal linkage for different value per cpp files
static inline const std::string getLogHeader() {
#ifdef LOG_TAG
    return std::string("<" LOG_TAG ">");
#else   // LOG_TAG
    return std::string("");
#endif  // LOG_TAG
}

// Sequence Log Header
constexpr char SEQUENCE_LOG_HEADER[] = "<SEQ> ";

// ----------------------------------------------------------
// common log template
// ----------------------------------------------------------
template <typename... Args>
static inline void snprintfWithHeader(std::string& buffer, const std::string logHeader, const char* const format, const Args... args) {
    char temp_buffer[LOG_BUF_SIZE];
    const char* safe_format;
    size_t availableWriteSize;
    availableWriteSize = sizeof(temp_buffer) - logHeader.length();
    buffer = logHeader;

    if (format == nullptr) {
        safe_format = "";
    } else if (format[0] == '\0') {
        safe_format = "";
    } else {
        safe_format = format;
    }

    if constexpr (sizeof...(Args) > 0U) {
        (void)snprintf(&(temp_buffer[0]), availableWriteSize, safe_format, args...);
    } else {
        // 引数がない場合は単純にコピー
        (void)strlcpy(&(temp_buffer[0]), safe_format, availableWriteSize);
    }

    buffer += std::string(temp_buffer);
}

// ----------------------------------------------------------
// log template for logcat and panalog
// ----------------------------------------------------------
template<typename... Args>
static inline void APLOGV(const char* const format, const Args... args) {
    if (isIpcDebugEnable()) {
        std::string buffer;
        snprintfWithHeader(buffer, getLogHeader(), format, args...);
        ipcWriteLogV((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
    }
}

template<typename... Args>
static inline void APLOGD(const char* const format, const Args... args) {
    if (isIpcDebugEnable()) {
        std::string buffer;
        snprintfWithHeader(buffer, getLogHeader(), format, args...);
        ipcWriteLogD((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
    }
}

template<typename... Args>
static inline void APLOGI(const char* const format, const Args... args) {
    std::string buffer;
    snprintfWithHeader(buffer, getLogHeader(), format, args...);
    ipcWriteLogI((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

template<typename... Args>
static inline void APLOGW(const char* const format, const Args... args) {
    std::string buffer;
    snprintfWithHeader(buffer, getLogHeader(), format, args...);
    ipcWriteLogW((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

template<typename... Args>
static inline void APLOGE(const char* const format, const Args... args) {
    std::string buffer;
    snprintfWithHeader(buffer, getLogHeader(), format, args...);
    ipcWriteLogE((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

template<typename... Args>
static inline void APLOGF(const char* const format, const Args... args) {
    std::string buffer;
    snprintfWithHeader(buffer, getLogHeader(), format, args...);
    ipcWriteLogE((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

// --------------------------------------------------------------------
// sequence log template for logcat, panalog and system history log
// --------------------------------------------------------------------
static inline std::string getFunctionLineSequenceHeader(const std::string base_header, const std::string function, const int line) {
    std::string functionLineHeader;
    if (function.empty() || (line < 0)) {
        functionLineHeader = "";
    } else {
        functionLineHeader = "[" + function + "](" + std::to_string(line) + ")";
    }

    return base_header + functionLineHeader + std::string(SEQUENCE_LOG_HEADER);
}

// For output logcat and panalog, with function and line number
template<typename... Args>
static inline void SEQ_APLOGI(const char* const format, const std::string function, const int line, const Args... args) {
    std::string buffer;
    snprintfWithHeader(buffer, getFunctionLineSequenceHeader(getLogHeader(), function, line).c_str(), format, args...);
    ipcWriteLogI((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

// For output logcat, panalog and system history log, with function and line number
template<typename... Args>
static inline void SEQ_APHLOGI(const char* const format, const std::string function, const int line, const Args... args) {
    std::string buffer;
    // write system history log with sequence header only
    snprintfWithHeader(buffer, SEQUENCE_LOG_HEADER, format, args...);
    ipcWriteLogI(TARGET_SYSTEM_HISTORY, buffer.c_str());

    // write logcat and panalog with full header
    snprintfWithHeader(buffer, getFunctionLineSequenceHeader(getLogHeader(), function, line).c_str(), format, args...);
    ipcWriteLogI((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

template<typename... Args>
static inline void SEQ_APHLOGE(const char* const format, const std::string function, const int line, const Args... args) {
    std::string buffer;
    // write system history log with sequence header only
    snprintfWithHeader(buffer, SEQUENCE_LOG_HEADER, format, args...);
    ipcWriteLogE(TARGET_SYSTEM_HISTORY, buffer.c_str());

    // write logcat and panalog with full header
    snprintfWithHeader(buffer, getFunctionLineSequenceHeader(getLogHeader(), function, line).c_str(), format, args...);
    ipcWriteLogE((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

template<typename... Args>
static inline void SEQ_APHLOGC(const char* const format, const std::string function, const int line, const Args... args) {
    std::string buffer;
    // write system history log with sequence header only
    snprintfWithHeader(buffer, SEQUENCE_LOG_HEADER, format, args...);
    ipcWriteLogC(TARGET_SYSTEM_HISTORY, buffer.c_str());

    // write logcat and panalog with full header
    snprintfWithHeader(buffer, getFunctionLineSequenceHeader(getLogHeader(), function, line).c_str(), format, args...);
    ipcWriteLogC((TARGET_LOGCAT_MAIN | TARGET_PANALOG), buffer.c_str());
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_Logger_H_