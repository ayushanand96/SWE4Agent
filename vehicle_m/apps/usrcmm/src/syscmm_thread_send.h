/*
 * syscmm_thread_send.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_THREAD_SEND
#define H_SYSCMM_THREAD_SEND

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmSendThreadStart( void )
 * @brief  Thread start.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmSendThreadStart( void );

/**
 * @fn int SysCmmSendThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.07.30
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmSendThreadStop( void );

/**
 * @fn int SysCmmSendRequest( SysCmmFrame * pFrame, unsigned long priority, unsigned long retry )
 * @brief  I will send.
 * @date   2015.05.19
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @param  priority[in] : Priority.
 * @param  retry[in] : The number of retries.
 * @return It's 0 in case of success.
 */
int SysCmmSendRequest( SysCmmFrame * pFrame, unsigned long priority, unsigned long retry );

/**
 * @fn void SysCmmSkipSend( int on )
 * @brief  Start / Stop skip transmission.
 * @date   2016.07.29
 * @author Kenji Masuda
 * @param  on[in] : If the start is true.
 * @return -
 */
void SysCmmSkipSend( int on );

#endif /* H_SYSCMM_THREAD_SEND */
/**
 * END OF FILE
 */
