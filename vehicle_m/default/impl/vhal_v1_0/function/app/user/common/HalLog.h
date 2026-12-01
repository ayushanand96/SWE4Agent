/* Copyright(c) Panasonic Automotive Systems Co., Ltd. 2024 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_HalLog_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_HalLog_H_

#include <android/log.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PERSONALIZE_USERHAL_LOG_TAG "PersonalizeUserHal"
#define DEFAULT_LOG_PRIORITY ANDROID_LOG_INFO
// MISRA C++-2008 Rule 5-0-11, 5-0-15
#define GET_FILENAME ((__FILE__ != nullptr) ? ((std::strrchr(__FILE__, static_cast<int>('/')) != nullptr) ? std::next(std::strrchr(__FILE__, static_cast<int>('/'))) : __FILE__) : "")

#define HALLOGV(fmt, ...) \
  do { \
    if ((__android_log_is_loggable(ANDROID_LOG_VERBOSE, PERSONALIZE_USERHAL_LOG_TAG, DEFAULT_LOG_PRIORITY)) != 0) { \
      (void)__android_log_print(ANDROID_LOG_VERBOSE, PERSONALIZE_USERHAL_LOG_TAG, "[%s:%d][%s]:" fmt, GET_FILENAME, __LINE__, __func__, ##__VA_ARGS__); \
    } \
  } while (false)

#define HALLOGD(fmt, ...) \
  do { \
    if ((__android_log_is_loggable(ANDROID_LOG_DEBUG, PERSONALIZE_USERHAL_LOG_TAG, DEFAULT_LOG_PRIORITY)) != 0) { \
      (void)__android_log_print(ANDROID_LOG_DEBUG, PERSONALIZE_USERHAL_LOG_TAG, "[%s:%d][%s]: " fmt, GET_FILENAME, __LINE__, __func__, ##__VA_ARGS__); \
    } \
  } while (false)

#define HALLOGI(fmt, ...) \
  do { \
    if ((__android_log_is_loggable(ANDROID_LOG_INFO, PERSONALIZE_USERHAL_LOG_TAG, DEFAULT_LOG_PRIORITY)) != 0) { \
      (void)__android_log_print(ANDROID_LOG_INFO, PERSONALIZE_USERHAL_LOG_TAG, "[%s:%d][%s]:" fmt, GET_FILENAME, __LINE__, __func__, ##__VA_ARGS__); \
    } \
  } while (false)

#define HALLOGW(fmt, ...) \
  do { \
    if ((__android_log_is_loggable(ANDROID_LOG_WARN, PERSONALIZE_USERHAL_LOG_TAG, DEFAULT_LOG_PRIORITY)) != 0) { \
      (void)__android_log_print(ANDROID_LOG_WARN, PERSONALIZE_USERHAL_LOG_TAG, "[%s:%d][%s]:" fmt, GET_FILENAME, __LINE__, __func__, ##__VA_ARGS__); \
    } \
  } while (false)

#define HALLOGE(fmt, ...) \
  do { \
    if ((__android_log_is_loggable(ANDROID_LOG_ERROR, PERSONALIZE_USERHAL_LOG_TAG, DEFAULT_LOG_PRIORITY)) != 0) { \
      (void)__android_log_print(ANDROID_LOG_ERROR, PERSONALIZE_USERHAL_LOG_TAG, "[%s:%d][%s]:" fmt, GET_FILENAME, __LINE__, __func__, ##__VA_ARGS__); \
    } \
  } while (false)

#ifdef __cplusplus
}
#endif

#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_HalLog_H_
