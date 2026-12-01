/*
 * syscmm_threads_ctrl.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_THREDS_CTRL
#define H_SYSCMM_THREDS_CTRL

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmThreadsCtrlInit( void )
 * @brief  Threads control initialization.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlInit( void );

/**
 * @fn int SysCmmThreadsCtrlStartPreparation( void )
 * @brief  To threads start.
 * @date   2015.10.20
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStartPreparation( void );

/**
 * @fn int SysCmmThreadsCtrlStart( void )
 * @brief  Threads start.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStart( void );

/**
 * @fn int SysCmmThreadsCtrlStopPreparation( void )
 * @brief  To threads stop.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStopPreparation( void );

/**
 * @fn int SysCmmThreadsCtrlStopPreparationPhase2( void )
 * @brief  Go threads stop.
 * @date   2015.10.20
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStopPreparationPhase2( void );

/**
 * @fn int SysCmmThreadsCtrlStop( void )
 * @brief  Threads stop.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStop( void );

/**
 * @fn int SysCmmThreadsCtrlGetState( const char ** pStateString, int * pFdSys, int * pFdAppServer, int * pFdAccc, int * pFdCan, int * pStateKeepaliveThread, int * pStateSendThread, int * pStateRecvThread, const char ** pStateRecvTopHalfThreadString )
 * @brief  Get the thread control state.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  pStateString[out] : Thread control state. (String)
 * @param  pFdSys[out] : File descriptor. (Sys communication.)
 * @param  pFdAppServer[out] : File descriptor. (Application server communication.)
 * @param  pFdAccc[out] : File descriptor. (Accc communication.)
 * @param  pFdCan[out] :File descriptor. (Can communication.)
 * @param  pStateKeepaliveThread[out] : Thread state. (SysCmmKeepAliveThread)
 * @param  pStateSendThread[out] : Thread state. (SysCmmSendThread)
 * @param  pStateRecvThread[out] : Thread state. (SysCmmRecvThread)
 * @param  pStateRecvTopHalfThreadString[out] : Thread state. (SysCmmRecvTopHalfThread) (String)
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlGetState( const char ** pStateString, int * pFdSys, int * pFdAppServer, int * pFdAccc, int * pFdCan, int * pStateKeepaliveThread, int * pStateSendThread, int * pStateRecvThread, const char ** pStateRecvTopHalfThreadString );

#endif /* H_SYSCMM_THREDS_CTRL */
/**
 * END OF FILE
 */
