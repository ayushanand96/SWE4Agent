/*
 * syscmm_thread_send.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_THREAD_SEND
#define C_SYSCMM_THREAD_SEND

/**
 * include
 */
#include "syscmm_analyze.h"
#include "syscmm_wait.h"
#include "syscmm_sys_communication.h"
#include "syscmm_thread_keepalive.h"
#include "syscmm_thread_recv.h"
#include "syscmm_thread_send.h"

/**
 * struct
 */
/**
 * @brief Structure for send request.
 */
typedef struct _stc_send_request
{
    SysCmmFrame   frame;
    unsigned long priority;
    unsigned long retry;
    int           is_stop; /* If the stop request, here is the true. */
} stc_send_request;

/**
 * function
 */
/**
 * @fn int SysCmmSendThreadIsSkipSend( SysCmmFrame * pFrame )
 * @brief  Skip transmission?
 * @date   2016.07.29
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @return Skip transmission in the case of true.
 */
/*----------------------------------------------------------*/
static int SysCmmSendThreadSkipSendFlag = 0;
/*----------------------------------------------------------*/
static int SysCmmSendThreadIsSkipSend( SysCmmFrame * pFrame )
{
    /****start****/

    /* Skip transmission? */
    if ( SysCmmSendThreadSkipSendFlag )
    {   /* Skip transmission. -> To stop the KeepAlive when retry failed? */
        const char * stringMsg                = "Not be parsed";
        const char * stringFrameType          = "Not be parsed";
        const char * stringAndroidCommandType = "Not be parsed";
        int          isAck                    = (SysCmmJudgACK(pFrame->header.ft));
        int          isSendOK                 = ((_Bool)SysCmmAnalyseSendFrame(NULL, 0, pFrame->header.ft, pFrame->dataFrame[0], NULL, NULL, &stringFrameType, &stringAndroidCommandType) ? 0 : 1);
        if ( (_Bool)SysCmmJudgSendRetryFailureToAbort(pFrame->header.ft, pFrame->dataFrame[0]) )
        {   /* yes -> KeepAlive stop. */
            SysCmmKeepAliveSetState(0);
            stringMsg = "KeepAlive stop";
            SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("KeepAlive stop, Because skip command transmission. (Command=cc:(0x%04x), ft:(%s:[%s]), androidCmdType:(%s))"
                , (int) pFrame->header.cc
                , stringFrameType, (isAck ? "ACK" : "NML"), stringAndroidCommandType
            );
        }
        else if ( (pFrame->header.cc != 0) && !isAck && isSendOK ) /* This is unsigned. */
        {   /* no -> NACK notification. */
            SysCmmFrame ack_frame;
            char *      ack_frame_arry = (char *) &ack_frame;
            memset(&ack_frame, 0x00, sizeof(ack_frame));
            ack_frame_arry[0] = (((unsigned short) pFrame->header.cc & (unsigned short) 0x00FF) >> 0);
            ack_frame_arry[1] = (((unsigned short) pFrame->header.cc & (unsigned short) 0xFF00) >> 8);
            ack_frame_arry[2] = SYSCMM_FT_MASTER_ACK;
            ack_frame_arry[3] = 0x01;
            calc_bcc((const unsigned char *) ack_frame_arry, (unsigned long) (4), (unsigned char *) &ack_frame_arry[4]);
            SysCmmRecvRequest(&ack_frame, 0);
            stringMsg = "NACK notification";
        }
        else { stringMsg = "Not NACK notification"; } /* no -> Not NACK notification. */

        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Skip transmission!! (%s) cc:(0x%04x), ft:(%s:[%s]), androidCmdType:(%s), EVENT Check:(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
            , stringMsg
            , (int) pFrame->header.cc
            , stringFrameType, (isAck ? "ACK" : "NML"), stringAndroidCommandType
            , (isSendOK ? "OK" : "NG")
        );
        return 1; /* Skip transmission. */
    }
    return 0; /* Do not skip transmission. */
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmSendWait( stc_send_request * pSendRequest )
 * @brief  To wait for the queuing, and dequeue.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  pSendRequest[in] : Send request.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
static SysCmmWaitCtrl waitCtrl = SYSCMM_WAIT_CTRL_INITVALUE;
/*----------------------------------------------------------*/
static int SysCmmSendWait( stc_send_request * pSendRequest )
{
#define TIMEOUT_US ((unsigned long) 0xFFFFFFFFU)
    int noWait = -1;

    /****start****/

    while ( (_Bool)send_request_dequeue((char *) pSendRequest, (unsigned long) sizeof(*pSendRequest)) )
    {
        if ( (_Bool)SysCmmWaitTopHalf(&waitCtrl) ) { continue; } /* ## WAIT START ## */
        if ( (noWait = 0), !send_request_empty() ) { noWait = 1; }
        if ( (_Bool)SysCmmWaitBtmHalf(&waitCtrl, noWait, TIMEOUT_US) ) { continue; }  /* ## WAIT END ## */
    }
    return 0;
#undef TIMEOUT_US
}
/*----------------------------------------------------------*/

/**
 * @fn void * SysCmmSendThread( void * pUserData )
 * @brief  Thread to process the received information from the Sys.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  pUserData[in] : -- Do not use --
 * @return NULL
 */
/*----------------------------------------------------------*/
#define SysCmmSendThreadIsStop(_sendRequest) (!!(_sendRequest).is_stop)
#define SysCmmSendThreadStopRequest()                                                                              \
({                                                                                                                 \
    int ret = -1;                                                                                                  \
    stc_send_request sendRequest;                                                                                  \
    memset(&sendRequest, 0x00, sizeof(sendRequest));                                                               \
    sendRequest.is_stop = 1;                                                                                       \
                                                                                                                   \
    /* I will send. */                                                                                             \
    if ( !(_Bool)send_request_enqueue((char *) &sendRequest, (unsigned long) sizeof(sendRequest), sendRequest.priority) ) \
    {   /* success */                                                                                              \
        SysCmmWakeup(&waitCtrl); /* ## WAKEUP ## */                                                                \
        ret = 0;                                                                                                   \
    }                                                                                                              \
    ret;                                                                                                           \
})
/*----------------------------------------------------------*/
static void * SysCmmSendThread( void * pUserData )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pUserData;

    /* If KeepAlive is stopped, restart it. */
    SysCmmKeepAliveSetState(1);

    /* Wait that SYS is started. */
    usleep_safe((useconds_t) settings_get_from_key("SYSCMM_SYS_START_UP_LATENCY_US", 0));

    while (1)
    {   /* Initialize variables. */
        int ret = -1;
        stc_send_request sendRequest;

        /* To wait for the queuing, and dequeue. */
        if ( !SysCmmSendWait(&sendRequest) )
        {   /* success -> Write the transfer frame. */
            if ( SysCmmSendThreadIsStop(sendRequest) ) { break; } /* Thread stop. */
            if ( SysCmmSendThreadIsSkipSend(&sendRequest.frame) ) { continue; } /* Skip transmission. */
            switch ( SysCmmFrameSend(&sendRequest.frame) )
            {
            case 0: /* success */
                ret = 0;
                break;
            case 1: /* timeout */
                /* Queuing! */
                if ( ((_Bool)sendRequest.retry--) && !(_Bool)SysCmmSendRequest(&sendRequest.frame, SYSCMM_SEND_PRY_MAX, sendRequest.retry) ) { ret = 1; } /* retry */
                if ( ret == 1 ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Retransmits!! (CC:0x%04x) (The remaining number of retries:%d)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) sendRequest.frame.header.cc, (int) sendRequest.retry); }
                else
                {   /* Retry failure. -> To stop the KeepAlive when retry failed? */
                    if ( SysCmmJudgSendRetryFailureToAbort(sendRequest.frame.header.ft, sendRequest.frame.dataFrame[0]) )
                    {   /* yes -> KeepAlive stop. */
                        SysCmmKeepAliveSetState(0);
                        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Retry failure!! -> KeepAlive stop!! (CC:0x%04x)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) sendRequest.frame.header.cc);
                        SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE("KeepAlive stop, Because command transmission failed. (Command=cc:(0x%04x))"
                            , (int) sendRequest.frame.header.cc
                        );
                    }
                    else
                    {   /* no -> NOP */
                        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Retry failure!! (CC:0x%04x)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) sendRequest.frame.header.cc);
                    }
                }
                break;
            case -1: /* error */
                break;
            default:
                /* NOP */
                break;
            }
        }
    }
    return NULL;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmSendThreadStart( void )
 * @brief  Thread start.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&SysCmmSendThreadPramLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&SysCmmSendThreadPramLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static pthread_t       SysCmmSendThreadPramThread;
static int             SysCmmSendThreadPramThreadStarted = 0;
static pthread_mutex_t SysCmmSendThreadPramLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
int SysCmmSendThreadStart( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Thread start.(SysCmmSendThread) */
    if ( SysCmmSendThreadPramThreadStarted ) { ret = 0; } /* It has already started. */
    else if ( !pthread_create(&SysCmmSendThreadPramThread, NULL, SysCmmSendThread, NULL) )
    {   /* success */
        SysCmmSendThreadPramThreadStarted = 1;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmSendThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.07.30
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmSendThreadStop( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Thread stop.(SysCmmSendThread) */
    if ( !SysCmmSendThreadPramThreadStarted ) { ret = 0; } /* Thread is not started. */
    else if ( !(_Bool)SysCmmSendThreadStopRequest() && !pthread_join(SysCmmSendThreadPramThread, NULL) )
    {   /* success */
        SysCmmSendThreadPramThreadStarted = 0;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmSendRequest( SysCmmFrame * pFrame, unsigned long priority, unsigned long retry )
 * @brief  I will send.
 * @date   2015.05.19
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @param  priority[in] : Priority.
 * @param  retry[in] : The number of retries.
 * @return It's 0 in case of success.
 */
int SysCmmSendRequest( SysCmmFrame * pFrame, unsigned long priority, unsigned long retry )
{
    int              ret = -1;
    stc_send_request sendRequest;

    /****start****/

    /* Create a send request. */
    memset(&sendRequest, 0x00, sizeof(sendRequest));
    memcpy(&sendRequest.frame, pFrame, sizeof(sendRequest.frame));
    sendRequest.priority = priority;
    sendRequest.retry    = retry;

    /* I will send. */
    if ( !(_Bool)send_request_enqueue((char *) &sendRequest, (unsigned long) sizeof(sendRequest), sendRequest.priority) ) { ret = 0; }

    if ( !(_Bool)ret ) { SysCmmWakeup(&waitCtrl); } /* ## WAKEUP ## */
    return ret;
}

/**
 * @fn void SysCmmSkipSend( int on )
 * @brief  Start / Stop skip transmission.
 * @date   2016.07.29
 * @author Kenji Masuda
 * @param  on[in] : If the start is true.
 * @return -
 */
void SysCmmSkipSend( int on )
{
    /****start****/

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s skip transmission.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ((_Bool)on ? "Start" : "Stop"));
    SysCmmSendThreadSkipSendFlag = !!(_Bool)on;
    return;
}

#endif /* C_SYSCMM_THREAD_SEND */
/**
 * END OF FILE
 */
