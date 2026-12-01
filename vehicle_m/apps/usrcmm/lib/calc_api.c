/*
 * calc_api.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_CALC_API
#define C_CALC_API

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>
#include "config.h"
#include "debug.h"
#include "calc_api.h"

/**
 * function
 */
/**
 * @fn int calc_bcc( const unsigned char * buf, unsigned long size, unsigned char * p_result )
 * @brief  I will calculate the bcc.
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @param  buf[in/out] : Calculation result.
 * @return  0 : Success
 * @return -1 : Error
 */
int calc_bcc( const unsigned char * buf, unsigned long size, unsigned char * p_result )
{
    unsigned char result = 0;
    unsigned long i      = 0;

    /****start****/

    /* An argument is checked. */
    if ( buf == NULL || p_result == NULL ) { return -1; } /* error */

    result = (*p_result);

    for ( i = 0; i < size; i++ )
    {
        result ^= buf[i];
    }

    (*p_result) = result;

    SYSCMMD_LIB_CALC_DEBUG_DUMP(buf, size);
    SYSCMMD_LIB_CALC_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "bcc=0x%02x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) result);
    return 0;
}

/**
 * @fn unsigned short calc_cc( void )
 * @brief  Calculate command counter.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return Command counter.
 */
unsigned short calc_cc( void )
{
#define CC_MIN (0x00008001)
#define CC_MAX (0x0000FFFF)
#define LOCK() ((pthread_mutex_lock(&lock) != 0) ? (print_error_information("lock (calc_cc) error!", -1),-1) : 0)
#define UNLOCK() ((pthread_mutex_unlock(&lock) != 0) ? (print_error_information("unlock (calc_cc) error!", -1),-1) : 0)
    const unsigned long    cc_min = CC_MIN;
    const unsigned long    cc_max = CC_MAX;
    static pthread_mutex_t lock   = PTHREAD_MUTEX_INITIALIZER;
    static unsigned long   now_cc = CC_MIN;
    unsigned long          cc     = 0;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* It will return the command counter. */
    cc = now_cc;

    /* Calculate command counter. */
    if ( now_cc == cc_max ) { now_cc = cc_min; }
    else                    { now_cc++; }

    UNLOCK(); /* ## UNLOCK ## */
    SYSCMMD_LIB_CALC_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "cc=0x%04x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) cc);
    return (unsigned short) cc;
#undef CC_MIN
#undef CC_MAX
#undef LOCK
#undef UNLOCK
}

/**
 * @fn void usleep_safe( useconds_t usec )
 * @brief  It will sleep for a specified time.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  usec[in] : Time to be sleep.
 * @return -
 */
void usleep_safe( useconds_t usec )
{
    /****start****/
    SYSCMMD_LIB_CALC_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "usec=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (unsigned long) usec);

    while ( usleep(usec) && errno == EINTR ) {}

    SYSCMMD_LIB_CALC_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return;
}

#endif /* C_CALC_API */
/**
 * END OF FILE
 */
