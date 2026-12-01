/*
 * syscmm_accc_communication.c
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_ACCC_COMMUNICATION
#define C_SYSCMM_ACCC_COMMUNICATION

/**
 * include
 */
#include "../src/syscmm_accc_communication.h"

/**
 * function
 */
/**
 * @fn void SysCmmAcccInit( void )
 * @brief  ACC control device communication initialization.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&dummyAcccCommunicationLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&dummyAcccCommunicationLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static int             dummyAcccCommunicationPipe[2] = {-1, -1}; /* Pipe for dummy ACC control device communication. */
static pthread_mutex_t dummyAcccCommunicationLock = PTHREAD_MUTEX_INITIALIZER;
static SysCmmAcccState dummyAcccState = ACCC_STATE_TYPE_ACTIVE; /* Dummy ACCC system state. */
/*----------------------------------------------------------*/
void SysCmmAcccInit( void )
{
    /****start****/

    LOCK(); /* ## LOCK ## */

    if ( pipe(dummyAcccCommunicationPipe) ) { SYSCMMD_ABORT("ACC control device communication initialization failure."); } /* error- > System abort!! */

    UNLOCK(); /* ## UNLOCK ## */
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmAcccStart( const char * name )
 * @brief  ACC control device communication start.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  name[in] : The name of the ACC control device.
 * @return File descriptor.
 */
int SysCmmAcccStart( const char * name )
{
    int fd = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) name;

    LOCK(); /* ## LOCK ## */

    fd = dummyAcccCommunicationPipe[0];

    UNLOCK(); /* ## UNLOCK ## */

    return fd;
}

/**
 * @fn int SysCmmAcccStop( void )
 * @brief  ACC control device communication end.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success. (Always -1)
 */
int SysCmmAcccStop( void )
{
    /****start****/

    SYSCMMD_ABORT("ACC control device communication does not stop."); /* System abort!! */
    return -1;
}

/**
 * @fn SysCmmEvent SysCmmAcccRecvEvent( void )
 * @brief  Request from ACC control device.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return Event type. (Always SYSCMM_EVENT_TYPE_NOP)
 */
SysCmmEvent SysCmmAcccRecvEvent( void )
{
    /****start****/

    SYSCMMD_ABORT("Do not communicate with ACC control device."); /* System abort!! */
    return SYSCMM_EVENT_TYPE_NOP;
}

/**
 * @fn int SysCmmAcccSendSetState( SysCmmAcccState state )
 * @brief  Set ACCC system state.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  state[in] : ACCC system state.
 * @return It's 0 in case of success. (Always 0)
 */
int SysCmmAcccSendSetState( SysCmmAcccState state )
{

    /****start****/

    LOCK(); /* ## LOCK ## */

    dummyAcccState = state;

    UNLOCK(); /* ## UNLOCK ## */

    return 0;
}

/**
 * @fn SysCmmAcccState SysCmmAcccSendGetState( void )
 * @brief  Get ACCC system state.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return ACCC system state.
 */
SysCmmAcccState SysCmmAcccSendGetState( void )
{
    SysCmmAcccState state = ACCC_STATE_TYPE_UNKNOWN;

    /****start****/

    LOCK(); /* ## LOCK ## */

    state = dummyAcccState;

    UNLOCK(); /* ## UNLOCK ## */

    return state;
}

/**
 * @fn SysCmmAcccInputState SysCmmAcccSendGetInputState( void )
 * @brief  Get ACCC system input state.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return ACCC system input state. (Always ACCC_INPUT_STATE_TYPE_WAIT)
 */
SysCmmAcccInputState SysCmmAcccSendGetInputState( void )
{
    /****start****/

    return ACCC_INPUT_STATE_TYPE_WAIT;
}

#endif /* C_SYSCMM_ACCC_COMMUNICATION */
/**
 * END OF FILE
 */
