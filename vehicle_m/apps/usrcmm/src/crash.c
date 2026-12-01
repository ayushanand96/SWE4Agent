/*
 * crash.c
 *
 * Copyright (C) 2016 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_CRASH
#define C_CRASH

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#define LOG_TAG "SYSCMM_CRASH"
#include <log/log.h>
#include <cutils/properties.h>

/**
 * macro
 */
/**
 * @brief Log output.
 */
#define print_log(...) ALOGE(__VA_ARGS__)

/**
 * @brief System property.
 */
#define SYSTEM_PROPERTY_AUTOPF_CRASH_DELAY_US               ("persist.autopf_crash_delay_us")
#define SYSTEM_PROPERTY_AUTOPF_CRASH_DELAY_US_DEFAULT_VALUE ("60000000")

/**
 * @brief Crash delay.
 */
#define crash_delay(_property_name, _property_default_value)                   \
({                                                                             \
    int    __usec                   = 0;                                       \
    char * __property_name          = (char *) (_property_name);               \
    char * __property_default_value = (char *) (_property_default_value);      \
    char   __property_value[PROPERTY_VALUE_MAX];                               \
                                                                               \
    /* Get crash delay time. */                                                \
    memset(__property_value, 0x00, sizeof(__property_value));                  \
    property_get(__property_name, __property_value, __property_default_value); \
    __usec = (int) strtoul(__property_value, NULL, 0);                         \
                                                                               \
    if ( __usec > 0 )                                                          \
    {   /* Crash delay. */                                                     \
        print_log("Crash after %d us.\n", __usec);                             \
        while ( usleep((useconds_t) __usec) && errno == EINTR ) {};            \
    }                                                                          \
    else if ( __usec < 0 )                                                     \
    {   /* Do not crash. */                                                    \
        print_log("Do not crash.\n");                                          \
        while (1) { sleep(10000); }                                            \
    }                                                                          \
    (0);                                                                       \
})

/**
 * function
 */
/**
 * @fn int main( int argc, const char * argv[] )
 * @brief  Main function.
 * @date   2016.07.29
 * @author Kenji Masuda
 * @param  argc[in] : Command-line argument.
 * @param  argv[in] : The number of command-line arguments.
 * @return 0
 */
int main( int argc, const char * argv[] )
{
    useconds_t usec = 0; /* Interval time */

    /****start****/

    /* Interval time set. */
    if ( argc >= 2 ) { usec = (useconds_t) strtoul(argv[1], NULL, 0); }

    /* Crash delay. */
    crash_delay(SYSTEM_PROPERTY_AUTOPF_CRASH_DELAY_US, ((argc >= 3) ? argv[2] : SYSTEM_PROPERTY_AUTOPF_CRASH_DELAY_US_DEFAULT_VALUE));

    /* Crash start. */
    print_log("Crash start. (Interval time is %d us.)\n", ((int) usec));

    while ( 1 )
    {
        system("sdc 0 normal crash"); /* System crash. */
        system("sdc 0 normal response NG 3"); /* Response reception. (NG:3) */
        if ( usec ) { usleep(usec); } /* I wait a moment. */
    }

    /***********************************/
    /* warning! This is not performed. */
    /***********************************/
    return 0;
}

#endif /* C_CRASH */
/**
 * END OF FILE
 */
