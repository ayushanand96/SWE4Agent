/*
 * syscmm_daemon.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_DAEMON
#define C_SYSCMM_DAEMON

/**
 * include
 */
#include "syscmm_sys_communication.h"
#include "syscmm_accc_communication.h"
#include "syscmm_can_communication.h"
#include "syscmm_thread_recv.h"
#include "syscmm_threads_ctrl.h"

// #include "wrapper_belog_settingslib.h"

/**
 * macro
 */
/**
 * @brief Log output.
 */
#define print_log(...) ALOGD(__VA_ARGS__)

/**
 * function (Local)
 */
/**
 * @fn void SysCmmProcessConfig( void )
 * @brief  Process config.
 * @date   2017.03.02
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
#ifdef LINUX_TEST
#define SysCmmProcessConfig()
#else /* LINUX_TEST */
/*----------------------------------------------------------*/
#define SYSCMM_NICE         (20 - ((int)(settings_get_from_key("SYSCMM_NICE", 0))))
#define SYSCMM_ENABLE_MLOCK (settings_get_from_key("SYSCMM_ENABLE_MLOCK", 0))
/*----------------------------------------------------------*/
static void SysCmmProcessConfig( void )
{
    int  nice_old        = (int) (0);
    int  nice_new        = (int) (SYSCMM_NICE);
    int  is_nice_enable  = (int) ((-20 <= nice_new) && (nice_new <= 19));
    int  is_mlock_enable = (int) (SYSCMM_ENABLE_MLOCK);

    /****start****/

    /* Change nice value? */
    if ( is_nice_enable )
    {   /* yes -> Get nice value. */
        if ( ((errno = 0),((nice_old = getpriority(PRIO_PROCESS, 0)) == -1)) && errno )
        {   /* error */
            print_log("*** Process config (Because getpriority() failed, Could not change nice value)\n");
        }
        else
        {   /* success -> Set nice value. */
            if ( ((errno = 0),(nice(nice_new) == -1)) && errno )
            {   /* error */
                print_log("*** Process config (Because nice() failed, Could not change nice value)\n");
            }
            else
            {   /* success */
                print_log("*** Process config (Change nice value from %d to %d)\n", nice_old, nice_new);
            }
        }
    }
    else
    {   /* no */
        print_log("*** Process config (Do not change nice value)\n");
    }

    /* Memory lock? */
    if ( (_Bool)is_mlock_enable )
    {   /* yes -> Memory lock. */
        if ( mlockall(MCL_FUTURE | MCL_CURRENT) )
        {   /* error */
            print_log("*** Process config (Because mlockall() failed, Memory could not be locked)\n");
        }
        else
        {   /* success */
            print_log("*** Process config (Memory locked)\n");
        }
    }
    else
    {   /* no */
        print_log("*** Process config (Do not lock memory)\n");
    }
    return;
}
/*----------------------------------------------------------*/
#endif /* LINUX_TEST */

/**
 * @fn void SysCmmAdjFreezeTimeout( void )
 * @brief  Adjust freeze timeout.
 * @date   2021.07.07
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
#ifdef LINUX_TEST
#define SysCmmAdjFreezeTimeout()
#else /* LINUX_TEST */
static
void SysCmmAdjFreezeTimeout( void )
{
    const char * ms = "250";
    int          fd = -1;

    /****start****/

    if ( (fd = open("/sys/power/pm_freeze_timeout", O_WRONLY | O_CLOEXEC, 0)) >= 0 )
    {
        size_t len = strlen(ms);
        if ( ((ssize_t) len) == write(fd, ms, len) )
        {   /* success */
            print_log("*** Adjust freeze timeout (To %sms)\n", ms);
        }
        else
        {   /* error */
            print_log("*** Adjust freeze timeout (Can not write)\n");
        }
        (void) close(fd);
    }
    else
    {   /* error */
        print_log("*** Adjust freeze timeout (Can not open file)\n");
    }
    return;
}
#endif /* LINUX_TEST */

/**
 * @fn void SysCmmMain( void )
 * @brief  Main processing.
 * @date   2015.04.21
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
static void SysCmmMain( void )
{
    /****start****/

    /* The state machine for communication between the CPU. (SysCmmEvent_BootStart) */
    SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_BOOT_START, 0);
#ifdef LINUX_TEST

    /* The state machine for communication between the CPU. (SysCmmEvent_BootComplete) */
    SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_BOOT_COMPLETE, 0);
#else /* LINUX_TEST */
#endif /* LINUX_TEST */

    /* System start. */
    if ( (_Bool)SysCmmThreadsCtrlInit() ) { SYSCMMD_ABORT("System start failure!"); } /* error */

    while (1) { sleep(10000); }
    /***********************************/
    /* warning! This is not performed. */
    /***********************************/
    return;
}

/**
 * function
 */
/**
 * @fn int main( int argc, const char * argv[] )
 * @brief  Main function.
 * @date   2015.05.15
 * @author Kenji Masuda
 * @param  argc[in] : Command-line argument.
 * @param  argv[in] : The number of command-line arguments.
 * @return -1
 */
#ifdef LINUX_TEST
int daemon_main( int argc, const char * argv[] )
#else /* LINUX_TEST */
int main( int argc, const char * argv[] )
#endif /* LINUX_TEST */
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) argv;

    /* Adjust freeze timeout. */
    SysCmmAdjFreezeTimeout();

    /* Process config. */
    SysCmmProcessConfig();

    SYSCMMD_MSG("Start!");

    /* Add a marker for bootkpi. */
    _syscmm_bootkpi_marker_entry("Syscmm Start");

    /* Register the file access debugged. */
    if ( (SYSCMM_FILE_ACCESS_DEBUG_TARGET == 0x000000FF) ) { register_file_access_debug_target("*"); } /* All file access debugged. */ /* This is unsigned. */
    else
    {   /* Choose the file access debugged. */
        if ( (_Bool)(SYSCMM_FILE_ACCESS_DEBUG_TARGET & 0x00000001U) ) { register_file_access_debug_target(UARTDEV_NAME); } /* This is unsigned. */
        if ( (_Bool)(SYSCMM_FILE_ACCESS_DEBUG_TARGET & 0x00000002U) ) { register_file_access_debug_target("socket:["); } /* This is unsigned. */
        if ( (_Bool)(SYSCMM_FILE_ACCESS_DEBUG_TARGET & 0x00000004U) ) { register_file_access_debug_target(ACCCDEV_NAME); } /* This is unsigned. */
        if ( (_Bool)(SYSCMM_FILE_ACCESS_DEBUG_TARGET & 0x00000008U) ) { register_file_access_debug_target(CAN_DRIVER); } /* This is unsigned. */
    }

    /* An argument is checked. */
    if ( argc < 1 )
    {   /* error */
        SYSCMMD_ABORT("There are few arguments!");
    }

    /* SIGPIPE is ignored. */
    if ( signal(SIGPIPE, SIG_IGN) == SIG_ERR ) { SYSCMMD_ABORT("SIGPIPE can not be ignored!"); } /* error */

// ******************************************** skorupap ************************************************************
// TODO: Disable all code related to libcfg and belog
// ******************************************************************************************************************
//     /* Is recovery kernel? */
//     if ( access("/sbin/recovery", F_OK) )
//     {   /* no -> Is system cleared? */
//         if ( cfglib_read_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT() == (signed char) 1 )
//         {   /* yes -> Reset AUTOPF_LAST_SYSTEM_TIME_SETTING. */
// /* # Note : In the case of Trinity, AUTOPF_LAST_SYSTEM_TIME_SETTING will continue even after the system is cleared.
//             Therefore, comment out the following.
// */
// //            if ( cfglib_write_AUTOPF_LAST_SYSTEM_TIME_SETTING(0, (struct last_timeval64) { .tv_sec = 0, .tv_usec = 0, }) ) { SYSCMMD_ABORT("AUTOPF_LAST_SYSTEM_TIME_SETTING reset failure."); } /* error -> System abort!! */

//             /* Reset BeLog writable. */
//              belog_settingslib_reset_belog_writable();

//             /* Reset AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT. */
//             if ( (_Bool)cfglib_write_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT(0) ) { SYSCMMD_ABORT("AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT reset failure."); } /* error -> System abort!! */
//         }
//     }
// ******************************************************************************************************************

    /* Main processing. */
    SysCmmMain();

    /***********************************/
    /* warning! This is not performed. */
    /***********************************/
    SYSCMMD_ABORT("Abnormal termination!"); /* error */
    return -1;
}

#endif /* C_SYSCMM_DAEMON */
/**
 * END OF FILE
 */
