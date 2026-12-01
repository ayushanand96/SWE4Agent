/*
 * config.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_CONFIG
#define H_CONFIG

/**
 * macro
 */
/**
 * @brief I will adjust the control here. (log)
 */
//#define CONFIG_ENABLE_FILE_DEBUG
//#define CONFIG_ENABLE_CONNECT_APP_DEBUG
//#define CONFIG_ENABLE_REQUEST_DEBUG
//#define CONFIG_ENABLE_CALC_DEBUG
#define CONFIG_ENABLE_DAEMON_DEBUG

/**
 * @brief I will adjust the control here. (lock)
 */
//#define CONFIG_ENABLE_FILE_LOCK
#define CONFIG_ENABLE_QUEUE_LOCK
//#define CONFIG_ENABLE_SETTINGS_LOCK

/**
 * @brief I will adjust the where the constant.
 */
#define CONFIG_REQUEST_BUFSIZE (512)
#define CONFIG_REQUEST_NUM (512)
#define CONFIG_CONNECT_APP_NUM (32)
#define CONFIG_RESPONSE_WAIT_NUM CONFIG_CONNECT_APP_NUM
#define CONFIG_SETTINGS_NUM (128)
#define CONFIG_SETTING_KEY_MAX_LEN (128)

/**
 * @brief Settings file name.
 */
#ifdef LINUX_TEST
#define CONFIG_SETTINGS_FILE_NAME_RO "../setting_files/settings.dat"
#define CONFIG_SETTINGS_FILE_NAME_RW NULL
#else /* LINUX_TEST */
#define CONFIG_SETTINGS_FILE_NAME_RO "/vendor/etc/syscmm/settings.dat"
#define CONFIG_SETTINGS_FILE_NAME_RW "/data/syscmm/settings.dat"
#endif /* LINUX_TEST */

#endif /* H_CONFIG */
/**
 * END OF FILE
 */
