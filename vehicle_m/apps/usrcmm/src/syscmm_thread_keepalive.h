/*
 * syscmm_thread_keepalive.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by T.S.
 *
 * Sho Tsuji <tsuji.sho@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_THREAD_KEEPALIVE
#define H_SYSCMM_THREAD_KEEPALIVE

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmKeepAliveThreadStart( unsigned long usec )
 * @brief  Thread start.
 * @date   2015.06.25
 * @author Sho Tsuji
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
int SysCmmKeepAliveThreadStart( unsigned long usec );

/**
 * @fn int SysCmmKeepAliveThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.07.30
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmKeepAliveThreadStop( void );

/**
 * @fn void SysCmmKeepAliveSetState( int on )
 * @brief  Change keepalive state.
 * @date   2015.07.10
 * @author Kenji Masuda
 * @param  on[in] : keepalive state.
 * @return -
 */
void SysCmmKeepAliveSetState( int on );

/**
 * @fn int SysCmmKeepAliveRequest( void )
 * @brief  Keepalive request from other.
 * @date   2016.03.16
 * @author Sho Tsuji
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmKeepAliveRequest( void );

#endif /* H_SYSCMM_THREAD_KEEPALIVE */
/**
 * END OF FILE
 */
