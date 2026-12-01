/*
 * syscmm_can_communication.c
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_CAN_COMMUNICATION
#define C_SYSCMM_CAN_COMMUNICATION

/**
 * include
 */
#include "../src/syscmm_can_communication.h"

/**
 * function
 */
/**
 * @fn void SysCmmCanInit( void )
 * @brief  Can device communication initialization.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&dummyCanCommunicationLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&dummyCanCommunicationLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static int             dummyCanCommunicationPipe[2] = {-1, -1}; /* Pipe for dummy ACC control device communication. */
static pthread_mutex_t dummyCanCommunicationLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
void SysCmmCanInit( void )
{
    /****start****/

    LOCK(); /* ## LOCK ## */

    if ( pipe(dummyCanCommunicationPipe) ) { SYSCMMD_ABORT("Can device communication initialization failure."); } /* error- > System abort!! */

    UNLOCK(); /* ## UNLOCK ## */
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmCanStart( const char * name )
 * @brief  Can device communication start.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  name[in] : Can device name.
 * @return File descriptor.
 */
int SysCmmCanStart( const char * name )
{
    int fd = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) name;

    LOCK(); /* ## LOCK ## */

    fd = dummyCanCommunicationPipe[0];

    UNLOCK(); /* ## UNLOCK ## */

    return fd;
}

/**
 * @fn int SysCmmCanStop( void )
 * @brief  Can device communication end.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success. (Always -1)
 */
int SysCmmCanStop( void )
{
    /****start****/

    SYSCMMD_ABORT("CAN communication does not stop."); /* System abort!! */
    return -1;
}

/**
 * @fn int SysCmmCanRequestFromCan( void )
 * @brief  Request from can device.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success. (Always -1)
 */
int SysCmmCanRequestFromCan( void )
{
    /****start****/

    SYSCMMD_ABORT("Do not communicate with CAN. (SoC)"); /* System abort!! */
    return -1;
}

/**
 * @fn int SysCmmCanRequestFromSys( unsigned char * dataFrame )
 * @brief  Request to can device.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  dataFrame[in] : Data frame.
 * @return It's 0 in case of success. (Always -1)
 */
int SysCmmCanRequestFromSys( unsigned char * dataFrame )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) dataFrame;

    SYSCMMD_ABORT("Do not communicate with CAN. (SYSuCOM)"); /* System abort!! */
    return -1;
}

#endif /* C_SYSCMM_CAN_COMMUNICATION */
/**
 * END OF FILE
 */
