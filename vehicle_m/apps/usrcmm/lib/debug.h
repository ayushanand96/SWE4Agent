/*
 * debug.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2015-2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_DEBUG
#define H_DEBUG
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * include
 */
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include "config.h"

/**
 * macro
 */
/**
 * @brief Version information.
 */
#define SYSCMMD_LIB_NAME             "libsyscmmd.so"
#define SYSCMMD_LIB_VERSION_MAJER    ( 2)
#define SYSCMMD_LIB_VERSION_MINOR    ( 0)
#define SYSCMMD_LIB_VERSION_REVISION ( 0)

/**
 * @brief The intended death.
 */
#define dead_exit(a) (((*((volatile char *) 0x00000000)) = (a)), sleep(10), _exit((a)))

/**
 * @brief Presenting of version information.
 */
#ifdef LINUX_TEST
#define print_information(a)                     \
(                                                \
printk("%s Ver.%d.%02d.%02d (PID=%04d): " a "\n" \
    , SYSCMMD_LIB_NAME                           \
    , SYSCMMD_LIB_VERSION_MAJER                  \
    , SYSCMMD_LIB_VERSION_MINOR                  \
    , SYSCMMD_LIB_VERSION_REVISION               \
    , (int) getpid())                            \
)
#else /* LINUX_TEST */
#define print_information(a)                                \
({                                                          \
    debug_lock();                                           \
    printk_locked("%s Ver.%d.%02d.%02d (PID=%04d): " a "\n" \
        , SYSCMMD_LIB_NAME                                  \
        , SYSCMMD_LIB_VERSION_MAJER                         \
        , SYSCMMD_LIB_VERSION_MINOR                         \
        , SYSCMMD_LIB_VERSION_REVISION                      \
        , (int) getpid());                                  \
    ALOGD("%s Ver.%d.%02d.%02d (PID=%04d): " a "\n"         \
        , SYSCMMD_LIB_NAME                                  \
        , SYSCMMD_LIB_VERSION_MAJER                         \
        , SYSCMMD_LIB_VERSION_MINOR                         \
        , SYSCMMD_LIB_VERSION_REVISION                      \
        , (int) getpid());                                  \
    debug_unlock();                                         \
    (0);                                                    \
})
#endif /* LINUX_TEST */

/**
 * @brief It is terminated with an error.
 */
#ifdef LINUX_TEST
#define print_error_information(a, b) (print_information(a), dead_exit(b))
#else /* LINUX_TEST */
#define print_error_information(a, b)                                                                             \
({                                                                                                                \
    print_information(a);                                                                                         \
    sysloghlib_write(SYSLOGH_SYSCMM_HISTORY, 1, "Inter-CPU communication Library Fatal stop. (Message=%s)", (a)); \
    _exit(b);                                                                                                     \
    (0);                                                                                                          \
})
#endif /* LINUX_TEST */

/**
 * @brief Presenting of version information. (To be used in the loaded executable file)
 */
#ifdef LINUX_TEST
#define exec_print_information(a, b, c, d, e)    \
(                                                \
printk("%s Ver.%d.%02d.%02d (PID=%04d): " e "\n" \
    , a, b, c, d                                 \
    , (int) getpid())                            \
)
#else /* LINUX_TEST */
#define exec_print_information(a, b, c, d, e)               \
({                                                          \
    debug_lock();                                           \
    printk_locked("%s Ver.%d.%02d.%02d (PID=%04d): " e "\n" \
        , a, b, c, d                                        \
        , (int) getpid());                                  \
    ALOGD("%s Ver.%d.%02d.%02d (PID=%04d): " e "\n"         \
        , a, b, c, d                                        \
        , (int) getpid());                                  \
    debug_unlock();                                         \
    (0);                                                    \
})
#endif /* LINUX_TEST */

/**
 * @brief It is terminated with an error. (To be used in the loaded executable file)
 */
#ifdef LINUX_TEST
#define exec_print_error_information(a, b, c, d, e, f) (exec_print_information(a, b, c, d, e), dead_exit(f))
#else /* LINUX_TEST */
#define exec_print_error_information(a, b, c, d, e, f)                                                    \
({                                                                                                        \
    exec_print_information(a, b, c, d, e);                                                                \
    sysloghlib_write(SYSLOGH_SYSCMM_HISTORY, 1, "Inter-CPU communication Fatal stop. (Message=%s)", (e)); \
    _exit(f);                                                                                             \
    (0);                                                                                                  \
})
#endif /* LINUX_TEST */

/**
 * @brief Interface for debug log.
 */
#ifdef LINUX_TEST
/* -+-+-+- */
/* It is for Test. */
#define printk_locked(...) printf(__VA_ARGS__)
#define debug_lock() _debug_lock()
#define debug_unlock() _debug_unlock()
#define _accumulate_log(...)
#else /* LINUX_TEST */
/* -+-+-+- */
/* It is for Target. */
#define LOG_TAG "SYSCMM"
#include <log/log.h>
#define printk_locked(...) RLOGD(__VA_ARGS__)
#define debug_lock() _debug_lock()
#define debug_unlock() _debug_unlock()
#include <syslogh/sysloghlib.h>
#define _accumulate_log(...) (sysloghlib_write(SYSLOGH_SYSCMM_HISTORY, 0, __VA_ARGS__))
#endif /* LINUX_TEST */

/**
 * @brief Log output.
 */
#define printk(...)             \
({                              \
    debug_lock();               \
    printk_locked(__VA_ARGS__); \
    debug_unlock();             \
    (0);                        \
})

/**
 * @brief Memory dump.
 */
/* -+-+-+- */
#define dumpk_one_line_max (32) /* Number of bytes per line in memory dump. */
#define _dumpk(_prefix, _buffer, _length, _line_max)                                                                       \
({                                                                                                                         \
    const unsigned char * __buffer          = (const unsigned char *) (_buffer);                                           \
    int                   __length          = (_length);                                                                   \
    int                   __i               = 0;                                                                           \
    char                  __print_tmp0[512] = "";                                                                          \
    char                  __print_tmp1[512] = "";                                                                          \
                                                                                                                           \
    if ( (__buffer != NULL) && (__length > 0) )                                                                                      \
    {                                                                                                                      \
        int __line_max = (_line_max); /* If less than 0, there is no limit. */                                             \
        int __line_num = __length / dumpk_one_line_max + ((_Bool)(__length % dumpk_one_line_max) ? 1 : 0);                        \
        int __line     = 0;                                                                                                \
                                                                                                                           \
        /* Memory dump. */                                                                                                 \
        for ( __i = 0; __i < __length; __i++ )                                                                             \
        {   /* Memory dump. (1 byte accumulation) */                                                                       \
            if ( (__line_max >= 0) && (__line >= __line_max) )                                                             \
            {   /* Maximum number of lines possible has been output. */                                                    \
                if ( __line == 0 )                                                                                         \
                {                                                                                                          \
                    printk_locked(_prefix "[D]" DEBUG_PRINT_TITLE_FORMAT "... ... ...\n"                                   \
                        , (int) syscall(SYS_gettid), (int) getpid(), __func__);                                            \
                }                                                                                                          \
                break;                                                                                                     \
            }                                                                                                              \
                                                                                                                           \
            (void) snprintf(__print_tmp0, sizeof(__print_tmp0), "%s%02x%s", __print_tmp1                                   \
                , (int) __buffer[__i], ( (((__i + 1) % dumpk_one_line_max) == 0) || ((__i + 1) == __length) ) ? "" : " "); \
            (void) snprintf(__print_tmp1, sizeof(__print_tmp1), "%s", __print_tmp0);                                       \
                                                                                                                           \
            if ( (((__i + 1) % dumpk_one_line_max) == 0) || ((__i + 1) == __length) )                                      \
            {   /* Memory dump. (One line output) */                                                                       \
                __line++;                                                                                                  \
                printk_locked(_prefix "[D]" DEBUG_PRINT_TITLE_FORMAT "[%2d/%2d] : %s%s\n"                                  \
                    , (int) syscall(SYS_gettid), (int) getpid(), __func__, __line, __line_num, __print_tmp0                \
                    , (((__i + 1) < __length) && (__line_max >= 0) && (__line >= __line_max)) ? " ..." : ""                \
                );                                                                                                         \
                                                                                                                           \
                /* Clear temporary. */                                                                                     \
                (void) memset(__print_tmp0, 0x00, sizeof(__print_tmp0));                                                   \
                (void) memset(__print_tmp1, 0x00, sizeof(__print_tmp1));                                                   \
            }                                                                                                              \
        }                                                                                                                  \
    }                                                                                                                      \
    else                                                                                                                   \
    {   /* Unable to memory dump. */                                                                                       \
        printk_locked(_prefix "[D]" DEBUG_PRINT_TITLE_FORMAT "Unable to memory dump. (%p, %d)\n"                           \
            , (int) syscall(SYS_gettid), (int) getpid(), __func__, __buffer, __length);                                    \
    }                                                                                                                      \
    (0);                                                                                                                   \
})
/* -+-+-+- */
#define dumpk(_prefix, _buffer, _length)   \
({                                         \
    debug_lock();                          \
    _dumpk(_prefix, _buffer, _length, -1); \
    debug_unlock();                        \
    (0);                                   \
})
/* -+-+-+- */
#define dumpk2(_prefix, _buffer, _length, _line_max) \
({                                                   \
    debug_lock();                                    \
    _dumpk(_prefix, _buffer, _length, _line_max);    \
    debug_unlock();                                  \
    (0);                                             \
})
/* -+-+-+- */

/**
 * @brief Log output. (Inter-CPU communication history)
 */
#define accumulate_log(...)       \
({                                \
    _accumulate_log(__VA_ARGS__); \
    (0);                          \
})

/**
 * @brief Prefix of output debug log. (They must all be the same length)
 */
#define DEBUG_PRINT_PREFIX_SYSCMMD     "[SYSCMMD]    "
#define DEBUG_PRINT_PREFIX_SYSCMMD_LIB "[SYSCMMD_LIB]"

/**
 * @brief Debug log output. (CONFIG_ENABLE_FILE_DEBUG)
 */
#ifdef CONFIG_ENABLE_FILE_DEBUG
#define SYSCMMD_LIB_FILE_DEBUG_PRINT(...) printk(DEBUG_PRINT_PREFIX_SYSCMMD_LIB " " __VA_ARGS__)
#define SYSCMMD_LIB_FILE_DEBUG_DUMP(_buffer, _length) dumpk(DEBUG_PRINT_PREFIX_SYSCMMD_LIB " ", _buffer, _length)
#else /* CONFIG_ENABLE_FILE_DEBUG */
#define SYSCMMD_LIB_FILE_DEBUG_PRINT(...)
#define SYSCMMD_LIB_FILE_DEBUG_DUMP(_buffer, _length)
#endif /* CONFIG_ENABLE_FILE_DEBUG */

/**
 * @brief Debug log output. (CONFIG_ENABLE_CONNECT_APP_DEBUG)
 */
#ifdef CONFIG_ENABLE_CONNECT_APP_DEBUG
#define SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT(...) printk(DEBUG_PRINT_PREFIX_SYSCMMD_LIB " " __VA_ARGS__)
#else /* CONFIG_ENABLE_CONNECT_APP_DEBUG */
#define SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT(...)
#endif /* CONFIG_ENABLE_CONNECT_APP_DEBUG */

/**
 * @brief Debug log output. (CONFIG_ENABLE_REQUEST_DEBUG)
 */
#ifdef CONFIG_ENABLE_REQUEST_DEBUG
#define SYSCMMD_LIB_REQUEST_DEBUG_PRINT(...) printk(DEBUG_PRINT_PREFIX_SYSCMMD_LIB " " __VA_ARGS__)
#define SYSCMMD_LIB_REQUEST_DEBUG_DUMP(_buffer, _length) dumpk(DEBUG_PRINT_PREFIX_SYSCMMD_LIB " ", _buffer, _length)
#else /* CONFIG_ENABLE_REQUEST_DEBUG */
#define SYSCMMD_LIB_REQUEST_DEBUG_PRINT(...)
#define SYSCMMD_LIB_REQUEST_DEBUG_DUMP(_buffer, _length)
#endif /* CONFIG_ENABLE_REQUEST_DEBUG */

/**
 * @brief Debug log output. (CONFIG_ENABLE_CALC_DEBUG)
 */
#ifdef CONFIG_ENABLE_CALC_DEBUG
#define SYSCMMD_LIB_CALC_DEBUG_PRINT(...) printk(DEBUG_PRINT_PREFIX_SYSCMMD_LIB " " __VA_ARGS__)
#define SYSCMMD_LIB_CALC_DEBUG_DUMP(_buffer, _length) dumpk(DEBUG_PRINT_PREFIX_SYSCMMD_LIB " ", _buffer, _length)
#else /* CONFIG_ENABLE_CALC_DEBUG */
#define SYSCMMD_LIB_CALC_DEBUG_PRINT(...)
#define SYSCMMD_LIB_CALC_DEBUG_DUMP(_buffer, _length)
#endif /* CONFIG_ENABLE_CALC_DEBUG */

/**
 * @brief Debug log output. (CONFIG_ENABLE_DAEMON_DEBUG)
 */
#ifdef CONFIG_ENABLE_DAEMON_DEBUG
#define SYSCMMD_LIB_DAEMON_DEBUG_PRINT(...) printk(DEBUG_PRINT_PREFIX_SYSCMMD " " __VA_ARGS__)
#define SYSCMMD_LIB_DAEMON_DEBUG_DUMP(_buffer, _length) dumpk(DEBUG_PRINT_PREFIX_SYSCMMD " ", _buffer, _length)
#ifdef LINUX_TEST
#define SYSCMMD_LIB_DAEMON_DEBUG_DUMP2(_buffer, _length, _line_max) SYSCMMD_LIB_DAEMON_DEBUG_DUMP(_buffer, _length)
#else /* LINUX_TEST */
#define SYSCMMD_LIB_DAEMON_DEBUG_DUMP2(_buffer, _length, _line_max) dumpk2(DEBUG_PRINT_PREFIX_SYSCMMD " ", _buffer, _length, _line_max)
#endif /* LINUX_TEST */
#define SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE(...) accumulate_log(__VA_ARGS__)
#else /* CONFIG_ENABLE_DAEMON_DEBUG */
#define SYSCMMD_LIB_DAEMON_DEBUG_PRINT(...)
#define SYSCMMD_LIB_DAEMON_DEBUG_DUMP(_buffer, _length)
#define SYSCMMD_LIB_DAEMON_DEBUG_DUMP2(_buffer, _length, _line_max)
#define SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE(...)
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */

/**
 * @brief Format string for debugging.
 */
#define DEBUG_PRINT_TITLE_FORMAT " (%04d/%04d) %-32s : "

/**
 * function
 */
/**
 * @fn int _debug_lock( void )
 * @brief  Lock during log output.
 * @date   2015.04.27
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int _debug_lock( void );

/**
 * @fn int _debug_unlock( void )
 * @brief  Unlock during log output.
 * @date   2015.04.27
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int _debug_unlock( void );

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* H_DEBUG */
/**
 * END OF FILE
 */
