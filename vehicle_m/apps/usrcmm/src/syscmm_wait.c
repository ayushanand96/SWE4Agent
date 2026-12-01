/*
 * syscmm_wait.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_WAIT
#define C_SYSCMM_WAIT

/**
 * include
 */
#include "syscmm_wait.h"

/**
 * macro
 */
/**
 * @brief Critical section control.
 */
/*----------------------------------------------------------*/
#define LOCK(a) ((_syscmm_mutex_lock(&(a)->lock) != 0) ? -1 : 0) /* A critical section begins it. */
#define UNLOCK(a) ((_syscmm_mutex_unlock(&(a)->lock) != 0) ? -1 : 0) /* A critical section ends. */
/*----------------------------------------------------------*/

/**
 * function (Local)
 */
/**
 * @fn void toIdle( SysCmmWaitCtrl * pWaitCtrl )
 * @brief  Initialize the state.
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  pWaitCtrl[in] :Wait management information.
 * @return -
 */
static void toIdle( SysCmmWaitCtrl * pWaitCtrl )
{
    /****start****/

    if ( pWaitCtrl->fds[0] != -1 ) { file_close(pWaitCtrl->fds[0]); pWaitCtrl->fds[0] = -1; } /* pipe is closed. */
    if ( pWaitCtrl->fds[1] != -1 ) { file_close(pWaitCtrl->fds[1]); pWaitCtrl->fds[1] = -1; } /* pipe is closed. */
    pWaitCtrl->isWait = 0;
    return ;
}

/**
 * function
 */
/**
 * @fn int SysCmmWaitTopHalf( SysCmmWaitCtrl * pWaitCtrl )
 * @brief  Waiting for a response. (It is called from the same thread in the "SysCmmWaitBtmHalf()" and the pair always.)
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  pWaitCtrl[in] :Wait management information.
 * @return It's 0 in case of success.
 */
int SysCmmWaitTopHalf( SysCmmWaitCtrl * pWaitCtrl )
{
    int ret = -1;

    /****start****/

    if ( LOCK(pWaitCtrl) == -1 ) { return -1; } /* ## LOCK ## */

    /* pipe is opened. */
    if ( !file_pipe(pWaitCtrl->fds) )
    {   /* success -> State transition. */
        pWaitCtrl->isWait = 1;
        ret = 0;
    }

    UNLOCK(pWaitCtrl); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmWaitBtmHalf( SysCmmWaitCtrl * pWaitCtrl, int isNoWait, unsigned long usec )
 * @brief  Waiting for a response. (It is called from the same thread in the "SysCmmWaitTopHalf()" and the pair always.)
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  pWaitCtrl[in] :Wait management information.
 * @param  isNoWait[in] : If true it is the end processing.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success. (Time-out in the case of 1)
 */
int SysCmmWaitBtmHalf( SysCmmWaitCtrl * pWaitCtrl, int isNoWait, unsigned long usec )
{
    int            ret      = -1;
    int            selected = -1;
    int            fd       =  0;
    struct timeval timeout  = { 5, 0 };
    fd_set         readfds;

    /****start****/

    timeout.tv_sec  = usec / (1000 * 1000); /* This is unsigned. */
    timeout.tv_usec = usec % (1000 * 1000); /* This is unsigned. */

    if ( LOCK(pWaitCtrl) == -1 ) { return -1; } /* ## LOCK ## */

    /* OK -> Is end processing? */
    if ( isNoWait )
    {   /* yes -> ACKpWaitCtrlwaiting Exit. */
        toIdle(pWaitCtrl);

        UNLOCK(pWaitCtrl); /* ## UNLOCK ## */
        return 0;
    }

    /* Set wait information. */
    FD_ZERO(&readfds);
    fd = pWaitCtrl->fds[0];
    FD_SET(fd, &readfds);

    UNLOCK(pWaitCtrl); /* ## UNLOCK ## */

    do
    {
retry_select :
        /* Wait. */
        if ( (selected = select(fd + 1, &readfds, NULL, NULL, &timeout)) > 0 )
        {   /* success */
            if ( FD_ISSET(fd, &readfds) ) { ret = 0; } /* success */
        }
        else if ( !(_Bool)selected ) { ret = 1; } /* timeout */
        else if ( errno == EINTR ) { goto retry_select; } /* retry */
        else { /* Do nothing. */ }
    } while (0);

    if ( LOCK(pWaitCtrl) == -1 ) { return -1; } /* ## LOCK ## */

    /* ACK waiting Exit. */
    toIdle(pWaitCtrl);

    UNLOCK(pWaitCtrl); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmWakeup( SysCmmWaitCtrl * pWaitCtrl )
 * @brief  Response.
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  pWaitCtrl[in] :Wait management information.
 * @return It's 0 in case of success.
 */
int SysCmmWakeup( SysCmmWaitCtrl * pWaitCtrl )
{
    int ret = -1;

    /****start****/

    if ( LOCK(pWaitCtrl) == -1 ) { return -1; } /* ## LOCK ## */

    /* Status check. */
    if ( (_Bool)pWaitCtrl->isWait )
    {   /* OK -> pipe is written. */
        if ( file_write(pWaitCtrl->fds[1], "@", 1) == 1 ) { ret = 0; } /* success */
    }

    UNLOCK(pWaitCtrl); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_WAIT */
/**
 * END OF FILE
 */
