/*
 * syscmm_wait_ack.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_WAIT_ACK
#define C_SYSCMM_WAIT_ACK

/**
 * include
 */
#include "syscmm_wait.h"
#include "syscmm_wait_ack.h"

/**
 * function
 */
/**
 * @fn int SysCmmAckWaitTopHalf( unsigned short cc )
 * @brief  ACK response waiting. (It is called from the same thread in the "SysCmmAckWaitBtmHalf()" and the pair always.)
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
typedef struct _stc_sys_wait_ack_ctrl
{
    SysCmmWaitCtrl  wait;
    pthread_mutex_t lock;
    unsigned short  cc;
    int             isWaitAck;
} stc_sys_wait_ack_ctrl;
/*----------------------------------------------------------*/
typedef stc_sys_wait_ack_ctrl SysCmmWaitAckCtrl;
/*----------------------------------------------------------*/
static SysCmmWaitAckCtrl waitAckCtrl = { SYSCMM_WAIT_CTRL_INITVALUE, PTHREAD_MUTEX_INITIALIZER, 0, 0 };
/*----------------------------------------------------------*/
#define getSysCmmWaitAckCtrl() (&waitAckCtrl)
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&getSysCmmWaitAckCtrl()->lock) != 0) ? -1 : 0) /* A critical section begins it. */
#define UNLOCK() ((_syscmm_mutex_unlock(&getSysCmmWaitAckCtrl()->lock) != 0) ? -1 : 0) /* A critical section ends. */
/*----------------------------------------------------------*/
int SysCmmAckWaitTopHalf( unsigned short cc )
{
    int                 ret          = -1;
    SysCmmWaitAckCtrl * pWaitAckCtrl = getSysCmmWaitAckCtrl();

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    pWaitAckCtrl->cc        = cc;
    pWaitAckCtrl->isWaitAck = 1;

    ret = SysCmmWaitTopHalf(&pWaitAckCtrl->wait);

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmAckWaitBtmHalf( int isNoWait, unsigned long usec )
 * @brief  ACK response waiting. (It is called from the same thread in the "SysCmmAckWaitTopHalf()" and the pair always.)
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  isNoWait[in] : If true it is the end processing.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success. (Time-out in the case of 1)
 */
int SysCmmAckWaitBtmHalf( int isNoWait, unsigned long usec )
{
    int                 ret          = -1;
    SysCmmWaitAckCtrl * pWaitAckCtrl = getSysCmmWaitAckCtrl();

    /****start****/

    ret = SysCmmWaitBtmHalf(&pWaitAckCtrl->wait, isNoWait, usec);

    if ( LOCK() ) { return -1; } /* ## LOCK ## */

    pWaitAckCtrl->isWaitAck = 0;

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmAckWakeup( unsigned short cc )
 * @brief  ACK response.
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return It's 0 in case of success.
 */
int SysCmmAckWakeup( unsigned short cc )
{
    int                 ret          = -1;
    SysCmmWaitAckCtrl * pWaitAckCtrl = getSysCmmWaitAckCtrl();

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    if ( pWaitAckCtrl->isWaitAck && cc == pWaitAckCtrl->cc ) { ret = SysCmmWakeup(&pWaitAckCtrl->wait); }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_WAIT_ACK */
/**
 * END OF FILE
 */
