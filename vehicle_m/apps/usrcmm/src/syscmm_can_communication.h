/*
 * syscmm_can_communication.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by S.T.
 *
 * Sho Tsuji <tsuji.sho@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_CAN_COMMUNICATION
#define H_SYSCMM_CAN_COMMUNICATION

/**
 * include
 */
#include "syscmm_common.h"

/**
 * macro
 */
/**
 * @brief Can device name.
 */
#define CAN_DRIVER "/dev/canif"

/**
 * function
 */
/**
 * @fn void SysCmmCanInit( void )
 * @brief  Initialize the communication control of the can device.
 * @date   2015.06.04
 * @author Sho Tsuji
 * @param  -
 * @return -
 */
#ifdef LINUX_TEST
static void SysCmmCanInit( void ) { return; }
static
#endif /* LINUX_TEST */
void SysCmmCanInit( void );

/**
 * @fn int SysCmmCanStart( const char * name )
 * @brief  Start the communication control of the can device.
 * @date   2015.06.04
 * @author Sho Tsuji
 * @param  name[in] : Can device name.
 * @return File descriptor.
 */
#ifdef LINUX_TEST
static int SysCmmCanStart( const char * name ) { return STDIN_FILENO; }
static
#endif /* LINUX_TEST */
int SysCmmCanStart( const char * name );

/**
 * @fn int SysCmmCanStop( void )
 * @brief  Stop the communication control of the can device.
 * @date   2015.06.04
 * @author Sho Tsuji
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmCanStop( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmCanStop( void );

/**
 * @fn int SysCmmCanRequestFromCan( void )
 * @brief  Request from the can device.
 * @date   2015.06.04
 * @author Sho Tsuji
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmCanRequestFromCan( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmCanRequestFromCan( void );

/**
 * @fn int SysCmmCanRequestFromSys( unsigned char * dataFrame )
 * @brief  Request to the can device.
 * @date   2015.06.04
 * @author Sho Tsuji
 * @param  dataFrame[in] : Data frame.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmCanRequestFromSys( unsigned char * dataFrame ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmCanRequestFromSys( unsigned char * dataFrame );

#endif /* H_SYSCMM_CAN_COMMUNICATION */
/**
 * END OF FILE
 */
