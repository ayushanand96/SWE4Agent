/*
 * syscmm_time.c
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_TIME
#define C_SYSCMM_TIME

/**
 * include
 */
#include "../src/syscmm_time.h"
#include "../src/syscmm_thread_keepalive.h"

/**
 * @fn int is_timeval_valid( const struct timeval64 * p_timeval )
 * @brief  Is time of day valid?
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  p_timeval[in] : Time of day.
 * @return It's true in case of valid.
 */
static int is_timeval_valid( const struct timeval64 * p_timeval )
{
    /****start****/

    /* NULL check. */
    if ( p_timeval != NULL )
    {   /* OK -> Value check. */
        if (   (1)
            && (((long long) 0) <= ((long long) p_timeval->tv_sec))
            && ((((long long) 0) <= ((long long) p_timeval->tv_usec)) && (((long long) p_timeval->tv_usec) < ((long long) 1000000)))
        )
        {   /* OK -> Valid time. */
            return 1;
        }
    }
    return 0; /* Invalid time. */
}

/**
 * function
 */
/**
 * @fn int SysCmmTimeSet( SysCmmTimeSrcReq timeSrcReq, const struct timeval64 * pTimeVal, const struct timezone * pTimeZone )
 * @brief  Set time.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  timeSrcReq[in] : Request time notification source.
 * @param  pTimeVal[in] : Time of day. (Only when necessary)
 * @param  pTimeZone[in] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
#define LOCK() ((_syscmm_mutex_lock(&SysCmmTimeLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&SysCmmTimeLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static pthread_mutex_t SysCmmTimeLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
static SysCmmTimeSrc notifyTimeSrc = TIME_SRC_TYPE_NONE;
/*----------------------------------------------------------*/
// int SysCmmTimeSet( SysCmmTimeSrc timeSrc, const struct timeval * pTimeVal, const struct timezone * pTimeZone )
int SysCmmTimeSet( SysCmmTimeSrcReq timeSrcReq, const struct timeval64 * pTimeVal, const struct timezone * pTimeZone )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pTimeVal;
    (void) pTimeZone;

    /* An argument is checked. */
    if ( timeSrcReq >= TIME_SRC_REQ_TYPE_NUM ) { return -1; } /* error */

    LOCK(); /* ## LOCK ## */

    SysCmmTimeSrc currentTimeSrc = TIME_SRC_TYPE_NONE;
    switch (timeSrcReq)
    {
        case TIME_SRC_REQ_TYPE_SYS:
            currentTimeSrc = TIME_SRC_TYPE_SYS;
            break;
        case TIME_SRC_REQ_TYPE_USER_DEF:
        case TIME_SRC_REQ_TYPE_USER:
        case TIME_SRC_REQ_TYPE_USER_LOCAL:
        case TIME_SRC_REQ_TYPE_USER_GPS:
            currentTimeSrc = TIME_SRC_TYPE_USER;
            break;
        case TIME_SRC_REQ_TYPE_NUM:
            currentTimeSrc = TIME_SRC_TYPE_NUM;
            break;
        default:
            currentTimeSrc = TIME_SRC_TYPE_NONE;
            break;
    };

    /* Set time notification source. */
    notifyTimeSrc = currentTimeSrc;

    /* For update time, send keepalive to SYS. */
    SysCmmKeepAliveRequest();

    UNLOCK(); /* ## UNLOCK ## */
    return 0;
}

/**
 * @fn int SysCmmTimeGet( SysCmmTimeSrc * pTimeSrc, struct timeval * pTimeVal, struct timezone * pTimeZone )
 * @brief  Get time notification source.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  pTimeSrc[out] : Time notification source.
 * @param  pTimeVal[out] : Times of Day. (Only when necessary.)
 * @param  pTimeZone[out] : Time zone. (Only when necessary.)
 * @return It's 0 in case of success.
 */
int SysCmmTimeGet( SysCmmTimeSrc * pTimeSrc, struct timeval64 * pTimeVal, struct timezone * pTimeZone )
{
    int ret = -1;

    /****start****/

    /* An argument is checked. */
    if ( !pTimeSrc ) { return -1; } /* error */

    LOCK(); /* ## LOCK ## */

    /* Get Current time. */
    if ( (!pTimeVal && !pTimeZone) || (!gettimeofday(pTimeVal, pTimeZone)) )
    {   /* success -> Get time notification source. */
        (*pTimeSrc) = notifyTimeSrc;
        ret = 0;
    }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_TIME */
/**
 * END OF FILE
 */
