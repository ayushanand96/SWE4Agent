/*
 * syscmm_thread_keepalive.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by T.S.
 *
 * Sho Tsuji <tsuji.sho@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_THREAD_KEEPALIVE
#define C_SYSCMM_THREAD_KEEPALIVE

/**
 * include
 */
#include "syscmm_thread_recv.h"
#include "syscmm_thread_keepalive.h"

#include <stdint.h> /* Use uintptr_t. */

/**
 * function
 */
/**
 * @fn void * SysCmmKeepAliveThread( void * pUserData )
 * @brief  thread for sending keepAlive.
 * @date   2015.06.25
 * @author Sho Tsuji
 * @param  pUserData[in] : Time until timeout. (us)
 * @return NULL
 */
/*----------------------------------------------------------*/
static int SysCmmKeepAliveThreadStopFds[2] = {-1, -1}; /* Pipes for thread stop control. */
static int SysCmmKeepAliveTimeUpdateFds[2] = {-1, -1}; /* Pipes for time update. */
/*----------------------------------------------------------*/
#define SysCmmKeepAliveThreadStopCtrlOpen()    (file_pipe(SysCmmKeepAliveThreadStopFds))
#define SysCmmKeepAliveThreadStopCtrlClose()   (file_close(SysCmmKeepAliveThreadStopFds[0]),SysCmmKeepAliveThreadStopFds[0] = -1,file_close(SysCmmKeepAliveThreadStopFds[1]),SysCmmKeepAliveThreadStopFds[1] = -1,0)
#define SysCmmKeepAliveThreadStopCtrlFd()      (SysCmmKeepAliveThreadStopFds[0])
#define SysCmmKeepAliveThreadStopCtrlRequest() (!(file_write(SysCmmKeepAliveThreadStopFds[1], "@", 1) == 1))
#define SysCmmKeepAliveThreadStopCtrlRequestRecv()                                                 \
({                                                                                                 \
    int ret = -1;                                                                                  \
    char buf[1];                                                                                   \
    if ( (file_read(SysCmmKeepAliveThreadStopFds[0], buf, 1) == 1) && buf[0] == '@' ) { ret = 0; } \
    ret;                                                                                           \
})
#define SysCmmKeepAliveThreadTimeUpdateOpen()    (file_pipe(SysCmmKeepAliveTimeUpdateFds))
#define SysCmmKeepAliveThreadTimeUpdateClose()   (file_close(SysCmmKeepAliveTimeUpdateFds[0]),SysCmmKeepAliveTimeUpdateFds[0] = -1,file_close(SysCmmKeepAliveTimeUpdateFds[1]),SysCmmKeepAliveTimeUpdateFds[1] = -1,0)
#define SysCmmKeepAliveThreadTimeUpdateFd()      (SysCmmKeepAliveTimeUpdateFds[0])
#define SysCmmKeepAliveThreadTimeUpdateRequest() (!(file_write(SysCmmKeepAliveTimeUpdateFds[1], "@", 1) == 1))
#define SysCmmKeepAliveThreadTimeUpdateRequestRecv()                                               \
({                                                                                                 \
    int ret = -1;                                                                                  \
    char buf[1];                                                                                   \
    if ( (file_read(SysCmmKeepAliveTimeUpdateFds[0], buf, 1) == 1) && buf[0] == '@' ) { ret = 0; } \
    ret;                                                                                           \
})
/*----------------------------------------------------------*/
static int SysCmmKeepAliveThreadActiveFlag = 1; /* Flag indicating KeepAlive send capability. */
/*----------------------------------------------------------*/
#define SysCmmKeepAliveThreadIsKeepAliveSend(_num, _timeout) ( ((_num) == 0) && ((_timeout).tv_sec == 0 && (_timeout).tv_usec == 0) && SysCmmKeepAliveThreadActiveFlag )
/*----------------------------------------------------------*/
static void * SysCmmKeepAliveThread( void * pUserData )
{
    fd_set         readfds;
    int            ret     = -1;
    int            max     =  0;
    int            stopfd  = SysCmmKeepAliveThreadStopCtrlFd();
    int            timefd  = SysCmmKeepAliveThreadTimeUpdateFd();
    struct timeval timeout = {0, 0};
    unsigned int   usec    = (unsigned int) (uintptr_t) pUserData;

    struct timeval * p_timeout = (usec < 0xFFFFFFFFU) ? &timeout : NULL; /* If the time determined by usec is too long, do not time out. */

    /****start****/

    while ( 1 )
    {   /* Creating select parameters. */
        FD_ZERO(&readfds);
        max = -1;
        FD_SET(stopfd, &readfds);
        if ( stopfd > max ) { max = stopfd; }
        FD_SET(timefd, &readfds);
        if ( timefd > max ) { max = timefd; }
        timeout.tv_sec  = usec / (1000 * 1000); /* This is unsigned. */
        timeout.tv_usec = usec % (1000 * 1000); /* This is unsigned. */

        /* Wait for a request. */
        if ( (ret = file_select(max + 1, &readfds, NULL, NULL, p_timeout)) < 0 ) { continue; } /* error */

        /* Time update ? */
        if ( FD_ISSET(timefd, &readfds) && !(_Bool)SysCmmKeepAliveThreadTimeUpdateRequestRecv() )
        {   /* time update. */
            SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_KEEPALIVE, 0);
            continue;
        }

        /* KeepAlive send. */
        if ( SysCmmKeepAliveThreadIsKeepAliveSend(ret, timeout) ) { SysCmmRecvRequestEventSpecific(SYSCMM_EVENT_TYPE_KEEPALIVE, 0); }

        /* Thread stop? */
        if ( FD_ISSET(stopfd, &readfds) && !(_Bool)SysCmmKeepAliveThreadStopCtrlRequestRecv() ) { break; } /* Thread stop. */
    }
    return NULL;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmKeepAliveThreadStart( unsigned long usec )
 * @brief  Thread start.
 * @date   2015.06.25
 * @author Sho Tsuji
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&SysCmmKeepAliveThreadPramLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&SysCmmKeepAliveThreadPramLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static pthread_t       SysCmmKeepAliveThreadPramThread;
static int             SysCmmKeepAliveThreadPramThreadStarted = 0;
static pthread_mutex_t SysCmmKeepAliveThreadPramLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
int SysCmmKeepAliveThreadStart( unsigned long usec )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Thread start.(SysCmmKeepAliveThread) */
    if ( SysCmmKeepAliveThreadPramThreadStarted ) { ret = 0; } /* It has already started. */
    else if ( !SysCmmKeepAliveThreadStopCtrlOpen() && !SysCmmKeepAliveThreadTimeUpdateOpen() && !pthread_create(&SysCmmKeepAliveThreadPramThread, NULL, SysCmmKeepAliveThread, (void *) usec) )
    {   /* success */
        SysCmmKeepAliveThreadPramThreadStarted = 1;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmKeepAliveThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.07.30
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmKeepAliveThreadStop( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Thread stop.(SysCmmKeepAliveThread) */
    if ( !SysCmmKeepAliveThreadPramThreadStarted ) { ret = 0; } /* Thread is not started. */
    else if ( !SysCmmKeepAliveThreadStopCtrlRequest() && !pthread_join(SysCmmKeepAliveThreadPramThread, NULL) )
    {   /* success */
        SysCmmKeepAliveThreadTimeUpdateClose();
        SysCmmKeepAliveThreadStopCtrlClose();
        SysCmmKeepAliveThreadPramThreadStarted = 0;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn void SysCmmKeepAliveSetState( int on )
 * @brief  Change keepalive state.
 * @date   2015.07.10
 * @author Kenji Masuda
 * @param  on[in] : keepalive state.
 * @return -
 */
void SysCmmKeepAliveSetState( int on )
{
    /****start****/

    SysCmmKeepAliveThreadActiveFlag = !!(_Bool)on;
    return;
}

/**
 * @fn int SysCmmKeepAliveRequest( void )
 * @brief  Keepalive request from other.
 * @date   2016.03.16
 * @author Sho Tsuji
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmKeepAliveRequest( void )
{
    int ret = -1;

    /****start****/

    LOCK(); /* ## LOCK ## */

    if ( SysCmmKeepAliveThreadPramThreadStarted ) { ret = SysCmmKeepAliveThreadTimeUpdateRequest(); }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_THREAD_KEEPALIVE */
/**
 * END OF FILE
 */
