/*
 * sham_reboot.c
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SHAM_REBOOT
#define C_SHAM_REBOOT

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <cutils/properties.h>
#include <cutils/android_reboot.h>
#include "sham_reboot_common.h"

/**
 * macro
 */
/**
 * @brief Log output.
 */
#define SHAM_REBOOT_DEBUG_MODE /* SHAM_REBOOT_DEBUG_MODE ON/OFF */
#ifdef SHAM_REBOOT_DEBUG_MODE
#include <syslogh/sysloghlib.h>
#define print_log(...) (sysloghlib_write(SYSLOGH_SYSCMM_HISTORY, 0, __VA_ARGS__))
#else /* SHAM_REBOOT_DEBUG_MODE */
#define print_log(...)
#endif /* SHAM_REBOOT_DEBUG_MODE */

/**
 * @brief Sham reboot delay.
 */
/*----------------------------------------------------------*/
#define sham_reboot_delay_shutdown() (_sham_reboot_delay("persist.autopf_sham_reboot_dly1", "1"))
#define sham_reboot_delay_force_shutdown() (_sham_reboot_delay("persist.autopf_sham_reboot_dly2", "30"))
/*----------------------------------------------------------*/
#define _sham_reboot_delay(_property_name, _property_default_value)                   \
({                                                                                    \
    unsigned int __wait_s = 0;                                                        \
    const char * __property_name = (const char *) (_property_name);                   \
    const char * __property_default_value = (const char *) (_property_default_value); \
    char __property_value[PROPERTY_VALUE_MAX] = "0";                                  \
    memset(__property_value, 0x00, sizeof(__property_value));                         \
    property_get(__property_name, __property_value, __property_default_value);        \
    __wait_s = (unsigned int) strtoul(__property_value, NULL, 0);                     \
    while ( __wait_s ) { __wait_s = sleep(__wait_s); }                                \
    (0);                                                                              \
})
/*----------------------------------------------------------*/

/**
 * function
 */
/**
 * @fn void sham_reboot( void )
 * @brief  Sham reboot.
 * @date   2017.02.21
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
static void sham_reboot( void )
{
    char property_value[PROPERTY_VALUE_MAX] = SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DEFAULT_VALUE;

    /****start****/

    /* Get sham reboot mode. */
    memset(property_value, 0x00, sizeof(property_value));
    property_get(SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE, property_value, SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DEFAULT_VALUE);
    print_log("Sham reboot. (Mode is \"%s\")", property_value);

    /* Sham reboot disabled? */
    if ( !strcmp(property_value, SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DISABLE_VALUE) ) { return; } /* yes -> Do nothing. */

    /* Processing is branched according to sham reboot mode. */
    if ( 0 ) {}
    else if ( !strcmp(property_value, SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_WARM_VALUE) )
    {   /* System reset. (warm) */
        (void) system("sdc 0 normal adb_port_ctrl_disconnect");
        (void) sham_reboot_delay_shutdown(); /* Sham reboot delay. */
        (void) system("sdc 0 normal reset warm sham_reboot");
    }
    else if ( !strcmp(property_value, SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_COLD_VALUE) )
    {   /* System reset. (cold) */
        (void) system("sdc 0 normal adb_port_ctrl_disconnect");
        (void) sham_reboot_delay_shutdown(); /* Sham reboot delay. */
        (void) system("sdc 0 normal reset cold sham_reboot");
    }
    else
    {   /* Shutdown. */
        (void) system("sdc 0 normal adb_port_ctrl_disconnect");
        (void) sham_reboot_delay_shutdown(); /* Sham reboot delay. */
        (void) property_set(ANDROID_RB_PROPERTY, "shutdown");
    }

    while ( 1 )
    {   /* Sham reboot delay. */
        (void) sham_reboot_delay_force_shutdown();

        /* Shutdown. (It should not be executed!!) */
        print_log("Sham reboot. (Force shutdown)");
        (void) property_set(ANDROID_RB_PROPERTY, "shutdown");
    }

    /***********************************/
    /* warning! This is not performed. */
    /***********************************/
    return;
}

/**
 * @fn int main( int argc, const char * argv[] )
 * @brief  Main function.
 * @date   2017.02.21
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return Always 0.
 */
int main( int argc, const char * argv[] )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) argc;
    (void) argv;

    /* Sham reboot. */
    (void) sham_reboot();

    return 0;
}

#endif /* C_SHAM_REBOOT */
/**
 * END OF FILE
 */
