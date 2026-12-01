/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "OemVehicleHalIpc"
#include <Logger.h>
#include <log/log.h>
//#include <panalog.h>
//#include <syslogh/sysloghlib.h>

// TODO: Replace with real panalog functions from lib
#define PANALOGV (void)
#define PANALOGD (void)
#define PANALOGI (void)
#define PANALOGW (void)
#define PANALOGE (void)

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

// log level (internal use only)
enum class LogLevel {
    VERBOSE     = 0,
    DEBUG       = 1,
    INFO        = 2,
    WARN        = 3,
    ERROR       = 4,
    CRITICAL    = 5,
    FATAL       = 6,
};

constexpr bool IPC_DEBUG_DEFAULT = false;

bool gIsIpcDebug = IPC_DEBUG_DEFAULT;

// for System History log
static void ipcWriteSystemHistoryLog(const LogLevel level, const char* const msg, const bool log_collect);
static std::string getLogLevelString(const LogLevel level);

/**
 * @fn void setIpcDebugEnable(const bool debug)
 * @brief  Sets the debug status for IPC.
 * @param  debug[in] : Boolean value to set the debug status.
 */
void setIpcDebugEnable(const bool debug)
{
    gIsIpcDebug = debug;
}

/**
 * @fn bool isIpcDebugEnable(void)
 * @brief  Checks if the debug is enabled for IPC.
 * @return Boolean value indicating the debug status.
 */
bool isIpcDebugEnable(void)
{
    return gIsIpcDebug;
}

/**
 * @fn void ipcWriteLogV(const u_int8_t target, const char* const msg)
 * @brief  Writes a verbose log message to the specified targets.
 * @param  target The logging targets (e.g., LOGCAT_MAIN, PANALOG).
 * @param  msg The message to log.
 * @return None.
 */
void ipcWriteLogV(const u_int8_t target, const char* const msg) {
    if ( (target & TARGET_LOGCAT_MAIN) != 0U ) {
        ALOGV("%s", msg);
    }
    if ( (target & TARGET_PANALOG) != 0U ) {
        PANALOGV("%s", msg);
    }
    if ( (target & TARGET_SYSTEM_HISTORY) != 0U ) {
        ipcWriteSystemHistoryLog(LogLevel::VERBOSE, msg, /* log_collect */ false);
    }
}

/**
 * @fn void ipcWriteLogD(const u_int8_t target, const char* const msg)
 * @brief  Writes a debug log message to the specified targets.
 * @param  target The logging targets (e.g., LOGCAT_MAIN, PANALOG).
 * @param  msg The message to log.
 * @return None.
 */
void ipcWriteLogD(const u_int8_t target, const char* const msg) {
    if ( (target & TARGET_LOGCAT_MAIN) != 0U ) {
        ALOGD("%s", msg);
    }
    if ( (target & TARGET_PANALOG) != 0U ) {
        PANALOGD("%s", msg);
    }
    if ( (target & TARGET_SYSTEM_HISTORY) != 0U ) {
        ipcWriteSystemHistoryLog(LogLevel::DEBUG, msg, /* log_collect */ false);
    }
}

/**
 * @fn void ipcWriteLogI(const u_int8_t target, const char* const msg)
 * @brief  Writes an informational log message to the specified targets.
 * @param  target The logging targets (e.g., LOGCAT_MAIN, PANALOG).
 * @param  msg The message to log.
 * @return None.
 */
void ipcWriteLogI(const u_int8_t target, const char* const msg) {
    if ( (target & TARGET_LOGCAT_MAIN) != 0U ) {
        ALOGI("%s", msg);
    }
    if ( (target & TARGET_PANALOG) != 0U ) {
        PANALOGI("%s", msg);
    }
    if ( (target & TARGET_SYSTEM_HISTORY) != 0U ) {
        ipcWriteSystemHistoryLog(LogLevel::INFO, msg, /* log_collect */ false);
    }
}

/**
 * @fn void ipcWriteLogW(const u_int8_t target, const char* const msg)
 * @brief  Writes a warning log message to the specified targets.
 * @param  target The logging targets (e.g., LOGCAT_MAIN, PANALOG).
 * @param  msg The message to log.
 * @return None.
 */
void ipcWriteLogW(const u_int8_t target, const char* const msg) {
    if ( (target & TARGET_LOGCAT_MAIN) != 0U ) {
        ALOGW("%s", msg);
    }
    if ( (target & TARGET_PANALOG) != 0U ) {
        PANALOGW("%s", msg);
    }
    if ( (target & TARGET_SYSTEM_HISTORY) != 0U ) {
        ipcWriteSystemHistoryLog(LogLevel::WARN, msg, /* log_collect */ false);
    }
}

/**
 * @fn void ipcWriteLogE(const u_int8_t target, const char* const msg)
 * @brief  Writes an error log message to the specified targets.
 * @param  target The logging targets (e.g., LOGCAT_MAIN, PANALOG).
 * @param  msg The message to log.
 * @return None.
 */
void ipcWriteLogE(const u_int8_t target, const char* const msg) {
    if ( (target & TARGET_LOGCAT_MAIN) != 0U ) {
        ALOGE("%s", msg);
    }
    if ( (target & TARGET_PANALOG) != 0U ) {
        PANALOGE("%s", msg);
    }
    if ( (target & TARGET_SYSTEM_HISTORY) != 0U ) {
        ipcWriteSystemHistoryLog(LogLevel::ERROR, msg, /* log_collect */ false);
    }
}

/**
 * @fn void ipcWriteLogC(const u_int8_t target, const char* const msg)
 * @brief  Writes an critical log message to the specified targets.
 * @param  target The logging targets (e.g., LOGCAT_MAIN, PANALOG).
 * @param  msg The message to log.
 * @return None.
 */
void ipcWriteLogC(const u_int8_t target, const char* const msg) {
    if ( (target & TARGET_LOGCAT_MAIN) != 0U ) {
        ALOGE("%s", msg);
    }
    if ( (target & TARGET_PANALOG) != 0U ) {
        PANALOGE("%s", msg);
    }
    if ( (target & TARGET_SYSTEM_HISTORY) != 0U ) {
        ipcWriteSystemHistoryLog(LogLevel::CRITICAL, msg, /* log_collect */ true);
    }
}

/**
 * @fn void ipcWriteSystemHistoryLog(const LogLevel level, const char* const msg, const bool log_collect)
 * @brief  Writes an log message to system history log, and request log collect.
 * @param  level log level.
 * @param  msg The message to log.
 * @param  log_collect Whether log collect or not.
 * @return None.
 */
static void ipcWriteSystemHistoryLog(const LogLevel level, const char* const msg, const bool log_collect) {
    int sync;
    if (log_collect) {
        sync = 1;
    } else {
        sync = 0;
    }
    /************************** iveksler: no definition of SYSLOGH_SYSTEM_HISTORY found
     * TODO: figure out how to write this log
     */
    //sysloghlib_write(SYSLOGH_SYSTEM_HISTORY, sync, "%s %s: %s", getLogLevelString(level).c_str(), LOG_TAG, msg);
}

/**
 * @fn void getLogLevelString(const LogLevel level)
 * @brief  get the string to present log level.
 * @param  level log level.
 * @return string to present log level.
 */
static std::string getLogLevelString(const LogLevel level) {
    std::string logLevelString;
    switch (level) {
        case LogLevel::VERBOSE  : logLevelString = "V"; break;
        case LogLevel::DEBUG    : logLevelString = "D"; break;
        case LogLevel::INFO     : logLevelString = "I"; break;
        case LogLevel::WARN     : logLevelString = "W"; break;
        case LogLevel::ERROR    : logLevelString = "E"; break;
        case LogLevel::CRITICAL : logLevelString = "C"; break;
        case LogLevel::FATAL    : logLevelString = "F"; break;
        default                 : logLevelString = "-"; break;
    }
    return logLevelString;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor