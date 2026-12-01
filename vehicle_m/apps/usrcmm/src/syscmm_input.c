/*
 * syscmm_input.c
 *
 * Copyright(c) 2018 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_INPUT
#define C_SYSCMM_INPUT

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LOG_TAG "SYSuCOMIn"
#include <log/log.h>

/**
 * function
 */
/**
 * @fn int SysCmmInput( unsigned short code, signed char value )
 * @brief  Input request.
 * @date   2018/04/20
 * @author Kenji Masuda
 * @param  code[in] : Input code. (SYSuCOM)
 * @param  value[in] : Input value. (SYSuCOM)
 * @return It's 0 in case of success.
 */
int SysCmmInput( unsigned short code, signed char value )
{
    int fd  = -1;
    int ret = -1;

    /****start****/

    /* Open SYSuCOM keys input file. */
    if ( (fd = open("/proc/sys_keys_in", O_WRONLY, 0)) >= 0 )
    {   /* success -> Input request. */
        short data[2] = { ((short) code), ((short) value), }; /* Input code. (SYSuCOM) / Input value. (SYSuCOM) */
        if ( write(fd, (void *) data, sizeof(data)) == ((ssize_t) sizeof(data)) ) { ret = 0; } /* success */

        /* Close SYSuCOM keys input file. */
        (void) close(fd);
    }

    /* Log output. */
    ALOGI("Input request. (code=%03x, value=%d, result=%d)\n", (int) code, (int) value, ret);
    return ret;
}

#endif /* C_SYSCMM_INPUT */
/**
 * END OF FILE
 */
