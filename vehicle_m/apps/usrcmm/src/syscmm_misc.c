/*
 * syscmm_misc.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_MISC
#define C_SYSCMM_MISC

/**
 * include
 */
#include "syscmm_misc.h"

/**
 * macro
 */
/**
 * @brief Debug log output. (SYSCMM_MISC_DEBUG_MODE)
 */
#define SYSCMM_MISC_DEBUG_MODE /* SYSCMM_MISC_DEBUG_MODE ON/OFF */
#ifdef SYSCMM_MISC_DEBUG_MODE
#ifdef LINUX_TEST
#define SYSCMM_MISC_PRINTK(...) printf("[SYSCMM-MISC] "__VA_ARGS__)
#else /* LINUX_TEST */
#define SYSCMM_MISC_PRINTK(...) RLOGD("[SYSCMM-MISC] "__VA_ARGS__)
#endif /* LINUX_TEST */
#else /* SYSCMM_MISC_DEBUG_MODE */
#define SYSCMM_MISC_PRINTK(...) (0)
#endif /* SYSCMM_MISC_DEBUG_MODE */
#define SYSCMM_MISC_PRINTK_TITLE_FORMAT " (%04d/%04d) %-32s : "

/**
 * @brief Switch execute/not-execute command.
 */
//#define SYSCMM_MISC_NOT_EXECUTE_COMMAND /* If enabled, Not-execute command. */
#ifdef LINUX_TEST
#ifdef SYSCMM_MISC_NOT_EXECUTE_COMMAND
#else /* SYSCMM_MISC_NOT_EXECUTE_COMMAND */
#define SYSCMM_MISC_NOT_EXECUTE_COMMAND
#endif /* SYSCMM_MISC_NOT_EXECUTE_COMMAND */
#endif /* LINUX_TEST */

/**
 * @brief Execute command.
 */
#ifdef SYSCMM_MISC_NOT_EXECUTE_COMMAND
#define SysCmmCommand(a)                                                                            \
({                                                                                                  \
    int __ret = 0;                                                                                  \
    SYSCMM_MISC_PRINTK("[D]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Not-execute command. (\"%s\") (%d)\n" \
        , (int) syscall(SYS_gettid), (int) getpid(), __func__                                       \
        , (a), __ret);                                                                              \
    (__ret);                                                                                        \
})
#else /* SYSCMM_MISC_NOT_EXECUTE_COMMAND */
#define SysCmmCommand(a)                                                                        \
({                                                                                              \
    int __status = system((a));                                                                 \
    int __ret = -1;                                                                             \
    if ( WIFEXITED(__status) && (((int) WEXITSTATUS(__status)) == 0) ) { __ret = 0; }           \
    SYSCMM_MISC_PRINTK("[D]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Execute command. (\"%s\") (%d)\n" \
        , (int) syscall(SYS_gettid), (int) getpid(), __func__                                   \
        , (a), __ret);                                                                          \
    (__ret);                                                                                    \
})
#endif /* SYSCMM_MISC_NOT_EXECUTE_COMMAND */

/**
 * @brief Settings.
 */
#define SYSCMM_XO_SHUTDOWN_WAIT_START_US        (settings_get_from_key("SYSCMM_XO_SHUTDOWN_WAIT_START_US", 0))
#define SYSCMM_XO_SHUTDOWN_WAIT_END_US          (settings_get_from_key("SYSCMM_XO_SHUTDOWN_WAIT_END_US", 0))
#define SYSCMM_XO_SHUTDOWN_RETURN_WAIT_START_US (settings_get_from_key("SYSCMM_XO_SHUTDOWN_RETURN_WAIT_START_US", 0))
#define SYSCMM_XO_SHUTDOWN_RETURN_WAIT_END_US   (settings_get_from_key("SYSCMM_XO_SHUTDOWN_RETURN_WAIT_END_US", 0))
#define SYSCMM_ENABLE_WAKE_LOCK                 (settings_get_from_key("SYSCMM_ENABLE_WAKE_LOCK", 1))

/**
 * function
 */
/**
 * @fn void SysCmmSupportXOShutdown( void )
 * @brief  Processing for XO shutdown.
 * @date   2015.12.10
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&sysCmmSupportXOShutdownLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&sysCmmSupportXOShutdownLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static pthread_mutex_t sysCmmSupportXOShutdownLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
static int sysCmmSupportIsXOShutdown = 0;
/*----------------------------------------------------------*/
void SysCmmSupportXOShutdown( void )
{
    /****start****/

    /* Invalid? */
    if ( !(settings_get_from_key("SYSCMM_ZANTEI_XO_SHUTDOWN", 1)) )
    {   /* Invalid. */
        SYSCMM_MISC_PRINTK("[D]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Invalid.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        return;
    }

    LOCK(); /* ## LOCK ## */
    if ( sysCmmSupportIsXOShutdown )
    {   /* Do not run. */
        SYSCMM_MISC_PRINTK("[D]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Do not run.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    }
    else
    {   /* Run. */
        SYSCMM_MISC_PRINTK("[S]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Start.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        usleep_safe(SYSCMM_XO_SHUTDOWN_WAIT_START_US);

        /* Run processing here. */

        sysCmmSupportIsXOShutdown = 1;
        usleep_safe(SYSCMM_XO_SHUTDOWN_WAIT_END_US);
        SYSCMM_MISC_PRINTK("[E]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Complete.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    }
    UNLOCK(); /* ## UNLOCK ## */
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn void SysCmmSupportXOShutdownReturn( void )
 * @brief  Processing for XO shutdown return.
 * @date   2015.12.10
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmSupportXOShutdownReturn( void )
{
    /****start****/

    /* Invalid? */
    if ( !(settings_get_from_key("SYSCMM_ZANTEI_XO_SHUTDOWN", 1)) )
    {   /* Invalid. */
        SYSCMM_MISC_PRINTK("[D]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Invalid.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        return;
    }

    LOCK(); /* ## LOCK ## */
    if ( !sysCmmSupportIsXOShutdown )
    {   /* Do not run. */
        SYSCMM_MISC_PRINTK("[D]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Do not run.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    }
    else
    {   /* Run. */
        SYSCMM_MISC_PRINTK("[S]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Start.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        usleep_safe(SYSCMM_XO_SHUTDOWN_RETURN_WAIT_START_US);

        /* Run processing here. */

        sysCmmSupportIsXOShutdown = 0;
        usleep_safe(SYSCMM_XO_SHUTDOWN_RETURN_WAIT_END_US);
        SYSCMM_MISC_PRINTK("[E]" SYSCMM_MISC_PRINTK_TITLE_FORMAT "Complete.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    }
    UNLOCK(); /* ## UNLOCK ## */
    return;
}

/**
 * @fn void SysCmmSupportWakeLock( void )
 * @brief  Get Wake lock.
 * @date   2015.12.15
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
#ifdef LINUX_TEST
void SysCmmSupportWakeLock( void )
{
    /****start****/

    if ( SYSCMM_ENABLE_WAKE_LOCK ) { SysCmmCommand("echo syscmmd > /sys/power/wake_lock"); }
    return;
}
#else /* LINUX_TEST */
#include "syscmm_wakelock.h"
void SysCmmSupportWakeLock( void )
{
    /****start****/

    if ( SYSCMM_ENABLE_WAKE_LOCK )
    {   /* Control wake lock for syscmmd. */
        if ( SysCmmWakeLock("syscmmd""\n", 1) )
        {   /* error -> System abort!! */
            SYSCMMD_ABORT("Control wake lock for syscmmd failed.");
        }
    }
    return;
}
#endif /* LINUX_TEST */

/**
 * @fn void SysCmmSupportUSBDebugPort( int no )
 * @brief  Start USB debug port.
 * @date   2018.06.19
 * @author Kenji Masuda
 * @param  no[in] : USB debug port number.
 * @return -
 */
void SysCmmSupportUSBDebugPort( int no )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) no;

    return;
}

#endif /* C_SYSCMM_MISC */
/**
 * END OF FILE
 */
