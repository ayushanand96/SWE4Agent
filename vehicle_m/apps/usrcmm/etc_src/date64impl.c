/*
 * date64impl.c
 *
 * Copyright(c) 2022 Panasonic Automotive Systems Co., Ltd.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_DATE64IMPL
#define C_DATE64IMPL

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <errno.h>
#include <sys/syscall.h>

/**
 * macro
 */
/**
 * @brief Log output.
 */
//#define DATE64IMPL_DEBUG_MODE /* DATE64IMPL_DEBUG_MODE ON/OFF */
#define LOG_TAG "SYSCMM"
#define LOG_TAG2 "date64impl"
#ifdef DATE64IMPL_DEBUG_MODE
#define DATE64IMPL_PRINT(...) ({ fprintf(stderr, "[%s] ", LOG_TAG2); fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n"); }) /* Outputs only the result to standard output. So the debug log outputs to standard error. */
#else /* DATE64IMPL_DEBUG_MODE */
#define DATE64IMPL_PRINT(...)
#endif /* DATE64IMPL_DEBUG_MODE */

#define DATE64IMPL_DEBUG_MODE2 /* DATE64IMPL_DEBUG_MODE2 ON/OFF */
#ifdef DATE64IMPL_DEBUG_MODE2
#ifdef LINUX_TEST
#define DATE64IMPL_PRINT2(...) ({ fprintf(stderr, "%-8s: ", LOG_TAG); fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n"); }) /* Outputs only the result to standard output. So the debug log outputs to standard error. */
#else /* LINUX_TEST */
#include <log/log.h>
#define DATE64IMPL_PRINT2(...) RLOGD(__VA_ARGS__)
#endif /* LINUX_TEST */
#else /* DATE64IMPL_DEBUG_MODE2 */
#define DATE64IMPL_PRINT2(...)
#endif /* DATE64IMPL_DEBUG_MODE2 */
#define DATE64IMPL_PRINT2_TITLE_FORMAT "%-14s%s (%04d/%04d) %-32s : "

/**
 * @brief Get real-time.
 */
#ifdef LINUX_TEST
#define getrealtime(_timeval, _is_timestampval_valid) /* Dummy. */               \
({                                                                               \
    (_is_timestampval_valid) = 1; (_timeval).tv_sec = 0; (_timeval).tv_usec = 0; \
    (0);                                                                         \
})
#else /* LINUX_TEST */
#define getrealtime(_timeval, _is_timestampval_valid)                                \
({                                                                                   \
    if ( gettimeofday(&(_timeval), NULL) )                                           \
    {                                                                                \
        (_is_timestampval_valid) = 0; (_timeval).tv_sec = 0; (_timeval).tv_usec = 0; \
    }                                                                                \
    (0);                                                                             \
})
#endif /* LINUX_TEST */

/**
 * @brief Dummy functions.
 */
#ifdef LINUX_TEST
#define settimeofday(_p_timeval, _p_timezone) /* Dummy. */ \
({                                                         \
    (0);                                                   \
})
#define gettimeofday(_p_timeval, _p_timezone) /* Dummy. */                    \
({                                                                            \
    struct timeval * __p_timeval = (_p_timeval);                              \
    if ( __p_timeval )                                                        \
    {   /* Get dummy time of day. */                                          \
        __p_timeval->tv_sec  = 9223372036854775807;                           \
        __p_timeval->tv_usec = 0x8000000000000000; /* -9223372036854775808 */ \
    }                                                                         \
    (0);                                                                      \
})
#else /* LINUX_TEST */
#endif /* LINUX_TEST */

/**
 * function
 */
/**
 * @fn int call_settimeofday( const struct timeval * p_timeval )
 * @brief  Call settimeofday().
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval[in] : Time of day.
 * @return It's 0 in case of success.
 */
static
int call_settimeofday( const struct timeval * p_timeval )
{
    int ret = -1;

    struct timeval timestampval0          = { .tv_sec = 0, .tv_usec = 0, };
    struct timeval timestampval1          = { .tv_sec = 0, .tv_usec = 0, };
    int            is_timestampval0_valid = 1;
    int            is_timestampval1_valid = 1;

    /****start****/

    getrealtime(timestampval0, is_timestampval0_valid);

    /* Call settimeofday(). */
    if ( !settimeofday(p_timeval, NULL) )
    {   /* success */
        ret = 0;
    }

    getrealtime(timestampval1, is_timestampval1_valid);

    DATE64IMPL_PRINT2(DATE64IMPL_PRINT2_TITLE_FORMAT "%s :"
        " "
        "timeval=%lld.%06lld(%s)"
        " "
        "(%lld.%06lld(%s) -> %lld.%06lld(%s))"
        , LOG_TAG2, "[D]"
        , (int) syscall(SYS_gettid), (int) getpid(), "settimeofday-64bit"
        , ((!ret) ? "OK" : "NG")
        , (p_timeval ? (long long) p_timeval->tv_sec : 0LL), (p_timeval ? (long long) p_timeval->tv_usec : 0LL), (p_timeval ? "Valid" : "Invalid")
        , (long long) timestampval0.tv_sec, (long long) timestampval0.tv_usec, (is_timestampval0_valid ? "Valid" : "Invalid"), (long long) timestampval1.tv_sec, (long long) timestampval1.tv_usec, (is_timestampval1_valid ? "Valid" : "Invalid")
    );

    DATE64IMPL_PRINT("Call %s(%lld.%06lld(%s), NULL), the result is %s."
        " (errno=%d)"
        , "settimeofday"
        , (p_timeval ? (long long) p_timeval->tv_sec : 0LL), (p_timeval ? (long long) p_timeval->tv_usec : 0LL), (p_timeval ? "Valid" : "Invalid")
        , ((!ret) ? "success" : "error")
        , ((!ret) ? 0 : errno)
    );
    return ret;
}

/**
 * @fn int call_gettimeofday( struct timeval * p_timeval )
 * @brief  Call gettimeofday().
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval[out] : Time of day.
 * @return It's 0 in case of success.
 */
static
int call_gettimeofday( struct timeval * p_timeval )
{
    int ret = -1;

    /****start****/

    /* Call settimeofday(). */
    if ( !gettimeofday(p_timeval, NULL) )
    {   /* success */
        ret = 0;
    }

    DATE64IMPL_PRINT("Call %s(%lld.%06lld(%s), NULL), the result is %s."
        " (errno=%d)"
        , "gettimeofday"
        , (p_timeval ? (long long) p_timeval->tv_sec : 0LL), (p_timeval ? (long long) p_timeval->tv_usec : 0LL), (p_timeval ? "Valid" : "Invalid")
        , ((!ret) ? "success" : "error")
        , ((!ret) ? 0 : errno)
    );
    return ret;
}

/**
 * @fn int main( int argc, char * argv[] )
 * @brief  Main function.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  argc[in] : Number of command-line arguments.
 * @param  argv[in] : Command-line arguments.
 * @return Exit code.
 */
int main( int argc, char * argv[] )
{
    int ret      = 2;
    int is_64bit = (sizeof(long) >= 8);

    /****start****/

    if ( !is_64bit )
    {
        DATE64IMPL_PRINT("This is not 64-bit build, and it is not allowed. (%d)", ret);
        return ret;
    }

    if ( 0 ) {}
    else if ( (argc >= 4) && !strcmp("settimeofday", argv[1]) )
    {   /***********************/
        /* settimeofday        */
        /***********************/
        struct timeval timeval = { .tv_sec = strtoll(argv[2], NULL, 0), .tv_usec = strtoll(argv[3], NULL, 0), };

        /* Call settimeofday(). */
        if ( !call_settimeofday(&timeval) )
        {   /* success */
            ret = 0;
        }

        DATE64IMPL_PRINT("Set time of day. (%d)", ret);
    }
    else if ( (argc >= 2) && !strcmp("gettimeofday", argv[1]) )
    {   /***********************/
        /* gettimeofday        */
        /***********************/
        struct timeval timeval = { .tv_sec = 0, .tv_usec = 0, };

        /* Call gettimeofday(). */
        if ( !call_gettimeofday(&timeval) )
        {   /* success */
            char         value_string[64] = "";
            const char * delim            = ",";
            int          sn               = -1;

            /* Create an output value string. */
            sn = snprintf(value_string, sizeof(value_string), "%lld%s%lld%s"
                , (long long) timeval.tv_sec, delim /* Time of day. (Seconds) */
                , (long long) timeval.tv_usec, delim /* Time of day. (Microsecond) */
            );
            if ( (0 <= sn) && (sn < (int) sizeof(value_string)) )
            {   /* success -> Write to standard output. */
                if ( ((ssize_t) sizeof(value_string)) == write(STDOUT_FILENO, value_string, sizeof(value_string)) )
                {   /* success */
                    ret = 0;
                }
            }
        }
        DATE64IMPL_PRINT("Get time of day. (%d)", ret);
    }
    else
    {   /* Invalid command-line arguments. */
        DATE64IMPL_PRINT("Invalid command-line arguments. (%d)", ret);
    }
    return ret;
}

#endif /* C_DATE64IMPL */
/**
 * END OF FILE
 */
