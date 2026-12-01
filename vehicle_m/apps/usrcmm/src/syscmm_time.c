/*
 * syscmm_time.c
 *
 * Copyright(c) 2019 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_TIME
#define C_SYSCMM_TIME

/**
 * include
 */
#include "syscmm_time.h"
#include "syscmm_thread_keepalive.h"
#ifdef LINUX_TEST
#else /* LINUX_TEST */
#include <cutils/properties.h>
#include <date64lib.h>
#endif /* LINUX_TEST */

/**
 * macro
 */
/**
 * @brief System property.
 */
#define SYSTEM_PROPERTY_NAVI_TIME_SRC_NAME             ("vendor.com.panasonic.autopf_time_source")
#define SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_NONE       ("0") /* None */
#define SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_SYS        ("1") /* RTC (SYSuCOM) */
#define SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_USER       ("2") /* RTC (SoC) */
#define SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_USER_LOCAL ("3") /* RTC (SoC:Local time) */
#define SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_USER_GPS   ("4") /* RTC (SoC:GPS) */

/**
 * @brief Time type.
 */
#define TIME_TYPE_NONE       ((unsigned char) 0) /* None */
#define TIME_TYPE_USER_LOCAL ((unsigned char) 1) /* RTC (SoC:Local time) */
#define TIME_TYPE_USER_GPS   ((unsigned char) 2) /* RTC (SoC:GPS) */
#define TIME_TYPE_USER_MAX   (TIME_TYPE_USER_GPS)

/**
 * global variable
 */
/**
 * @name e_time_src_state_type g_time_src_state
 * @brief  Time notification source state.
 * @date   2019.06.24
 * @author Kenji Masuda
 */
/*----------------------------------------------------------*/
typedef enum _e_time_src_state_type
{
    TIME_SRC_STATE_TYPE_NONE = 0,   /* None */
    TIME_SRC_STATE_TYPE_SYS,        /* RTC (SYSuCOM) */
    TIME_SRC_STATE_TYPE_SYS_INVAL,  /* RTC (SYSuCOM:Invalid time) */
    TIME_SRC_STATE_TYPE_USER_DEF,   /* RTC (SoC:Default time) */
    TIME_SRC_STATE_TYPE_USER,       /* RTC (SoC) */
    TIME_SRC_STATE_TYPE_USER_LOCAL, /* RTC (SoC:Local time) */
    TIME_SRC_STATE_TYPE_USER_GPS,   /* RTC (SoC:GPS) */
    TIME_SRC_STATE_TYPE_NUM,
} e_time_src_state_type;
/*----------------------------------------------------------*/
#define time_src_state_type_to_string(_type)                                       \
({                                                                                 \
    const char * __string = "???";                                                 \
    switch ( (_type) )                                                             \
    {                                                                              \
    case TIME_SRC_STATE_TYPE_NONE :       __string = "None";                break; \
    case TIME_SRC_STATE_TYPE_SYS :        __string = "SYSuCOM";             break; \
    case TIME_SRC_STATE_TYPE_SYS_INVAL :  __string = "SYSuCOM_InvalidTime"; break; \
    case TIME_SRC_STATE_TYPE_USER_DEF :   __string = "SoC_DefaultTime";     break; \
    case TIME_SRC_STATE_TYPE_USER :       __string = "SoC";                 break; \
    case TIME_SRC_STATE_TYPE_USER_LOCAL : __string = "SoC_LocalTime";       break; \
    case TIME_SRC_STATE_TYPE_USER_GPS :   __string = "SoC_GPS";             break; \
    default :                                                                      \
        /* NOP */                                                                  \
        break;                                                                     \
    }                                                                              \
    (__string);                                                                    \
})
/*----------------------------------------------------------*/
static e_time_src_state_type g_time_src_state = TIME_SRC_STATE_TYPE_NONE; /* Time notification source state. */
#define set_time_src_state(_time_src_state) (g_time_src_state = ((e_time_src_state_type) (_time_src_state))) /* Set time notification source state. */
#define get_time_src_state() (g_time_src_state) /* Get time notification source state. */
/*----------------------------------------------------------*/
static pthread_mutex_t g_time_src_state_lock = PTHREAD_MUTEX_INITIALIZER; /* Lock for time notification source state. */
#define LOCK() ((_syscmm_mutex_lock(&g_time_src_state_lock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&g_time_src_state_lock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
#define get_time_src() /* Get time notification source. */                                               \
({                                                                                                       \
    e_time_src_state_type __time_src_state = get_time_src_state(); /* Time notification source state. */ \
    e_time_src_type       __time_src       = TIME_SRC_TYPE_NUM; /* Time notification source. */          \
    switch ( __time_src_state )                                                                          \
    {                                                                                                    \
    case TIME_SRC_STATE_TYPE_NONE :       __time_src = TIME_SRC_TYPE_NONE; break;                        \
    case TIME_SRC_STATE_TYPE_SYS :        /* Intentionally continue. */                                  \
    case TIME_SRC_STATE_TYPE_SYS_INVAL :  __time_src = TIME_SRC_TYPE_SYS;  break;                        \
    case TIME_SRC_STATE_TYPE_USER_DEF :   /* Intentionally continue. */                                  \
    case TIME_SRC_STATE_TYPE_USER :       /* Intentionally continue. */                                  \
    case TIME_SRC_STATE_TYPE_USER_LOCAL : /* Intentionally continue. */                                  \
    case TIME_SRC_STATE_TYPE_USER_GPS :   __time_src = TIME_SRC_TYPE_USER; break;                        \
    default :                                                                                            \
        SYSCMMD_ABORT("Get time notification source failed"); /* System abort!! */                       \
        break;                                                                                           \
    }                                                                                                    \
    (__time_src);                                                                                        \
})
/*----------------------------------------------------------*/

/**
 * function
 */
/**
 * @fn int wrap_settimeofday( const struct timeval64 * p_timeval, const struct timezone * p_timezone )
 * @brief  Call settimeofday().
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  p_timeval[in] : Time of day. (Only when necessary)
 * @param  p_timezone[in] : Time zone. (Only when necessary.)
 * @return It's 0 in case of success.
 */
static int wrap_settimeofday( const struct timeval64 * p_timeval, const struct timezone * p_timezone )
{
    int ret = -1;

    /****start****/

    /* Call settimeofday(). */
#ifdef LINUX_TEST
    if ( 1 )
#else /* LINUX_TEST */
    if ( (p_timeval == NULL && p_timezone == NULL) || (!(_Bool)settimeofday64(((p_timeval != NULL) ? &p_timeval->tv_sec : NULL), ((p_timeval != NULL) ? &p_timeval->tv_usec : NULL), p_timezone)) )
#endif /* LINUX_TEST */
    {   /* success */
        ret = 0;
    }
    return ret;
}

/**
 * @fn int wrap_gettimeofday( struct timeval64 * p_timeval, struct timezone * p_timezone )
 * @brief  Call gettimeofday().
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  p_timeval[in] : Time of day. (Only when necessary)
 * @param  p_timezone[in] : Time zone. (Only when necessary.)
 * @return It's 0 in case of success.
 */
static int wrap_gettimeofday( struct timeval64 * p_timeval, struct timezone * p_timezone )
{
    int ret = -1;

    /****start****/

    /* Call gettimeofday(). */
#ifdef LINUX_TEST
    if ( 1 )
#else /* LINUX_TEST */
    if ( (p_timeval == NULL && p_timezone == NULL) || (!(_Bool)gettimeofday64(((p_timeval != NULL) ? &p_timeval->tv_sec : NULL), ((p_timeval != NULL) ? &p_timeval->tv_usec : NULL), p_timezone)) )
#endif /* LINUX_TEST */
    {   /* success */
        ret = 0;
    }
    return ret;
}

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
 * @fn int is_timeval_after( const struct timeval64 timeval_a, const struct timeval64 timeval_b )
 * @brief  Is "timeval_a" greater than or equal to "timeval_b"?
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  timeval_a[in] : Time of day.
 * @param  timeval_b[in] : Time of day.
 * @return It's true in case of "timeval_a >= timeval_b".
 */
static int is_timeval_after( const struct timeval64 timeval_a, const struct timeval64 timeval_b )
{
    /****start****/

    /* Compare time of day. */
    if (   (0)
        || (((long long) timeval_a.tv_sec) > ((long long) timeval_b.tv_sec))
        || ((((long long) timeval_a.tv_sec) == ((long long) timeval_b.tv_sec)) && (((long long) timeval_a.tv_usec) >= ((long long) timeval_b.tv_usec)))
    )
    {   /* "timeval_a >= timeval_b" is confirmed. */
        return 1;
    }
    return 0;
}

/**
 * @fn void set_navi_time_src( const e_time_src_state_type time_src_state )
 * @brief  Set time notification source for navi.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  time_src_state[in] : Time notification source state.
 * @return -
 */
static void set_navi_time_src( const e_time_src_state_type time_src_state )
{
    const char * navi_time_src_value_string = SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_NONE;

    /****start****/

    /* Select time notification source for navi. */
    switch ( time_src_state )
    {
    case TIME_SRC_STATE_TYPE_NONE :
        SYSCMMD_ABORT("Select time notification source for navi failed (None)"); /* System abort!! */
        break;
    case TIME_SRC_STATE_TYPE_SYS :        navi_time_src_value_string = SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_SYS;        break;
    case TIME_SRC_STATE_TYPE_SYS_INVAL :  navi_time_src_value_string = SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_NONE;       break;
    case TIME_SRC_STATE_TYPE_USER_DEF :   navi_time_src_value_string = SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_NONE;       break;
    case TIME_SRC_STATE_TYPE_USER :       navi_time_src_value_string = SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_USER;       break;
    case TIME_SRC_STATE_TYPE_USER_LOCAL : navi_time_src_value_string = SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_USER_LOCAL; break;
    case TIME_SRC_STATE_TYPE_USER_GPS :   navi_time_src_value_string = SYSTEM_PROPERTY_NAVI_TIME_SRC_VALUE_USER_GPS;   break;
    default :
        SYSCMMD_ABORT("Select time notification source for navi failed"); /* System abort!! */
        break;
    }

    /* Call property_set(). */
#ifdef LINUX_TEST
    if ( 0 )
#else /* LINUX_TEST */
    if ( property_set(SYSTEM_PROPERTY_NAVI_TIME_SRC_NAME, navi_time_src_value_string) )
#endif /* LINUX_TEST */
    {   /* System abort!! */
        SYSCMMD_ABORT("Set time notification source for navi failed");
    }
    return;
}

/**
 * @fn void set_last_time_impl( const unsigned char timetype, const struct timeval64 timeval )
 * @brief  Set last time.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  timetype[in] : Time type.
 * @param  timeval[in] : Time of day.
 * @return -
 */
static void set_last_time_impl( const unsigned char timetype, const struct timeval64 timeval )
{
    struct last_timeval64 last_timeval = { .tv_sec = timeval.tv_sec, .tv_usec = timeval.tv_usec, }; /* Time of day. (Temporary) */

    /****start****/

    /* Write to Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING). */
    if ( (_Bool)cfglib_write_AUTOPF_LAST_SYSTEM_TIME_SETTING(timetype, last_timeval) ) { SYSCMMD_ABORT("Set last time failed"); } /* System abort!! */
    return;
}

/**
 * @fn void set_last_time( const e_time_src_state_type time_src_state, const struct timeval64 * p_timeval )
 * @brief  Set last time.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  time_src_state[in] : Time notification source state.
 * @param  p_timeval[in] : Time of day.
 * @return -
 */
static void set_last_time( const e_time_src_state_type time_src_state, const struct timeval64 * p_timeval )
{
    const struct timeval64 timeval_zero = { .tv_sec = 0, .tv_usec = 0, }; /* Time of day. (Reset) */

    /****start****/

    /* Set last time. */
    switch ( time_src_state )
    {
    case TIME_SRC_STATE_TYPE_NONE :
        SYSCMMD_ABORT("Set last time failed (None)"); /* System abort!! */
        break;
    case TIME_SRC_STATE_TYPE_SYS :
        if ( p_timeval != NULL ) { set_last_time_impl(TIME_TYPE_USER_GPS, *p_timeval); } /* Set last time. */
        else { SYSCMMD_ABORT("Set last time failed (SYSuCOM)"); } /* System abort!! */
        break;
    case TIME_SRC_STATE_TYPE_SYS_INVAL :
        set_last_time_impl(TIME_TYPE_NONE, timeval_zero); /* Reset last time. */
        break;
    case TIME_SRC_STATE_TYPE_USER_DEF :
        set_last_time_impl(TIME_TYPE_NONE, timeval_zero); /* Reset last time. */
        break;
    case TIME_SRC_STATE_TYPE_USER :
        /* NOP */
        break;
    case TIME_SRC_STATE_TYPE_USER_LOCAL :
        if ( p_timeval != NULL ) { set_last_time_impl(TIME_TYPE_USER_LOCAL, *p_timeval); } /* Set last time. */
        else { SYSCMMD_ABORT("Set last time failed (SoC_LocalTime)"); } /* System abort!! */
        break;
    case TIME_SRC_STATE_TYPE_USER_GPS :
        if ( p_timeval != NULL ) { set_last_time_impl(TIME_TYPE_USER_GPS, *p_timeval); } /* Set last time. */
        else { SYSCMMD_ABORT("Set last time failed (SoC_GPS)"); } /* System abort!! */
        break;
    default :
        SYSCMMD_ABORT("Set last time failed (Unknwon)"); /* System abort!! */
        break;
    }
    return;
}

/**
 * @fn void get_last_time( unsigned char * p_timetype, struct timeval64 * p_timeval )
 * @brief  Get last time.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  p_timetype[out] : Time type. (Only when necessary)
 * @param  p_timeval[out] : Time of day. (Only when necessary)
 * @return -
 */
static void get_last_time( unsigned char * p_timetype, struct timeval64 * p_timeval )
{
    unsigned char         timetype     = TIME_TYPE_NONE; /* Time type. (Temporary) */
    struct last_timeval64 last_timeval = { .tv_sec = 0, .tv_usec = 0, }; /* Time of day. (Temporary) */

    /****start****/

    /* From Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING) to reading. */
    if ( !(_Bool)cfglib_read_AUTOPF_LAST_SYSTEM_TIME_SETTING(&timetype, &last_timeval) )
    {   /* success */
        if ( p_timetype != NULL ) { (*p_timetype) = timetype; } /* Get time type. */
        if ( p_timeval != NULL ) { p_timeval->tv_sec = last_timeval.tv_sec; p_timeval->tv_usec = last_timeval.tv_usec; } /* Get time of day. */
    }
    else { SYSCMMD_ABORT("Get last time failed"); } /* System abort!! */
    return;
}

/**
 * @fn int get_last_time2( unsigned char * p_timetype, struct timeval64 * p_timeval )
 * @brief  Get last time.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timetype[out] : Time type.
 * @param  p_timeval[out] : Time of day.
 * @return It's 0 in case of success. (It's 1 in case of replace last time)
 */
static
int get_last_time2( unsigned char * p_timetype, struct timeval64 * p_timeval )
{
    int ret = 0;

    /****start****/

    /* NULL check. */
    if ( (p_timetype != NULL) && (p_timeval != NULL) )
    {   /* OK -> Get last time. */
        get_last_time(p_timetype, p_timeval);

        /* Is last time valid? */
        if ( ((*p_timetype) > TIME_TYPE_USER_MAX) || (!is_timeval_valid(p_timeval)) )
        {   /* no -> Replace last time. */
            (*p_timetype)      = TIME_TYPE_NONE;
            p_timeval->tv_sec  = 0;
            p_timeval->tv_usec = 0;

            /* Return value modified. */
            ret = 1;
        }
    }
    else
    {   /* NG -> System abort!! */
        SYSCMMD_ABORT("Invalid call get_last_time2");
    }
    return ret;
}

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
int SysCmmTimeSet( SysCmmTimeSrcReq timeSrcReq, const struct timeval64 * pTimeVal, const struct timezone * pTimeZone )
{
    int                   isSuccessful     = 0;
    e_time_src_state_type timeSrcState     = TIME_SRC_STATE_TYPE_NUM; /* Time notification source state. (Current) */
    e_time_src_state_type timeSrcStateNext = TIME_SRC_STATE_TYPE_NUM; /* Time notification source state. (Next) */
    unsigned char         lastTimeType     = TIME_TYPE_NONE; /* Last time type. */
    struct timeval64      lastTimeVal      = { .tv_sec = 0, .tv_usec = 0, }; /* Last time of day. */
    struct timeval64      timeVal          = { .tv_sec = 0, .tv_usec = 0, }; /* Time of day. (Current) */
//    struct timezone       timeZone         = { .tz_minuteswest = 0, .tz_dsttime = 0, }; /* Time zone. (Current) */
    int32_t               naviTimeSrc      = (int32_t) 0; /* Time notification source for navi. (Current) */
    int                   isLastTimeValid  = 0; /* Is last time valid? */

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pTimeZone;

    LOCK(); /* ## LOCK ## */

    /* Get time notification source for navi. */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
    naviTimeSrc = property_get_int32(SYSTEM_PROPERTY_NAVI_TIME_SRC_NAME , (int32_t) 0);
#endif /* LINUX_TEST */

    /* Call gettimeofday(). */
//    (void) wrap_gettimeofday(&timeVal, &timeZone);
    (void) wrap_gettimeofday(&timeVal, NULL);

    /* Get time notification source state. */
    timeSrcState = get_time_src_state();

    /* Is time of day valid? */
    if ( !is_timeval_valid(pTimeVal) ) { pTimeVal = NULL; } /* no -> Replace time of day. */

    /* Get last time. */
    isLastTimeValid = (get_last_time2(&lastTimeType, &lastTimeVal) ? 0 : 1);

    /* Select next time notification source state. */
    if ( 0 ) {}
    else if ( (timeSrcReq == TIME_SRC_REQ_TYPE_SYS) && (pTimeVal != NULL) )
    {   /* RTC (SYSuCOM) */
        if ( timeSrcState == TIME_SRC_STATE_TYPE_NONE )
        {
            if ( 0 ) {}
            else if ( lastTimeType == TIME_TYPE_NONE )       { timeSrcStateNext = TIME_SRC_STATE_TYPE_SYS_INVAL; }
            else if ( lastTimeType == TIME_TYPE_USER_LOCAL ) { timeSrcStateNext = is_timeval_after(*pTimeVal, lastTimeVal) ? TIME_SRC_STATE_TYPE_USER_LOCAL : TIME_SRC_STATE_TYPE_SYS_INVAL; }
            else if ( lastTimeType == TIME_TYPE_USER_GPS )   { timeSrcStateNext = is_timeval_after(*pTimeVal, lastTimeVal) ? TIME_SRC_STATE_TYPE_SYS : TIME_SRC_STATE_TYPE_SYS_INVAL; }
            else { /* Do nothing. */ }
        }
    }
    else if ( (timeSrcReq == TIME_SRC_REQ_TYPE_USER_DEF) && (pTimeVal != NULL) )
    {   /* RTC (SoC:Default time) */
        timeSrcStateNext = TIME_SRC_STATE_TYPE_USER_DEF;
    }
    else if ( timeSrcReq == TIME_SRC_REQ_TYPE_USER )
    {   /* RTC (SoC) */
        if ( timeSrcState == TIME_SRC_STATE_TYPE_USER_GPS ) { timeSrcStateNext = TIME_SRC_STATE_TYPE_USER; }
    }
    else if ( (timeSrcReq == TIME_SRC_REQ_TYPE_USER_LOCAL) && (pTimeVal != NULL) )
    {   /* RTC (SoC:Local time) */
        timeSrcStateNext = TIME_SRC_STATE_TYPE_USER_LOCAL;
    }
    else if ( (timeSrcReq == TIME_SRC_REQ_TYPE_USER_GPS) && (pTimeVal != NULL) )
    {   /* RTC (SoC:GPS) */
        timeSrcStateNext = TIME_SRC_STATE_TYPE_USER_GPS;
    }
    else { SYSCMMD_ABORT("Select next time notification source state failed"); } /* System abort!! */

    /* State transition? */
    if ( timeSrcStateNext == TIME_SRC_STATE_TYPE_NUM ) { goto done; } /* no -> Done. */

    /*************/
    /* Set time. */
    /*************/

    /* Call settimeofday(). */
    if ( (_Bool)wrap_settimeofday(pTimeVal, NULL) ) { goto done; } /* error -> Done. */

    /* Set last time. */
    set_last_time(timeSrcStateNext, pTimeVal);

    /* Set time notification source for navi. */
    set_navi_time_src(timeSrcStateNext);

    /* Set time notification source state. */
    set_time_src_state(timeSrcStateNext);

    /* For update time, send keepalive to SYS. */
    SysCmmKeepAliveRequest();

    /* Successful. */
    isSuccessful = 1;
    /*************/

done :
#ifdef CONFIG_ENABLE_DAEMON_DEBUG
    {
    e_time_src_state_type timeSrcState2 = get_time_src_state(); /* Time notification source state. (After) */
    struct timeval64      timeVal2      = { .tv_sec = 0, .tv_usec = 0, }; /* Time of day. (After) */
//    struct timezone       timeZone2     = { .tz_minuteswest = (int) 0, .tz_dsttime = (int) 0, }; /* Time zone. (After) */
    unsigned char         lastTimeType2 = TIME_TYPE_NONE; /* Last time type. (After) */
    struct timeval64      lastTimeVal2  = { .tv_sec = 0, .tv_usec = 0, }; /* Last time of day. (After) */
    int32_t               naviTimeSrc2  = (int32_t) 0; /* Time notification source for navi. (After) */
    int                   isLastTimeValid2 = 0; /* Is last time valid? */

    /* Get time notification source for navi. */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
    naviTimeSrc2 = property_get_int32(SYSTEM_PROPERTY_NAVI_TIME_SRC_NAME , (int32_t) 0);
#endif /* LINUX_TEST */

    /* Call gettimeofday(). */
//    (void) wrap_gettimeofday(&timeVal2, &timeZone2);
    (void) wrap_gettimeofday(&timeVal2, NULL);

    /* Get last time. */
    isLastTimeValid2 = (get_last_time2(&lastTimeType2, &lastTimeVal2) ? 0 : 1);

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s :"
        " "
        "timeSrcReq=%s"
        ", "
        "timeSrcState=(%s -> %s)"
        ", "
        "timeVal=%lld.%06lld(%s)"
//        " "
//        "(%lld.%06lld -> %lld.%06lld)"
//        ", "
//        "timeZone=%d/%d(%s)"
//        " "
//        "(%d/%d -> %d/%d)"
        ", "
        "lastTime=(%d:%lld.%06lld%s -> %d:%lld.%06lld%s)"
        ", "
        "navi=(%d -> %d)"
        "\n"

        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , (isSuccessful ? "OK" : "NG")
        , time_src_req_type_to_string(timeSrcReq)
        , time_src_state_type_to_string(timeSrcState), time_src_state_type_to_string(timeSrcState2)
        , (long long) ((pTimeVal != NULL) ? pTimeVal->tv_sec : 0), (long long) ((pTimeVal != NULL) ? pTimeVal->tv_usec : 0), ((pTimeVal != NULL) ? "Valid" : "Invalid")
//        , (long long) timeVal.tv_sec, (long long) timeVal.tv_usec, (long long) timeVal2.tv_sec, (long long) timeVal2.tv_usec
//        , (int) (pTimeZone ? pTimeZone->tz_minuteswest : 0), (int) (pTimeZone ? pTimeZone->tz_dsttime : 0), (pTimeZone ? "Valid" : "Invalid")
//        , (int) timeZone.tz_minuteswest, (int) timeZone.tz_dsttime, (int) timeZone2.tz_minuteswest, (int) timeZone2.tz_dsttime
        , (int) lastTimeType, (long long) lastTimeVal.tv_sec, (long long) lastTimeVal.tv_usec, (isLastTimeValid ? "" : "(Fixed)"), (int) lastTimeType2, (long long) lastTimeVal2.tv_sec, (long long) lastTimeVal2.tv_usec, (isLastTimeValid2 ? "" : "(Fixed)")
        , naviTimeSrc, naviTimeSrc2
    );

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE(
        "Set Time."
        " "
        "(Result=%d)"
        " "
        "(%s / %s > %s)"
        " "
        "(Time=%lld.%06lld%s / %lld.%06lld > %lld.%06lld)"
        " "
        "(Last=%d:%lld.%06lld%s > %d:%lld.%06lld%s)"
        " "
        "(Navi=%d > %d)"

        , (isSuccessful ? 0 : -1)
        , time_src_req_type_to_string(timeSrcReq)
        , time_src_state_type_to_string(timeSrcState), time_src_state_type_to_string(timeSrcState2)
        , (long long) ((pTimeVal != NULL) ? pTimeVal->tv_sec : 0), (long long) ((pTimeVal != NULL) ? pTimeVal->tv_usec : 0), ((pTimeVal != NULL) ? "" : "X")
        , (long long) timeVal.tv_sec, (long long) timeVal.tv_usec, (long long) timeVal2.tv_sec, (long long) timeVal2.tv_usec
        , (int) lastTimeType, (long long) lastTimeVal.tv_sec, (long long) lastTimeVal.tv_usec, (isLastTimeValid ? "" : "X"), (int) lastTimeType2, (long long) lastTimeVal2.tv_sec, (long long) lastTimeVal2.tv_usec, (isLastTimeValid2 ? "" : "X")
        , naviTimeSrc, naviTimeSrc2
    );
    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
    UNLOCK(); /* ## UNLOCK ## */
    return (isSuccessful ? 0 : -1);
}

/**
 * @fn int SysCmmTimeGet( SysCmmTimeSrc * pTimeSrc, struct timeval64 * pTimeVal, struct timezone * pTimeZone )
 * @brief  Get time.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  pTimeSrc[out] : Time notification source. (Only when necessary)
 * @param  pTimeVal[out] : Time of day. (Only when necessary)
 * @param  pTimeZone[out] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int SysCmmTimeGet( SysCmmTimeSrc * pTimeSrc, struct timeval64 * pTimeVal, struct timezone * pTimeZone )
{
    int isSuccessful = 0;

    /****start****/

    LOCK(); /* ## LOCK ## */

    /*************/
    /* Get time. */
    /*************/

    /* Call gettimeofday(). */
    if ( (_Bool)wrap_gettimeofday(pTimeVal, pTimeZone) ) { goto done; } /* error -> Done. */

    /* Get time notification source. */
    if ( pTimeSrc != NULL ) { (*pTimeSrc) = get_time_src(); }

    /* Successful. */
    isSuccessful = 1;
    /*************/

done :
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s :"
        " "
        "timeSrc=%s"
        ", "
        "timeVal=%lld.%06lld(%s)"
        ", "
        "timeZone=%d/%d(%s)"
        "\n"

        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , (isSuccessful ? "OK" : "NG")
        , ((pTimeSrc != NULL) ? time_src_type_to_string((*pTimeSrc)) : "Invalid")
        , (long long) ((pTimeVal != NULL) ? pTimeVal->tv_sec : 0), (long long) ((pTimeVal != NULL) ? pTimeVal->tv_usec : 0), ((pTimeVal != NULL) ? "Valid" : "Invalid")
        , (int) ((pTimeZone != NULL) ? pTimeZone->tz_minuteswest : 0), (int) ((pTimeZone != NULL) ? pTimeZone->tz_dsttime : 0), ((pTimeZone != NULL) ? "Valid" : "Invalid")
    );
    UNLOCK(); /* ## UNLOCK ## */
    return (isSuccessful ? 0 : -1);
}

#endif /* C_SYSCMM_TIME */
/**
 * END OF FILE
 */
