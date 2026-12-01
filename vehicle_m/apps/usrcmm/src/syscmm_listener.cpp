/*
 * syscmm_listener.cpp
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef CPP_SYSCMM_LISTENER
#define CPP_SYSCMM_LISTENER

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <cutils/properties.h>
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#include <adb_port_ctrl.h>
extern "C"
{
#include <daemonlib.h>
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#include "syscmm_listener_common.h"
extern "C"
{
#include "syscmm_analyze.h"
#include "syscmm_thread_keepalive.h"
#include "syscmm_thread_send.h"
#include "syscmm_thread_recv.h"
#include "syscmm_threads_ctrl.h"
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#include "syscmm_app_communication.h"
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#include "syscmm_time.h"
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#include "syscmm_misc.h"
#include "syscmm_SYSuCOM_log.h"
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#include "compat_SYSuCOM.h"
}
#include "syscmm_listener.h"

/**
 * macro
 */
/**
 * @brief Critical section control.
 */
#define LOCK(_lock) ((_syscmm_mutex_lock(&(_lock)) != 0) ? -1 : 0) /* A critical section begins it. */
#define UNLOCK(_lock) ((_syscmm_mutex_unlock(&(_lock)) != 0) ? -1 : 0) /* A critical section ends. */

/**
 * @brief Broadcast message maximum length.
 */
#define BROADCAST_MSG_MAX_LEN (128)

/**
 * @brief Temporary buffer size.
 */
#define TMP_BUF_SIZE (512)

/**
 * @brief Log output.
 */
#define print_log(...) ALOGD(__VA_ARGS__)

/**
 * @brief System property.
 */
#define SYSTEM_PROPERTY_AUTOPF_ACTIVATION_STATUS                    ("vendor.com.panasonic.autopf_action_status")
#define SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS          ("vendor.com.panasonic.autopf_b_status")
#define SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS          ("vendor.com.panasonic.autopf_boot_type")
#define SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS ("vendor.com.panasonic.autopf_power_flicker_status")
#define SYSTEM_PROPERTY_AUTOPF_ACC_STATUS                           ("vendor.com.panasonic.autopf_acc_status")
#define SYSTEM_PROPERTY_AUTOPF_DEFAULT_TIME_STATUS                  ("persist.autopf_def_time_status")
#define SYSTEM_PROPERTY_AUTOPF_VUP_MODE_VERIFY_STATUS               ("vendor.com.panasonic.autopf_vup_mode_verify_status")

/**
 * @brief System property. (for debugging)
 */
#define SYSTEM_PROPERTY_DEBUG_ACTIVATION_BOOT_TYPE_STATUS ("persist.activation_boot_type")
#define SYSTEM_PROPERTY_DEBUG_ACTIVATION_MODE_TYPE_STATUS ("persist.activation_mode_type")
#define SYSTEM_PROPERTY_DEBUG_ACTIVATION_SCENE_STATUS     ("persist.activation_scene")
#define SYSTEM_PROPERTY_DEBUG_DEVICE_RESET_OP_STATUS      ("persist.device_reset_op")

/**
 * @brief Start USB debug port.
 */
#define SysCmmListenerUSBDebugPort()                                                                                                \
({                                                                                                                                  \
    unsigned char __value[PROPERTY_VALUE_MAX] = "";                                                                                 \
    int __no = 1;                                                                                                                   \
                                                                                                                                    \
    /* Get USB debug port number from system property. */                                                                           \
    property_get("persist.sys.usb.debug.port", (char *) __value, "1");                                                              \
    if ( (((unsigned char) '0') <= __value[0]) && (__value[0] <= ((unsigned char) '9')) && (__value[1] <= ((unsigned char) '\0')) ) \
    {                                                                                                                               \
        __no = (int) (__value[0] - ((unsigned char) '0'));                                                                          \
    }                                                                                                                               \
                                                                                                                                    \
    /* Start USB debug port. */                                                                                                     \
    SysCmmSupportUSBDebugPort(__no);                                                                                                \
    (0);                                                                                                                            \
})

/**
 * @brief Create belog checkpoint.
 */
#define belog_checkpoint() ((void) system("/vendor/bin/belogger backup"))

/**
 * function (Class Value)
 */
/**
 * @name syscmm_listener * syscmm_listener::m_instance
 * @brief  "syscmm_listener" instance.
 * @date   2015.05.28
 * @author Kenji Masuda
 */
syscmm_listener * syscmm_listener::m_instance = NULL;

/**
 * @name pthread_mutex_t syscmm_listener::m_lock
 * @brief  Lock control variable.
 * @date   2015.05.28
 * @author Kenji Masuda
 */
pthread_mutex_t syscmm_listener::m_lock = PTHREAD_MUTEX_INITIALIZER;

/**
 * function (Class function)
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn syscmm_boot_infomation::syscmm_boot_infomation( void )
 * @brief  The constructor of the "boot_infomation" class.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
syscmm_boot_infomation::syscmm_boot_infomation( void )
{
    /****start****/

    /* Lock initialization. */
    if ( _syscmm_mutex_init(&m_lock, NULL) ) { /* NOP */ } /* error */

    /* Boot information initialization. */
    m_enable               = 0;
    m_raw_boot             = 0;
    m_raw_mode_anti_theft  = 0;
    m_raw_mode_inline_diag = 0;
    m_raw_boot_soc         = 0;
    m_raw_boot_soc_errno   = 0;
    m_raw_version_up_mode  = 0;

    /* Unset factor initialization. */
    m_unset_factor_is_cranking = 0;

    /* Physical ACC state initialization. */
    m_acc_state = 0xFF; /* Unknown */

    /* Boot information log output. */
    print_log("*** Boot infomation (Initialization)");
}

/**
 * @fn int syscmm_boot_infomation::set( unsigned char raw_boot, unsigned char raw_mode_anti_theft, unsigned char raw_mode_inline_diag, unsigned char raw_boot_soc, unsigned char raw_boot_soc_errno, unsigned char raw_version_up_mode, unsigned long * p_raw_debug_info )
 * @brief  Set boot information.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  raw_boot[in] : Activation boot type. (Raw data from the "SYS".)
 * @param  raw_mode_anti_theft[in] : Activation mode type. (In the case of Anti-Theft is true.)
 * @param  raw_mode_inline_diag[in] : Activation mode type. (In the case of Inline-Diag is true.)
 * @param  raw_boot_soc[in] : "SYS" is determined "SoC" Activation boot type.
 * @param  raw_boot_soc_errno[in] : Factors that "SYS" was not able to determine the "SoC" Activation boot type.
 * @param  raw_version_up_mode[in] : Version up mode.
 * @param  p_raw_debug_info[in] : Debug information for "SYS".
 * @return It's 0 in case of success.
 */
int syscmm_boot_infomation::set( unsigned char raw_boot, unsigned char raw_mode_anti_theft, unsigned char raw_mode_inline_diag, unsigned char raw_boot_soc, unsigned char raw_boot_soc_errno, unsigned char raw_version_up_mode, unsigned long * p_raw_debug_info )
{
    char raw_debug_info_string[TMP_BUF_SIZE] = "None";

    /****start****/

    LOCK(m_lock); /* ## LOCK ## */

    /* Convert debug information for "SYS" to string? */
    if ( p_raw_debug_info )
    {   /* yes -> Convert debug information for "SYS" to string. */
        snprintf(raw_debug_info_string, sizeof(raw_debug_info_string), "(%1d) 0x%08x 0x%08x 0x%08x 0x%08x"
            , (int) (!!(p_raw_debug_info[4] & 0x00000001UL))
            , (int) (p_raw_debug_info[0])
            , (int) (p_raw_debug_info[1])
            , (int) (p_raw_debug_info[2])
            , (int) (p_raw_debug_info[3])
        );
    }

    /* Set boot information. */
    m_enable               = 1;
    m_raw_boot             = raw_boot;
    m_raw_mode_anti_theft  = raw_mode_anti_theft;
    m_raw_mode_inline_diag = raw_mode_inline_diag;
    m_raw_boot_soc         = raw_boot_soc;
    m_raw_boot_soc_errno   = raw_boot_soc_errno;
    m_raw_version_up_mode  = raw_version_up_mode;

    /* Boot information log output. */
    print_log("*** Boot infomation (Set : Boot(for SYS)=%s(0x%02x), Mode(Anti-Theft)=%s(0x%02x), Mode(Inline-Diag)=%s(0x%02x), Boot(for SoC)=0x%02x, ErrorNo(for SoC)=0x%02x, VerUpMode=0x%02x) {%s}"
        , (char *) ((!!m_raw_boot) ? "Warm" : "Cold"), (int) (m_raw_boot)
        , (char *) ((!!m_raw_mode_anti_theft) ? "ON" : "OFF"), (int) (m_raw_mode_anti_theft)
        , (char *) ((!!m_raw_mode_inline_diag) ? "ON" : "OFF"), (int) (m_raw_mode_inline_diag)
        , (int) (m_raw_boot_soc)
        , (int) (m_raw_boot_soc_errno)
        , (int) (m_raw_version_up_mode)
        , (char *) (raw_debug_info_string)
    );

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Boot infomation Update. (Set : Boot(for SYS)=%s(0x%02x) Mode(Anti-Theft)=%s(0x%02x) Mode(Inline-Diag)=%s(0x%02x) Boot(for SoC)=0x%02x ErrorNo(for SoC)=0x%02x VerUpMode=0x%02x) {%s}"
        , (char *) ((!!m_raw_boot) ? "Warm" : "Cold"), (int) (m_raw_boot)
        , (char *) ((!!m_raw_mode_anti_theft) ? "ON" : "OFF"), (int) (m_raw_mode_anti_theft)
        , (char *) ((!!m_raw_mode_inline_diag) ? "ON" : "OFF"), (int) (m_raw_mode_inline_diag)
        , (int) (m_raw_boot_soc)
        , (int) (m_raw_boot_soc_errno)
        , (int) (m_raw_version_up_mode)
        , (char *) (raw_debug_info_string)
    );

    UNLOCK(m_lock); /* ## UNLOCK ## */
    return 0;
}

/**
 * @fn int syscmm_boot_infomation::set( unsigned char raw_mode_anti_theft, unsigned char raw_mode_inline_diag )
 * @brief  Set boot information. (Activation mode type)
 * @date   2019.03.19
 * @author Kenji Masuda
 * @param  raw_mode_anti_theft[in] : Activation mode type. (In the case of Anti-Theft is true.)
 * @param  raw_mode_inline_diag[in] : Activation mode type. (In the case of Inline-Diag is true.)
 * @return It's 0 in case of success.
 */
int syscmm_boot_infomation::set( unsigned char raw_mode_anti_theft, unsigned char raw_mode_inline_diag )
{
    int ret = 0;

    /****start****/

    LOCK(m_lock); /* ## LOCK ## */

    if ( m_enable )
    {   /* Set boot information. */
        m_raw_mode_anti_theft  = raw_mode_anti_theft;
        m_raw_mode_inline_diag = raw_mode_inline_diag;

        /* Boot information log output. */
        print_log("*** Boot infomation (Set : Mode(Anti-Theft)=%s(0x%02x), Mode(Inline-Diag)=%s(0x%02x))"
            , (char *) ((!!m_raw_mode_anti_theft) ? "ON" : "OFF"), (int) (m_raw_mode_anti_theft)
            , (char *) ((!!m_raw_mode_inline_diag) ? "ON" : "OFF"), (int) (m_raw_mode_inline_diag)
        );

        SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Boot infomation Update. (Set : Mode(Anti-Theft)=%s(0x%02x), Mode(Inline-Diag)=%s(0x%02x))"
            , (char *) ((!!m_raw_mode_anti_theft) ? "ON" : "OFF"), (int) (m_raw_mode_anti_theft)
            , (char *) ((!!m_raw_mode_inline_diag) ? "ON" : "OFF"), (int) (m_raw_mode_inline_diag)
        );
    }
    else
    {   /* Boot information is not. -> Boot information log output. */
        print_log("*** Boot infomation (Set : Because no boot information, activation mode type can not be updated)");
        ret = -1;
    }

    UNLOCK(m_lock); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int syscmm_boot_infomation::unset( unsigned char unset_factor_is_cranking )
 * @brief  Unset boot information.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  unset_factor_is_cranking[in] : Unset factor. (In the case of cranking it is true.)
 * @return It's 0 in case of success.
 */
int syscmm_boot_infomation::unset( unsigned char unset_factor_is_cranking )
{
    /****start****/

    LOCK(m_lock); /* ## LOCK ## */

    /* Unset boot information. */
    m_enable = 0;

    /* Set unset factor. */
    m_unset_factor_is_cranking = unset_factor_is_cranking;

    /* Boot information log output. */
    print_log("*** Boot infomation (Unset : Factor=%s)", (char *) ((!!m_unset_factor_is_cranking) ? "Cranking" : "Not cranking"));

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Boot infomation Update. (Unset : Factor=%s)", (char *) ((!!m_unset_factor_is_cranking) ? "Cranking" : "Not cranking"));

    UNLOCK(m_lock); /* ## UNLOCK ## */
    return 0;
}

/**
 * @fn int syscmm_boot_infomation::get( unsigned char * p_raw_boot, unsigned char * p_raw_mode_anti_theft, unsigned char * p_raw_mode_inline_diag, unsigned char * p_raw_boot_soc, unsigned char * p_raw_boot_soc_errno, unsigned char * p_raw_version_up_mode )
 * @brief  Get boot information.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  p_raw_boot[out] : Activation boot type. (Raw data from the "SYS".)
 * @param  p_raw_mode_anti_theft[out] : Activation mode type. (In the case of Anti-Theft is true.)
 * @param  p_raw_mode_inline_diag[out] : Activation mode type. (In the case of Inline-Diag is true.)
 * @param  p_raw_boot_soc[out] : "SYS" is determined "SoC" Activation boot type.
 * @param  p_raw_boot_soc_errno[out] : Factors that "SYS" was not able to determine the "SoC" Activation boot type.
 * @param  p_raw_version_up_mode[out] : Version up mode.
 * @return It's 0 in case of success.
 */
int syscmm_boot_infomation::get( unsigned char * p_raw_boot, unsigned char * p_raw_mode_anti_theft, unsigned char * p_raw_mode_inline_diag, unsigned char * p_raw_boot_soc, unsigned char * p_raw_boot_soc_errno, unsigned char * p_raw_version_up_mode )
{
    int ret = 0;

    /****start****/

    LOCK(m_lock); /* ## LOCK ## */

    if ( m_enable )
    {   /* Get boot information. */
        if ( p_raw_boot )             { (*p_raw_boot)             = m_raw_boot; }
        if ( p_raw_mode_anti_theft )  { (*p_raw_mode_anti_theft)  = m_raw_mode_anti_theft; }
        if ( p_raw_mode_inline_diag ) { (*p_raw_mode_inline_diag) = m_raw_mode_inline_diag; }
        if ( p_raw_boot_soc )         { (*p_raw_boot_soc)         = m_raw_boot_soc; }
        if ( p_raw_boot_soc_errno )   { (*p_raw_boot_soc_errno)   = m_raw_boot_soc_errno; }
        if ( p_raw_version_up_mode )  { (*p_raw_version_up_mode)  = m_raw_version_up_mode; }

        /* Boot information log output. */
        char raw_boot_string[TMP_BUF_SIZE]             = "";
        char raw_mode_anti_theft_string[TMP_BUF_SIZE]  = "";
        char raw_mode_inline_diag_string[TMP_BUF_SIZE] = "";
        char raw_boot_soc_string[TMP_BUF_SIZE]         = "";
        char raw_boot_soc_errno_string[TMP_BUF_SIZE]   = "";
        char raw_version_up_mode_string[TMP_BUF_SIZE]  = "";

        snprintf(raw_boot_string,             sizeof(raw_boot_string),             "%s(0x%02x)", (char *) ((!!m_raw_boot) ? "Warm" : "Cold"), (int) (m_raw_boot));
        snprintf(raw_mode_anti_theft_string,  sizeof(raw_mode_anti_theft_string),  "%s(0x%02x)", (char *) ((!!m_raw_mode_anti_theft) ? "ON" : "OFF"), (int) (m_raw_mode_anti_theft));
        snprintf(raw_mode_inline_diag_string, sizeof(raw_mode_inline_diag_string), "%s(0x%02x)", (char *) ((!!m_raw_mode_inline_diag) ? "ON" : "OFF"), (int) (m_raw_mode_inline_diag));
        snprintf(raw_boot_soc_string,         sizeof(raw_boot_soc_string),         "0x%02x",     (int) (m_raw_boot_soc));
        snprintf(raw_boot_soc_errno_string,   sizeof(raw_boot_soc_errno_string),   "0x%02x",     (int) (m_raw_boot_soc_errno));
        snprintf(raw_version_up_mode_string,  sizeof(raw_version_up_mode_string),  "0x%02x",     (int) (m_raw_version_up_mode));

        print_log("*** Boot infomation (Get : Boot(for SYS)=%s, Mode(Anti-Theft)=%s, Mode(Inline-Diag)=%s, Boot(for SoC)=%s, ErrorNo(for SoC)=%s, VerUpMode=%s)"
            , (p_raw_boot ?             raw_boot_string : "Ignore")
            , (p_raw_mode_anti_theft ?  raw_mode_anti_theft_string : "Ignore")
            , (p_raw_mode_inline_diag ? raw_mode_inline_diag_string : "Ignore")
            , (p_raw_boot_soc ?         raw_boot_soc_string : "Ignore")
            , (p_raw_boot_soc_errno ?   raw_boot_soc_errno_string : "Ignore")
            , (p_raw_version_up_mode ?  raw_version_up_mode_string : "Ignore")
        );
    }
    else
    {   /* Boot information is not. -> Boot information log output. */
        print_log("*** Boot infomation (Get : No boot information)");
        ret = -1;
    }

    UNLOCK(m_lock); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn unsigned char syscmm_boot_infomation::get_unset_factor( void )
 * @brief  Get unset factor.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  -
 * @return Unset factor. (In the case of cranking it is true.)
 */
unsigned char syscmm_boot_infomation::get_unset_factor( void )
{
    unsigned char unset_factor_is_cranking = 0;

    /****start****/

    LOCK(m_lock); /* ## LOCK ## */

    /* Get unset factor. */
    unset_factor_is_cranking = m_unset_factor_is_cranking;

    /* Boot information log output. */
    print_log("*** Boot infomation (Get : UnsetFactor=%s)", (char *) ((!!m_unset_factor_is_cranking) ? "Cranking" : "Not cranking"));

    UNLOCK(m_lock); /* ## UNLOCK ## */
    return unset_factor_is_cranking;
}

/**
 * @fn int syscmm_boot_infomation::set_acc_state( unsigned char acc_state )
 * @brief  Set physical ACC state.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  acc_state[in] : Physical ACC state.
 * @return It's 0 in case of success.
 */
int syscmm_boot_infomation::set_acc_state( unsigned char acc_state )
{
    /****start****/

    LOCK(m_lock); /* ## LOCK ## */

    /* Set physical ACC state. */
    m_acc_state = acc_state;

    /* Boot information log output. */
    print_log("*** Boot infomation (Set : AccState=%s)", (char *) ((m_acc_state == 0xFF) ? "Unknown" : ((!!m_acc_state) ? "ON" : "OFF")));

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("ACC state Update. (%s)", (char *) ((m_acc_state == 0xFF) ? "Unknown" : ((!!m_acc_state) ? "ON" : "OFF")));

    UNLOCK(m_lock); /* ## UNLOCK ## */
    return 0;
}

/**
 * @fn unsigned char syscmm_boot_infomation::get_acc_state( void )
 * @brief  Get physical ACC state.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  -
 * @return Physical ACC state.
 */
unsigned char syscmm_boot_infomation::get_acc_state( void )
{
    unsigned char acc_state = 0;

    /****start****/

    LOCK(m_lock); /* ## LOCK ## */

    /* Get physical ACC state. */
    acc_state = m_acc_state;

    /* Boot information log output. */
    print_log("*** Boot infomation (Get : AccState=%s)", (char *) ((m_acc_state == 0xFF) ? "Unknown" : ((!!m_acc_state) ? "ON" : "OFF")));

    UNLOCK(m_lock); /* ## UNLOCK ## */
    return acc_state;
}

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn syscmm_listener * syscmm_listener::instance( void )
 * @brief  Get the "syscmm_listener".
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  -
 * @return "syscmm_listener".
 */
syscmm_listener * syscmm_listener::instance( void )
{
    /****start****/

    if ( m_instance == NULL ) { m_instance = new syscmm_listener(); }
    return m_instance;
}

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn const char * syscmm_listener::convert_activation_boot_type( unsigned char boot )
 * @brief  It will convert the activation boot type to a string.
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  boot[in] : Activation boot type.
 * @return Activation boot type. (String)
 */
/*----------------------------------------------------------*/
#define debug_fix_activation_type(_tbl, _tbl_num, _property_name)                                \
({                                                                                               \
    int i = 0;                                                                                   \
    char property_value[PROPERTY_VALUE_MAX];                                                     \
    memset(property_value, 0x00, sizeof(property_value));                                        \
    property_get((_property_name), property_value, "none");                                      \
    for ( i = 0 ; i < (_tbl_num); i++ )                                                          \
    {                                                                                            \
        if ( ((_tbl)[i] != NULL) && (!strcmp((_tbl)[i], property_value)) ) { return (_tbl)[i]; } \
    }                                                                                            \
})
/*----------------------------------------------------------*/
const char * syscmm_listener::convert_activation_boot_type( unsigned char boot )
{
    enum
    {
        ACTIVATION_BOOT_TYPE_COLD = 0
       ,ACTIVATION_BOOT_TYPE_WARM
       ,ACTIVATION_BOOT_TYPE_NUM
    };
    static const char * activation_boot_type_tbl[ACTIVATION_BOOT_TYPE_NUM] =
    {
        [ACTIVATION_BOOT_TYPE_COLD] = "COLD_BOOT"
       ,[ACTIVATION_BOOT_TYPE_WARM] = "WARM_BOOT"
    };
    syscmm_listener * sl       = syscmm_listener::instance();
    unsigned char     raw_boot = 0;

    /****start****/

    /* Get boot information. */
    if ( sl && (!sl->m_boot_infomation.get(&raw_boot, NULL, NULL, NULL, NULL, NULL)) )
    {   /* Boot information conversion. (Activation boot type.) */
        if ( (!!raw_boot) ) { boot = ACTIVATION_BOOT_TYPE_WARM; } /* Warm boot */
        else                { boot = ACTIVATION_BOOT_TYPE_COLD; } /* Cold boot */
    }

    debug_fix_activation_type(activation_boot_type_tbl, ACTIVATION_BOOT_TYPE_NUM, SYSTEM_PROPERTY_DEBUG_ACTIVATION_BOOT_TYPE_STATUS); /* Change notification parameters. (for debugging) */

    /* It will convert the activation boot type to a string. */
    return ((boot < ACTIVATION_BOOT_TYPE_NUM) ? activation_boot_type_tbl[boot] : "UNKNOWN_BOOT");
}
/*----------------------------------------------------------*/

/**
 * @fn const char * syscmm_listener::convert_activation_mode_type( unsigned char mode )
 * @brief  It will convert the activation mode type to a string.
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  mode[in] : Activation mode type.
 * @return Activation mode type. (String)
 */
const char * syscmm_listener::convert_activation_mode_type( unsigned char mode )
{
    enum
    {
        ACTIVATION_MODE_TYPE_ACT_NORMAL = 0
       ,ACTIVATION_MODE_TYPE_ACT_ANTITHEFT
       ,ACTIVATION_MODE_TYPE_ACT_INLINEDIAG
       ,ACTIVATION_MODE_TYPE_ACT_KEYOFF
       ,ACTIVATION_MODE_TYPE_ACT_KEYOFFTIMEOUT
       ,ACTIVATION_MODE_TYPE_ACT_ANTITHEFT_AND_INLINEDIAG
       ,ACTIVATION_MODE_TYPE_NUM
    };
    static const char * activation_mode_type_tbl[ACTIVATION_MODE_TYPE_NUM] =
    {
        [ACTIVATION_MODE_TYPE_ACT_NORMAL]                   = "ACT_NORMAL"
       ,[ACTIVATION_MODE_TYPE_ACT_ANTITHEFT]                = "ACT_ANTITHEFT"
       ,[ACTIVATION_MODE_TYPE_ACT_INLINEDIAG]               = "ACT_INLINEDIAG"
       ,[ACTIVATION_MODE_TYPE_ACT_KEYOFF]                   = "ACT_KEYOFF"
       ,[ACTIVATION_MODE_TYPE_ACT_KEYOFFTIMEOUT]            = "ACT_KEYOFFTIMEOUT"
       ,[ACTIVATION_MODE_TYPE_ACT_ANTITHEFT_AND_INLINEDIAG] = "ACT_ANTITHEFT_AND_INLINEDIAG"
    };
    syscmm_listener * sl                   = syscmm_listener::instance();
    unsigned char     raw_mode_anti_theft  = 0;
    unsigned char     raw_mode_inline_diag = 0;

    /****start****/

    /* Get boot information. */
    if ( sl && (!sl->m_boot_infomation.get(NULL, &raw_mode_anti_theft, &raw_mode_inline_diag, NULL, NULL, NULL)) )
    {   /* Boot information conversion. (Activation mode type.) */
             if ( ( (!!raw_mode_anti_theft)) && ( (!!raw_mode_inline_diag)) ) { mode = ACTIVATION_MODE_TYPE_ACT_ANTITHEFT_AND_INLINEDIAG; } /* Anti-Theft, Inline-Diag */
        else if ( ( (!!raw_mode_anti_theft)) && (!(!!raw_mode_inline_diag)) ) { mode = ACTIVATION_MODE_TYPE_ACT_ANTITHEFT; }                /* Anti-Theft */
        else if ( (!(!!raw_mode_anti_theft)) && ( (!!raw_mode_inline_diag)) ) { mode = ACTIVATION_MODE_TYPE_ACT_INLINEDIAG; }               /* Inline-Diag */
        else                                                                  { mode = ACTIVATION_MODE_TYPE_ACT_NORMAL; }                   /* Normal */
    }

    debug_fix_activation_type(activation_mode_type_tbl, ACTIVATION_MODE_TYPE_NUM, SYSTEM_PROPERTY_DEBUG_ACTIVATION_MODE_TYPE_STATUS); /* Change notification parameters. (for debugging) */

    /* It will convert the activation mode type to a string. */
    return ((mode < ACTIVATION_MODE_TYPE_NUM) ? activation_mode_type_tbl[mode] : "ACT_UNKNOWN");
}

/**
 * @fn const char * syscmm_listener::convert_activation_scene( unsigned char scene )
 * @brief  It will convert the activation scene to a string.
 * @date   2018.08.06
 * @author Kenji Masuda
 * @param  scene[in] : Activation scene.
 * @return Activation scene. (String)
 */
const char * syscmm_listener::convert_activation_scene( unsigned char scene )
{
    enum
    {
        ACTIVATION_SCENE_0 = 0,
        ACTIVATION_SCENE_1,
        ACTIVATION_SCENE_2,
        ACTIVATION_SCENE_3,
        ACTIVATION_SCENE_4,
        ACTIVATION_SCENE_5,
        ACTIVATION_SCENE_6,
        ACTIVATION_SCENE_7,
        ACTIVATION_SCENE_8,
        ACTIVATION_SCENE_9,
        ACTIVATION_SCENE_NUM,
    };
    static const char * activation_scene_tbl[ACTIVATION_SCENE_NUM] =
    {
        [ACTIVATION_SCENE_0] = "0",
        [ACTIVATION_SCENE_1] = "1",
        [ACTIVATION_SCENE_2] = "2",
        [ACTIVATION_SCENE_3] = "3",
        [ACTIVATION_SCENE_4] = "4",
        [ACTIVATION_SCENE_5] = "5",
        [ACTIVATION_SCENE_6] = "6",
        [ACTIVATION_SCENE_7] = "7",
        [ACTIVATION_SCENE_8] = "8",
        [ACTIVATION_SCENE_9] = "9",
    };

    /****start****/

    debug_fix_activation_type(activation_scene_tbl, ACTIVATION_SCENE_NUM, SYSTEM_PROPERTY_DEBUG_ACTIVATION_SCENE_STATUS); /* Change notification parameters. (for debugging) */

    /* It will convert the activation scene to a string. */
    return ((scene < ACTIVATION_SCENE_NUM) ? activation_scene_tbl[scene] : "-1");
}

/**
 * @fn const char * syscmm_listener::convert_device_reset_op( unsigned char op )
 * @brief  It will convert device reset operation to a string.
 * @date   2018.08.06
 * @author Kenji Masuda
 * @param  op[in] : Device reset operation.
 * @return Device reset operation. (String)
 */
const char * syscmm_listener::convert_device_reset_op( unsigned char op )
{
    enum
    {
        DEVICE_RESET_NOP = 0,
        DEVICE_RESET_OP_PROCESS,
        DEVICE_RESET_OP_NUM,
    };
    static const char * device_reset_op_tbl[DEVICE_RESET_OP_NUM] =
    {
        [DEVICE_RESET_NOP]        = "0",
        [DEVICE_RESET_OP_PROCESS] = "1",
    };

    /****start****/

    debug_fix_activation_type(device_reset_op_tbl, DEVICE_RESET_OP_NUM, SYSTEM_PROPERTY_DEBUG_DEVICE_RESET_OP_STATUS); /* Change notification parameters. (for debugging) */

    /* It will convert device reset operation to a string. */
    return ((op < DEVICE_RESET_OP_NUM) ? device_reset_op_tbl[op] : "-1");
}

/**
 * @fn void * syscmm_listener::reboot_thread( void * p_user_data )
 * @brief  Thread for the system shutdown.
 * @date   2016.03.31
 * @author Kenji Masuda
 * @param  p_user_data[in] : -- Do not use --
 * @return NULL
 */
void * syscmm_listener::reboot_thread( void * p_user_data )
{
#define SYSCMM_REBOOT_BEFORE_WAIT_US ((useconds_t) (settings_get_from_key("SYSCMM_REBOOT_BEFORE_WAIT_US", 1000000)))
#define SYSCMM_REBOOT_AFTER_WAIT_US  ((useconds_t) (settings_get_from_key("SYSCMM_REBOOT_AFTER_WAIT_US",  10000000)))
    unsigned long retry = 0;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p_user_data;

    while ( 1 )
    {
        print_log("*** System Shutdown (Number of trials is %lu times)", (++retry));

        usleep_safe(SYSCMM_REBOOT_BEFORE_WAIT_US);

        /* System Shutdown. */
        (void) property_set("sys.powerctl", "shutdown");

        usleep_safe(SYSCMM_REBOOT_AFTER_WAIT_US);
    }
/* Here it is not executed! */
    return NULL;
#undef SYSCMM_REBOOT_BEFORE_WAIT_US
#undef SYSCMM_REBOOT_AFTER_WAIT_US
}

/**
 * @fn int syscmm_listener::send_broadcast_not_wait( int code, char * msg )
 * @brief  Send to the upper layer.
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  code[in] : Notification code.
 * @param  msg[in] : Notification message.
 * @return It's 0 in case of success.
 */
int syscmm_listener::send_broadcast_not_wait( int code, char * msg )
{
    /****start****/

    /* Send to the upper layer. */
    send_broadcast(code, msg);
    return 0;
}

/**
 * @fn int syscmm_listener::send_broadcast_wait( int code, char * msg, unsigned long usec )
 * @brief  Send to the upper layer. (Be sure to lock when you call!)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  code[in] : Notification code.
 * @param  msg[in] : Notification message.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
int syscmm_listener::send_broadcast_wait( int code, char * msg, unsigned long usec )
{
    /****start****/

    if ( SysCmmWaitTopHalf(&m_wait) ) { return -1; } /* ## WAIT START ## */

    /* Send to the upper layer. */
    send_broadcast(code, msg);

    UNLOCK(m_lock); /* ## UNLOCK ## */

    SysCmmWaitBtmHalf(&m_wait, 0, usec);  /* ## WAIT END ## */

    LOCK(m_lock); /* ## LOCK ## */
    return m_response;
}

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn void syscmm_listener::print_string( SocketClient * cli, const char * fmt, ... )
 * @brief  Log output.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  cli[in] : Log output destination.
 * @param  fmt[in] : Output format.
 * @return -
 */
void syscmm_listener::print_string( SocketClient * cli, const char * fmt, ... )
{
    char    buf[TMP_BUF_SIZE];
    va_list ap;

    /****start****/

    (void) memset(buf, 0x00, sizeof(buf));

    va_start(ap, fmt);
    (void) vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    (void) cli->sendMsg(RESPONSE_CODE_MESSAGE_DISP, buf, false);
    return;
}

/**
 * @fn void syscmm_listener::print_args( SocketClient * cli, int argc, char ** argv )
 * @brief  Log output.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  cli[in] : Log output destination.
 * @param  argc[in] : Command-line argument.
 * @param  argv[in] : The number of command-line arguments.
 * @return -
 */
void syscmm_listener::print_args( SocketClient * cli, int argc, char ** argv )
{
    char buf_0[TMP_BUF_SIZE];
    char buf_1[TMP_BUF_SIZE];

    /****start****/

    (void) memset(buf_0, 0x00, sizeof(buf_0));
    (void) memset(buf_1, 0x00, sizeof(buf_1));

    for ( int i = 0; i < argc; i++ )
    {
        (void) snprintf(buf_0, sizeof(buf_0), "%s%s[%s]", buf_1, ((i == 0) ? "":" "), argv[i]);
        (void) snprintf(buf_1, sizeof(buf_1), "%s", buf_0);
    }
    print_string(cli, "COMMAND ARGS : %s", buf_0);
    return;
}

/**
 * @fn void syscmm_listener::print_connect_app_list( char * msg, void * user_data )
 * @brief  Dump the connection application information.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  msg[in] : Connection application information.
 * @param  user_data[in] : Data for execution function. (Log output destination.)
 * @return -
 */
void syscmm_listener::print_connect_app_list( char * msg, void * user_data )
{
    SocketClient * const cli = reinterpret_cast<SocketClient *>(user_data);

    /****start****/

    print_string(cli, "%s", msg);
    return;
}

/**
 * @fn void syscmm_listener::send_result( SocketClient * cli, int ret )
 * @brief  Send result.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  cli[in] : Result destination.
 * @param  ret[in] : Result.
 * @return -
 */
void syscmm_listener::send_result( SocketClient * cli, int ret )
{
    /****start****/

    (void) cli->sendMsg(ret, (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG", false);
    return;
}

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn void syscmm_listener::send_broadcast( int code, char * msg )
 * @brief  Send to the upper layer.
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  code[in] : Notification code.
 * @param  msg[in] : Notification message.
 * @return -
 */
void syscmm_listener::send_broadcast( int code, char * msg )
{
    /****start****/

    /* Send to the upper layer. */
    m_response = -1;
    sendBroadcast(code, msg, false);
    return;
}

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn syscmm_listener::syscmm_listener( void )
 * @brief  The constructor of the "syscmm_listener" class.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
syscmm_listener::syscmm_listener( void ) : FrameworkListener("syscmm_upper", true)
{
    /****start****/

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    /* wait information initialization. */
    if ( _syscmm_mutex_init(&m_wait.lock, NULL) ) { /* NOP */ } /* error */
    m_wait.fds[0] = -1;
    m_wait.fds[1] = -1;
    m_wait.isWait =  0;
    m_response = -1;

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    /* Command registration. */
    registerCmd( new syscmm_normal_cmd() );
    registerCmd( new syscmm_debug_cmd() );
}

/**
 * @fn syscmm_listener::syscmm_normal_cmd::syscmm_normal_cmd( void )
 * @brief  The constructor of the "syscmm_normal_cmd" class.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
syscmm_listener::syscmm_normal_cmd::syscmm_normal_cmd( void ) : FrameworkCommand("normal")
{
    /****start****/
}

/**
 * @fn int syscmm_listener::syscmm_normal_cmd::runCommand( SocketClient * cli, int argc, char ** argv )
 * @brief  The command interface of the "syscmm_normal_cmd" class.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  cli[in] : Inter-CPU communication request.
 * @param  argc[in] : Inter-CPU communication request.
 * @param  argv[in] : Inter-CPU communication request.
 * @return 0
 */
int syscmm_listener::syscmm_normal_cmd::runCommand( SocketClient * cli, int argc, char ** argv )
{
    int ret = RESPONSE_CODE_COMMAND_RESULT_OK;
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    static int is_adb_port_ctrl_next_boot_up = 0;
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

    /****start****/
    LOCK(m_lock); /* ## LOCK ## */
    print_string(cli, "We accept the inter-CPU communication request. (normal)"); print_args(cli, argc, argv);

    /* Command execution. */
    if ( (argc == 2) && (!strcmp(argv[1], "boot_complete")) )
    {   /* Boot complete reception. */
        if ( static_cast<bool>(SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_BOOT_COMPLETE, 0U)) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Boot complete reception. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
        /* ADB port control recovery? */
        if ( !is_adb_port_ctrl_next_boot_up )
        {   /* yes -> ADB port control recovery. */
            adb_port_ctrl_recovery();
            print_string(cli, "ADB port control recovery. : Run");
        }

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
        /* Create belog checkpoint. */
        belog_checkpoint();
    }
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    else if ( (argc == 2) && (!strcmp(argv[1], "e911_cancel")) )
    {   /* e911_cancel reception. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_SLAVE_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 1;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_OK;
        if ( SysCmmSendRequest(&frame, SYSCMM_SEND_PRY_ANDROID_DEACTIVATION_OK, SYSCMM_SEND_RETRY_CNT_ANDROID_DEACTIVATION_OK) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "e911_cancel reception. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "not_e911")) )
    {   /* e911_cancel reception. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_SLAVE_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 2;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_RES;
        frame.dataFrame[1]    = 0x80;
        if ( SysCmmSendRequest(&frame, SYSCMM_SEND_PRY_ANDROID_ACTIVATION_RES, SYSCMM_SEND_RETRY_CNT_ANDROID_DEACTIVATION_RES) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "not_e911 reception. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");

        /* Create belog checkpoint. */
        belog_checkpoint();
    }
    else if ( (argc >= 3) && (!strcmp(argv[1], "response")) )
    {   /* Response reception. */
        syscmm_listener * sl = syscmm_listener::instance();
        int response = -1;
        if ( !sl ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        else
        {   /* success */
            sl->m_response = response = ((!strcmp(argv[2], "OK")) ? 0 : -1);
            if ( response && (argc >= 4) )
            {
                int response_tmp = (int) strtol(argv[3], NULL, 0);
                if ( response_tmp > 0 ) { sl->m_response = response = (response_tmp * -1); }
            }
            SysCmmWakeup(&sl->m_wait); /* ## WAKE UP ## */
        }
        print_string(cli, "%s(%d) response reception. : %s", ((response == 0) ? "OK" : "NG"), (int) response, ((ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG"));
    }
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    else if ( (argc >= 3) && (!strcmp(argv[1], "set_time")) )
    {   /* Set time reception. */
        struct timeval64   timeVal  = { .tv_sec = 0, .tv_usec = 0 };
        struct timeval64 * pTimeVal = ((argc >= 4) ? &timeVal : NULL);
        if ( pTimeVal != nullptr ) { pTimeVal->tv_sec = strtoll(argv[3], NULL, 0); }
        if ( (pTimeVal != nullptr) && (argc >= 5) ) { pTimeVal->tv_usec = strtoll(argv[4], NULL, 0); }
        if ( static_cast<bool>(SysCmmTimeSet((SysCmmTimeSrcReq) strtoul(argv[2], NULL, 0), (const struct timeval64 *) pTimeVal, NULL)) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; }
        print_string(cli, "Set time reception. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    else if ( (argc >= 3) && (!strcmp(argv[1], "reset")) )
    {   /* System reset request. */
        if ( !strcmp(argv[2], "cold") )
        {   /* System reset request. (COLD) */
            if ( SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_REBOOT_COLD, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        }
        else if ( !strcmp(argv[2], "warm") )
        {   /* System reset request. (WARM) */
            if ( SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_REBOOT_WARM, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "System reset request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("System reset request from upper layer. %s (Request from %s, Next boot type is %s)"
            , ((ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG")
            , ((argc >= 4) ? argv[3] : "unknown")
            , argv[2]
        );
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "version_up_mode_set")) )
    {   /* Version up mode change request. */
        if ( SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_VUP_REQ, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Version up mode change request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Version up mode change request from upper layer. %s"
            , ((ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG")
        );
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "clear_request")) )
    {   /* System clear request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 3;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_CLEAR_RES;
        frame.dataFrame[1]    = (unsigned char) strtol(argv[2], NULL, 0); /* System clear type. */
        frame.dataFrame[2]    = (unsigned char) 0x00;
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "System clear request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 5) && (!strcmp(argv[1], "verification_mode_change_response")) )
    {   /* Verification mode change response. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 5;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_VERIFY_REQ;
        frame.dataFrame[1]    = (unsigned char) strtol(argv[2], NULL, 0); /* Verification mode type change result. */
        frame.dataFrame[2]    = (unsigned char) strtol(argv[3], NULL, 0); /* Verification mode type. */
        frame.dataFrame[3]    = (unsigned char) strtol(argv[4], NULL, 0); /* Transition type. */
        frame.dataFrame[4]    = (unsigned char) 0x00;
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Verification mode change response. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "crash")) )
    {   /* System crash. */
        if ( SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_CRASH, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "System crash. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "abort_delay")) )
    {   /* Abort delay request. */
        int on = ((!strcmp(argv[2], "on")) ? 1 : ((!strcmp(argv[2], "off")) ? 0 : -1));
        if ( on != -1 )
        {   /* Abort delay ON / OFF. */
            SysCmmFrame frame;
            memset(&frame, 0, sizeof(frame));
            frame.header.cc       = 0;
            frame.header.ft       = SYSCMM_FT_SLAVE_ANDROID;
            frame.header.si.num   = 1;
            frame.header.si.times = 1;
            frame.header.dl       = 2;
            frame.dataFrame[0]    = SYSCMM_CMDTYP_SYSUCOM_ABORT_DELAY_REQ;
            frame.dataFrame[1]    = (unsigned char) on;
            if ( SysCmmSendRequest(&frame, SYSCMM_SEND_PRY_ANDROID_ABORT_DELAY_REQ, SYSCMM_SEND_RETRY_CNT_ANDROID_ABORT_DELAY_REQ) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Abort delay request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "adb_port_ctrl_disconnect")) )
    {   /* ADB port control disconnect request. -> ADB port control disconnect? */
        if ( !is_adb_port_ctrl_next_boot_up )
        {   /* yes -> ADB port control disconnect. */
            adb_port_ctrl_disconnect();

            /* ADB port recovery is done at next boot up. */
            is_adb_port_ctrl_next_boot_up = 1;
            print_string(cli, "ADB port control disconnect. : Run");
        }
        print_string(cli, "ADB port control disconnect request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "scene_change_request")) )
    {   /* Scene change request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 2;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_SCENE_CHG;
        frame.dataFrame[1]    = (unsigned char) strtoul(argv[2], NULL, 0); /* Scene. */
        frame.dataFrame[2]    = (unsigned char) 0;
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Scene change request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "system_sleep")) )
    {   /* System sleep request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 2;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_SCENE_CHG;
        frame.dataFrame[1]    = (unsigned char) strtoul(argv[2], NULL, 0); /* Deactivation factor. */
        frame.dataFrame[2]    = (unsigned char) 1;
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "System sleep request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( ((argc == 3) || (argc == 5)) && (!strcmp(argv[1], "refresh_response")) )
    {   /* Refresh response. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 1;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_REFRESH_REQ;
        frame.dataFrame[1]    = (unsigned char) strtol(argv[2], NULL, 0); /* Refresh is necessary? */
        frame.dataFrame[2]    = (argc == 5) ? ((unsigned char) strtol(argv[3], NULL, 0)) : ((unsigned char) 0); /* Delay time. (Hour) (Only if there are many arguments) */
        frame.dataFrame[3]    = (argc == 5) ? ((unsigned char) strtol(argv[4], NULL, 0)) : ((unsigned char) 0); /* Delay time. (Minute) (Only if there are many arguments) */
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Refresh response. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 4) && (!strcmp(argv[1], "log_dump_request")) )
    {   /* SYSuCOM log dump request. */
        unsigned long param = (unsigned long) strtoul(argv[3], NULL, 0);
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 1 + 1 + sizeof(param);
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_LOG_DUMP_RES;
        frame.dataFrame[1]    = (unsigned char) strtoul(argv[2], NULL, 0); /* Request ID. */
        memcpy(&frame.dataFrame[2], &param, sizeof(param)); /* Parameter. */
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "SYSuCOM log dump request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    else
    {   /* It is an invalid command. */
        ret = RESPONSE_CODE_COMMAND_RESULT_NG;
        print_string(cli, "It is an invalid command. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }

    /* Send result. */
    send_result(cli, ret);
    UNLOCK(m_lock); /* ## UNLOCK ## */
    return 0;
}

/**
 * @fn syscmm_listener::syscmm_debug_cmd::syscmm_debug_cmd( void )
 * @brief  The constructor of the "syscmm_debug_cmd" class.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
syscmm_listener::syscmm_debug_cmd::syscmm_debug_cmd( void ) : FrameworkCommand("debug")
{
    /****start****/
}

/**
 * @fn int syscmm_listener::syscmm_debug_cmd::runCommand( SocketClient * cli, int argc, char ** argv )
 * @brief  The command interface of the "syscmm_debug_cmd" class.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  cli[in] : Inter-CPU communication request.
 * @param  argc[in] : Inter-CPU communication request.
 * @param  argv[in] : Inter-CPU communication request.
 * @return 0
 */
int syscmm_listener::syscmm_debug_cmd::runCommand( SocketClient * cli, int argc, char ** argv )
{
    int ret = RESPONSE_CODE_COMMAND_RESULT_OK;

    /****start****/
    LOCK(m_lock); /* ## LOCK ## */
    print_string(cli, "We accept the inter-CPU communication request. (debug)"); print_args(cli, argc, argv);

    /* Command execution. */
    if ( (argc == 2) && (!strcmp(argv[1], "app_list")) )
    {   /* to accept boot completion. */
        print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
        connect_app_queue_dump(print_connect_app_list, (void *) cli);
        print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "state")) )
    {   /* Event reception. */
        SysCmmEvent event = (SysCmmEvent) strtoul(argv[2], NULL, 0);
        if ( (event >= SYSCMM_EVENT_TYPE_NUM) || (event < 0) ) { event = SYSCMM_EVENT_TYPE_NOP; }
        if ( static_cast<bool>(SysCmmRecvRequestEventSpecific(event, 0U)) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Event(%s) reception. : %s", SysCmmEventToString(event), (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 4) && (!strcmp(argv[1], "echo")) )
    {   /* to accept boot completion. */
        syscmm_listener * sl = syscmm_listener::instance();
        if ( sl != nullptr ) { sl->sendBroadcast((int) strtoul(argv[2], NULL, 0), (const char *) argv[3], false); }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Notification to the upper layer. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "keepalive")) )
    {   /* Change keepalive state. */
        int on = ((!strcmp(argv[2], "on")) ? 1 : ((!strcmp(argv[2], "off")) ? 0 : -1));
        if ( on != -1 ) { SysCmmKeepAliveSetState(on); }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Change keepalive state. (%s) : %s", ((on == 1) ? "ON" : ((on == 0) ? "OFF" : "UNKNOWN")), (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    else if ( (argc == 3) && (!strcmp(argv[1], "app_to_sys")) )
    {   /* Communication state change from the application to the SYS. */
        int on = ((!strcmp(argv[2], "on")) ? 1 : ((!strcmp(argv[2], "off")) ? 0 : -1));
        if ( on != -1 )
        {   /* It will be suspend (or resume). */
            if ( SysCmmAppSuspend(!on) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Communication state change from the application to the SYS. (%s) : %s", ((on == 1) ? "ON" : ((on == 0) ? "OFF" : "UNKNOWN")), (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#if 0 /* 0 : Prohibits frame transmission to the SYSuCOM for debugging. */
    else if ( argc == 3 && !strcmp(argv[1], "send") )
    {   /* Frame transmission to the SYS. */
        SysCmmFrame   frame;
        unsigned long send_num = 0;
        ssize_t       remaining_byte = 0;
        int fd = file_open_lite(argv[2], O_RDONLY);
        if ( fd >= 0 )
        {   /* success */
            while ( (remaining_byte = file_read(fd, (void *) &frame, (size_t) sizeof(frame))) == sizeof(frame) )
            {   /* success */
                SysCmmSendRequest(&frame, 0, 0);
                send_num++;
            }
            file_close(fd);
        }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Frame transmission to the SYS. : %s (Number of transmission frame is %d. Remaining %d byte.)", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG", (int) send_num, (int) remaining_byte);
    }
#endif /* 0 : Prohibits frame transmission to the SYSuCOM for debugging. */
    else if ( (argc == 2) && (!strcmp(argv[1], "threads")) )
    {   /* Frame transmission to the SYS. */
        const char * state_string                = NULL;
        int          fd_sys                      = -1;
        int          fd_app_server               = -1;
        int          fd_accc                     = -1;
        int          fd_can                      = -1;
        int          state_thread_keepalive      =  0;
        int          state_thread_send           =  0;
        int          state_thread_recv           =  0;
        const char * state_thread_recv_th_string = NULL;
        if ( !static_cast<bool>(SysCmmThreadsCtrlGetState(&state_string, &fd_sys, &fd_app_server, &fd_accc, &fd_can, &state_thread_keepalive, &state_thread_send, &state_thread_recv, &state_thread_recv_th_string)) )
        {   /* success */
            print_string(cli, "Threads control state : %s", state_string);
            print_string(cli, "Communication state : Sys(%d), AppServer(%d), Accc(%d), Can(%d)", fd_sys, fd_app_server, fd_accc, fd_can);
            print_string(cli, "Threads state : KeepAlive(%s), Send(%s), Recv(%s), RecvTH(%s)", (state_thread_keepalive ? "ON":"OFF"), (state_thread_send ? "ON":"OFF"), (state_thread_recv ? "ON":"OFF"), state_thread_recv_th_string);
        }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Get threads control state. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "settings")) )
    {   /* View settings. */
        char          key[CONFIG_SETTING_KEY_MAX_LEN];
        unsigned long value = 0U;
        unsigned long i     = 0U;
        unsigned long len   = 0U;
        char          format_string[32];
        while ( !static_cast<bool>(settings_get_from_id(i++, key, &value)) ) { if ( ((unsigned long) strlen(key)) >= len ) { len = (unsigned long) strlen(key); } }
        snprintf(format_string, sizeof(format_string), "%%-%lus : %%lu", len);
        i = 0U;
        print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
        while ( !static_cast<bool>(settings_get_from_id(i++, key, &value)) ) { print_string(cli, (const char *) format_string, key, value); }
        print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "chk_time")) )
    {   /* Check time setting. */
        static const char * tbl[TIME_SRC_TYPE_NUM] =
        {
            [TIME_SRC_TYPE_NONE] = "NONE"
           ,[TIME_SRC_TYPE_SYS]  = "SYS"
           ,[TIME_SRC_TYPE_USER] = "USER"
        };
        SysCmmTimeSrc    timeSrc  = TIME_SRC_TYPE_NONE;
        struct timeval64 timeVal  = { .tv_sec = 0, .tv_usec = 0 };
        struct timezone  timeZone = { .tz_minuteswest = 0, .tz_dsttime = 0 };
        if ( !static_cast<bool>(SysCmmTimeGet(&timeSrc, &timeVal, &timeZone)) )
        {   /* success */
            print_string(cli, "Time notification source : %s(%d)", ((timeSrc < TIME_SRC_TYPE_NUM) ? tbl[timeSrc] : "UNKNOWN"), (int) timeSrc);
            print_string(cli, "Times of Day : %lld(sec) + %lld(usec)", timeVal.tv_sec, timeVal.tv_usec);
            print_string(cli, "Time zone : %d(min)[%d]", (int) timeZone.tz_minuteswest, (int) timeZone.tz_dsttime);
        }
        else { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Check time setting. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "usleep")) )
    {   /* Specified time sleep. */
        useconds_t us = (useconds_t) strtoul(argv[2], NULL, 0);
        print_string(cli, "%d microseconds sleep start.", (int) us);
        usleep_safe(us);
        print_string(cli, "%d microseconds sleep end. : %s", (int) us, (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    else if ( (argc == 8) && (!strcmp(argv[1], "boot_infomation_set")) )
    {   /* Set boot information. (dummy) */
        syscmm_listener * sl                   = syscmm_listener::instance();
        unsigned char     raw_boot             = (unsigned char) strtoul(argv[2], NULL, 0);
        unsigned char     raw_mode_anti_theft  = (unsigned char) strtoul(argv[3], NULL, 0);
        unsigned char     raw_mode_inline_diag = (unsigned char) strtoul(argv[4], NULL, 0);
        unsigned char     raw_boot_soc         = (unsigned char) strtoul(argv[5], NULL, 0);
        unsigned char     raw_boot_soc_errno   = (unsigned char) strtoul(argv[6], NULL, 0);
        unsigned char     raw_version_up_mode  = (unsigned char) strtoul(argv[7], NULL, 0);
        if ( (!sl) || sl->m_boot_infomation.set(raw_boot, raw_mode_anti_theft, raw_mode_inline_diag, raw_boot_soc, raw_boot_soc_errno, raw_version_up_mode, NULL) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Set boot information. (dummy). : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "boot_infomation_unset")) )
    {   /* Unset boot information. (dummy) */
        syscmm_listener * sl                       = syscmm_listener::instance();
        unsigned char     unset_factor_is_cranking = (unsigned char) strtoul(argv[2], NULL, 0);
        if ( (!sl) || sl->m_boot_infomation.unset((unsigned char) !!(unset_factor_is_cranking)) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Unset boot information. (dummy). : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "boot_infomation_get")) )
    {   /* Get boot information. (dummy) */
        syscmm_listener * sl                   = syscmm_listener::instance();
        unsigned char     raw_boot             = 0;
        unsigned char     raw_mode_anti_theft  = 0;
        unsigned char     raw_mode_inline_diag = 0;
        unsigned char     raw_boot_soc         = 0;
        unsigned char     raw_boot_soc_errno   = 0;
        unsigned char     raw_version_up_mode  = 0;
        if ( !sl ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        else
        {   /* success -> Get boot information. */
            int already = 0;
            if ( !sl->m_boot_infomation.get(&raw_boot, &raw_mode_anti_theft, &raw_mode_inline_diag, &raw_boot_soc, &raw_boot_soc_errno, &raw_version_up_mode) ) { already = 1; } /* success */
            print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
            print_string(cli, "%s",                             (char *) (already ? "* Boot information is as follows." : "* Boot information is not ready!!"));
            print_string(cli, "Boot(for SYS)     : %s(0x%02x)", (char *) ((!!raw_boot) ? "Warm" : "Cold"), (int) (raw_boot));
            print_string(cli, "Mode(Anti-Theft)  : %s(0x%02x)", (char *) ((!!raw_mode_anti_theft) ? "ON" : "OFF"), (int) (raw_mode_anti_theft));
            print_string(cli, "Mode(Inline-Diag) : %s(0x%02x)", (char *) ((!!raw_mode_inline_diag) ? "ON" : "OFF"), (int) (raw_mode_inline_diag));
            print_string(cli, "Boot(for SoC)     : 0x%02x",     (int) (raw_boot_soc));
            print_string(cli, "ErrorNo(for SoC)  : 0x%02x",     (int) (raw_boot_soc_errno));
            print_string(cli, "VerUpMode         : 0x%02x",     (int) (raw_version_up_mode));
            print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
            print_string(cli, "UnsetFactor       : %s",         (char *) ((!!sl->m_boot_infomation.get_unset_factor()) ? "Cranking" : "Not cranking"));
            unsigned char acc_state = sl->m_boot_infomation.get_acc_state();
            print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
            print_string(cli, "AccState          : %s",         (char *) ((acc_state == 0xFF) ? "Unknown" : ((!!acc_state) ? "ON" : "OFF")));
            print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
        }
        print_string(cli, "Get boot information. (dummy). : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "boot_infomation_set_acc_state")) )
    {   /* Set physical ACC state. (dummy) */
        syscmm_listener * sl        = syscmm_listener::instance();
        unsigned char     acc_state = (unsigned char) strtoul(argv[2], NULL, 0);
        if ( (!sl) || sl->m_boot_infomation.set_acc_state((unsigned char) !!(acc_state)) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Set physical ACC state. (dummy). : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "cfg")) )
    {   /* From Non-volatile memory to reading. */
        print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
        print_string(cli, "AUTOPF_OTA_SYS_VUP_MODE        : %d", (int) cfglib_read_AUTOPF_OTA_SYS_VUP_MODE());
        print_string(cli, "AUTOPF_OTA_SYS_RESET_STATE     : %d", (int) cfglib_read_AUTOPF_OTA_SYS_RESET_STATE());
        print_string(cli, "AUTOPF_OTA_SYS_ACCOFF_WAKEUP   : %d", (int) cfglib_read_AUTOPF_OTA_SYS_ACCOFF_WAKEUP());
        print_string(cli, "AUTOPF_OTA_SYS_ACCOFF_CONTINUE : %d", (int) cfglib_read_AUTOPF_OTA_SYS_ACCOFF_CONTINUE());
/* ## When the non-volatile memory ID added, add the processing here. */
        print_string(cli, "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-");
        print_string(cli, "From Non-volatile memory to reading. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 4) && (!strcmp(argv[1], "clear_response")) )
    {   /* System clear response. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 4;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_CLEAR_RES;
        frame.dataFrame[1]    = (unsigned char) strtol(argv[2], NULL, 0); /* System clear result. */
        frame.dataFrame[2]    = (unsigned char) strtol(argv[3], NULL, 0); /* System clear type. */
        frame.dataFrame[3]    = (unsigned char) 0x00;
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "System clear response. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 4) && (!strcmp(argv[1], "verification_mode_change_request")) )
    {   /* Verification mode change request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 4;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_VERIFY_REQ;
        frame.dataFrame[1]    = (unsigned char) strtol(argv[2], NULL, 0); /* Verification mode type. */
        frame.dataFrame[2]    = (unsigned char) strtol(argv[3], NULL, 0); /* Transition type. */
        frame.dataFrame[3]    = (unsigned char) 0x00;
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Verification mode change request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 4) && (!strcmp(argv[1], "key")) )
    {   /* Key input request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 3;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_KEY_VALUE;
        frame.dataFrame[1]    = (unsigned char) strtol(argv[2], NULL, 0); /* Key code. */
        frame.dataFrame[2]    = (unsigned char) strtol(argv[3], NULL, 0); /* Key value. */
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Key input request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "scene_change")) )
    {   /* Scene change notice. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 2;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_SCENE_CHG;
        frame.dataFrame[1]    = (unsigned char) strtoul(argv[2], NULL, 0); /* Scene. */
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Scene change notice. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 5) && (!strcmp(argv[1], "scene_change2")) )
    {   /* Scene change notice. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 3;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_SCENE_CHG;
        frame.dataFrame[1]    = (unsigned char) strtoul(argv[2], NULL, 0); /* Scene. */
        frame.dataFrame[2]    = (unsigned char) (((((unsigned char) (!!strtoul(argv[3], NULL, 0))) << 0) & ((unsigned char) 0x0F))
            | ((((unsigned char) (!!strtoul(argv[4], NULL, 0))) << 4) & ((unsigned char) 0xF0))); /* Activation mode type. */
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Scene change notice. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "keyoff_timer")) )
    {   /* Key-off timer notice. */
        unsigned short sec = (unsigned short) strtoul(argv[2], NULL, 0); /* Elapsed time. (sec) */
        SysCmmFrame    frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 3;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_KEYOFF_TIMER;
        frame.dataFrame[1]    = ((unsigned char) (sec >> 0));
        frame.dataFrame[2]    = ((unsigned char) (sec >> 8));
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Key-off timer notice. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 2) && (!strcmp(argv[1], "refresh_request")) )
    {   /* Refresh request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 1;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_REFRESH_REQ;
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Refresh request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "deactivation")) )
    {   /* Deactivation request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 2;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_DEACTIVATION_REQ;
        frame.dataFrame[1]    = (unsigned char) strtoul(argv[2], NULL, 0); /* Deactivation status. */
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Deactivation request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
    else if ( (argc == 3) && (!strcmp(argv[1], "log_dump_response")) )
    {   /* SYSuCOM log dump response. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 1 + 1 + 100;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_LOG_DUMP_RES;
        frame.dataFrame[1]    = (unsigned char) strtoul(argv[2], NULL, 0); /* Frame number. */
        (void) memset(&frame.dataFrame[2], frame.dataFrame[1], 100);
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "SYSuCOM log dump response. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    // *****************************************************************
    // skorupap TODO: Do not build this code (libcfg dependency)
    // *****************************************************************
    // else if ( (argc == 5) && (!strcmp(argv[1], "set_last_time")) )
    // {   /* Set last time reception. */
    //     unsigned char         timetype = (unsigned char) strtoul(argv[2], NULL, 0);
    //     struct last_timeval64 timeval  = { .tv_sec = strtoll(argv[3], NULL, 0), .tv_usec = strtoll(argv[4], NULL, 0), };
    //     if ( static_cast<bool>(cfglib_write_AUTOPF_LAST_SYSTEM_TIME_SETTING(timetype, timeval)) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
    //     print_string(cli, "Set last time reception. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    // }
    // else if ( (argc == 2) && (!strcmp(argv[1], "get_last_time")) )
    // {   /* Get last time reception. */
    //     unsigned char         timetype = (unsigned char) 0;
    //     struct last_timeval64 timeval  = { .tv_sec = 0, .tv_usec = 0, };
    //     if ( static_cast<bool>(cfglib_read_AUTOPF_LAST_SYSTEM_TIME_SETTING(&timetype, &timeval)) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
    //     print_string(cli, "Last time : TimeType(%d), TimeVal(%lld/%lld)", (int) timetype, timeval.tv_sec, timeval.tv_usec);
    //     print_string(cli, "Get last time reception. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    // }
    // ***********************************************************************
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    else if ( (argc == 5) && (!strcmp(argv[1], "input")) )
    {   /* Dummy input request. */
        SysCmmFrame frame;
        memset(&frame, 0, sizeof(frame));
        frame.header.cc       = 0x0001;
        frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;
        frame.header.si.num   = 1;
        frame.header.si.times = 1;
        frame.header.dl       = 4;
        frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_INPUT_REQ;
        frame.dataFrame[1]    = (unsigned char) strtol(argv[2], NULL, 0); /* Device code. */
        frame.dataFrame[2]    = (unsigned char) strtol(argv[3], NULL, 0); /* Input value. */
        frame.dataFrame[3]    = (unsigned char) strtol(argv[4], NULL, 0); /* Input code. */
        calc_bcc((const unsigned char *) &frame.header, (unsigned long) sizeof(frame.header), &frame.bcc);
        calc_bcc((const unsigned char *) &frame.dataFrame[0], (unsigned long) (frame.header.dl), &frame.bcc);
        if ( SysCmmRecvRequest(&frame, 0) ) { ret = RESPONSE_CODE_COMMAND_RESULT_NG; } /* error */
        print_string(cli, "Dummy input request. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
#if 0 /* 0 : Prohibits send back SYSuCOM transfer frame for debugging. */
    else if ( (argc == 4) && !strcmp(argv[1], "send_back") )
    {   /* Send back SYSuCOM transfer frame. */
        unsigned char ft                 = strtoul(argv[2], NULL, 0);
        unsigned char dl                 = 0;
        unsigned char df[DATA_FRAME_LEN] = "";
        char          dfString[1024]     = "";

        const char * delim   = ",";
        char *       save    = NULL;
        char *       dfToken = NULL;

        (void) snprintf(dfString, sizeof(dfString), "%s", argv[3]);

        dfToken = strtok_r(dfString, delim, &save);

        while ( (dfToken != NULL)
            && (dl < (unsigned char) sizeof(df))
        )
        {
            df[dl++] = strtoul(dfToken, NULL, 0);
            dfToken  = strtok_r(NULL, delim, &save);
        }

        if ( SYSuCOM_send_back(ft, dl, df) )
        {
            ret = RESPONSE_CODE_COMMAND_RESULT_NG;
        }
        print_string(cli, "Send back SYSuCOM transfer frame (ft=0x%02x, dl=%d, df=0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,...). : %s"
            , (int) ft, (int) dl
            , (int) df[0], (int) df[1], (int) df[2], (int) df[3], (int) df[4]
            , (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG"
        );
    }
#endif /* 0 : Prohibits send back SYSuCOM transfer frame for debugging. */
    else if ( (argc == 3) && (!strcmp(argv[1], "send_back2")) )
    {   /* Send back SYSuCOM transfer frame. */
        unsigned char ft                 = SYSCMM_FT_STATUS;
        unsigned char dl                 = 0U;
        unsigned char df[DATA_FRAME_LEN] = "";
        char          dfString[1024]     = "";

        const char * delim   = ",";
        char *       save    = NULL;
        char *       dfToken = NULL;

        (void) snprintf(dfString, sizeof(dfString), "%s", argv[2]);

        dfToken = strtok_r(dfString, delim, &save);

        while ( (dfToken != NULL)
            && (dl < (unsigned char) sizeof(df))
        )
        {
            df[dl++] = strtoul(dfToken, NULL, 0);
            dfToken  = strtok_r(NULL, delim, &save);
        }

        if ( static_cast<bool>(SYSuCOM_send_back(ft, dl, df)) )
        {
            ret = RESPONSE_CODE_COMMAND_RESULT_NG;
        }
        print_string(cli, "Send back SYSuCOM transfer frame (ft=0x%02x, dl=%d, df=0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,...). : %s"
            , (int) ft, (int) dl
            , (int) df[0], (int) df[1], (int) df[2], (int) df[3], (int) df[4]
            , (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG"
        );
    }
    else
    {   /* It is an invalid command. */
        ret = RESPONSE_CODE_COMMAND_RESULT_NG;
        print_string(cli, "It is an invalid command. : %s", (ret == RESPONSE_CODE_COMMAND_RESULT_OK) ? "OK" : "NG");
    }

    /* Send result. */
    send_result(cli, ret);
    UNLOCK(m_lock); /* ## UNLOCK ## */
    return 0;
}

/**
 * @fn int SysCmmListenerStart( void )
 * @brief  Registration of a command is started.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerStart( void )
{
    syscmm_listener * sl  = NULL;
    int               ret = -1;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    /* Start USB debug port. */
    SysCmmListenerUSBDebugPort();

    /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_STATUS") */
    property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_STATUS, "-1"); /* Unknown */

    /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS") */
    property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS, "-1"); /* Unknown */

    /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS") */
    property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "ff"); /* Unknown */

    /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS") */
    property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS, "-1"); /* Unknown */

    /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACC_STATUS") */
    property_set(SYSTEM_PROPERTY_AUTOPF_ACC_STATUS, "-1"); /* Unknown */

    /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_VUP_MODE_VERIFY_STATUS") */
    property_set(SYSTEM_PROPERTY_AUTOPF_VUP_MODE_VERIFY_STATUS, "-1"); /* Unknown */

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    /* The instance of "syscmm_listener" is acquired. */
    sl = syscmm_listener::instance();

    /* Now that we're up, we can respond to commands */
    if ( (sl != nullptr) && (!static_cast<bool>(sl->startListener())) ) { ret = 0; } /* success */

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
    return ret;
}

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn int SysCmmListenerBroadcastNotWait( int code, char * msg )
 * @brief  Notification to the upper layer.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  code[in] : Notification code.
 * @param  msg[in] : Notification message.
 * @return It's 0 in case of success.
 */
static int SysCmmListenerBroadcastNotWait( int code, char * msg )
{
    syscmm_listener * sl  = NULL;
    int               ret = -1;

    /****start****/

    /* The instance of "syscmm_listener" is acquired. */
    sl = syscmm_listener::instance();

    /* Notifies the upper layer. */
    if ( sl && (!sl->send_broadcast_not_wait(code, msg)) ) { ret = 0; } /* success */

    return ret;
}

/**
 * @fn int SysCmmListenerBroadcastWait( int code, char * msg, unsigned long usec )
 * @brief  Notification to the upper layer.
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  code[in] : Notification code.
 * @param  msg[in] : Notification message.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
static int SysCmmListenerBroadcastWait( int code, char * msg, unsigned long usec )
{
    syscmm_listener * sl       = NULL;
    int               ret      = -1;
    int               response = -1;

    /****start****/

    /* The instance of "syscmm_listener" is acquired. */
    sl = syscmm_listener::instance();

    /* It notifies the upper layer, and wait for its response. */
    if ( sl && (!(response = sl->send_broadcast_wait(code, msg, usec))) ) { ret = 0; } /* success */

    /* In case of error, change the return value. */
    if ( ret && sl && (response < 0) ) { ret = response; }

    return ret;
}

/**
 * @fn int SysCmmListenerBroadcastLocked( int code, char * msg, unsigned long usec )
 * @brief  Notification to the upper layer. (Be sure to lock when you call!)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  code[in] : Notification code.
 * @param  msg[in] : Notification message.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
static int SysCmmListenerBroadcastLocked( int code, char * msg, unsigned long usec )
{
    int ret = -1;

    /****start****/
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Notification. (S) (Code=%s) (Message=\"%s\") (%lu[us])", response_code_notify_to_string(code), (msg ? msg : "NULL"), usec);

    if ( code == RESPONSE_CODE_NOTIFY_ACTIVATION )
    {   /* Activation -> Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_STATUS") */
        property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_STATUS, "1"); /* ON */

        /* Processing for XO shutdown return. */
        SysCmmSupportXOShutdownReturn();
    }

    if ( code == RESPONSE_CODE_NOTIFY_ACTIVATION )
    {   /* Notify Audio. */
        notify_ADSPDaemon_ActivationStatus(1);
    }

    /* Now that we're up, we can respond to commands */
    if ( msg == NULL ) { ret = 0; } /* Do not send! */
    else
    if ( usec == 0 ) { ret = SysCmmListenerBroadcastNotWait(code, msg);    } /* Do not wait! */
    else             { ret = SysCmmListenerBroadcastWait(code, msg, usec); } /* I'll wait! */

    if ( code != RESPONSE_CODE_NOTIFY_DEACTIVATION ) { ret = 0; } /* Always OK. */

    if (   (!ret)
        && (   (code == RESPONSE_CODE_NOTIFY_DEACTIVATION) /* Deactivation */
            || (code == RESPONSE_CODE_NOTIFY_CRANKING) /* Cranking */
            || (code == RESPONSE_CODE_NOTIFY_STOP) /* Stop */
        )
    )
    {   /* Notify Audio. */
        notify_ADSPDaemon_ActivationStatus(0);
    }

    if (   (!ret)
        && (   (code == RESPONSE_CODE_NOTIFY_DEACTIVATION) /* Deactivation */
            || (code == RESPONSE_CODE_NOTIFY_CRANKING) /* Cranking */
            || (code == RESPONSE_CODE_NOTIFY_STOP) /* Stop */
        )
    )
    {   /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_STATUS") */
        property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_STATUS, "0"); /* OFF */

        /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS") */
        property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS, "-1"); /* Unknown */

        /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS") */
        property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "ff"); /* Unknown */

        /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS") */
        property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS, "-1"); /* Unknown */

        /* Current time's accuracy is down. */
        (void) SysCmmTimeSet(TIME_SRC_REQ_TYPE_USER, NULL, NULL);

        /* Processing for XO shutdown. */
        if ( (code == RESPONSE_CODE_NOTIFY_DEACTIVATION) || (code == RESPONSE_CODE_NOTIFY_CRANKING) ) { SysCmmSupportXOShutdown(); }
        else if ( code == RESPONSE_CODE_NOTIFY_STOP ) { SysCmmSupportWakeLock(); }

        /* Unset boot information. */
        syscmm_listener * sl = syscmm_listener::instance();
        if ( sl ) { (void) sl->m_boot_infomation.unset((unsigned char) !!(code == RESPONSE_CODE_NOTIFY_CRANKING)); }

        /* Suspend updating SYSuCOM related service diag data. */
        SysCmmSYSuCOMDiagCodesCtrlSuspend();
    }

    if (   (!ret)
        && (   (code == RESPONSE_CODE_NOTIFY_DEACTIVATION) /* Deactivation */
            || (code == RESPONSE_CODE_NOTIFY_CRANKING) /* Cranking */
            || (code == RESPONSE_CODE_NOTIFY_STOP) /* Stop */
        )
    )
    {   /* Create belog checkpoint. */
        belog_checkpoint();
    }
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Notification. (E) (Code=%s) (Result=%d)", response_code_notify_to_string(code), (int) ret);
    return ret;
}

/**
 * @fn int SysCmmListenerBroadcast( int code, char * msg, unsigned long usec )
 * @brief  Notification to the upper layer.
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  code[in] : Notification code.
 * @param  msg[in] : Notification message.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
static int SysCmmListenerBroadcast( int code, char * msg, unsigned long usec )
{
    int ret = -1;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

    ret = SysCmmListenerBroadcastLocked(code, msg, usec);

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmListenerNotifyActivation( unsigned char boot, unsigned char mode, unsigned long usec )
 * @brief  Notification to the upper layer. (Activation)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  boot[in] : Activation boot type.
 * @param  mode[in] : Activation mode type.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyActivation( unsigned char boot, unsigned char mode, unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN];
    int  ret = -1;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

    /* Notification to the upper layer. (Activation) */
//    snprintf(msg, sizeof(msg), "%s %s"
//        , syscmm_listener::convert_activation_boot_type(boot)
//        , syscmm_listener::convert_activation_mode_type(mode));
    snprintf(msg, sizeof(msg), "%s %s %s %s"
        , syscmm_listener::convert_activation_boot_type((unsigned char) 0xFF)
        , syscmm_listener::convert_activation_mode_type((unsigned char) 0xFF)
        , syscmm_listener::convert_activation_scene(mode) /* Replace activation mode type with activation scene.  */
        , syscmm_listener::convert_device_reset_op(boot) /* Replace activation boot type with device reset operation. */
    );
    ret = SysCmmListenerBroadcastLocked(RESPONSE_CODE_NOTIFY_ACTIVATION, msg, usec);

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmListenerNotifyDeactivationRefresh( unsigned long usec )
 * @brief  Notification to the upper layer. (Deactivation:refresh)
 * @date   2018.09.03
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyDeactivationRefresh( unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN] = "";
    int  ret                        = -1;

    /****start****/

    /* Notification to the upper layer. (Deactivation:refresh) */
    snprintf(msg, sizeof(msg), "refresh");
//    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_DEACTIVATION, msg, usec);
    ret = SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_DEACTIVATION, msg, usec);
    if ( !ret )
    {   /* In the case of deactivation:refresh immediately after wakeup, suppress system suspend. */
        SysCmmSupportWakeLock();
    }
    return ret;
}

/**
 * @fn int SysCmmListenerNotifyDeactivation( unsigned long usec )
 * @brief  Notification to the upper layer. (Deactivation)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyDeactivation( unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* Notification to the upper layer. (Deactivation) */
    snprintf(msg, sizeof(msg), "none");
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_DEACTIVATION, msg, usec);
}

/**
 * @fn int SysCmmListenerNotifyCranking( unsigned long usec )
 * @brief  Notification to the upper layer. (Cranking)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
static void SysCmmListenerNotifyCranking_ToCanCtrl( void );
extern "C" int SysCmmListenerNotifyCranking( unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* Notification to CanCtrl. (Cranking) */
    SysCmmListenerNotifyCranking_ToCanCtrl();

    /* Notification to the upper layer. (Cranking) */
    snprintf(msg, sizeof(msg), "none");
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_CRANKING, msg, usec);
}

/**
 * @fn int SysCmmListenerNotifyStop_NotReady( void )
 * @brief  Notification to the upper layer. (Stop)
 * @date   2016.03.31
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyStop_NotReady( void )
{
    int              ret           = -1;
    static int       threadStarted =  0;
    static pthread_t thread;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

    /* Notification to the upper layer. (Stop) */
    if ( SysCmmListenerBroadcastLocked(RESPONSE_CODE_NOTIFY_STOP, NULL, 0) )
    {   /* error */
        UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
        return -1;
    }

    /* Thread start.(syscmm_listener::thread_reboot_func) */
    if ( threadStarted ) { ret = 0; } /* It has already started. */
    else if ( !pthread_create(&thread, NULL, syscmm_listener::reboot_thread, NULL) )
    {   /* success */
        threadStarted = 1;
        ret = 0;
    }

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmListenerNotifyStop( unsigned long usec )
 * @brief  Notification to the upper layer. (Stop)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyStop( unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* Notification to the upper layer. (Stop) */
    snprintf(msg, sizeof(msg), "none");
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_STOP, msg, usec);
}

/**
 * @fn int SysCmmListenerNotifyAccSw( int sw, unsigned long usec )
 * @brief  Notification to the upper layer. (ACC switch)
 * @date   2015.11.25
 * @author Kenji Masuda
 * @param  sw[in] : Physical ACC state.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyAccSw( int sw, unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN];
    int  ret = -1;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

    /* Notification to the upper layer. (ACC switch) */
    snprintf(msg, sizeof(msg), "none");
    if ( sw )
    {   /* Set physical ACC state. */
        syscmm_listener * sl = syscmm_listener::instance();
        (void) sl->m_boot_infomation.set_acc_state((unsigned char) 1); /* ON */

        /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACC_STATUS") */
        property_set(SYSTEM_PROPERTY_AUTOPF_ACC_STATUS, "1"); /* ON */

        /* Physical ACC status notification. (ON) */
        ret = SysCmmListenerBroadcastLocked(RESPONSE_CODE_NOTIFY_ACC_ON, msg, usec);
    }
    else
    {   /* Set physical ACC state. */
        syscmm_listener * sl = syscmm_listener::instance();
        (void) sl->m_boot_infomation.set_acc_state((unsigned char) 0); /* OFF */

        /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACC_STATUS") */
        property_set(SYSTEM_PROPERTY_AUTOPF_ACC_STATUS, "0"); /* OFF */

        /* Physical ACC status notification. (OFF) */
        ret = SysCmmListenerBroadcastLocked(RESPONSE_CODE_NOTIFY_ACC_OFF, msg, usec);
    }

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmListenerNotifyWakeUp( unsigned long usec )
 * @brief  Notification to the upper layer. (WakeUp)
 * @date   2016.01.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyWakeUp( unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* Notification to the upper layer. (WakeUp) */
    snprintf(msg, sizeof(msg), "none");
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_WAKE_UP, msg, usec);
}

/**
 * @fn int SysCmmListenerNotifyBootInfomation( unsigned char rawBoot, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag, unsigned char rawBootSoC, unsigned char rawEootSoCErrNo, unsigned char rawVersionUpMode, unsigned long * pRawDebugInfo )
 * @brief  Boot information notification.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  rawBoot[in] : Activation boot type. (Raw data from the "SYS".)
 * @param  rawModeAntiTheft[in] : Activation mode type. (In the case of Anti-Theft is true.)
 * @param  rawModeInlineDiag[in] : Activation mode type. (In the case of Inline-Diag is true.)
 * @param  rawBootSoC[in] : "SYS" is determined "SoC" Activation boot type.
 * @param  rawEootSoCErrNo[in] : Factors that "SYS" was not able to determine the "SoC" Activation boot type.
 * @param  rawVersionUpMode[in] : Version up mode.
 * @param  pRawDebugInfo[in] : Debug information for "SYS".
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyBootInfomation( unsigned char rawBoot, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag, unsigned char rawBootSoC, unsigned char rawEootSoCErrNo, unsigned char rawVersionUpMode, unsigned long * pRawDebugInfo )
{
    int ret = 0;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

    /* Set boot information. */
    syscmm_listener * sl = syscmm_listener::instance();
    if ( sl && (!sl->m_boot_infomation.set(rawBoot, rawModeAntiTheft, rawModeInlineDiag, rawBootSoC, rawEootSoCErrNo, rawVersionUpMode, pRawDebugInfo)) )
    {   /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS") */
        if ( (!!rawBoot) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS, "0"); } /* Warm boot */
        else               { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_BOOT_TYPE_STATUS, "1"); } /* Cold boot */

        /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS") */
             if ( ( (!!rawModeAntiTheft)) && ( (!!rawModeInlineDiag)) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "11"); } /* Anti-Theft, Inline-Diag */
        else if ( ( (!!rawModeAntiTheft)) && (!(!!rawModeInlineDiag)) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "01"); } /* Anti-Theft */
        else if ( (!(!!rawModeAntiTheft)) && ( (!!rawModeInlineDiag)) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "10"); } /* Inline-Diag */
        else                                                            { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "00"); } /* Normal */

        /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS") */
        if ( (!!sl->m_boot_infomation.get_unset_factor()) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS, "1"); } /* From cranking */
        else                                                { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_FROM_POWER_FLICKER_STATUS, "0"); } /* Not from cranking*/
    }
    else { ret = -1; } /* error */

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmListenerNotifyVersionUpModeChangeResponse( int isOk )
 * @brief  Version up mode change response.
 * @date   2016.03.23
 * @author Kenji Masuda
 * @param  isOk[in] : Version up mode change result. (In the case of success is true.)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyVersionUpModeChangeResponse( int isOk )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* Version up mode change response. */
    snprintf(msg, sizeof(msg), "none");
    return SysCmmListenerBroadcast((isOk ? RESPONSE_CODE_NOTIFY_VUP_RES_OK : RESPONSE_CODE_NOTIFY_VUP_RES_NG), msg, 0);
}

/**
 * @fn int SysCmmListenerCompareBootInfomationVersionUpMode( unsigned char versionUpMode )
 * @brief  Compare the version up mode.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  versionUpMode[in] : Version up mode.
 * @return Non-zero if it does not match.
 */
extern "C" int SysCmmListenerCompareBootInfomationVersionUpMode( unsigned char versionUpMode )
{
    int           ret              = 0;
    unsigned char rawVersionUpMode = 0;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

    /* Get boot information. */
    syscmm_listener * sl = syscmm_listener::instance();
    if ( (!(0x80 & versionUpMode)) && sl && (!sl->m_boot_infomation.get(NULL, NULL, NULL, NULL, NULL, &rawVersionUpMode)) )
    {   /* success -> Compare the version up mode. */
        if ( rawVersionUpMode != versionUpMode ) { ret = 1; } /* Mismatch!! */
    }

    /* Is it the first call? */
    static bool isFirstCall = true;
    if ( isFirstCall )
    {   /* yes */
        if ( ret )
        {   /* Set system property to mismatch. ("SYSTEM_PROPERTY_AUTOPF_VUP_MODE_VERIFY_STATUS") */
            property_set(SYSTEM_PROPERTY_AUTOPF_VUP_MODE_VERIFY_STATUS, "0");
        }
        else
        {   /* Set system property to match. ("SYSTEM_PROPERTY_AUTOPF_VUP_MODE_VERIFY_STATUS") */
            property_set(SYSTEM_PROPERTY_AUTOPF_VUP_MODE_VERIFY_STATUS, "1");
        }
        isFirstCall = false;
    }

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */

    if ( ret ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Inter-CPU communication Version up mode matching. (%d - %d)", (int) rawVersionUpMode, (int) versionUpMode); }
    return ret;
}

/**
 * @fn int SysCmmListenerCheckIsColdBoot( void )
 * @brief  Check if cold boot.
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  -
 * @return It's true in case of cold boot.
 */
extern "C" int SysCmmListenerCheckIsColdBoot( void )
{
    unsigned char rawBoot = 0;

    /****start****/

    LOCK(syscmm_listener::m_lock); /* ## LOCK ## */

    /* Get boot information. */
    syscmm_listener * sl = syscmm_listener::instance();
    if ( sl && (!sl->m_boot_infomation.get(&rawBoot, NULL, NULL, NULL, NULL, NULL)) )
    {   /* success -> NOP */
    }
    else
    {   /* error -> System abort!! */
        SYSCMMD_ABORT("Boot information acquisition failure.");
    }

    UNLOCK(syscmm_listener::m_lock); /* ## UNLOCK ## */
    return (rawBoot ? 0 : 1);
}

/**
 * @fn int SysCmmListenerNotifyOverCurrent( unsigned long usec )
 * @brief  Notification to the upper layer. (Over-current)
 * @date   2016.05.22
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyOverCurrent( unsigned long usec )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* Notification to the upper layer. (Over-current) */
    snprintf(msg, sizeof(msg), "none");
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_OVER_CURRENT, msg, usec);
}

/**
 * @fn int SysCmmListenerNotifySystemClearResponce( unsigned char result, unsigned char type )
 * @brief  System clear response.
 * @date   2016.06.05
 * @author Kenji Masuda
 * @param  result[in] : System clear result.
 * @param  type[in] : System clear type.
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifySystemClearResponce( unsigned char result, unsigned char type )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* System clear response. */
    snprintf(msg, sizeof(msg), "%d", (int) type);
    return SysCmmListenerBroadcast(((!result) ? RESPONSE_CODE_NOTIFY_CLEAR_RES_OK : RESPONSE_CODE_NOTIFY_CLEAR_RES_NG), msg, 0);
}

/**
 * @fn int SysCmmListenerNotifyVerificationModeChangeRequest( unsigned char verificationModeType, unsigned char transitionType )
 * @brief  Verification mode change request.
 * @date   2016.06.05
 * @author Kenji Masuda
 * @param  verificationModeType[in] : Verification mode type.
 * @param  transitionType[in] : Transition type.
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyVerificationModeChangeRequest( unsigned char verificationModeType, unsigned char transitionType )
{
    char msg[BROADCAST_MSG_MAX_LEN];

    /****start****/

    /* Verification mode change request. */
    snprintf(msg, sizeof(msg), "%d %d", (int) verificationModeType, (int) transitionType);
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_VERIFY_REQ, msg, 0);
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @brief Dummy functions.
 */
extern "C"
{
int SysCmmListenerNotifyActivation( unsigned char /* boot */, unsigned char /* mode */, unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifyDeactivationRefresh( unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifyDeactivation( unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifyCranking( unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifyStop_NotReady( void ) { return 0; }
int SysCmmListenerNotifyStop( unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifyAccSw( int /* sw */, unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifyWakeUp( unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifyBootInfomation( unsigned char /* rawBoot */, unsigned char /* rawModeAntiTheft */, unsigned char /* rawModeInlineDiag */, unsigned char /* rawBootSoC */, unsigned char /* rawEootSoCErrNo */, unsigned char /* rawVersionUpMode */, unsigned long * /* pRawDebugInfo */ ) { return 0; }
int SysCmmListenerNotifyVersionUpModeChangeResponse( int /* isOk */ ) { return 0; }
int SysCmmListenerCompareBootInfomationVersionUpMode( unsigned char /* versionUpMode */ ) { return 0; }
int SysCmmListenerCheckIsColdBoot( void ) { return 0; }
int SysCmmListenerNotifyOverCurrent( unsigned long /* usec */ ) { return 0; }
int SysCmmListenerNotifySystemClearResponce( unsigned char /* result */, unsigned char /* type */ ) { return 0; }
int SysCmmListenerNotifyVerificationModeChangeRequest( unsigned char /* verificationModeType */, unsigned char /* transitionType */ ) { return 0; }
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

/**
 * @fn int SysCmmListenerNotifyBootStart( void )
 * @brief  Notification to the upper layer. (Boot up)
 * @date   2017.03.28
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyBootStart( void )
{
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    int          kernel_type        = -1;
    const char * kernel_type_string = "Unknown";
    char         init_svc_recovery_status[PROPERTY_VALUE_MAX];
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    const char * const kernel_type_string = "Normal";
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

    /****start****/

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    /* Get recovery service state. */
    memset(init_svc_recovery_status, 0x00, sizeof(init_svc_recovery_status));
    property_get("init.svc.recovery", init_svc_recovery_status, "unknown");

    /* Kernel type determination. */
    kernel_type = ((strcmp(init_svc_recovery_status, "unknown")) ? 1 : 0);

    /* Convert kernel type to string. */
    switch ( kernel_type )
    {
    case 0 :
        kernel_type_string = "Normal";
        break;
    case 1 :
        kernel_type_string = "Recovery";
        break;
    default :
        /* NOP */
        break;
    }

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Inter-CPU communication Start. (%s)", kernel_type_string);
    return 0;
}

/**
 * @fn int SysCmmListenerNotifyBootComplete( void )
 * @brief  Notification to the upper layer. (Boot complete)
 * @date   2017.03.28
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyBootComplete( void )
{
    /****start****/

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Inter-CPU communication Ready.");
    return 0;
}

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn int SysCmmListenerNotifySceneChange( unsigned char scene )
 * @brief  Scene change notice.
 * @date   2018.08.27
 * @author Kenji Masuda
 * @param  scene[in] : Activation scene.
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifySceneChange( unsigned char scene )
{
    char msg[BROADCAST_MSG_MAX_LEN] = "";

    /****start****/

    /* Scene change notice. */
    snprintf(msg, sizeof(msg), "%d", (int) scene);
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_SCENE_CHG, msg, 0);
}

/**
 * @fn int SysCmmListenerNotifySceneChangeAndUpdateActivationModeType( unsigned char scene, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag )
 * @brief  Scene change notice and update activation mode type.
 * @date   2019.03.19
 * @author Kenji Masuda
 * @param  scene[in] : Activation scene.
 * @param  rawModeAntiTheft[in] : Activation mode type. (In the case of Anti-Theft is true.)
 * @param  rawModeInlineDiag[in] : Activation mode type. (In the case of Inline-Diag is true.)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifySceneChangeAndUpdateActivationModeType( unsigned char scene, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag )
{
    char msg[BROADCAST_MSG_MAX_LEN] = "";

    /****start****/

    /* Set boot information. */
    syscmm_listener * sl = syscmm_listener::instance();
    if ( sl && (!sl->m_boot_infomation.set(rawModeAntiTheft, rawModeInlineDiag)) )
    {   /* Set system property. ("SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS") */
             if ( ( (!!rawModeAntiTheft)) && ( (!!rawModeInlineDiag)) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "11"); } /* Anti-Theft, Inline-Diag */
        else if ( ( (!!rawModeAntiTheft)) && (!(!!rawModeInlineDiag)) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "01"); } /* Anti-Theft */
        else if ( (!(!!rawModeAntiTheft)) && ( (!!rawModeInlineDiag)) ) { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "10"); } /* Inline-Diag */
        else                                                            { property_set(SYSTEM_PROPERTY_AUTOPF_ACTIVATION_MODE_TYPE_STATUS, "00"); } /* Normal */
    }

    /* Scene change notice. */
    (void) snprintf(msg, sizeof(msg), "%d %s", scene, syscmm_listener::convert_activation_mode_type((unsigned char) 0xFF));
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_SCENE_CHG, msg, 0);
}

/**
 * @fn int SysCmmListenerNotifyKeyoffTimer( unsigned short sec )
 * @brief  Key-off timer notice.
 * @date   2018.08.29
 * @author Kenji Masuda
 * @param  sec[in] : Elapsed time. (sec)
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyKeyoffTimer( unsigned short sec )
{
    char msg[BROADCAST_MSG_MAX_LEN] = "";

    /****start****/

    /* Key-off timer notice. */
    snprintf(msg, sizeof(msg), "%d", (int) sec);
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_KEYOFF_TIMER, msg, 0);
}

/**
 * @fn int SysCmmListenerNotifyRefreshRequest( void )
 * @brief  Refresh request.
 * @date   2018.08.31
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyRefreshRequest( void )
{
    char msg[BROADCAST_MSG_MAX_LEN] = "";

    /****start****/

    /* Refresh request. */
    snprintf(msg, sizeof(msg), "none");
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_REFRESH_REQ, msg, 0);
}

/**
 * @fn int SysCmmListenerNotifySYSuCOMLogDumpResponse( int resultCode )
 * @brief  SYSuCOM log dump response.
 * @date   2018.09.10
 * @author Kenji Masuda
 * @param  resultCode[in] : Result code.
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifySYSuCOMLogDumpResponse( int resultCode )
{
    char msg[BROADCAST_MSG_MAX_LEN] = "";

    /****start****/

    /* SYSuCOM log dump response. */
    snprintf(msg, sizeof(msg), "%d", resultCode);
    return SysCmmListenerBroadcast(RESPONSE_CODE_NOTIFY_LOG_DUMP_RES, msg, 0);
}

/**
 * @fn int SysCmmListenerNotifyCrash( void )
 * @brief  Notification to the upper layer. (Crash)
 * @date   2019.03.14
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
extern "C" int SysCmmListenerNotifyCrash( void )
{
    /****start****/

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Inter-CPU communication Upper layer crash.");
    return 0;
}

/**
 * @fn void SysCmmListenerNotifyCranking_ToCanCtrl( void )
 * @brief  Notification to CanCtrl. (Cranking)
 * @date   2019.12.02
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#include <can_control.h>
/*----------------------------------------------------------*/
static void SysCmmListenerNotifyCranking_ToCanCtrl( void )
{
    /****start****/

    /* Notification to CanCtrl. (Cranking) */
    if ( notifyCanCtrlCranking() != CANCTRL_SUCCESS )
    {   /* error */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("Notification to CanCtrl (Cranking) failed.");
    }
    return;
}
/*----------------------------------------------------------*/
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @brief Dummy functions.
 */
extern "C"
{
int SysCmmListenerNotifySceneChange( unsigned char /* scene */ ) { return 0; }
int SysCmmListenerNotifySceneChangeAndUpdateActivationModeType( unsigned char /* scene */, unsigned char /* rawModeAntiTheft */, unsigned char /* rawModeInlineDiag */ ) { return 0; }
int SysCmmListenerNotifyKeyoffTimer( unsigned short /* sec */ ) { return 0; }
int SysCmmListenerNotifyRefreshRequest( void ) { return 0; }
int SysCmmListenerNotifySYSuCOMLogDumpResponse( int /* resultCode */ ) { return 0; }
int SysCmmListenerNotifyCrash( void ) { return 0; }
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

#endif /* CPP_SYSCMM_LISTENER */
/**
 * END OF FILE
 */
