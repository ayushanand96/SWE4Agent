/*
 * debug.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2015-2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_DEBUG
#define C_DEBUG

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
//#include <stdarg.h>
#include <pthread.h>
#include "debug.h"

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
/* -+-+-+- */
#define __exit(a) (((*((volatile char *) 0x00000000)) = (a)), _exit((a)))
/* -+-+-+- */
static pthread_mutex_t pthread_lock = PTHREAD_MUTEX_INITIALIZER;
/* -+-+-+- */
int _debug_lock( void )
{
    /****start****/

    return ((pthread_mutex_lock(&pthread_lock) != 0) ? (__exit(-2), -1) : 0);
}
/* -+-+-+- */

/**
 * @fn int _debug_unlock( void )
 * @brief  Unlock during log output.
 * @date   2015.04.27
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int _debug_unlock( void )
{
    /****start****/

    return ((pthread_mutex_unlock(&pthread_lock) != 0) ? (__exit(-2), -1) : 0);
}

#endif /* C_DEBUG */
/**
 * END OF FILE
 */
