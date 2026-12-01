/*
 * syscmm_wait.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_WAIT
#define H_SYSCMM_WAIT

/**
 * include
 */
#include "syscmm_common.h"

/**
 * macro
 */
/**
 * @brief Wait management information initialization value.
 */
#define SYSCMM_WAIT_CTRL_INITVALUE { {-1, -1}, 0, PTHREAD_MUTEX_INITIALIZER }

/**
 * struct
 */
/**
 * @brief For waiting management information structure.
 */
/*----------------------------------------------------------*/
typedef struct _stc_sys_wait_ctrl
{
    int             fds[2];
    int             isWait;
    pthread_mutex_t lock;
} stc_sys_wait_ctrl;
/*----------------------------------------------------------*/
typedef stc_sys_wait_ctrl SysCmmWaitCtrl;
/*----------------------------------------------------------*/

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
int SysCmmWaitTopHalf( SysCmmWaitCtrl * pWaitCtrl );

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
int SysCmmWaitBtmHalf( SysCmmWaitCtrl * pWaitCtrl, int isNoWait, unsigned long usec );

/**
 * @fn int SysCmmWakeup( SysCmmWaitCtrl * pWaitCtrl )
 * @brief  Response.
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  pWaitCtrl[in] :Wait management information.
 * @return It's 0 in case of success.
 */
int SysCmmWakeup( SysCmmWaitCtrl * pWaitCtrl );

#endif /* H_SYSCMM_WAIT */
/**
 * END OF FILE
 */
