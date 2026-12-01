/*
 * cfglib_for_syscmmd_api.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_CFGLIB_FOR_SYSCMMD_API
#define C_CFGLIB_FOR_SYSCMMD_API

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <cfg/cfglib.h>
#include "wrapper_cfglib.h" /* Instead of cfg/cfglib.h. */
#include "config.h"
#include "debug.h"
#include "cfglib_for_syscmmd_api.h"

/**
 * function
 */
/**
 * @fn long long cfglib_read_for_syscmmd( unsigned short id )
 * @brief  From Non-volatile memory to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  id[in] : The value of this id is read.
 * @return Read value. (In the case of failure it is -1)
 */
static long long cfglib_read_for_syscmmd( unsigned short id )
{
    unsigned char value_string[16] = "";
    long long     value            = -1LL;

    /****start****/

    /* First, it's filled with 0. */
    memset(value_string, 0x00, sizeof(value_string));

    /* From Non-volatile memory to reading. */
    if ( !(_Bool)cfglib_read(id, (sizeof(value_string) - ((size_t) 1)), value_string) )
    {   /* success -> Convert a string to a value. */
        long long value_tmp = strtoll((const char *) value_string, NULL, 0);
        if ( (0x0000000000000000LL <= value_tmp) && (value_tmp <= 0x00000000FFFFFFFFLL) )
        {   /* success */
            value = value_tmp;
        }
    }
    return value;
}

/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_VUP_MODE( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_VUP_MODE) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_VUP_MODE( void )
{
    long long value = -1LL;

    /****start****/

    /* From Non-volatile memory (AUTOPF_OTA_SYS_VUP_MODE) to reading. */
    value = cfglib_read_for_syscmmd(AUTOPF_OTA_SYS_VUP_MODE);

    return (signed char) ((0LL <= value && value <= 127LL) ? value : -1LL);
}

/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_RESET_STATE( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_RESET_STATE) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_RESET_STATE( void )
{
    long long value = -1LL;

    /****start****/

    /* From Non-volatile memory (AUTOPF_OTA_SYS_RESET_STATE) to reading. */
    value = cfglib_read_for_syscmmd(AUTOPF_OTA_SYS_RESET_STATE);

    return (signed char) ((0LL <= value && value <= 127LL) ? value : -1LL);
}

/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_WAKEUP( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_ACCOFF_WAKEUP) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_WAKEUP( void )
{
    long long value = -1LL;

    /****start****/

    /* From Non-volatile memory (AUTOPF_OTA_SYS_ACCOFF_WAKEUP) to reading. */
    value = cfglib_read_for_syscmmd(AUTOPF_OTA_SYS_ACCOFF_WAKEUP);

    return (signed char) ((0LL <= value && value <= 127LL) ? value : -1LL);
}

/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_CONTINUE( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_ACCOFF_CONTINUE) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_CONTINUE( void )
{
    long long value = -1LL;

    /****start****/

    /* From Non-volatile memory (AUTOPF_OTA_SYS_ACCOFF_CONTINUE) to reading. */
    value = cfglib_read_for_syscmmd(AUTOPF_OTA_SYS_ACCOFF_CONTINUE);

    return (signed char) ((0LL <= value && value <= 127LL) ? value : -1LL);
}

/**
 * @fn int cfglib_read_AUTOPF_LAST_SYSTEM_TIME_SETTING( unsigned char * p_timetype, struct last_timeval64 * p_timeval )
 * @brief  From Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING) to reading.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  p_timetype[out] : Time type.
 * @param  p_timeval[out] : Time of day.
 * @return It's 0 in case of success.
 */
int cfglib_read_AUTOPF_LAST_SYSTEM_TIME_SETTING( unsigned char * p_timetype, struct last_timeval64 * p_timeval )
{
    unsigned char value_string[64] = "";

    /****start****/

    /* First, it's filled with 0. */
    memset(value_string, 0x00, sizeof(value_string));

    /* From Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING) to reading. */
    if ( !(_Bool)cfglib_read(AUTOPF_LAST_SYSTEM_TIME_SETTING, (sizeof(value_string) - ((size_t) 1)), value_string) )
    {   /* success -> Parse Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING). */
        int done = 0;
        do
        {
            const char * delim = ",";
            char *       save  = NULL;
            char *       ptr   = NULL;

            /* Get time type. */
            if ( (ptr = strtok_r((char *) value_string, delim, &save)) != NULL )
            {   /* success */
                if ( p_timetype != NULL ) { (*p_timetype) = (unsigned char) strtoll((const char *) ptr, NULL, 0); }
            }
            else { break; } /* error */

            /* Get time of day. (Seconds) */
            if ( (ptr = strtok_r(NULL, delim, &save)) != NULL )
            {   /* success */
                if ( p_timeval != NULL ) { p_timeval->tv_sec = strtoll((const char *) ptr, NULL, 0); }
            }
            else { break; } /* error */

            /* Get time of day. (Microsecond) */
            if ( (ptr = strtok_r(NULL, delim, &save)) != NULL )
            {   /* success */
                if ( p_timeval != NULL ) { p_timeval->tv_usec = strtoll((const char *) ptr, NULL, 0); }
            }
            else { break; } /* error */

            /* Done. */
            done = 1;
        } while ( 0 );

        /* Done? */
        if ( !done )
        {   /* Not done. -> Clear parameters. */
            if ( p_timetype != NULL ) { (*p_timetype) = (unsigned char) 0; }
            if ( p_timeval != NULL ) { p_timeval->tv_sec = 0; p_timeval->tv_usec = 0; }
        }
        return 0; /* success */
    }
    return -1; /* error */
}

/**
 * @fn signed char cfglib_read_AUTOPF_VEHICLE_SECURITY_STATUS( void )
 * @brief  From Non-volatile memory (AUTOPF_VEHICLE_SECURITY_STATUS) to reading.
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_VEHICLE_SECURITY_STATUS( void )
{
    long long value = -1LL;

    /****start****/

    /* From Non-volatile memory (AUTOPF_VEHICLE_SECURITY_STATUS) to reading. */
    value = cfglib_read_for_syscmmd(AUTOPF_VEHICLE_SECURITY_STATUS);

    return (signed char) ((0LL <= value && value <= 127LL) ? value : -1LL);
}

/**
 * @fn signed char cfglib_read_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( void )
 * @brief  From Non-volatile memory (AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT) to reading.
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( void )
{
    long long value = -1LL;

    /****start****/

    /* From Non-volatile memory (AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT) to reading. */
    value = cfglib_read_for_syscmmd(AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT);

    return (signed char) ((0LL <= value && value <= 127LL) ? value : -1LL);
}

/**
 * @fn int cfglib_write_AUTOPF_LAST_SYSTEM_TIME_SETTING( const unsigned char timetype, const struct last_timeval64 timeval )
 * @brief  Write to Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING).
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  timetype[in] : Time type.
 * @param  timeval[in] : Time of day.
 * @return It's 0 in case of success.
 */
int cfglib_write_AUTOPF_LAST_SYSTEM_TIME_SETTING( const unsigned char timetype, const struct last_timeval64 timeval )
{
    unsigned char value_string[64] = "";
    const char *  delim            = ",";
    int           sn               = -1;
    int           retry            = 5;

    /****start****/

    /* Create value string. */
    sn = snprintf((char *) value_string, sizeof(value_string), "%ld%s%lld%s%lld%s"
        , (long) timetype, delim /* Time type. */
        , (long long) timeval.tv_sec, delim /* Time of day. (Seconds) */
        , (long long) timeval.tv_usec, delim /* Time of day. (Microsecond) */
    );
    if ( (0 <= sn) && (sn < (int) sizeof(value_string)) )
    {   /* success -> Write to Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING). */
retry_write :
        if ( !(_Bool)cfglib_write(AUTOPF_LAST_SYSTEM_TIME_SETTING, (strlen((const char *) value_string) + ((size_t) 1)), value_string) )
        {   /* success */
            return 0;
        }
        if ( retry-- > 0 )
        {   /* Retry. */
            usleep((useconds_t) (100 * 1000));
            goto retry_write;
        }
    }
    return -1; /* error */
}

/**
 * @fn int cfglib_write_AUTOPF_VEHICLE_ANTITHEFT_STATUS( const signed char value )
 * @brief  Write to Non-volatile memory (AUTOPF_VEHICLE_ANTITHEFT_STATUS).
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  value[in] : Write value. (Always 0 or more)
 * @return It's 0 in case of success.
 */
int cfglib_write_AUTOPF_VEHICLE_ANTITHEFT_STATUS( const signed char value )
{
    unsigned char value_string[4] = "";
    int           sn              = -1;
    int           retry           = 5;

    /****start****/

    /* Arguments is checked. */
    if ( value < ((signed char) 0) ) { return -1; } /* Invalid arguments. */

    /* Create value string. */
    sn = snprintf((char *) value_string, sizeof(value_string), "%d", (int) value);
    if ( (0 <= sn) && (sn < (int) sizeof(value_string)) )
    {   /* success -> Write to Non-volatile memory (AUTOPF_VEHICLE_ANTITHEFT_STATUS). */
retry_write :
        if ( !(_Bool)cfglib_write(AUTOPF_VEHICLE_ANTITHEFT_STATUS, (strlen((const char *) value_string) + ((size_t) 1)), value_string) )
        {   /* success */
            return 0;
        }
        if ( retry-- > 0 )
        {   /* Retry. */
            usleep((useconds_t) (100 * 1000));
            goto retry_write;
        }
    }
    return -1; /* error */
}

/**
 * @fn int cfglib_write_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( const signed char value )
 * @brief  Write to Non-volatile memory (AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT).
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  value[in] : Write value. (Always 0 or more)
 * @return It's 0 in case of success.
 */
int cfglib_write_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( const signed char value )
{
    unsigned char value_string[4] = "";
    int           sn              = -1;
    int           retry           = 5;

    /****start****/

    /* Arguments is checked. */
    if ( value < ((signed char) 0) ) { return -1; } /* Invalid arguments. */

    /* Create value string. */
    sn = snprintf((char *) value_string, sizeof(value_string), "%d", (int) value);
    if ( (0 <= sn) && (sn < (int) sizeof(value_string)) )
    {   /* success -> Write to Non-volatile memory (AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT). */
retry_write :
        if ( !(_Bool)cfglib_write(AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT, (strlen((const char *) value_string) + ((size_t) 1)), value_string) )
        {   /* success */
            return 0;
        }
        if ( retry-- > 0 )
        {   /* Retry. */
            usleep((useconds_t) (100 * 1000));
            goto retry_write;
        }
    }
    return -1; /* error */
}

/* ## When the non-volatile memory ID added, add the processing here. */
#endif /* C_CFGLIB_FOR_SYSCMMD_API */
/**
 * END OF FILE
 */
