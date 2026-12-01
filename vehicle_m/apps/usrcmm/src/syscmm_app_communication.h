/*
 * syscmm_app_communication.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_APP_COMMUNICATION
#define H_SYSCMM_APP_COMMUNICATION

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn void SysCmmAppInit( void )
 * @brief  Initialize the communication control of the connection application.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmAppInit( void );

/**
 * @fn int SysCmmAppStart( const char * name )
 * @brief  Start the communication control of the connection application.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  name[in] : The name of the socket file.
 * @return File descriptor.
 */
int SysCmmAppStart( const char * name );

/**
 * @fn int SysCmmAppStop( void )
 * @brief  Stop the communication control of the connection application.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmAppStop( void );

/**
 * @fn int SysCmmAppRequestFromClient( int fd )
 * @brief  Request from the connected application client socket.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
int SysCmmAppRequestFromClient( int fd );

/**
 * @fn int SysCmmAppRequestFromServer( void )
 * @brief  Request from the connection application server socket.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmAppRequestFromServer( void );

/**
 * @fn int SysCmmAppNotificationToClient( int cc, SysCmmMsg * pMsg, SysCmmFrame * pFrame )
 * @brief  Send to the connected application client socket.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter. (-1 In the case of the broadcast transmission.)
 * @param  pMsg[in] : Message.
 * @param  pFrame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
int SysCmmAppNotificationToClient( int cc, SysCmmMsg * pMsg, SysCmmFrame * pFrame );
/*----------------------------------------------------------*/
#define SysCmmAppBroadcastToClient(_pMsg, _pFrame) SysCmmAppNotificationToClient(-1, (_pMsg), (_pFrame))
#define SysCmmAppUnicastToClient(_cc, _pMsg, _pFrame) SysCmmAppNotificationToClient((int) ((unsigned short) (_cc)), (_pMsg), (_pFrame))
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmAppClientFds( int * fds, unsigned long * pFdsNum )
 * @brief  I get all of the file descriptor.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fds[in] : Here are retrieved.
 * @param  pFdsNum[in/out] : Number that can be obtained.
 * @return It's 0 in case of success.
 */
int SysCmmAppClientFds( int * fds, unsigned long * pFdsNum );

/**
 * @fn int SysCmmAppSuspend( int isSuspend )
 * @brief  It will be suspend (or resume).
 * @date   2015.08.17
 * @author Kenji Masuda
 * @param  isSuspend[in] : It is a suspend in the case of true.
 * @return It's 0 in case of success.
 */
int SysCmmAppSuspend( int isSuspend );

/**
 * @fn int SysCmmAppRequestFromSecureServer( int fd )
 * @brief  Request from secure connection application server.
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
int SysCmmAppRequestFromSecureServer( int fd );

/**
 * @fn int SysCmmAppSecureServerFds( int * fds, unsigned long * pFdsNum )
 * @brief  Get secure connection application server socket descriptors.
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  fds[in] : Secure connection application server socket descriptors.
 * @param  pFdsNum[in/out] : Number of Secure connection application server socket descriptors.
 * @return It's 0 in case of success.
 */
int SysCmmAppSecureServerFds( int * fds, unsigned long * pFdsNum );

#endif /* H_SYSCMM_APP_COMMUNICATION */
/**
 * END OF FILE
 */
