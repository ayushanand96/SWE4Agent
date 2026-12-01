/*
 * syscmm_sys_communication.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_SYS_COMMUNICATION
#define H_SYSCMM_SYS_COMMUNICATION

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn void SysCmmFrameInit( void )
 * @brief  Initialize the transfer frame transmission and reception.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmFrameInit( void );

/**
 * @fn int SysCmmFrameStart( const char * name )
 * @brief  Transfer frame transmission and reception start.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  name[in] : Serial port name.
 * @return File descriptor.
 */
int SysCmmFrameStart( const char * name );

/**
 * @fn int SysCmmFrameStop( void )
 * @brief  Transfer frame transmission and reception stop.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmFrameStop( void );

/**
 * @fn int SysCmmFrameRecv( SysCmmFrame * pFrame )
 * @brief  Read the transfer frame.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
int SysCmmFrameRecv( SysCmmFrame * pFrame );

/**
 * @fn int SysCmmFrameSend( SysCmmFrame * pFrame )
 * @brief  Write the transfer frame.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @return It's 0 in case of success. (Time-out in the case of 1)
 */
int SysCmmFrameSend( SysCmmFrame * pFrame );

/**
 * @fn int SysCmmFrameState( SysCmmFrame * pFrame, int isPermitStateChg )
 * @brief  The state machine for communication between the CPU.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @param  isPermitStateChg[in] : State change permission. (It will allow a change in the case of true.)
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
int SysCmmFrameState( SysCmmFrame * pFrame, int isPermitStateChg );
/*----------------------------------------------------------*/
#define SysCmmFrameState_StateChangeAllow(_pFrame) SysCmmFrameState((_pFrame), 1)
#define SysCmmFrameState_StateChangeDisallow(_pFrame) SysCmmFrameState((_pFrame), 0)
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmFrameStateEventSpecific( SysCmmEvent event, int isPermitStateChg )
 * @brief  The state machine for communication between the CPU.
 * @date   2015.05.20
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  isPermitStateChg[in] : State change permission. (It will allow a change in the case of true.)
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
int SysCmmFrameStateEventSpecific( SysCmmEvent event, int isPermitStateChg );
/*----------------------------------------------------------*/
#define SysCmmFrameStateEventSpecific_StateChangeAllow(_event) SysCmmFrameStateEventSpecific((_event), 1)
#define SysCmmFrameStateEventSpecific_StateChangeDisallow(_event) SysCmmFrameStateEventSpecific((_event), 0)
/*----------------------------------------------------------*/

#endif /* H_SYSCMM_SYS_COMMUNICATION */
/**
 * END OF FILE
 */
