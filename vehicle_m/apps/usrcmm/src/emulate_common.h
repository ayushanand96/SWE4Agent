/*
 * emulate_common.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_EMULATE_COMMON
#define H_EMULATE_COMMON

/**
 * include
 */
#include "syscmm_common.h"

/**
 * macro
 */
/**
 * @brief Debug log output.
 */
#define EMULATE_DEVICE_PRINT_LEVEL (1)
#ifdef LINUX_TEST
#ifdef EMULATE_DEVICE_PRINT_LEVEL
#undef EMULATE_DEVICE_PRINT_LEVEL
#endif /* EMULATE_DEVICE_PRINT_LEVEL */
#define EMULATE_DEVICE_PRINT_LEVEL (3)
#endif /* LINUX_TEST */

#define EMULATE_DEVICE_MEMDUMP2(...)                                                                                                                  \
({                                                                                                                                                    \
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "_______________________________________________________________________________\n" \
        , (int) syscall(SYS_gettid), (int) getpid(), __func__);                                                                                       \
    SYSCMMD_LIB_DAEMON_DEBUG_DUMP(__VA_ARGS__);                                                                                                       \
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n" \
        , (int) syscall(SYS_gettid), (int) getpid(), __func__);                                                                                       \
    (0);                                                                                                                                              \
})

#if ( EMULATE_DEVICE_PRINT_LEVEL >= 3 )
#define EMULATE_DEVICE_PRINT_LO(...) SYSCMMD_LIB_DAEMON_DEBUG_PRINT(__VA_ARGS__)
#define EMULATE_DEVICE_MEMDUMP_LO(...) SYSCMMD_LIB_DAEMON_DEBUG_DUMP(__VA_ARGS__)
#define EMULATE_DEVICE_MEMDUMP2_LO(...) EMULATE_DEVICE_MEMDUMP2(__VA_ARGS__)
#else /* EMULATE_DEVICE_PRINT_LEVEL */
#define EMULATE_DEVICE_PRINT_LO(...)
#define EMULATE_DEVICE_MEMDUMP_LO(...)
#define EMULATE_DEVICE_MEMDUMP2_LO(...)
#endif /* EMULATE_DEVICE_PRINT_LEVEL */

#if ( EMULATE_DEVICE_PRINT_LEVEL >= 2 )
#define EMULATE_DEVICE_PRINT_MI(...) SYSCMMD_LIB_DAEMON_DEBUG_PRINT(__VA_ARGS__)
#define EMULATE_DEVICE_MEMDUMP_MI(...) SYSCMMD_LIB_DAEMON_DEBUG_DUMP(__VA_ARGS__)
#define EMULATE_DEVICE_MEMDUMP2_MI(...) EMULATE_DEVICE_MEMDUMP2(__VA_ARGS__)
#else /* EMULATE_DEVICE_PRINT_LEVEL */
#define EMULATE_DEVICE_PRINT_MI(...)
#define EMULATE_DEVICE_MEMDUMP_MI(...)
#define EMULATE_DEVICE_MEMDUMP2_MI(...)
#endif /* EMULATE_DEVICE_PRINT_LEVEL */

#if ( EMULATE_DEVICE_PRINT_LEVEL >= 1 )
#define EMULATE_DEVICE_PRINT_HI(...) SYSCMMD_LIB_DAEMON_DEBUG_PRINT(__VA_ARGS__)
#define EMULATE_DEVICE_MEMDUMP_HI(...) SYSCMMD_LIB_DAEMON_DEBUG_DUMP(__VA_ARGS__)
#define EMULATE_DEVICE_MEMDUMP2_HI(...) EMULATE_DEVICE_MEMDUMP2(__VA_ARGS__)
#else /* EMULATE_DEVICE_PRINT_LEVEL */
#define EMULATE_DEVICE_PRINT_HI(...)
#define EMULATE_DEVICE_MEMDUMP_HI(...)
#define EMULATE_DEVICE_MEMDUMP2_HI(...)
#endif /* EMULATE_DEVICE_PRINT_LEVEL */

//#define EMULATE_DEVICE_ERROR_IS_NOT_FATAL
#ifdef LINUX_TEST
#ifndef EMULATE_DEVICE_ERROR_IS_NOT_FATAL
#define EMULATE_DEVICE_ERROR_IS_NOT_FATAL
#endif /* EMULATE_DEVICE_ERROR_IS_NOT_FATAL */
#endif /* LINUX_TEST */
#ifdef EMULATE_DEVICE_ERROR_IS_NOT_FATAL
#define EMULATE_DEVICE_ERROR(a) SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Emulation warning!! < %s >\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, a)
#else /* EMULATE_DEVICE_ERROR_IS_NOT_FATAL */
#define EMULATE_DEVICE_ERROR(a) SYSCMMD_ABORT(a)
#endif /* EMULATE_DEVICE_ERROR_IS_NOT_FATAL */

#endif /* H_EMULATE_COMMON */
/**
 * END OF FILE
 */
