/*
 * syscmm_thread_recv_th.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_THREAD_RECV_TH
#define H_SYSCMM_THREAD_RECV_TH

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmRecvTopHalfThreadStart( int fdSys, int fdAppServer, int isAppToSys, int fdAccc, int fdCan )
 * @brief  Thread start.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  fdSys[in] : File descriptor. (Sys communication.)
 * @param  fdAppServer[in] : File descriptor. (Application server communication.)
 * @param  isAppToSys[in] : Communication availability of the Sys. (Application server communication.)
 * @param  fdAccc[in] : File descriptor. (Accc communication.)
 * @param  fdCan[in] : File descriptor. (Can communication.)
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
int SysCmmRecvTopHalfThreadStart( int fdSys, int fdAppServer, int isAppToSys, int fdAccc, int fdCan );
/*----------------------------------------------------------*/
#define SysCmmRecvTopHalfThreadRestart(_fdSys, _fdAppServer, _isAppToSys, _fdAccc, _fdCan) (!(!(_Bool)SysCmmRecvTopHalfThreadStop() && !(_Bool)SysCmmRecvTopHalfThreadStart((_fdSys), (_fdAppServer), (_isAppToSys), (_fdAccc), (_fdCan))))
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmRecvTopHalfThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmRecvTopHalfThreadStop( void );

#endif /* H_SYSCMM_THREAD_RECV_TH */
/**
 * END OF FILE
 */
