/*
 * syscmm_thread_recv.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_THREAD_RECV
#define C_SYSCMM_THREAD_RECV

/**
 * include
 */
#include "syscmm_wait.h"
#include "syscmm_sys_communication.h"
#include "syscmm_thread_recv.h"

/**
 * struct
 */
/**
 * @brief Structure for recv request.
 */
typedef struct _stc_recv_request
{
    SysCmmFrame   frame;
    unsigned long priority;
    int           is_event_specific; /* If you specify the event, here is a true. */
    SysCmmEvent   event;
    int           is_stop; /* If the stop request, here is the true. */
} stc_recv_request;

/**
 * function
 */
/**
 * @fn int SysCmmRecvWait( stc_recv_request * pRecvRequest )
 * @brief  To wait for the queuing, and dequeue.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  pRecvRequest[in] : Recv request.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
static SysCmmWaitCtrl waitCtrl = SYSCMM_WAIT_CTRL_INITVALUE;
/*----------------------------------------------------------*/
static int SysCmmRecvWait( stc_recv_request * pRecvRequest )
{
#define TIMEOUT_US ((unsigned long) 0xFFFFFFFFU)
    int noWait = -1;

    /****start****/

    while ( (_Bool)recv_request_dequeue((char *) pRecvRequest, (unsigned long) sizeof(*pRecvRequest)) )
    {
        if ( (_Bool)SysCmmWaitTopHalf(&waitCtrl) ) { continue; } /* ## WAIT START ## */
        if ( (noWait = 0), !recv_request_empty() ) { noWait = 1; }
        if ( (_Bool)SysCmmWaitBtmHalf(&waitCtrl, noWait, TIMEOUT_US) ) { continue; }  /* ## WAIT END ## */
    }
    return 0;
#undef TIMEOUT_US
}
/*----------------------------------------------------------*/

/**
 * @fn void * SysCmmRecvThread( void * pUserData )
 * @brief  Thread to process the received information from the Sys.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  pUserData[in] : -- Do not use --
 * @return NULL
 */
/*----------------------------------------------------------*/
#define SysCmmRecvThreadIsStop(_recvRequest) (!!(_Bool)(_recvRequest).is_stop)
#define SysCmmRecvThreadStopRequest()                                                                              \
({                                                                                                                 \
    int ret = -1;                                                                                                  \
    stc_recv_request recvRequest;                                                                                  \
    memset(&recvRequest, 0x00, sizeof(recvRequest));                                                               \
    recvRequest.is_stop = 1;                                                                                       \
                                                                                                                   \
    /* I will recv. */                                                                                             \
    if ( !(_Bool)recv_request_enqueue((char *) &recvRequest, (unsigned long) sizeof(recvRequest), recvRequest.priority) ) \
    {   /* success */                                                                                              \
        SysCmmWakeup(&waitCtrl); /* ## WAKEUP ## */                                                                \
        ret = 0;                                                                                                   \
    }                                                                                                              \
    ret;                                                                                                           \
})
/*----------------------------------------------------------*/
static void * SysCmmRecvThread( void * pUserData )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pUserData;

    while (1)
    {   /* Initialize variables. */
        int ret = -1;
        stc_recv_request recvRequest;

        /* To wait for the queuing, and dequeue. */
        if ( !SysCmmRecvWait(&recvRequest) )
        {   /* success -> Run the action. */
            if ( SysCmmRecvThreadIsStop(recvRequest) ) { break; } /* Thread stop. */
            if ( recvRequest.is_event_specific )
            {   /* The event has been designated. */
                if ( !(_Bool)SysCmmFrameStateEventSpecific_StateChangeAllow(recvRequest.event) ) { ret = 0; }
            }
            else
            if ( !(_Bool)SysCmmFrameState_StateChangeAllow(&recvRequest.frame) ) { ret = 0; }
            else { /* Do nothing. */ }
        }
    }
    return NULL;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmRecvThread_TrySyncProcessing( SysCmmEvent event, SysCmmFrame * pFrame )
 * @brief  Thread to process the received information from the Sys. (Synchronous execution!!)
 * @date   2015.08.20
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in] : Transfer frame. (It is used to preferentially, to determine the event.)
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#include "syscmm_analyze.h"
/*----------------------------------------------------------*/
static int SysCmmRecvThread_TrySyncProcessing( SysCmmEvent event, SysCmmFrame * pFrame )
{
    int ret = -1;
#define LOCAL_LOCK() ((_syscmm_mutex_lock(&lock) != 0) ? -1 : 0)
#define LOCAL_UNLOCK() ((_syscmm_mutex_unlock(&lock) != 0) ? -1 : 0)
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    static const int permissionEventList[SYSCMM_EVENT_TYPE_NUM] =
    {
        0 /* BOOT_START */
       ,0 /* BOOT_COMPLETE */
       ,0 /* STOP */
       ,0 /* ACTIVATE */
       ,0 /* DEACTIVATE */
       ,1 /* REPORT */
       ,0 /* REPORT_SYSTEM */
       ,1 /* KEEPALIVE */
       ,1 /* TIME */
       ,0 /* WAKE_UP */
       ,0 /* ACC_ON_STAT */
       ,0 /* CRANKING */
       ,0 /* CHECK_STATUS */
       ,1 /* CAN */
       ,0 /* REBOOT_WARM */
       ,0 /* REBOOT_COLD */
       ,0 /* VUP_REQ */
       ,0 /* OVER_CURRENT */
       ,0 /* CRASH */
       ,0 /* SEND */
       ,1 /* ACK */
       ,0 /* NOP */
    };

    /****strart****/

    if ( (_Bool)LOCAL_LOCK() ) { return -1; } /* ## LOCK ## */

    if ( pFrame != NULL )
    {   /* I will convert the transfer frame in the event. */
        if ( (_Bool)SysCmmFrameToRecvEvent(&event, pFrame->header.ft, pFrame->dataFrame[0]) ) { event = SYSCMM_EVENT_TYPE_NUM; } /* error */
    }

    /* Is it possible immediate execution? */
    if ( event < SYSCMM_EVENT_TYPE_NUM && permissionEventList[event] )
    {   /* yes -> Immediately executable. */
        if ( pFrame != NULL )
        {   /* Run the action. */
            if ( !(_Bool)SysCmmFrameState_StateChangeDisallow(pFrame) ) { /* NOP */ } /* error -> Ignore */
        }
        else
        {   /* Run the action. (The event has been designated.) */
            if ( !(_Bool)SysCmmFrameStateEventSpecific_StateChangeDisallow(event) ) { /* NOP */ } /* error -> Ignore */
        }
        ret = 0; /* It was immediate execution. */
    }
    LOCAL_UNLOCK(); /* ## UNLOCK ## */
    return ret;
#undef LOCAL_LOCK
#undef LOCAL_UNLOCK
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmRecvThreadStart( void )
 * @brief  Thread start.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&SysCmmRecvThreadPramLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&SysCmmRecvThreadPramLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static pthread_t       SysCmmRecvThreadPramThread;
static int             SysCmmRecvThreadPramThreadStarted = 0;
static pthread_mutex_t SysCmmRecvThreadPramLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
int SysCmmRecvThreadStart( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Thread start.(SysCmmRecvThread) */
    if ( SysCmmRecvThreadPramThreadStarted ) { ret = 0; } /* It has already started. */
    else if ( !pthread_create(&SysCmmRecvThreadPramThread, NULL, SysCmmRecvThread, NULL) )
    {   /* success */
        SysCmmRecvThreadPramThreadStarted = 1;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmRecvThreadStop( void )
 * @brief  Thread stop.
 * @date   2015.07.30
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmRecvThreadStop( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    /* Thread stop.(SysCmmRecvThread) */
    if ( !SysCmmRecvThreadPramThreadStarted ) { ret = 0; } /* Thread is not started. */
    else if ( !(_Bool)SysCmmRecvThreadStopRequest() && !pthread_join(SysCmmRecvThreadPramThread, NULL) )
    {   /* success */
        SysCmmRecvThreadPramThreadStarted = 0;
        ret = 0;
    }
    else { /* Do nothing. */ }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmRecvRequest( SysCmmFrame * pFrame, unsigned long priority )
 * @brief  I will recv.
 * @date   2015.05.19
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @param  priority[in] : Priority.
 * @return It's 0 in case of success.
 */
int SysCmmRecvRequest( SysCmmFrame * pFrame, unsigned long priority )
{
    int              ret = -1;
    stc_recv_request recvRequest;

    /****start****/

    /* Thread to process the received information from the Sys. (Synchronous execution!!) */
    if ( !(_Bool)SysCmmRecvThread_TrySyncProcessing(SYSCMM_EVENT_TYPE_NUM, pFrame) ) { return 0; } /* Synchronous execution!! */

    /* Create a recv request. */
    memset(&recvRequest, 0x00, sizeof(recvRequest));
    memcpy(&recvRequest.frame, pFrame, sizeof(recvRequest.frame));
    recvRequest.priority = priority;

    /* I will recv. */
    if ( !(_Bool)recv_request_enqueue((char *) &recvRequest, (unsigned long) sizeof(recvRequest), recvRequest.priority) ) { ret = 0; }

    if ( !(_Bool)ret ) { SysCmmWakeup(&waitCtrl); } /* ## WAKEUP ## */
    return ret;
}

/**
 * @fn int SysCmmRecvRequestEventSpecific( SysCmmEvent event, unsigned long priority )
 * @brief  I will recv. (Specify event)
 * @date   2015.05.19
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  priority[in] : Priority.
 * @return It's 0 in case of success.
 */
int SysCmmRecvRequestEventSpecific( SysCmmEvent event, unsigned long priority )
{
    int              ret = -1;
    stc_recv_request recvRequest;

    /****start****/

    /* Thread to process the received information from the Sys. (Synchronous execution!!) */
    if ( !(_Bool)SysCmmRecvThread_TrySyncProcessing(event, NULL) ) { return 0; } /* Synchronous execution!! */

    /* Create a recv request. */
    memset(&recvRequest, 0x00, sizeof(recvRequest));
    recvRequest.is_event_specific = 1;
    recvRequest.event             = event;
    recvRequest.priority          = priority;

    /* I will recv. */
    if ( !(_Bool)recv_request_enqueue((char *) &recvRequest, (unsigned long) sizeof(recvRequest), recvRequest.priority) ) { ret = 0; }

    if ( !(_Bool)ret ) { SysCmmWakeup(&waitCtrl); } /* ## WAKEUP ## */
    return ret;
}

#endif /* C_SYSCMM_THREAD_RECV */
/**
 * END OF FILE
 */
