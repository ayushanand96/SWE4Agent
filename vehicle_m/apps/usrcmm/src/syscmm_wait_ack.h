/*
 * syscmm_wait_ack.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_WAIT_ACK
#define H_SYSCMM_WAIT_ACK

/**
 * include
 */
#include "syscmm_common.h"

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
int SysCmmAckWaitTopHalf( unsigned short cc );

/**
 * @fn int SysCmmAckWaitBtmHalf( int isNoWait, unsigned long usec )
 * @brief  ACK response waiting. (It is called from the same thread in the "SysCmmAckWaitTopHalf()" and the pair always.)
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  isNoWait[in] : If true it is the end processing.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success. (Time-out in the case of 1)
 */
int SysCmmAckWaitBtmHalf( int isNoWait, unsigned long usec );

/**
 * @fn int SysCmmAckWakeup( unsigned short cc )
 * @brief  ACK response.
 * @date   2015.05.12
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return It's 0 in case of success.
 */
int SysCmmAckWakeup( unsigned short cc );

#endif /* H_SYSCMM_WAIT_ACK */
/**
 * END OF FILE
 */
