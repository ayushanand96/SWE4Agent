/*
 * usrcmm_communication.c
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_USRCMM_COMMUNICATION
#define C_USRCMM_COMMUNICATION

/**
 * include
 */
#include <fcntl.h>
#include <usrcmm_format.h>
#include "syscmm_format.h"
#include "usrcmm_common.h"
#include "usrcmm_communication.h"
#ifdef LINUX_TEST
#ifdef SYSC_APP_LISTEN_SOCKET
#undef SYSC_APP_LISTEN_SOCKET
#endif /* SYSC_APP_LISTEN_SOCKET */
#define SYSC_APP_LISTEN_SOCKET "../../../apps/usrcmm/src/app_connect_unix_domain"
#endif /* LINUX_TEST */

/**
 * macro
 */
/**
 * @brief ACK timeout time.
 */
#define ACK_TIMEOUT_MS ((unsigned long) (750))

/**
 * @brief Wait time between reconnect attempts when the SYSuCOM socket read fails.
 */
#define USRCMM_RECONNECT_WAIT_USEC ((unsigned long) (200000))

/**
 * @brief Choose smaller one.
 */
#define MIN(a, b) ((((unsigned long long)(a)) >= ((unsigned long long)(b))) ? ((unsigned long long)(b)) : ((unsigned long long)(a)))

/**
 * @brief Convert frame type to user data frame type.
 */
#define CONV_TO_USR_FT(_ft)                                                                            \
({                                                                                                     \
    unsigned char __usr_ft = USR_DATA_FRAME_TYPE_UNKNOWN;                                              \
    unsigned char __ft = (unsigned char) (_ft);                                                        \
    switch ( __ft )                                                                                    \
    {                                                                                                  \
    case SYSCMM_FT_MASTER_NORMAL : __usr_ft = USR_DATA_FRAME_TYPE_NORMAL; break; /* Normal command. */ \
    case SYSCMM_FT_STATUS :                                                                            \
    case SYSCMM_FT_MASTER_STATUS : __usr_ft = USR_DATA_FRAME_TYPE_STATUS; break; /* Status command. */ \
    case SYSCMM_FT_MASTER_GANET :  __usr_ft = USR_DATA_FRAME_TYPE_GANET;  break; /* GA-NET command. */ \
    default :                                                                                          \
        /* NOP */                                                                                      \
        break;                                                                                         \
    }                                                                                                  \
    (__usr_ft);                                                                                        \
})

/**
 * @brief Convert user data frame type to frame type.
 */
#define CONV_TO_FT(_usr_ft)                                                                       \
({                                                                                                \
    unsigned char __usr_ft = (unsigned char) (_usr_ft);                                           \
    unsigned char __ft = 0xff;                                                                    \
    switch ( __usr_ft )                                                                           \
    {                                                                                             \
    case USR_DATA_FRAME_TYPE_NORMAL : __ft = SYSCMM_FT_SLAVE_NORMAL; break; /* Normal command. */ \
    case USR_DATA_FRAME_TYPE_STATUS : __ft = SYSCMM_FT_SLAVE_STATUS; break; /* Status command. */ \
    case USR_DATA_FRAME_TYPE_GANET :  __ft = SYSCMM_FT_SLAVE_GANET;  break; /* GA-NET command. */ \
    default :                                                                                     \
        /* NOP */                                                                                 \
        break;                                                                                    \
    }                                                                                             \
    (__ft);                                                                                       \
})

/**
 * struct
 */
/**
 * @brief Structure for user communication control information.
 */
/*----------------------------------------------------------*/
typedef enum _e_usrcmm_ctrl_status_type
{
    USRCMM_CTRL_STATUS_TYPE_UNKNOWN = 0,
    USRCMM_CTRL_STATUS_TYPE_ACTIVE,
    USRCMM_CTRL_STATUS_TYPE_NUM,
} e_usrcmm_ctrl_status_type;
/*----------------------------------------------------------*/
typedef struct _stc_usrcmm_ctrl
{
    int                       fds_recv_thread_stop[2]; /* Pipe for stopping receive thread. */
    int                       fds_cb_thread_stop[2]; /* Pipe for stopping callback thread. */
    int                       fds_cb_thread_request[2]; /* Pipe for sending and receiving callback information. */
    int                       fds_ack[2]; /* Pipe for ACK notification. */
    int                       fd_sys; /* Socket for SYSuCOM communication. */
    char                      domain_name[128]; /* Socket file name (saved so the receive
                                                    thread can reconnect after a read failure). */
    pthread_t                 thread_recv; /* Receive thread information. */
    pthread_t                 thread_cb; /* Callback thread information. */
    pthread_mutex_t           lock; /* Lock for SYSuCOM communication. */
    e_usrcmm_ctrl_status_type status; /* User communication control information status. */
    cbFuncType                cb_func; /* Callback function. */
    void *                    p_ext; /* Extra data. */
} stc_usrcmm_ctrl;
/*----------------------------------------------------------*/
#define all_parameters_init(_p_usrcmm_ctrl) /* Parameters initialization. */    \
({                                                                              \
    stc_usrcmm_ctrl * __p_usrcmm_ctrl = ((stc_usrcmm_ctrl *) (_p_usrcmm_ctrl)); \
    (void) memset(__p_usrcmm_ctrl, 0x00, sizeof(*__p_usrcmm_ctrl));             \
    __p_usrcmm_ctrl->fds_recv_thread_stop[0] = -1;                              \
    __p_usrcmm_ctrl->fds_recv_thread_stop[1] = -1;                              \
    __p_usrcmm_ctrl->fds_cb_thread_stop[0] = -1;                                \
    __p_usrcmm_ctrl->fds_cb_thread_stop[1] = -1;                                \
    __p_usrcmm_ctrl->fds_cb_thread_request[0] = -1;                             \
    __p_usrcmm_ctrl->fds_cb_thread_request[1] = -1;                             \
    __p_usrcmm_ctrl->fds_ack[0] = -1;                                           \
    __p_usrcmm_ctrl->fds_ack[1] = -1;                                           \
    __p_usrcmm_ctrl->fd_sys = -1;                                               \
    (0);                                                                        \
})
/*----------------------------------------------------------*/

/**
 * function (Local)
 */
/**
 * @fn int usrcmm_communication_start( stc_usrcmm_ctrl * p_usrcmm_ctrl, const char * domain_name, void * cb_thread_func, void * recv_thread_func, cbFuncType * cb_func, void * p_ext )
 * @brief  User communication control start. (Be sure to lock when you call!)
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_usrcmm_ctrl[in] : User communication control information.
 * @param  domain_name[in] : Socket file name.
 * @param  cb_thread_func[in] : Callback thread function.
 * @param  recv_thread_func[in] : Receive thread function.
 * @param  cb_func[in] : Callback function.
 * @param  p_ext[in] : Extra data.
 * @return It's 0 in case of success.
 */
static int usrcmm_communication_start( stc_usrcmm_ctrl * p_usrcmm_ctrl, const char * domain_name, void * cb_thread_func, void * recv_thread_func, cbFuncType cb_func, void * p_ext )
{
    int ret = -1;

    /****start****/

    /* Arguments is checked. */
    if ( (p_usrcmm_ctrl == NULL) || (domain_name == NULL) || (cb_thread_func == NULL) || (recv_thread_func == NULL) ) { return -1; } /* Invalid arguments. */

    /* Cheack status. */
    if ( p_usrcmm_ctrl->status != USRCMM_CTRL_STATUS_TYPE_UNKNOWN ) { return -1; } /* Invalid status. */

    /* Status change. */
    p_usrcmm_ctrl->status = USRCMM_CTRL_STATUS_TYPE_ACTIVE;

    /* Save the socket path so the receive thread can reconnect to it later if needed. */
    (void) snprintf(p_usrcmm_ctrl->domain_name, sizeof(p_usrcmm_ctrl->domain_name), "%s", domain_name);

    /* Register callback function. */
    p_usrcmm_ctrl->cb_func = cb_func;

    /* Set extra data. */
    p_usrcmm_ctrl->p_ext = p_ext;

    (void) safe_mutex_init(&p_usrcmm_ctrl->lock); /* ## Lock initialization. (For SYSuCOM communication) ## */

    /* Socket connection. */
    if ( (p_usrcmm_ctrl->fd_sys = safe_socket_connect(domain_name)) >= 0 )
    {   /* success -> Pipe (ACK) create. */
        safe_pipe_create(p_usrcmm_ctrl->fds_ack, 0);

        /* Pipe (Callback request) create. */
        safe_pipe_create(p_usrcmm_ctrl->fds_cb_thread_request, O_NONBLOCK);

        /* Thread start. (Receive thread) */
        if ( !(_Bool)safe_thread_start(&p_usrcmm_ctrl->thread_recv, (void *) recv_thread_func, (void *) p_usrcmm_ctrl, p_usrcmm_ctrl->fds_recv_thread_stop) )
        {   /* success -> Thread start. (Callback thread) */
            if ( !(_Bool)safe_thread_start(&p_usrcmm_ctrl->thread_cb, (void *) cb_thread_func, (void *) p_usrcmm_ctrl, p_usrcmm_ctrl->fds_cb_thread_stop) ) {} /* success */
            else { goto error_state_recovery_phase_3; } /* error -> State recovery. */
        }
        else { goto error_state_recovery_phase_2; } /* error -> State recovery. */
    }
    else { goto error_state_recovery_phase_1; } /* error -> State recovery. */

    return 0;

error_state_recovery_phase_3 :
    /* Thread stop. (Receive thread) */
    safe_thread_stop(&p_usrcmm_ctrl->thread_recv, p_usrcmm_ctrl->fds_recv_thread_stop);
    safe_thread_join(&p_usrcmm_ctrl->thread_recv, p_usrcmm_ctrl->fds_recv_thread_stop);

error_state_recovery_phase_2 :
    /* Pipe (ACK) delete. */
    safe_pipe_delete(p_usrcmm_ctrl->fds_ack);

    /* Pipe (Callback request) delete. */
    safe_pipe_delete(p_usrcmm_ctrl->fds_cb_thread_request);

    /* Socket shutdown. */
    safe_close(p_usrcmm_ctrl->fd_sys);

error_state_recovery_phase_1 :
    (void) safe_mutex_destroy(&p_usrcmm_ctrl->lock); /* ## Lock destroy. (For SYSuCOM communication) ## */

    /* Unregister callback function. */
    p_usrcmm_ctrl->cb_func = NULL;
    return -1;
}

/**
 * @fn void usrcmm_communication_die( stc_usrcmm_ctrl * p_usrcmm_ctrl )
 * @brief  User communication control die. (Be sure to lock when you call!)
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_usrcmm_ctrl[in] : User communication control information.
 * @return -
 */
static void usrcmm_communication_die( stc_usrcmm_ctrl * p_usrcmm_ctrl )
{
    pthread_t thread_self = pthread_self(); /* Get calling thread. */

    /****start****/

    /* Arguments is checked. */
    if ( p_usrcmm_ctrl == NULL ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); return; } /* Invalid arguments. */

    /* Cheack status. */
    if ( p_usrcmm_ctrl->status != USRCMM_CTRL_STATUS_TYPE_ACTIVE ) { USRCMM_ABORT("fn %s : Invalid status.", __func__); return; } /* Invalid status. */

    /* Cheack calling thread. */
    if ( !pthread_equal(thread_self, p_usrcmm_ctrl->thread_cb) ) { USRCMM_ABORT("fn %s : Invalid call.", __func__); return; } /* Invalid call. */

    /* Thread stop. (Receive thread) */
    safe_thread_stop(&p_usrcmm_ctrl->thread_recv, p_usrcmm_ctrl->fds_recv_thread_stop);
    safe_thread_join(&p_usrcmm_ctrl->thread_recv, p_usrcmm_ctrl->fds_recv_thread_stop);

    /* Pipe (ACK) delete. */
    safe_pipe_delete(p_usrcmm_ctrl->fds_ack);

    /* Pipe (Callback request) delete. */
    safe_pipe_delete(p_usrcmm_ctrl->fds_cb_thread_request);

    /* Socket shutdown. */
    safe_close(p_usrcmm_ctrl->fd_sys);

    (void) safe_mutex_destroy(&p_usrcmm_ctrl->lock); /* ## Lock destroy. (For SYSuCOM communication) ## */
    return;
}

/**
 * @fn int usrcmm_communication_stop( stc_usrcmm_ctrl * p_usrcmm_ctrl )
 * @brief  User communication control stop. (Be sure to lock when you call!)
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_usrcmm_ctrl[in] : User communication control information.
 * @param  p_thread_cb[out] : Callback thread information.
 * @param  p_fds_cb_thread_stop[out] : Pipe for stopping callback thread.
 * @return It's 0 in case of success.
 */
static int usrcmm_communication_stop( stc_usrcmm_ctrl * p_usrcmm_ctrl, pthread_t * p_thread_cb, int * p_fds_cb_thread_stop )
{
    pthread_t thread_self = pthread_self(); /* Get calling thread. */

    /****start****/

    /* Arguments is checked. */
    if ( (p_usrcmm_ctrl == NULL) || (p_thread_cb == NULL) || (p_fds_cb_thread_stop == NULL) ) { return -1; } /* Invalid arguments. */

    /* Cheack status. */
    if ( p_usrcmm_ctrl->status != USRCMM_CTRL_STATUS_TYPE_ACTIVE ) { return -1; } /* Invalid status. */

    /* Cheack calling thread. */
    if ( pthread_equal(thread_self, p_usrcmm_ctrl->thread_cb) ) { return -1; } /* Invalid call. */

    /* Thread stop. (Callback thread) */
    safe_thread_stop(&p_usrcmm_ctrl->thread_cb, p_usrcmm_ctrl->fds_cb_thread_stop);

    /* Return callback thread information. */
    (*p_thread_cb)          = p_usrcmm_ctrl->thread_cb;
    p_fds_cb_thread_stop[0] = p_usrcmm_ctrl->fds_cb_thread_stop[0];
    p_fds_cb_thread_stop[1] = p_usrcmm_ctrl->fds_cb_thread_stop[1];
    return 0;
}

/**
 * @fn int usrcmm_communication_stop_and_join( stc_usrcmm_ctrl * p_usrcmm_ctrl )
 * @brief  User communication control stop.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_usrcmm_ctrl[in] : User communication control information.
 * @return It's 0 in case of success.
 */
static int usrcmm_communication_stop_and_join( stc_usrcmm_ctrl * p_usrcmm_ctrl )
{
    int       ret                   = -1;
    pthread_t thread_cb;
    int       fds_cb_thread_stop[2] = {-1, -1};

    /****start****/

    /* Arguments is checked. */
    if ( p_usrcmm_ctrl == NULL ) { return -1; } /* Invalid arguments. */

    safe_memory_lock(p_usrcmm_ctrl); /* ## LOCK ## */

    /* User communication control stop. */
    if ( !(_Bool)usrcmm_communication_stop(p_usrcmm_ctrl, &thread_cb, fds_cb_thread_stop) ) { ret = 0; } /* success */

    safe_memory_unlock(p_usrcmm_ctrl); /* ## UNLOCK ## */

    /* Thread join. (Callback thread) */
    if ( !(_Bool)ret ) { safe_thread_join(&thread_cb, fds_cb_thread_stop); }
    return ret;
}

/**
 * @fn int usrcmm_communication_send( stc_usrcmm_ctrl * p_usrcmm_ctrl, SysCmmFrame * p_frame, SysCmmMsg * p_msg )
 * @brief  Send transfer frame. (Be sure to lock when you call!)
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_usrcmm_ctrl[in] : User communication control information.
 * @param  p_frame[in] : Transfer frame.
 * @param  p_msg[in] : Message.
 * @return It's 0 in case of success.
 */
static int usrcmm_communication_send( stc_usrcmm_ctrl * p_usrcmm_ctrl, SysCmmFrame * p_frame, SysCmmMsg * p_msg )
{
    int ret = -1;

    /****start****/

    /* Arguments is checked. */
    if ( (p_usrcmm_ctrl == NULL) || (p_frame == NULL) || (p_msg == NULL) ) { return -1; } /* Invalid arguments. */

    /* Cheack status. */
    if ( p_usrcmm_ctrl->status != USRCMM_CTRL_STATUS_TYPE_ACTIVE ) { return -1; } /* Invalid status. */

    (void) safe_mutex_lock(&p_usrcmm_ctrl->lock); /* ## LOCK (For SYSuCOM communication) ## */

    if (    (1)
//         && !safe_write(p_usrcmm_ctrl->fd_sys, (char *) p_msg, sizeof(*p_msg), 1, 0) /* Send message. */
//         && !safe_write(p_usrcmm_ctrl->fd_sys, (char *) p_frame, sizeof(*p_frame), 1, 0) /* Send transfer frame. */
         && !(_Bool)safe_send(p_usrcmm_ctrl->fd_sys, (char *) p_msg, sizeof(*p_msg), 1, 0) /* Send message. */
         && !(_Bool)safe_send(p_usrcmm_ctrl->fd_sys, (char *) p_frame, sizeof(*p_frame), 1, 0) /* Send transfer frame. */
    ) { ret = 0; } /* success */

    (void) safe_mutex_unlock(&p_usrcmm_ctrl->lock); /* ## UNLOCK (For SYSuCOM communication) ## */

    if ( !(_Bool)ret )
    {   /* Wait until ACK response. */
        unsigned short cc = 0xFFFF;
//        if ( safe_read(p_usrcmm_ctrl->fds_ack[0], (char *) &cc, sizeof(cc), 1, 0) ) { ret = -1; } /* error */
        switch ( readable_wait_timeout(p_usrcmm_ctrl->fds_ack[0], (ACK_TIMEOUT_MS * 1000UL)) )
        {
        case 0 :
            /* Readable. */
            if ( (_Bool)safe_read(p_usrcmm_ctrl->fds_ack[0], (char *) &cc, sizeof(cc), 1, 0) )
            {   /* error */
                USRCMM_MSG("fn %s : Unexpected ACK response.", __func__);
                ret = -1;
            }
            else
            {   /* success */
                USRCMM_PRINT_LO("<D>" USRCMM_TITLE_FORMAT "ACK response. (cc=0x%04x)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) cc);
            }
            break;
        case 1 :
            /* Timeout. */
            USRCMM_MSG("fn %s : No ACK response. (Time out %lums)", __func__, ACK_TIMEOUT_MS);
            ret = -1;
            break;
        default :
            /* error */
            USRCMM_MSG("fn %s : Failed to wait until ACK response.", __func__);
            ret = -1;
            break;
        }
    }
    return ret;
}

/**
 * @fn void * UsrCmmCBThread( void * pUserData )
 * @brief  Callback thread function.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  pUserData[in] : User communication control information.
 * @return Always NULL.
 */
static void * UsrCmmCBThread( void * pUserData )
{
    char              stringMsg[128] = "";
    int               isThreadExit   = 0; /* Thread exit identifier. */
    stc_usrcmm_ctrl * pUsrCmmCtrl    = (stc_usrcmm_ctrl *) (pUserData); /* User communication control information. */
    SysCmmFrame       frame;

    /****start****/

    while ( !isThreadExit )
    {   /* Wait request. */
        switch ( readable_wait(pUsrCmmCtrl->fds_cb_thread_stop[0], pUsrCmmCtrl->fds_cb_thread_request[0]) )
        {
        case 0 :
            USRCMM_PRINT_MI("<S>" USRCMM_TITLE_FORMAT "Stop request. (%p)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pUserData);
            safe_memory_lock(pUsrCmmCtrl); /* ## LOCK ## */

            /* User communication control die. */
            usrcmm_communication_die(pUsrCmmCtrl);

            isThreadExit = 1; /* To exit. */

            safe_memory_unlock(pUsrCmmCtrl); /* ## UNLOCK ## */
            USRCMM_PRINT_MI("<E>" USRCMM_TITLE_FORMAT "Stop request done.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

            /* User communication control information release. */
            safe_memory_free(pUsrCmmCtrl);
            break;
        case 1 :
            USRCMM_PRINT_MI("<S>" USRCMM_TITLE_FORMAT "Callback. (%p)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pUserData);

            /* Receive callback information. */
            if ( !(_Bool)safe_read(pUsrCmmCtrl->fds_cb_thread_request[0], (char *) &frame, sizeof(frame), 1, 0) )
            {   /* success */
                cbFuncType cbFunc; /* Callback function. */

                /* Callback? */
                if ( (cbFunc = pUsrCmmCtrl->cb_func) != NULL )
                {   /* yes -> Callback. */
                    cbFunc((void *) pUsrCmmCtrl, frame.dataFrame, frame.header.dl, CONV_TO_USR_FT(frame.header.ft));
                    (void) snprintf(stringMsg, sizeof(stringMsg), "Callback. (cc=0x%04x, ft=0x%02x, dl=%d)", (int) frame.header.cc, (int) frame.header.ft, (int) frame.header.dl);
                }
                else { (void) snprintf(stringMsg, sizeof(stringMsg), "Not callback. (cc=0x%04x, ft=0x%02x, dl=%d)", (int) frame.header.cc, (int) frame.header.ft, (int) frame.header.dl); } /* Not callback */
            }
            else { (void) snprintf(stringMsg, sizeof(stringMsg), "Receive callback information error."); } /* error */

            USRCMM_PRINT_MI("<E>" USRCMM_TITLE_FORMAT "Callback done. (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringMsg);
            break;
        default :
            /* NOP */
            break;
        }
    }
    return NULL;
}

/**
 * @fn int usrcmm_communication_reconnect( stc_usrcmm_ctrl * p_usrcmm_ctrl )
 * @brief  Reconnect the SYSuCOM socket after the receive thread's read has failed.
 *         (Be sure to lock &p_usrcmm_ctrl->lock when you call!)
 * @date   2026.07.25
 * @param  p_usrcmm_ctrl[in] : User communication control information.
 * @return It's 0 in case of success, -1 if a stop request arrived while retrying.
 */
static int usrcmm_communication_reconnect( stc_usrcmm_ctrl * p_usrcmm_ctrl )
{
    int new_fd  = -1;
    int wait_ret = -1;

    /****start****/

    /* Arguments is checked. */
    if ( p_usrcmm_ctrl == NULL ) { return -1; } /* Invalid arguments. */

    /* Close the stale descriptor (the read on it already failed) before reconnecting. */
    if ( p_usrcmm_ctrl->fd_sys >= 0 ) { (void) safe_close(p_usrcmm_ctrl->fd_sys); }
    p_usrcmm_ctrl->fd_sys = -1;

    /* Retry until the connection is restored, or a stop request arrives meanwhile. */
    while ( p_usrcmm_ctrl->fd_sys < 0 )
    {
        wait_ret = readable_wait_timeout(p_usrcmm_ctrl->fds_recv_thread_stop[0], USRCMM_RECONNECT_WAIT_USEC);
        if ( wait_ret == 0 )
        {   /* Stop pipe became readable while waiting -> abort reconnect cleanly. */
            USRCMM_MSG("fn %s : Stop request received during reconnect.", __func__);
            return -1;
        }

        /* wait_ret == 1 (timeout, expected) or an error -> attempt to (re)connect either way. */
        new_fd = safe_socket_connect(p_usrcmm_ctrl->domain_name);
        if ( new_fd >= 0 )
        {
            p_usrcmm_ctrl->fd_sys = new_fd;
            USRCMM_MSG("fn %s : Reconnected successfully. (fd=%d)", __func__, new_fd);
        }
    }
    return 0;
}

/**
 * @fn void * UsrCmmRecvThread( void * pUserData )
 * @brief  Receive thread function.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  pUserData[in] : User communication control information.
 * @return Always NULL.
 */
static void * UsrCmmRecvThread( void * pUserData )
{
    char              stringMsg[128] = "";
    int               isThreadExit   = 0; /* Thread exit identifier. */
    stc_usrcmm_ctrl * pUsrCmmCtrl    = (stc_usrcmm_ctrl *) (pUserData); /* User communication control information. */
    int               fdSys          = pUsrCmmCtrl->fd_sys; /* Socket for SYSuCOM communication. */
    int               isRecvSuccess  = 0;
    SysCmmFrame       frame;

    /****start****/

    while ( !isThreadExit )
    {   /* Wait request. */
        switch ( readable_wait(pUsrCmmCtrl->fds_recv_thread_stop[0], fdSys) )
        {
        case 0 :
            USRCMM_PRINT_MI("<S>" USRCMM_TITLE_FORMAT "Stop request. (%p)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pUserData);

            isThreadExit = 1; /* To exit. */

            USRCMM_PRINT_MI("<E>" USRCMM_TITLE_FORMAT "Stop request done\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
            break;
        case 1 :
            USRCMM_PRINT_MI("<S>" USRCMM_TITLE_FORMAT "Receive transfer frame. (%p)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pUserData);

            (void) safe_mutex_lock(&pUsrCmmCtrl->lock); /* ## LOCK (For SYSuCOM communication) ## */

            isRecvSuccess = !(_Bool)safe_read(pUsrCmmCtrl->fd_sys, (char *) &frame, sizeof(frame), 1, 0); /* Receive transfer frame. */

            (void) safe_mutex_unlock(&pUsrCmmCtrl->lock); /* ## UNLOCK (For SYSuCOM communication) ## */

            if ( isRecvSuccess )
            {   /* success -> Is it ACK? */
                if ( frame.header.ft == SYSCMM_FT_MASTER_ACK )
                {   /* ACK -> ACK notification. */
                    if ( !(_Bool)safe_write(pUsrCmmCtrl->fds_ack[1], (char *) &frame.header.cc, sizeof(frame.header.cc), 1, 0) ) { (void) snprintf(stringMsg, sizeof(stringMsg), "ACK notification. (cc=0x%04x)", (int) frame.header.cc); } /* success */
                    else { (void) snprintf(stringMsg, sizeof(stringMsg), "ACK notification error. (cc=0x%04x)", (int) frame.header.cc); } /* error */
                }
                else
                {   /* Transfer frame -> Callback request. */
                    if ( !(_Bool)safe_write(pUsrCmmCtrl->fds_cb_thread_request[1], (char *) &frame, sizeof(frame), 1, 0) ) { (void) snprintf(stringMsg, sizeof(stringMsg), "Callback request. (cc=0x%04x, ft=0x%02x, dl=%d)", (int) frame.header.cc, (int) frame.header.ft, (int) frame.header.dl); } /* success */
                    else { (void) snprintf(stringMsg, sizeof(stringMsg), "Send callback information error. (cc=0x%04x, ft=0x%02x, dl=%d)", (int) frame.header.cc, (int) frame.header.ft, (int) frame.header.dl); } /* error */
                }
            }
            else
            {   /* error */
                (void) safe_mutex_lock(&pUsrCmmCtrl->lock); /* ## LOCK (For SYSuCOM communication) ## */

                if ( usrcmm_communication_reconnect(pUsrCmmCtrl) == 0 )
                {   /* Reconnected -> resume watching the (new) socket fd. */
                    fdSys = pUsrCmmCtrl->fd_sys;
                    (void) snprintf(stringMsg, sizeof(stringMsg), "Receive transfer frame error. Reconnected. (fd=%d)", fdSys);
                }
                else
                {   /* Stop request arrived while reconnecting -> let the stop pipe end the thread normally. */
                    fdSys = -1;
                    (void) snprintf(stringMsg, sizeof(stringMsg), "Receive transfer frame error. Reconnect aborted (stop requested).");
                }

                (void) safe_mutex_unlock(&pUsrCmmCtrl->lock); /* ## UNLOCK (For SYSuCOM communication) ## */
            }

            USRCMM_PRINT_MI("<E>" USRCMM_TITLE_FORMAT "Receive transfer frame done. (%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringMsg);
            break;
        default :
            /* NOP */
            break;
        }
    }
    return NULL;
}

/**
 * function
 */
/**
 * @fn void * _UsrCmmStartImpl( const char * domainName, cbFuncType cbFunc, void * pExt )
 * @brief  User communication start.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  domainName[in] : Socket file name.
 * @param  cbFunc[in] : Callback function.
 * @param  pExt[in] : Extra data.
 * @return User communication control information.
 */
static void * _UsrCmmStartImpl( const char * domainName, cbFuncType cbFunc, void * pExt )
{
    stc_usrcmm_ctrl * pUsrCmmCtrl  = NULL; /* User communication control information. */
    void *            _pUsrCmmCtrl = NULL;

    /****start****/
    USRCMM_PRINT_HI("<S>" USRCMM_TITLE_FORMAT "domainName=%s, cbFunc=%p, pExt=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (domainName ? domainName : "NULL"), cbFunc, pExt);

    /* User communication control information allocate. */
    if ( (pUsrCmmCtrl = (stc_usrcmm_ctrl *) safe_memory_alloc(sizeof(stc_usrcmm_ctrl))) != NULL )
    {   /* success -> Parameters initialization. */
        (void) all_parameters_init(pUsrCmmCtrl);

        safe_memory_lock(pUsrCmmCtrl); /* ## LOCK ## */

        /* User communication control start. */
        if ( !(_Bool)usrcmm_communication_start(pUsrCmmCtrl, domainName, (void *) UsrCmmCBThread, (void *) UsrCmmRecvThread, cbFunc, pExt) ) { _pUsrCmmCtrl = (void *) (pUsrCmmCtrl); } /* success */

        safe_memory_unlock(pUsrCmmCtrl); /* ## UNLOCK ## */

        /* User communication control start success? */
        if ( _pUsrCmmCtrl == NULL ) { safe_memory_free(pUsrCmmCtrl); } /* no -> User communication control information release. */
    }

    USRCMM_PRINT_HI("<E>" USRCMM_TITLE_FORMAT "pUsrCmmCtrl=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, _pUsrCmmCtrl);
    return _pUsrCmmCtrl;
}

#if 0 /* 0 : unused */
/**
 * @fn void * _UsrCmmStart( void * cbFunc )
 * @brief  User communication start. (Normal)
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * _UsrCmmStart( void * cbFunc )
{
    /****start****/

    /* User communication start. */
    return _UsrCmmStartImpl(SYSC_APP_LISTEN_SOCKET, ((cbFuncType) cbFunc), NULL);
}

/**
 * @fn void * _UsrCmmStartSecure( void * cbFunc )
 * @brief  User communication start. (OTA)
 * @date   2018.02.06
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * _UsrCmmStartSecure( void * cbFunc )
{
    /****start****/

    /* User communication start. */
    return _UsrCmmStartImpl(SYSC_APP_LISTEN_OTA_SOCKET, ((cbFuncType) cbFunc), NULL);
}

/**
 * @fn void * _UsrCmmStartSeN( void * cbFunc )
 * @brief  User communication start. (Sensor)
 * @date   2019.07.11
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * _UsrCmmStartSeN( void * cbFunc )
{
    /****start****/

    /* User communication start. */
    return _UsrCmmStartImpl(SYSC_APP_LISTEN_SENSOR_SOCKET, ((cbFuncType) cbFunc), NULL);
}

#endif /* 0 : unused */
/**
 * @fn void * _UsrCmmStart2( void * cbFunc, void * pExt, int socketPathKind )
 * @brief  User communication start.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @param  pExt[in] : Extra data.
 * @param  socketPathKind[in] : Socket path kind.
 * @return User communication control information.
 */
void * _UsrCmmStart2( void * cbFunc, void * pExt, int socketPathKind )
{
    /****start****/

    if ( socketPathKind == 0 )
    {   /* User communication start. (Normal) */
        return _UsrCmmStartImpl(SYSC_APP_LISTEN_SOCKET, ((cbFuncType) cbFunc), pExt);
    }
    else if ( socketPathKind == 1 )
    {   /* User communication start. (OTA) */
        return _UsrCmmStartImpl(SYSC_APP_LISTEN_OTA_SOCKET, ((cbFuncType) cbFunc), pExt);
    }
    else if ( socketPathKind == 2 )
    {   /* User communication start. (Sensor) */
        return _UsrCmmStartImpl(SYSC_APP_LISTEN_SENSOR_SOCKET, ((cbFuncType) cbFunc), pExt);
    }
    else
    {   /* Unknown socket path kind. */
        return NULL;
    }
}

/**
 * @fn int _UsrCmmStop( void * _pUsrCmmCtrl )
 * @brief  User communication stop.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @return It's 0 in case of success.
 */
int _UsrCmmStop( void * _pUsrCmmCtrl )
{
    int               ret         = -1;
    stc_usrcmm_ctrl * pUsrCmmCtrl = ((stc_usrcmm_ctrl *) _pUsrCmmCtrl); /* User communication control information. */

    /****start****/
    USRCMM_PRINT_HI("<S>" USRCMM_TITLE_FORMAT "pUsrCmmCtrl=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, _pUsrCmmCtrl);

    /* User communication control stop. */
    if ( !(_Bool)usrcmm_communication_stop_and_join(pUsrCmmCtrl) ) { ret = 0; } /* success */

    USRCMM_PRINT_HI("<E>" USRCMM_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error" : "Success"));
    return ret;
}

/**
 * @fn int _UsrCmmSend( void * _pUsrCmmCtrl, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt, unsigned char priority )
 * @brief  User communication.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @param  pDataFrame[in] : User data frame.
 * @param  length[in] : User data frame length.
 * @param  usrFt[in] :  User data frame type.
 * @param  priority[in] : Priority.
 * @return It's 0 in case of success.
 */
int _UsrCmmSend( void * _pUsrCmmCtrl, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt, unsigned char priority )
{
    int               ret         = -1;
    stc_usrcmm_ctrl * pUsrCmmCtrl = ((stc_usrcmm_ctrl *) _pUsrCmmCtrl); /* User communication control information. */
    SysCmmFrame       frame; /* Transfer frame. */
    SysCmmMsg         msg; /* Message. */

    /****start****/
    USRCMM_PRINT_HI("<S>" USRCMM_TITLE_FORMAT "pUsrCmmCtrl=%p, pUsrDataFrame=%p, length=%d, usrFt=%s, priority=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pUsrCmmCtrl, pUsrDataFrame, (int) length, usr_data_frame_type_to_string(usrFt), (int) priority);
    if ( (pUsrCmmCtrl == NULL) || (pUsrDataFrame == NULL) || (CONV_TO_FT(usrFt) == 0xff) ) { USRCMM_PRINT_HI("<E>" USRCMM_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, -1, "Error"); return -1; } /* This is unsigned. */
    safe_memory_lock(pUsrCmmCtrl); /* ## LOCK ## */

    /* Create transfer frame. */
    (void) memset(&frame, 0x00, sizeof(frame));
    frame.header.ft       = CONV_TO_FT(usrFt);
    frame.header.si.num   = 0x01;
    frame.header.si.times = 0x01;
    frame.header.dl       = MIN(length, sizeof(frame.dataFrame));
    (void) memcpy(frame.dataFrame, pUsrDataFrame, frame.header.dl);

    /* Create message. */
    (void) memset(&msg, 0x00, sizeof(msg));
    msg.priority = priority;

    /* Send transfer frame. */
    if ( !(_Bool)usrcmm_communication_send(pUsrCmmCtrl, &frame, &msg) ) { ret = 0; } /* success */

    safe_memory_unlock(pUsrCmmCtrl); /* ## UNLOCK ## */
    USRCMM_PRINT_HI("<E>" USRCMM_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error" : "Success"));
    return ret;
}

#if 0 /* 0 : unused */
/**
 * @fn void * _UsrCmmRest( void * _pUsrCmmCtrl, unsigned short size )
 * @brief  Get rest.
 * @date   2018.02.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @param  size[in] : Size to use.
 * @return Rest.
 */
void * _UsrCmmRest( void * _pUsrCmmCtrl, unsigned short size )
{
    void * pRest    = NULL; /* Rest. */
    size_t restSize = (safe_memory_real_size() - sizeof(stc_usrcmm_ctrl)); /* Rest size. */

    /****start****/
    USRCMM_PRINT_HI("<S>" USRCMM_TITLE_FORMAT "pUsrCmmCtrl=%p, size=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, _pUsrCmmCtrl, (int) size, (int) restSize);

    if (   (1)
        && (_pUsrCmmCtrl != NULL)
        && (((size_t) size) <= restSize)
    )
    {   /* Get rest. */
        pRest = (void *) (((unsigned long long) _pUsrCmmCtrl) + ((unsigned long long) sizeof(stc_usrcmm_ctrl)));
    }

    USRCMM_PRINT_HI("<E>" USRCMM_TITLE_FORMAT "pRest=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pRest);
    return pRest;
}

#endif /* 0 : unused */
/**
 * @fn void * _UsrCmmExt( void * _pUsrCmmCtrl )
 * @brief  Get extra data.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @return Extra data.
 */
void * _UsrCmmExt( void * _pUsrCmmCtrl )
{
    stc_usrcmm_ctrl * pUsrCmmCtrl = ((stc_usrcmm_ctrl *) _pUsrCmmCtrl); /* User communication control information. */
    void *            pExt        = NULL; /* Extra data. */

    /****start****/
    USRCMM_PRINT_HI("<S>" USRCMM_TITLE_FORMAT "pUsrCmmCtrl=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, _pUsrCmmCtrl);
    if ( pUsrCmmCtrl == NULL ) { USRCMM_PRINT_HI("<E>" USRCMM_TITLE_FORMAT "pExt=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, NULL); return NULL; }
    safe_memory_lock(pUsrCmmCtrl); /* ## LOCK ## */

    /* Get extra data. */
    if ( pUsrCmmCtrl != NULL ) { pExt = pUsrCmmCtrl->p_ext; }

    safe_memory_unlock(pUsrCmmCtrl); /* ## UNLOCK ## */
    USRCMM_PRINT_HI("<E>" USRCMM_TITLE_FORMAT "pExt=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pExt);
    return pExt;
}

#endif /* C_USRCMM_COMMUNICATION */
/**
 * END OF FILE
 */
