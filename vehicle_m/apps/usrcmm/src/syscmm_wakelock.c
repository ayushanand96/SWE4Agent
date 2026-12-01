/*
 * syscmm_wakelock.c
 *
 * Copyright(c) 2021 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_WAKELOCK
#define C_SYSCMM_WAKELOCK

/**
 * include
 */
#include "syscmm_wakelock.h"

/**
 * function
 */
/**
 * @fn int SysCmmWakeLock( const char * name, int sw )
 * @brief  Wake lock control.
 * @date   2021.06.28
 * @author Kenji Masuda
 * @param  name[in] : Wake lock name.
 * @param  sw[in] : If true, get wake lock.
 * @return It's 0 in case of success.
 */
int SysCmmWakeLock( const char * name, int sw )
{
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    int                    fd   = -1;
    int                    ret  = -1;

    /****start****/

    /* Arguments is checked. */
    if ( name == NULL ) { return -1; } /* Invalid arguments. */

    pthread_mutex_lock(&lock); /* ## LOCK ## */

    if ( (fd = open((sw ? "/sys/power/wake_lock" : "/sys/power/wake_unlock"), O_WRONLY | O_CLOEXEC, 0)) >= 0 )
    {
        size_t len = strlen(name);
        if ( ((ssize_t) len) == write(fd, name, len) ) { ret = 0; } /* success */
        (void) close(fd);
    }

    pthread_mutex_unlock(&lock); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_WAKELOCK */
/**
 * END OF FILE
 */
