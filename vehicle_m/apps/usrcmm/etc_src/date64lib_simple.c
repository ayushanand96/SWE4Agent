/*
 * date64lib_simple.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_DATE64LIB_SIMPLE
#define C_DATE64LIB_SIMPLE

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include "date64lib.h"

/**
 * function
 */
/**
 * @fn int settimeofday64( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec, const struct timezone * p_timezone );
 * @brief  Set time of day. (Available only in 64-bit build)
 * @date   2025.08.26
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[in] : Time of day. (Seconds) (Required)
 * @param  p_timeval_tv_usec[in] : Time of day. (Microsecond) (Required)
 * @param  p_timezone[in] : Time zone. (Must be NULL)
 * @return It's 0 in case of success.
 */
int settimeofday64( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec, const struct timezone * p_timezone )
{
    int ret = -1;

    /****start****/

    /* Arguments is checked. */
    if ( (p_timeval_tv_sec != NULL) && (p_timeval_tv_usec != NULL) && (p_timezone == NULL) )
    {   /* Valid arguments. -> Set time of day. */
        struct timeval timeval = { .tv_sec = (time_t) (*p_timeval_tv_sec), .tv_usec = (suseconds_t) (*p_timeval_tv_usec), };
        if ( 0 == settimeofday(&timeval, NULL) )
        {   /* Success. */
            ret = 0;
        }
    }

    return ret;
}

/**
 * @fn int gettimeofday64( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec, struct timezone * p_timezone )
 * @brief  Get time of day. (Available only in 64-bit build)
 * @date   2025.08.26
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[out] : Time of day. (Seconds) (Required)
 * @param  p_timeval_tv_usec[out] : Time of day. (Microsecond) (Required)
 * @param  p_timezone[out] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int gettimeofday64( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec, struct timezone * p_timezone )
{
    int ret = -1;

    /****start****/

    /* Arguments is checked. */
    if ( (p_timeval_tv_sec != NULL) && (p_timeval_tv_usec != NULL) )
    {   /* Valid arguments. -> Get time of day. */
        struct timeval timeval = { .tv_sec = (time_t) 0, .tv_usec = (suseconds_t) 0, };
        if ( 0 == gettimeofday(&timeval, p_timezone) )
        {   /* Success. -> Store result. */
            (*p_timeval_tv_sec)  = timeval.tv_sec;
            (*p_timeval_tv_usec) = timeval.tv_usec;

            /* All was successful. */
            ret = 0;
        }
    }

    return ret;
}

#endif /* C_DATE64LIB_SIMPLE */
/**
 * END OF FILE
 */
