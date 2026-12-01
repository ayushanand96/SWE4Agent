/*
 * syscmm_accc_communication.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_ACCC_COMMUNICATION
#define H_SYSCMM_ACCC_COMMUNICATION

/**
 * include
 */
#include "syscmm_common.h"

/**
 * macro
 */
/**
 * @brief The name of the ACC control device.
 */
#ifdef LINUX_TEST
#define ACCCDEV_NAME "./accc"
#else /* LINUX_TEST */
#define ACCCDEV_NAME "/dev/accc"
#endif /* LINUX_TEST */

/**
 * enum
 */
/**
 * @brief ACCC system state.
 */
/*----------------------------------------------------------*/
typedef enum _e_syscmm_accc_state_type
{
    ACCC_STATE_TYPE_DEACTIVE = 0
   ,ACCC_STATE_TYPE_ACTIVE_PHASE1
   ,ACCC_STATE_TYPE_ACTIVE_PHASE2
   ,ACCC_STATE_TYPE_ACTIVE
   ,ACCC_STATE_TYPE_CRANKING
   ,ACCC_STATE_TYPE_UNKNOWN
   ,ACCC_STATE_TYPE_NUM
} e_syscmm_accc_state_type;
/*----------------------------------------------------------*/
typedef e_syscmm_accc_state_type SysCmmAcccState;
/*----------------------------------------------------------*/

/**
 * @brief ACCC system input state.
 */
/*----------------------------------------------------------*/
typedef enum _e_syscmm_accc_input_state_type
{
    ACCC_INPUT_STATE_TYPE_WAIT = 0
   ,ACCC_INPUT_STATE_TYPE_READY
   ,ACCC_INPUT_STATE_TYPE_CRANKING
   ,ACCC_INPUT_STATE_TYPE_UNKNOWN
   ,ACCC_INPUT_STATE_TYPE_NUM
} e_syscmm_accc_input_state_type;
/*----------------------------------------------------------*/
typedef e_syscmm_accc_input_state_type SysCmmAcccInputState;
/*----------------------------------------------------------*/

/**
 * function
 */
/**
 * @fn void SysCmmAcccInit( void )
 * @brief  ACC control device communication initialization.
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmAcccInit( void );

/**
 * @fn int SysCmmAcccStart( const char * name )
 * @brief  ACC control device communication start.
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  name[in] : The name of the ACC control device.
 * @return File descriptor.
 */
int SysCmmAcccStart( const char * name );

/**
 * @fn int SysCmmAcccStop( void )
 * @brief  ACC control device communication end.
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmAcccStop( void );

/**
 * @fn SysCmmEvent SysCmmAcccRecvEvent( void )
 * @brief  Event received from the ACC control device.
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return Event type.
 */
SysCmmEvent SysCmmAcccRecvEvent( void );

/**
 * @fn int SysCmmAcccSendSetState( SysCmmAcccState state )
 * @brief  Request (Set State) sent to ACC control device.
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  state[in] : ACCC system state.
 * @return It's 0 in case of success.
 */
int SysCmmAcccSendSetState( SysCmmAcccState state );

/**
 * @fn SysCmmAcccState SysCmmAcccSendGetState( void )
 * @brief  Request (Get State) sent to ACC control device. (Return is converted to ACCC system state.)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
SysCmmAcccState SysCmmAcccSendGetState( void );

/**
 * @fn SysCmmAcccInputState SysCmmAcccSendGetInputState( void )
 * @brief  Request (Get State) sent to ACC control device. (Return is converted to ACCC system input state.)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
SysCmmAcccInputState SysCmmAcccSendGetInputState( void );

#endif /* H_SYSCMM_ACCC_COMMUNICATION */
/**
 * END OF FILE
 */
