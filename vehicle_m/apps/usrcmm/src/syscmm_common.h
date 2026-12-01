/*
 * syscmm_common.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_COMMON
#define H_SYSCMM_COMMON

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <syscmmdlib.h>

/**
 * macro
 */
/**
 * @brief Version information.
 */
#define SYSCMMD_CMD_NAME         "syscmmd"
#define SYSCMMD_VERSION_MAJER    ( 2)
#define SYSCMMD_VERSION_MINOR    ( 0)
#define SYSCMMD_VERSION_REVISION ( 0)

/**
 * @brief Presenting of version information, and the end of a process.
 */
#define SYSCMMD_MSG(a) exec_print_information(SYSCMMD_CMD_NAME, SYSCMMD_VERSION_MAJER, SYSCMMD_VERSION_MINOR, SYSCMMD_VERSION_REVISION, a)
#define SYSCMMD_ABORT(a) exec_print_error_information(SYSCMMD_CMD_NAME, SYSCMMD_VERSION_MAJER, SYSCMMD_VERSION_MINOR, SYSCMMD_VERSION_REVISION, a, -1)

/**
 * @brief Fail-safe locking macro.
 */
#define _syscmm_mutex_init(a,b)                                \
({                                                             \
    int ret = (pthread_mutex_init((a),(b)));                   \
    if ( ret ) { SYSCMMD_ABORT("lock_init (daemon) error!"); } \
    ret;                                                       \
})
#define _syscmm_mutex_lock(a)                             \
({                                                        \
    int ret = (pthread_mutex_lock((a)));                  \
    if ( (_Bool)ret ) { SYSCMMD_ABORT("lock (daemon) error!"); } \
    ret;                                                  \
})
#define _syscmm_mutex_unlock(a)                             \
({                                                          \
    int ret = (pthread_mutex_unlock((a)));                  \
    if ( (_Bool)ret ) { SYSCMMD_ABORT("unlock (daemon) error!"); } \
    ret;                                                    \
})

/**
 * @brief Transmission priority.
 */
#define SYSCMM_SEND_PRY_ANDROID_BOOT_START       (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_BOOT_START",       0))
#define SYSCMM_SEND_PRY_ANDROID_BOOT_COMP        (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_BOOT_COMP",        0))
#define SYSCMM_SEND_PRY_ANDROID_STOP_COMP        (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_STOP_COMP",        0))
#define SYSCMM_SEND_PRY_ANDROID_ACTIVATION_RES   (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_ACTIVATION_RES",   0))
#define SYSCMM_SEND_PRY_ANDROID_DEACTIVATION_RES (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_DEACTIVATION_RES", 0))
#define SYSCMM_SEND_PRY_ANDROID_KEEPALIVE        (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_KEEPALIVE",        0))
#define SYSCMM_SEND_PRY_ANDROID_STATUS_NOTIFY    (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_STATUS_NOTIFY",    0))
#define SYSCMM_SEND_PRY_ANDROID_DEACTIVATION_OK  (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_DEACTIVATION_OK",  0))
#define SYSCMM_SEND_PRY_ANDROID_SYSTEM_RESET     (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_SYSTEM_RESET",     0))
#define SYSCMM_SEND_PRY_ANDROID_VUP_REQ          (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_VUP_REQ",          0))
#define SYSCMM_SEND_PRY_ANDROID_CLEAR_REQ        (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_CLEAR_REQ",        0))
#define SYSCMM_SEND_PRY_ANDROID_VERIFY_RES       (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_VERIFY_RES",       0))
#define SYSCMM_SEND_PRY_ANDROID_ABORT_DELAY_REQ  (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_ABORT_DELAY_REQ",  0))
#define SYSCMM_SEND_PRY_ANDROID_SCENE_CHG_REQ    (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_SCENE_CHG_REQ",    0))
#define SYSCMM_SEND_PRY_ANDROID_SYSTEM_SLEEP     (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_SYSTEM_SLEEP",     0))
#define SYSCMM_SEND_PRY_ANDROID_REFRESH_RES      (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_REFRESH_RES",      0))
#define SYSCMM_SEND_PRY_ANDROID_LOG_DUMP_REQ     (settings_get_from_key("SYSCMM_SEND_PRY_ANDROID_LOG_DUMP_REQ",     0))
#define SYSCMM_SEND_PRY_ACK                      (settings_get_from_key("SYSCMM_SEND_PRY_ACK",                      1))
#define SYSCMM_SEND_PRY_MAX                      (settings_get_from_key("SYSCMM_SEND_PRY_MAX",                      0))

/**
 * @brief Retransmit count.
 */
#define SYSCMM_SEND_RETRY_CNT_ANDROID_BOOT_START       (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_BOOT_START",       0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_BOOT_COMP        (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_BOOT_COMP",        0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_STOP_COMP        (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_STOP_COMP",        0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_ACTIVATION_RES   (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_ACTIVATION_RES",   0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_DEACTIVATION_RES (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_DEACTIVATION_RES", 0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_KEEPALIVE        (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_KEEPALIVE",        0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_STATUS_NOTIFY    (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_STATUS_NOTIFY",    0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_DEACTIVATION_OK  (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_DEACTIVATION_OK",  0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_SYSTEM_RESET     (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_SYSTEM_RESET",     0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_VUP_REQ          (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_VUP_REQ",          0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_CLEAR_REQ        (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_CLEAR_REQ",        0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_VERIFY_RES       (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_VERIFY_RES",       0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_ABORT_DELAY_REQ  (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_ABORT_DELAY_REQ",  0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_SCENE_CHG_REQ    (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_SCENE_CHG_REQ",    0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_SYSTEM_SLEEP     (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_SYSTEM_SLEEP",     0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_REFRESH_RES      (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_REFRESH_RES",      0))
#define SYSCMM_SEND_RETRY_CNT_ANDROID_LOG_DUMP_REQ     (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ANDROID_LOG_DUMP_REQ",     0))
#define SYSCMM_SEND_RETRY_CNT_ACK                      (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_ACK",                      0))
#define SYSCMM_SEND_RETRY_CNT_FROM_APP                 (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_FROM_APP",                 0))
#define SYSCMM_SEND_RETRY_CNT_FROM_CAN                 (settings_get_from_key("SYSCMM_SEND_RETRY_CNT_FROM_CAN",                 0))

/**
 * @brief Retransmission interval.
 */
#define SYSCMM_SEND_RETRY_INTERVAL_US (settings_get_from_key("SYSCMM_SEND_RETRY_INTERVAL_US", 5 * 1000 * 1000))

/**
 * @brief KeepAlive interval.
 */
#define SYSCMM_KEEPALIVE_INTERVAL_US (settings_get_from_key("SYSCMM_KEEPALIVE_INTERVAL_US", 5 * 1000 * 1000))

/**
 * @brief Communication number of trials.
 */
#define SYSCMM_TRY_SYS_COMMUNICATION_MAX_NUM  (settings_get_from_key("SYSCMM_TRY_SYS_COMMUNICATION_MAX_NUM",  1000))
#define SYSCMM_TRY_APP_COMMUNICATION_MAX_NUM  (settings_get_from_key("SYSCMM_TRY_APP_COMMUNICATION_MAX_NUM",  10))
#define SYSCMM_TRY_ACCC_COMMUNICATION_MAX_NUM (settings_get_from_key("SYSCMM_TRY_ACCC_COMMUNICATION_MAX_NUM", 1))

/**
 * @brief Communication attempt interval.
 */
#define SYSCMM_RETRY_SYS_COMMUNICATION_WAIT_TIME_US  (settings_get_from_key("SYSCMM_RETRY_SYS_COMMUNICATION_WAIT_TIME_US",  1000))
#define SYSCMM_RETRY_APP_COMMUNICATION_WAIT_TIME_US  (settings_get_from_key("SYSCMM_RETRY_APP_COMMUNICATION_WAIT_TIME_US",  1000))
#define SYSCMM_RETRY_ACCC_COMMUNICATION_WAIT_TIME_US (settings_get_from_key("SYSCMM_RETRY_ACCC_COMMUNICATION_WAIT_TIME_US", 1))

/**
 * @brief Add a marker for bootkpi.
 */
#define SYSCMM_ENABLE_BOOTKPI_MARRKER_ENTRY (settings_get_from_key("SYSCMM_ENABLE_BOOTKPI_MARRKER_ENTRY", 1))
#define _syscmm_bootkpi_marker_entry(_marker_entry_name)                                       \
({                                                                                             \
    if ( (_Bool)SYSCMM_ENABLE_BOOTKPI_MARRKER_ENTRY ) { bootkpi_marker_entry((_marker_entry_name)); } \
    0;                                                                                         \
})

/**
 * @brief File access debugged.
 */
#define SYSCMM_FILE_ACCESS_DEBUG_TARGET (settings_get_from_key("SYSCMM_FILE_ACCESS_DEBUG_TARGET", 0))

/**
 * @brief Response waiting time from the upper layer.
 */
#define SYSCMM_UPPER_RESPONSE_WAIT_TIME_US (settings_get_from_key("SYSCMM_UPPER_RESPONSE_WAIT_TIME_US", 0xFFFFFFFF))

/**
 * enum
 */
/**
 * @brief System state.
 */
/*----------------------------------------------------------*/
typedef enum _e_state_type
{
    SYSCMM_STATE_TYPE_IDLE = 0
   ,SYSCMM_STATE_TYPE_BOOTING
   ,SYSCMM_STATE_TYPE_WAITING
   ,SYSCMM_STATE_TYPE_INACTIVE
   ,SYSCMM_STATE_TYPE_ACTIVE
   ,SYSCMM_STATE_TYPE_NUM
} e_state_type;
/*----------------------------------------------------------*/
typedef e_state_type SysCmmState;
/*----------------------------------------------------------*/

/**
 * @brief Event type.
 */
/*----------------------------------------------------------*/
typedef enum _e_event_type
{
    SYSCMM_EVENT_TYPE_BOOT_START = 0
   ,SYSCMM_EVENT_TYPE_BOOT_COMPLETE
   ,SYSCMM_EVENT_TYPE_STOP
   ,SYSCMM_EVENT_TYPE_ACTIVATE
   ,SYSCMM_EVENT_TYPE_DEACTIVATE
   ,SYSCMM_EVENT_TYPE_REPORT
   ,SYSCMM_EVENT_TYPE_REPORT_SYSTEM
   ,SYSCMM_EVENT_TYPE_KEEPALIVE   /* from KeepAlive Thread Only */
   ,SYSCMM_EVENT_TYPE_TIME
   ,SYSCMM_EVENT_TYPE_WAKE_UP     /* from ACCC Only */
   ,SYSCMM_EVENT_TYPE_ACC_ON_STAT /* from ACCC Only */
   ,SYSCMM_EVENT_TYPE_CRANKING    /* from ACCC Only */
   ,SYSCMM_EVENT_TYPE_CHECK_STATUS
   ,SYSCMM_EVENT_TYPE_CAN
   ,SYSCMM_EVENT_TYPE_REBOOT_WARM /* from Upper Only */
   ,SYSCMM_EVENT_TYPE_REBOOT_COLD /* from Upper Only */
   ,SYSCMM_EVENT_TYPE_VUP_REQ     /* from Upper Only */
   ,SYSCMM_EVENT_TYPE_OVER_CURRENT/* from ACCC Only (Over-current) */
   ,SYSCMM_EVENT_TYPE_CRASH       /* from Upper Only */
   ,SYSCMM_EVENT_TYPE_SEND
   ,SYSCMM_EVENT_TYPE_ACK
   ,SYSCMM_EVENT_TYPE_NOP
   ,SYSCMM_EVENT_TYPE_NUM
} e_event_type;
/*----------------------------------------------------------*/
typedef e_event_type SysCmmEvent;
/*----------------------------------------------------------*/

/**
 * include (Related to SYS)
 */
#include <syscmm_format.h>

#ifdef LINUX_TEST
/**
 * macro
 */
/**
 * @brief The path to the required file.
 */
#ifdef UARTDEV_NAME
#undef UARTDEV_NAME
#endif /* UARTDEV_NAME */
#define UARTDEV_NAME "./ttyHSx"
#ifdef SYSC_APP_LISTEN_SOCKET
#undef SYSC_APP_LISTEN_SOCKET
#endif /* SYSC_APP_LISTEN_SOCKET */
#define SYSC_APP_LISTEN_SOCKET "./app_connect_unix_domain"

#endif /* LINUX_TEST */
#endif /* H_SYSCMM_COMMON */
/**
 * END OF FILE
 */
