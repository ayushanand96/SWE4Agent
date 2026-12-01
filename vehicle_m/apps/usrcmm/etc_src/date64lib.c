/*
 * date64lib.c
 *
 * Copyright(c) 2022 Panasonic Automotive Systems Co., Ltd.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_DATE64LIB
#define C_DATE64LIB

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include "date64lib.h"

/**
 * macro
 */
/**
 * @brief Log output.
 */
//#define DATE64LIB_DEBUG_MODE /* DATE64LIB_DEBUG_MODE ON/OFF */
#define LOG_TAG "SYSCMM"
#define LOG_TAG2 "libdate64"
#ifdef DATE64LIB_DEBUG_MODE
#ifdef LINUX_TEST
#define DATE64LIB_PRINT(...) ({ fprintf(stdout, "%-8s: ", LOG_TAG); fprintf(stdout, __VA_ARGS__); fprintf(stdout, "\n"); })
#else /* LINUX_TEST */
#include <log/log.h>
#define DATE64LIB_PRINT(...) RLOGD(__VA_ARGS__)
#endif /* LINUX_TEST */
#else /* DATE64LIB_DEBUG_MODE */
#define DATE64LIB_PRINT(...)
#endif /* DATE64LIB_DEBUG_MODE */
#define DATE64LIB_PRINT_TITLE_FORMAT "%-14s%s (%04d/%04d) %-32s : "

/**
 * @brief Command name.
 */
#ifdef LINUX_TEST
#define EXE_NAME "./date64impl"
#else /* LINUX_TEST */
#define EXE_NAME "date64impl"
#endif /* LINUX_TEST */

/**
 * @brief Dummy functions.
 */
#ifdef LINUX_TEST
#define settimeofday(_p_timeval, _p_timezone) /* Dummy. */ \
({                                                         \
    (0);                                                   \
})
#define gettimeofday(_p_timeval, _p_timezone) /* Dummy. */ \
({                                                         \
    struct timezone * __p_timezone = (_p_timezone);        \
    if ( __p_timezone )                                    \
    {   /* Get dummy time zone. */                         \
        __p_timezone->tz_minuteswest = 123;                \
        __p_timezone->tz_dsttime     = 456;                \
    }                                                      \
    (0);                                                   \
})
#else /* LINUX_TEST */
#endif /* LINUX_TEST */

/**
 * function
 */
/**
 * @fn int settimeofday64_tv( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec )
 * @brief  Set time of day.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[in] : Time of day. (Seconds)
 * @param  p_timeval_tv_usec[in] : Time of day. (Microsecond)
 * @return It's 0 in case of success.
 */
static
int settimeofday64_tv( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec )
{
    int ret = -1;

    /****start****/

    /* Set time of day. */
    if ( (p_timeval_tv_sec != NULL)
        && (p_timeval_tv_usec != NULL)
    )
    {   /* Set only if all are valid. -> Create an command string. */
        char cmd_string[128] = "";
        int  sn              = snprintf(cmd_string, sizeof(cmd_string), "%s settimeofday %lld %lld", EXE_NAME, (*p_timeval_tv_sec), (*p_timeval_tv_usec));
        if ( (0 <= sn) && (sn < (int) sizeof(cmd_string)) )
        {   /* success -> Execute the command. */
            FILE * fp = popen(cmd_string, "re");
            if ( fp != NULL )
            {   /* success -> Wait for command completion. */
                int status = pclose(fp);
                if ( (status != -1) && WIFEXITED(status) && (((int) WEXITSTATUS(status)) == 0) )
                {   /* success */
                    ret = 0;
                }
            }
        }
    }
    else { ret = 0; } /* NOP -> success */
    return ret;
}

/**
 * @fn int gettimeofday64_tv( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec )
 * @brief  Get time of day.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[out] : Time of day. (Seconds)
 * @param  p_timeval_tv_usec[out] : Time of day. (Microsecond)
 * @return It's 0 in case of success.
 */
static
int gettimeofday64_tv( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec )
{
    int ret = -1;

    /****start****/

    /* Get time of day. */
    if ( (p_timeval_tv_sec != NULL)
        && (p_timeval_tv_usec != NULL)
    )
    {   /* Get only if all are valid. -> Execute the command. */
        FILE * fp = popen(EXE_NAME " " "gettimeofday", "re");
        if ( fp != NULL )
        {   /* success -> Read from standard input, and wait for command completion. */
            char   value_string[64] = "";
            size_t fr               = fread(value_string, sizeof(value_string), ((size_t ) 1), fp);
            int    status           = pclose(fp);
            if ( (fr == ((size_t ) 1))
                && (status != -1) && WIFEXITED(status) && (((int) WEXITSTATUS(status)) == 0)
            )
            {   /* success -> Parse an standard input string. */
                do
                {
                    const char * delim = ",";
                    char *       save  = NULL;
                    char *       ptr   = NULL;

                    /* Get time of day. (Seconds) */
                    if ( (ptr = strtok_r((char *) value_string, delim, &save)) != NULL )
                    {   /* success */
                        (*p_timeval_tv_sec) = strtoll((const char *) ptr, NULL, 0);
                    }
                    else { break; } /* error */

                    /* Get time of day. (Microsecond) */
                    if ( (ptr = strtok_r(NULL, delim, &save)) != NULL )
                    {   /* success */
                        (*p_timeval_tv_usec) = strtoll((const char *) ptr, NULL, 0);
                    }
                    else { break; } /* error */

                    /* Done. -> success */
                    ret = 0;
                } while ( 0 );
            }
        }
    }
    else { ret = 0; } /* NOP -> success */
    return ret;
}

/**
 * @fn int settimeofday64( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec, const struct timezone * p_timezone );
 * @brief  Set time of day.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[in] : Time of day. (Seconds) (Only when necessary)
 * @param  p_timeval_tv_usec[in] : Time of day. (Microsecond) (Only when necessary)
 * @param  p_timezone[in] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int settimeofday64( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec, const struct timezone * p_timezone )
{
    int ret = -1;

    /****start****/

    /* Set time of day. */
    if ( !settimeofday64_tv(p_timeval_tv_sec, p_timeval_tv_usec) )
    {   /* success -> Get time zone. */
        if ( (p_timezone == NULL)
            || !settimeofday(NULL, p_timezone)
        )
        {   /* success */
            ret = 0;
        }
   }

    DATE64LIB_PRINT(DATE64LIB_PRINT_TITLE_FORMAT "%s : timeval=%lld.%06lld(%s/%s), timezone=%d/%d(%s)"
        , LOG_TAG2, "[D]"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ((!ret) ? "OK" : "NG")
        , (p_timeval_tv_sec ? (long long) (*p_timeval_tv_sec) : 0LL), (p_timeval_tv_usec ? (long long) (*p_timeval_tv_usec) : 0LL), (p_timeval_tv_sec ? "Valid" : "Invalid"), (p_timeval_tv_sec ? "Valid" : "Invalid")
        , (p_timezone ? (int) (*p_timezone).tz_minuteswest : 0), (p_timezone ? (int) (*p_timezone).tz_dsttime : 0), (p_timezone ? "Valid" : "Invalid")
    );
    return ret;
}

/**
 * @fn int gettimeofday64( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec, struct timezone * p_timezone )
 * @brief  Get time of day.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[out] : Time of day. (Seconds) (Only when necessary)
 * @param  p_timeval_tv_usec[out] : Time of day. (Microsecond) (Only when necessary)
 * @param  p_timezone[out] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int gettimeofday64( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec, struct timezone * p_timezone )
{
    int ret = -1;

    /****start****/

    /* Get time of day. */
    if ( !gettimeofday64_tv(p_timeval_tv_sec, p_timeval_tv_usec) )
    {   /* success -> Get time zone. */
        if ( (p_timezone == NULL)
            || !gettimeofday(NULL, p_timezone)
        )
        {   /* success */
            ret = 0;
        }
    }

    DATE64LIB_PRINT(DATE64LIB_PRINT_TITLE_FORMAT "%s : timeval=%lld.%06lld(%s/%s), timezone=%d/%d(%s)"
        , LOG_TAG2, "[D]"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ((!ret) ? "OK" : "NG")
        , (p_timeval_tv_sec ? (long long) (*p_timeval_tv_sec) : 0LL), (p_timeval_tv_usec ? (long long) (*p_timeval_tv_usec) : 0LL), (p_timeval_tv_sec ? "Valid" : "Invalid"), (p_timeval_tv_sec ? "Valid" : "Invalid")
        , (p_timezone ? (int) (*p_timezone).tz_minuteswest : 0), (p_timezone ? (int) (*p_timezone).tz_dsttime : 0), (p_timezone ? "Valid" : "Invalid")
    );
    return ret;
}

#endif /* C_DATE64LIB */
/**
 * END OF FILE
 */
