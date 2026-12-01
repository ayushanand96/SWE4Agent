/*
 * syscmm_thread_recv.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_THREAD_RECV
#define H_SYSCMM_THREAD_RECV

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmRecvThreadStart( void )
 * @brief  Thread start.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmRecvThreadStart( void );

/**
 * @fn int SysCmmRecvThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.07.30
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmRecvThreadStop( void );

/**
 * @fn int SysCmmRecvRequest( SysCmmFrame * pFrame, unsigned long priority )
 * @brief  I will recv.
 * @date   2015.05.19
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @param  priority[in] : Priority.
 * @return It's 0 in case of success.
 */
int SysCmmRecvRequest( SysCmmFrame * pFrame, unsigned long priority );

/**
 * @fn int SysCmmRecvRequestEventSpecific( SysCmmEvent event, unsigned long priority )
 * @brief  I will recv. (Specify event)
 * @date   2015.05.19
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  priority[in] : Priority.
 * @return It's 0 in case of success.
 */
int SysCmmRecvRequestEventSpecific( SysCmmEvent event, unsigned long priority );

#endif /* H_SYSCMM_THREAD_RECV */
/**
 * END OF FILE
 */
