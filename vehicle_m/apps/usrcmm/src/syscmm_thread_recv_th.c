/*
 * syscmm_thread_recv_th.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_THREAD_RECV_TH
#define C_SYSCMM_THREAD_RECV_TH

/**
 * include
 */
#include "syscmm_sys_communication.h"
#include "syscmm_app_communication.h"
#include "syscmm_accc_communication.h"
#include "syscmm_can_communication.h"
#include "syscmm_thread_recv.h"
#include "syscmm_thread_recv_th.h"

/**
 * function
 */
/**
 * @fn void * SysCmmRecvTopHalfThread( void * pUserData )
 * @brief  Communication thread.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  pUserData[in] : Mode information.
 * @return NULL
 */
/*----------------------------------------------------------*/
static int SysCmmRecvTopHalfThreadStopFds[2] = {-1, -1}; /* Pipes for thread stop control. */
/*----------------------------------------------------------*/
#define SysCmmRecvTopHalfThreadStopCtrlOpen()    (file_pipe(SysCmmRecvTopHalfThreadStopFds))
#define SysCmmRecvTopHalfThreadStopCtrlClose()   (file_close(SysCmmRecvTopHalfThreadStopFds[0]),SysCmmRecvTopHalfThreadStopFds[0] = -1,file_close(SysCmmRecvTopHalfThreadStopFds[1]),SysCmmRecvTopHalfThreadStopFds[1] = -1,0)
#define SysCmmRecvTopHalfThreadStopCtrlFd()      (SysCmmRecvTopHalfThreadStopFds[0])
#define SysCmmRecvTopHalfThreadStopCtrlRequest() (!(file_write(SysCmmRecvTopHalfThreadStopFds[1], "@", 1) == 1))
#define SysCmmRecvTopHalfThreadStopCtrlRequestRecv()                                                 \
({                                                                                                   \
    int ret = -1;                                                                                    \
    char buf[1];                                                                                     \
    if ( (file_read(SysCmmRecvTopHalfThreadStopFds[0], buf, 1) == 1) && buf[0] == '@' ) { ret = 0; } \
    ret;                                                                                             \
})
/*----------------------------------------------------------*/
typedef struct _stc_syscmm_recv_top_half_thread_mode
{
    int fdSys;
    int fdAppServer;
    int fdAccc;
    int fdCan;
    int isAppToSys;
} SysCmmRecvTopHalfThreadMode;
/*----------------------------------------------------------*/
#define SysCmmRecvTopHalfThreadModeToString(_msg, _fdSys, _fdAppServer, _isSuspendApp, _fdAccc, _fdCan, _fdAppClient, _fdAppClientNum)  \
({                                                                                                                                      \
    unsigned long i = 0;                                                                                                                \
    char fdAppClientString[256] = "";                                                                                                   \
    char fdAppClientStringTmp[256] = "";                                                                                                \
    for ( i = 0; i < (_fdAppClientNum); i++ )                                                                                           \
    {   /* Connection application client socket is terminated. */                                                                       \
        snprintf(fdAppClientString, sizeof(fdAppClientString), "%s%s%d", fdAppClientStringTmp, ((i == 0) ? "":","), (_fdAppClient)[i]); \
        snprintf(fdAppClientStringTmp, sizeof(fdAppClientStringTmp), "%s", fdAppClientString);                                          \
    }                                                                                                                                   \
    snprintf((_msg), sizeof((_msg)), "Sys(%d), Application server(%d:%s), Accc(%d), Can(%d), Application client(%lu:%s)"                \
        , (_fdSys), (_fdAppServer), ((_isSuspendApp) ? "Suspend":"Active"), (_fdAccc), (_fdCan), (_fdAppClientNum), fdAppClientString); \
    (_msg);                                                                                                                             \
})
/*----------------------------------------------------------*/
static void * SysCmmRecvTopHalfThread( void * pUserData )
{
    int                           stopfd          = SysCmmRecvTopHalfThreadStopCtrlFd();
    SysCmmFrame                   frame;
    fd_set                        readfds;
    SysCmmRecvTopHalfThreadMode * pMode           = (SysCmmRecvTopHalfThreadMode *) pUserData;
    int                           fdAppClients[CONFIG_CONNECT_APP_NUM];
    unsigned long                 fdAppClientsNum = sizeof(fdAppClients)/sizeof(int);
    int                           fdSys           = pMode->fdSys;
    int                           fdAppServer     = pMode->fdAppServer;
    int                           fdAccc          = pMode->fdAccc;
    int                           fdCan           = pMode->fdCan;
    int                           max             =  0;
    unsigned long                 i               =  0;
    int                           ret             = -1;
    SysCmmEvent                   event           = SYSCMM_EVENT_TYPE_NOP;
    char                          msg[256]        = "";
    int                           fdAppSecureServers[32]; /* Secure connection application server socket descriptors. */
    unsigned long                 fdAppSecureServersNum = (sizeof(fdAppSecureServers) / sizeof(int)); /* Number of Secure connection application server socket descriptors. */

    /****start****/

    /* Get secure connection application server socket descriptors. */
    if ( fdAppServer < 0 ) { fdAppSecureServersNum = 0; } /* Reject. */
    else if ( (_Bool)SysCmmAppSecureServerFds(fdAppSecureServers, &fdAppSecureServersNum) ) { fdAppSecureServersNum = 0; } /* Reject. */
    else { /* Do nothing. */ }

    /* App server communication (It will be suspend or resume.) */
    SysCmmAppSuspend(!(_Bool)pMode->isAppToSys);

    while ( 1 )
    {   /******************************/
        /* Acceptance preparation.    */
        /******************************/
#ifdef RECV_INTERVAL_TIME_SEC
        sleep(RECV_INTERVAL_TIME_SEC); /* Wait a little. */
#endif /* RECV_INTERVAL_TIME_SEC */

        /* Read file descriptor initialization. */
        FD_ZERO(&readfds);
        max = -1;
        FD_SET(stopfd, &readfds);
        if ( stopfd > max ) { max = stopfd; }

        /* Acceptance preparation. (Sys communication.) */
        if ( fdSys >= 0 )
        {   /* Accepts. */
            FD_SET(fdSys, &readfds);
            if ( fdSys > max ) { max = fdSys; }
        }

        /* Acceptance preparation. (Application server communication.) */
        if ( fdAppServer >= 0 )
        {   /* Accepts. */
            FD_SET(fdAppServer, &readfds);
            if ( fdAppServer > max ) { max = fdAppServer; }
        }

        /* Acceptance preparation. (Secure connection application servers communication.) */
        for ( i = 0; i < fdAppSecureServersNum; i++ )
        {   /* Accepts. */
            FD_SET(fdAppSecureServers[i], &readfds);
            if ( fdAppSecureServers[i] > max ) { max = fdAppSecureServers[i]; }
        }

        /* Acceptance preparation. (Accc communication.) */
        if ( fdAccc >= 0 )
        {   /* Accepts. */
            FD_SET(fdAccc, &readfds);
            if ( fdAccc > max ) { max = fdAccc; }
        }

        /* Acceptance preparation. (Can communication.) */
        if ( fdCan >= 0 )
        {   /* Accepts. */
            FD_SET(fdCan, &readfds);
            if ( fdCan > max ) { max = fdCan; }
        }

        /* Acceptance preparation. (All application client communication.) */
        if ( fdAppServer >= 0 )
        {   /* Accepts. */
            if ( ((fdAppClientsNum = sizeof(fdAppClients) / sizeof(int)), !(_Bool)SysCmmAppClientFds(fdAppClients, &fdAppClientsNum)) )
            {   /* Acceptance preparation. (Application client communication.) */
                for ( i = 0; i < fdAppClientsNum; i++ ) { FD_SET(fdAppClients[i], &readfds); if ( fdAppClients[i] > max ) { max = fdAppClients[i]; } }
            }
            else { continue; } /* error */
        }
        else { fdAppClientsNum = 0; } /* Reject. */
        /******************************/

//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>*****************************************************************************\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>* {%s}\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, SysCmmRecvTopHalfThreadModeToString(msg, fdSys, fdAppServer, !pMode->isAppToSys, fdAccc, fdCan, fdAppClients, fdAppClientsNum));

        /* Wait for a request. */
        if ( (ret = file_select(max + 1, &readfds, NULL, NULL, NULL)) < 0 ) { continue; } /* error */

        /******************************/
        /* Sys communication.         */
        /******************************/

        /* Sys communication? */
        if ( (ret > 0) && (fdSys >= 0) && FD_ISSET(fdSys, &readfds) )
        {   /* Sys communication. */
            snprintf(msg, sizeof(msg), "Success!");
            if ( !(_Bool)SysCmmFrameRecv(&frame) )
            {   /* success */
                static unsigned short ccLast = 0x0000;
                if ( (SYSCMM_FT_MASTER_ACK != frame.header.ft) && (!(0x0001 <= frame.header.cc && frame.header.cc <= 0x7FFF) || (frame.header.cc == ccLast)) ) { snprintf(msg, sizeof(msg), "This frame is ignored! (CC:0x%04x)", frame.header.cc); } /* ignore */ /* This is unsigned. */
                else
                if ( (_Bool)SysCmmRecvRequest(&frame, 0) ) { snprintf(msg, sizeof(msg), "This frame is ignored unintentionally! (CC:0x%04x)", frame.header.cc); } /* error */
                else if ( (SYSCMM_FT_MASTER_ACK != frame.header.ft) ) { ccLast = frame.header.cc; }
                else { /* Do nothing. */ }
            }
            else { snprintf(msg, sizeof(msg), "It failed to frame reception!"); } /* error */
//            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result. : from Sys (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg);
            if ( strcmp(msg, "Success!") ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result Error. : from Sys (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg); }
        }
        /******************************/

        /******************************/
        /* Application communication. */
        /******************************/

        /* Application server communication? */
        if ( (ret > 0) && (fdAppServer >= 0) && FD_ISSET(fdAppServer, &readfds) )
        {   /* Application server communication. */
            snprintf(msg, sizeof(msg), "Success!");
            if ( (_Bool)SysCmmAppRequestFromServer() ) { snprintf(msg, sizeof(msg), "It failed to communicate the start of the application!"); } /* error */
//            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result. : from Application server (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg);
            if ( strcmp(msg, "Success!") ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result Error. : from Application server (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg); }
        }

        /* Secure connection application servers communication. */
        for ( i = 0; i < fdAppSecureServersNum; i++ )
        {   /* Secure connection application server communication? */
            if ( (ret > 0) && (fdAppSecureServers[i] >= 0) && FD_ISSET(fdAppSecureServers[i], &readfds) )
            {   /* Secure connection application server communication. */
                snprintf(msg, sizeof(msg), "Success!");
                if ( (_Bool)SysCmmAppRequestFromSecureServer(fdAppSecureServers[i]) ) { snprintf(msg, sizeof(msg), "It failed to communicate the start of the application!"); } /* error */
                if ( strcmp(msg, "Success!") ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result Error. : from Secure connection application server (%d) (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fdAppSecureServers[i], msg); }
            }
        }

        /* Application client communication? */
        for ( i = 0; i < fdAppClientsNum; i++ )
        {   /* All application client communication. */
            if ( (ret > 0) && (fdAppClients[i] >= 0) && FD_ISSET(fdAppClients[i], &readfds) )
            {   /* Application client communication. */
                snprintf(msg, sizeof(msg), "Success!");
                if ( (_Bool)SysCmmAppRequestFromClient(fdAppClients[i]) ) { snprintf(msg, sizeof(msg), "It failed to communicate with the application!"); } /* error */
//                SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result. : from Application client:%d (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fdAppClients[i], msg);
                if ( strcmp(msg, "Success!") ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result Error. : from Application client:%d (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fdAppClients[i], msg); }
            }
        }
        /******************************/

        /******************************/
        /* Accc communication.        */
        /******************************/

        /* Accc communication? */
        if ( (ret > 0) && (fdAccc >= 0) && FD_ISSET(fdAccc, &readfds) )
        {   /* Accc communication. */
            snprintf(msg, sizeof(msg), "Success!");
            if ( (event = SysCmmAcccRecvEvent()) != SYSCMM_EVENT_TYPE_NOP )
            {   /* success */
                if ( (_Bool)SysCmmRecvRequestEventSpecific(event, 0) ) { snprintf(msg, sizeof(msg), "Requests from this Accc is ignored unintentionally!"); } /* error */
            }
            else { snprintf(msg, sizeof(msg), "It failed to receipt of a request from Accc!"); } /* error */
//            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result. : from Accc (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg);
            if ( strcmp(msg, "Success!") ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result Error. : from Accc (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg); }
        }
        /******************************/

        /******************************/
        /* Can communication.         */
        /******************************/

        /* Can communication? */
        if ( (ret > 0) && (fdCan >= 0) && FD_ISSET(fdCan, &readfds) )
        {   /* Can communication. */
            snprintf(msg, sizeof(msg), "Success!");
            if ( (_Bool)SysCmmCanRequestFromCan() ) { snprintf(msg, sizeof(msg), "It failed to receipt of a request from Can!"); } /* error */
//            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result. : from Can (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg);
            if ( strcmp(msg, "Success!") ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>* Communication Result Error. : from Can (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, msg); }
        }
        /******************************/

//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<*****************************************************************************\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

        /* Thread stop? */
        if ( FD_ISSET(stopfd, &readfds) && !(_Bool)SysCmmRecvTopHalfThreadStopCtrlRequestRecv() ) { break; } /* Thread stop. */
    }
    return NULL;
}
/*----------------------------------------------------------*/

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
#define LOCK() ((_syscmm_mutex_lock(&SysCmmRecvTopHalfThreadPramLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&SysCmmRecvTopHalfThreadPramLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static pthread_t       SysCmmRecvTopHalfThreadPramThread;
static int             SysCmmRecvTopHalfThreadPramThreadStarted = 0;
static pthread_mutex_t SysCmmRecvTopHalfThreadPramLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
int SysCmmRecvTopHalfThreadStart( int fdSys, int fdAppServer, int isAppToSys, int fdAccc, int fdCan )
{
    /*----------------------------------------------------------*/
    static SysCmmRecvTopHalfThreadMode mode; /* This is also referred to in "SysCmmRecvTopHalfThread()"! */
    /*----------------------------------------------------------*/
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Set the mode information. */
    mode.fdSys       = fdSys;
    mode.fdAppServer = fdAppServer;
    mode.fdAccc      = fdAccc;
    mode.fdCan       = fdCan;
    mode.isAppToSys  = isAppToSys;

    /* Thread start.(SysCmmRecvTopHalfThread) */
    if ( SysCmmRecvTopHalfThreadPramThreadStarted ) { ret = 0; } /* It has already started. */
    else if ( !SysCmmRecvTopHalfThreadStopCtrlOpen() && !pthread_create(&SysCmmRecvTopHalfThreadPramThread, NULL, SysCmmRecvTopHalfThread, (void *) &mode) )
    {   /* success */
        SysCmmRecvTopHalfThreadPramThreadStarted = 1;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmRecvTopHalfThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmRecvTopHalfThreadStop( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Thread stop.(SysCmmRecvTopHalfThread) */
    if ( !SysCmmRecvTopHalfThreadPramThreadStarted ) { ret = 0; } /* Thread is not started. */
    else if ( !SysCmmRecvTopHalfThreadStopCtrlRequest() && !pthread_join(SysCmmRecvTopHalfThreadPramThread, NULL) )
    {   /* success */
        SysCmmRecvTopHalfThreadStopCtrlClose();
        SysCmmRecvTopHalfThreadPramThreadStarted = 0;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_THREAD_RECV_TH */
/**
 * END OF FILE
 */
