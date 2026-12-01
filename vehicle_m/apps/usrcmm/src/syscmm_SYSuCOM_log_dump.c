/*
 * syscmm_SYSuCOM_log_dump.c
 *
 * Copyright(c) 2018 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_SYSUCOM_LOG_DUMP
#define C_SYSCMM_SYSUCOM_LOG_DUMP

/**
 * include
 */
#include "syscmm_thread_send.h"
#include "syscmm_thread_recv.h"
#include "syscmm_listener.h"
#include "syscmm_SYSuCOM_log_dump.h"

/**
 * macro
 */
/**
 * @brief Result code.
 */
#define LOG_DUMP_RESULT_CODE_DO_NOT_NOTIFY      ((int) (-1)) /* Less than 0. */
#define LOG_DUMP_RESULT_CODE_DONE               ((int) ( 0)) /* Always 0. */
#define LOG_DUMP_RESULT_CODE_FAILED_PREPARE     ((int) (10)) /* 1 or more. */
#define LOG_DUMP_RESULT_CODE_FAILED_IN_DEACTIVE ((int) (11)) /* 1 or more. */
#define LOG_DUMP_RESULT_CODE_FAILED_IN_FATAL    ((int) (12)) /* 1 or more. */
#define LOG_DUMP_RESULT_CODE_FAILED_WRITE       ((int) (13)) /* 1 or more. */
#define LOG_DUMP_RESULT_CODE_TIMEOUT            ((int) (20)) /* 1 or more. */
#define LOG_DUMP_RESULT_CODE_INVALID_FRAME      ((int) (30)) /* 1 or more. */
#define LOG_DUMP_RESULT_CODE_UNEXPECTED_RESET   ((int) (40)) /* 1 or more. */

/**
 * @brief Settings.
 */
#define SYSCMM_LOG_DUMP_REQ_TIMEOUT_S (settings_get_from_key("SYSCMM_LOG_DUMP_REQ_TIMEOUT_S", 10))

/**
 * @brief Notify keep alive to SYSuCOM log dump watch thread.
 */
#define notify_keep_alive() (SYSuCOMLogDumpWatchThreadKeepAliveCtrlRequest())

/**
 * @brief Notify timeout to SYSuCOM log dump control.
 */
#define notify_timeout(_seq_no)                                                                   \
({                                                                                                \
    unsigned long __param = ((unsigned long) (_seq_no));                                          \
    SysCmmFrame __frame;                                                                          \
    (void) memset(&__frame, 0, sizeof(__frame));                                                  \
    __frame.header.cc       = 0;                                                                  \
    __frame.header.ft       = SYSCMM_FT_MASTER_ANDROID;                                           \
    __frame.header.si.num   = 1;                                                                  \
    __frame.header.si.times = 1;                                                                  \
    __frame.header.dl       = 1 + 1 + sizeof(__param);                                            \
    __frame.dataFrame[0]    = SYSCMM_CMDTYP_ANDROID_LOG_DUMP_RES;                                 \
    __frame.dataFrame[1]    = 1; /* Request ID. */                                                \
    memcpy(&__frame.dataFrame[2], &__param, sizeof(__param)); /* Parameter. */                    \
    if ( SysCmmRecvRequest(&__frame, 0)                                                           \
    ) { SYSCMMD_ABORT("Notify SYSuCOM log dump timeout failed."); } /* error -> System abort!! */ \
    (0);                                                                                          \
})

/**
* @brief SYSuCOM log dump request. (Myself -> Sys)
 */
#define send_log_dump_request()                                                                                                                                                                                 \
({                                                                                              \
    SysCmmFrame __frame;                                                                        \
    memset(&__frame, 0, sizeof(__frame));                                                       \
    __frame.header.cc       = 0;                                                                \
    __frame.header.ft       = SYSCMM_FT_SLAVE_ANDROID;                                          \
    __frame.header.si.num   = 1;                                                                \
    __frame.header.si.times = 1;                                                                \
    __frame.header.dl       = 1;                                                                \
    __frame.dataFrame[0]    = SYSCMM_CMDTYP_SYSUCOM_LOG_DUMP_REQ;                               \
    if ( SysCmmSendRequest(&__frame                                                             \
        , SYSCMM_SEND_PRY_ANDROID_LOG_DUMP_REQ                                                  \
        , SYSCMM_SEND_RETRY_CNT_ANDROID_LOG_DUMP_REQ)                                           \
    ) { SYSCMMD_ABORT("Send SYSuCOM log dump request failed."); } /* error -> System abort!! */ \
    (0);                                                                                        \
})

/**
 * global variable
 */
/**
 * @name stc_log_dump_ctrl log_dump_ctrl
 * @brief  SYSuCOM log dump control.
 * @date   2018.09.18
 * @author Kenji Masuda
 */
/*----------------------------------------------------------*/
typedef enum _e_log_dump_ctrl_state_type
{
    LOG_DUMP_CTRL_STATE_TYPE_IDLE = 0,
    LOG_DUMP_CTRL_STATE_TYPE_ACTIVE,
    LOG_DUMP_CTRL_STATE_TYPE_FATAL,
    LOG_DUMP_CTRL_STATE_TYPE_NUM,
} e_log_dump_ctrl_state_type;
/*----------------------------------------------------------*/
#define log_dump_ctrl_state_type_to_string(_type)                   \
({                                                                  \
    const char * __string = "???";                                  \
    switch ( (_type) )                                              \
    {                                                               \
    case LOG_DUMP_CTRL_STATE_TYPE_IDLE :   __string = "Idl"; break; \
    case LOG_DUMP_CTRL_STATE_TYPE_ACTIVE : __string = "Act"; break; \
    case LOG_DUMP_CTRL_STATE_TYPE_FATAL :  __string = "Ftl"; break; \
    default :                              __string = "???"; break; \
    }                                                               \
    (__string);                                                     \
})
/*----------------------------------------------------------*/
typedef struct _stc_log_dump_ctrl
{
    e_log_dump_ctrl_state_type state; /* SYSuCOM log dump state. */
    unsigned long              seq_no; /* SYSuCOM log dump sequence number. */
    int                        fn; /* SYSuCOM log dump last frame number. */
    int                        fd; /* SYSuCOM log dump file descriptor. */
} stc_log_dump_ctrl;
/*----------------------------------------------------------*/
static stc_log_dump_ctrl log_dump_ctrl = /* SYSuCOM log dump control. */
{
    .state = LOG_DUMP_CTRL_STATE_TYPE_IDLE,
    .seq_no = 0UL,
    .fn = -1,
    .fd = -1,
};
/*----------------------------------------------------------*/
#define get_log_dump_ctrl_state()  (log_dump_ctrl.state) /* Get SYSuCOM log dump state. */
#define get_log_dump_ctrl_seq_no() (log_dump_ctrl.seq_no) /* Get SYSuCOM log dump sequence number. */
#define get_log_dump_ctrl_fn()     (log_dump_ctrl.fn) /* Get SYSuCOM log dump last frame number. */
#define get_log_dump_ctrl_fd()     (log_dump_ctrl.fd) /* Get SYSuCOM log dump file descriptor. */
/*----------------------------------------------------------*/
#define set_log_dump_ctrl_state(_value) ((++log_dump_ctrl.seq_no),(log_dump_ctrl.state = (unsigned long) (_value))) /* Set SYSuCOM log dump state. */
#define set_log_dump_ctrl_fn(_value)    (log_dump_ctrl.fn = (int) (_value)) /* Set SYSuCOM log dump last frame number. */
#define set_log_dump_ctrl_fd(_value) /* Set SYSuCOM log dump file descriptor. */                \
({                                                                                              \
    if ( log_dump_ctrl.fd >= 0 ) { ((void) close(log_dump_ctrl.fd)); (log_dump_ctrl.fd = -1); } \
    (log_dump_ctrl.fd = ((int) (_value)));                                                      \
})
/*----------------------------------------------------------*/
#define setup_log_dump_ctrl_idle(_result_code) /* Setup SYSuCOM log dump control. (Idle) */    \
({                                                                                             \
    /* Setup SYSuCOM log dump control. */                                                      \
    set_log_dump_ctrl_state(LOG_DUMP_CTRL_STATE_TYPE_IDLE);                                    \
    set_log_dump_ctrl_fn(-1);                                                                  \
    set_log_dump_ctrl_fd(-1);                                                                  \
                                                                                               \
    /* Stop SYSuCOM log dump watch. */                                                         \
    SYSuCOMLogDumpWatchThreadStop();                                                           \
                                                                                               \
    /* SYSuCOM log dump done response. (Myself -> Upper) */                                    \
    if ( (_result_code) >= 0 ) { SysCmmListenerNotifySYSuCOMLogDumpResponse((_result_code)); } \
    (0);                                                                                       \
})
/*----------------------------------------------------------*/
#define setup_log_dump_ctrl_active(_fd) /* Setup SYSuCOM log dump control. (Active) */  \
({                                                                                      \
    unsigned long __seq_no = 0UL;                                                       \
    int __fd = ((int) _fd);                                                             \
                                                                                        \
    /* Setup SYSuCOM log dump control. */                                               \
    set_log_dump_ctrl_state(LOG_DUMP_CTRL_STATE_TYPE_ACTIVE);                           \
    set_log_dump_ctrl_fn(-1);                                                           \
    set_log_dump_ctrl_fd(__fd);                                                         \
                                                                                        \
    /* Restart SYSuCOM log dump watch. */                                               \
    __seq_no = get_log_dump_ctrl_seq_no();                                              \
    SYSuCOMLogDumpWatchThreadStop();                                                    \
    SYSuCOMLogDumpWatchThreadStart(__seq_no);                                           \
    (0);                                                                                \
})
/*----------------------------------------------------------*/
#define setup_log_dump_ctrl_fatal(_result_code) /* Setup SYSuCOM log dump control. (Fatal) */  \
({                                                                                             \
    /* Setup SYSuCOM log dump control. */                                                      \
    set_log_dump_ctrl_state(LOG_DUMP_CTRL_STATE_TYPE_FATAL);                                   \
    set_log_dump_ctrl_fn(-1);                                                                  \
    set_log_dump_ctrl_fd(-1);                                                                  \
                                                                                               \
    /* Stop SYSuCOM log dump watch. */                                                         \
    SYSuCOMLogDumpWatchThreadStop();                                                           \
                                                                                               \
    /* SYSuCOM log dump done response. (Myself -> Upper) */                                    \
    if ( (_result_code) >= 0 ) { SysCmmListenerNotifySYSuCOMLogDumpResponse((_result_code)); } \
    (0);                                                                                       \
})
/*----------------------------------------------------------*/

/**
 * function
 */
/**
 * @fn void * SYSuCOMLogDumpWatchThread( void * pUserData )
 * @brief  SYSuCOM log dump watch thread function.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  pUserData[in] : Sequence number.
 * @return Always NULL.
 */
/*----------------------------------------------------------*/
static int SYSuCOMLogDumpWatchThreadStopCtrlFds[2] = { -1, -1 }; /* Pipes for thread stop control. */
/*----------------------------------------------------------*/
#define SYSuCOMLogDumpWatchThreadStopCtrlOpen()    (syscall(SYS_pipe2, SYSuCOMLogDumpWatchThreadStopCtrlFds, O_CLOEXEC))
#define SYSuCOMLogDumpWatchThreadStopCtrlClose()   ((close(SYSuCOMLogDumpWatchThreadStopCtrlFds[0])),(SYSuCOMLogDumpWatchThreadStopCtrlFds[0] = -1),(close(SYSuCOMLogDumpWatchThreadStopCtrlFds[1])),(SYSuCOMLogDumpWatchThreadStopCtrlFds[1] = -1),0)
#define SYSuCOMLogDumpWatchThreadStopCtrlFd()      (SYSuCOMLogDumpWatchThreadStopCtrlFds[0])
#define SYSuCOMLogDumpWatchThreadStopCtrlRequest() (!(write(SYSuCOMLogDumpWatchThreadStopCtrlFds[1], "@", 1) == 1))
/*----------------------------------------------------------*/
static int SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[2] = { -1, -1 }; /* Pipes for keep alive control. */
/*----------------------------------------------------------*/
#define SYSuCOMLogDumpWatchThreadKeepAliveCtrlOpen()    (syscall(SYS_pipe2, SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds, O_CLOEXEC))
#define SYSuCOMLogDumpWatchThreadKeepAliveCtrlClose()   ((close(SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[0])),(SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[0] = -1),(close(SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[1])),(SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[1] = -1),0)
#define SYSuCOMLogDumpWatchThreadKeepAliveCtrlFd()      (SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[0])
#define SYSuCOMLogDumpWatchThreadKeepAliveCtrlRequest() (!(write(SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[1], "@", 1) == 1))
#define SYSuCOMLogDumpWatchThreadKeepAliveCtrlRecv()                         \
({                                                                           \
    int __ret = -1;                                                          \
    char __buf[1] = "";                                                      \
    if ( (read(SYSuCOMLogDumpWatchThreadKeepAliveCtrlFds[0], __buf, 1) == 1) \
        && (__buf[0] == '@') ) { __ret = 0; }                                \
    (__ret);                                                                 \
})
/*----------------------------------------------------------*/
static void * SYSuCOMLogDumpWatchThread( void * pUserData )
{
    long             sec      = ((long) SYSCMM_LOG_DUMP_REQ_TIMEOUT_S); /* Timeout time. */
    struct timeval   timeout  = { .tv_sec = 0L, .tv_usec = 0L };
    struct timeval * pTimeout = &timeout;
    unsigned long    seqNo    = ((unsigned long) pUserData); /* Sequence number. */

    /****start****/

    while ( 1 )
    {   /* Set select parameters. */
        int            funcRet     = -1;
        int            max         = -1;
        int            stopFd      = SYSuCOMLogDumpWatchThreadStopCtrlFd();
        int            keepAliveFd = SYSuCOMLogDumpWatchThreadKeepAliveCtrlFd();
        fd_set         readfds;
        FD_ZERO(&readfds);
        FD_SET(stopFd, &readfds);
        if ( stopFd > max ) { max = stopFd; }
        FD_SET(keepAliveFd, &readfds);
        if ( keepAliveFd > max ) { max = keepAliveFd; }

        /* Wait for a request. */
        timeout.tv_sec = sec;
        if ( (funcRet = select(max + 1, &readfds, NULL, NULL, pTimeout)) < 0 ) {} /* error -> NOP */
        else if ( funcRet == 0 )
        {   /* Timeout. -> Notify timeout to SYSuCOM log dump control. */
            notify_timeout(seqNo);
            pTimeout = NULL;
        }
        else if ( (funcRet > 0) && FD_ISSET(keepAliveFd, &readfds) && (!SYSuCOMLogDumpWatchThreadKeepAliveCtrlRecv()) ) {} /* Keep alive. -> NOP */
        else { break; } /* Stop request. -> Thread stop. */
    }
    return NULL;
}
/*----------------------------------------------------------*/

/**
 * @fn void SYSuCOMLogDumpWatchThreadStart( unsigned long seqNo )
 * @brief  SYSuCOM log dump watch thread start.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  seqNo[in] : Sequence number.
 * @return -
 */
/*----------------------------------------------------------*/
static pthread_t SYSuCOMLogDumpWatchThreadPramThread;
static int       SYSuCOMLogDumpWatchThreadPramThreadStarted = 0;
/*----------------------------------------------------------*/
static void SYSuCOMLogDumpWatchThreadStart( unsigned long seqNo )
{
    /****start****/

    /* SYSuCOM log dump watch thread start. */
    if ( 0 ) {}
    else if ( SYSuCOMLogDumpWatchThreadPramThreadStarted ) {} /* It has already started. */
    else if ( !SYSuCOMLogDumpWatchThreadStopCtrlOpen() && !SYSuCOMLogDumpWatchThreadKeepAliveCtrlOpen()
        && !pthread_create(&SYSuCOMLogDumpWatchThreadPramThread, NULL, SYSuCOMLogDumpWatchThread, ((void *) (unsigned long) seqNo))
    )
    {   /* success */
        SYSuCOMLogDumpWatchThreadPramThreadStarted = 1;
    }
    else { SYSCMMD_ABORT("SYSuCOM log dump watch thread start failed."); } /* error -> System abort!! */
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn void SYSuCOMLogDumpWatchThreadStop( void )
 * @brief  SYSuCOM log dump watch thread stop.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
static void SYSuCOMLogDumpWatchThreadStop( void )
{
    /****start****/

    /* SYSuCOM log dump watch thread stop. */
    if ( 0 ) {}
    else if ( !SYSuCOMLogDumpWatchThreadPramThreadStarted ) {} /* Thread is not started. */
    else if ( !SYSuCOMLogDumpWatchThreadStopCtrlRequest() && !pthread_join(SYSuCOMLogDumpWatchThreadPramThread, NULL) )
    {   /* success */
        SYSuCOMLogDumpWatchThreadStopCtrlClose();
        SYSuCOMLogDumpWatchThreadKeepAliveCtrlClose();
        SYSuCOMLogDumpWatchThreadPramThreadStarted = 0;
    }
    else { SYSCMMD_ABORT("SYSuCOM log dump watch thread stop failed."); } /* error -> System abort!! */
    return;
}

/**
 * @fn int log_append( int fd, unsigned char * data, size_t data_size )
 * @brief  SYSuCOM log append. (One frame)
 * @date   2018.10.01
 * @author Kenji Masuda
 * @param  fd[in] : SYSuCOM log dump file descriptor. (Negative values are not allowed)
 * @param  data[in] : Data. (NULL is not allowed)
 * @param  data_size[in] : Data size.
 * @return It's 0 in case of success.
 */
static int log_append( int fd, unsigned char * data, size_t data_size )
{
    int ret = -1;

    /****start****/

    /* SYSuCOM log append. (One frame) */
    if ( write(fd, ((const void *) data), data_size) == ((ssize_t) data_size) ) { ret = 0; } /* success */
    return ret;
}

/**
 * @fn int log_dump_start_prepare( void )
 * @brief  SYSuCOM log dump prepare.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  -
 * @return SYSuCOM log dump file descriptor.
 */
static int log_dump_start_prepare( void )
{
    int          fd        = -1;
    const char * dir_name  = "/log/syscmm";
    const char * file_name = "/log/syscmm/SYSuCOM.log";
    const mode_t mode      = ((mode_t) 0777);
    const uid_t  owner     = ((uid_t) 1000);
    const gid_t  group     = ((gid_t) 1000);
    struct stat  sb;

    /****start****/

    /* A directory is created. */
    if (    (!mkdir(dir_name, mode))
         || ((errno == EEXIST) && !stat(dir_name, &sb) && S_ISDIR(sb.st_mode))
    )
    {   /* success -> UID, GID, and permission are changed. */
        if (    !chmod(dir_name, mode)
             && !chown(dir_name, owner, group)
        )
        {   /* success -> SYSuCOM log dump file is created. */
            if ( (fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, mode)) >= 0 )
            {   /* success -> UID, GID, and permission are changed. */
                if (    !chmod(file_name, mode)
                     && !chown(file_name, owner, group)
                )
                {   /* success */
                    return fd;
                }
            }
        }
    }

    /* File close in case of error. */
    if ( fd >= 0 ) { (void) close(fd); }
    return -1; /* error */
}

/**
 * @fn void log_dump_start( int is_active )
 * @brief  SYSuCOM log dump start.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  is_active[in] : It is true if it is in the activation state.
 * @return -
 */
static void log_dump_start( int is_active )
{
    e_log_dump_ctrl_state_type state = get_log_dump_ctrl_state(); /* SYSuCOM log dump state. */

    /****start****/
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">> {State=%s(%10lu/%3d), Progress=%3d/255} (Active:%s)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Start"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
        , (is_active ? "ON" : "OFF")
    );

    if ( 0 ) {}
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_IDLE )
    {   /* ### Idle ### */
        /* Is active? */
        if ( is_active )
        {   /* yes -> SYSuCOM log dump prepare. */
            int fd = -1;
            if ( (fd = log_dump_start_prepare()) >= 0 )
            {   /* success */
                send_log_dump_request(); /* SYSuCOM log dump request. (Myself -> Sys) */
                setup_log_dump_ctrl_active(fd); /* Setup SYSuCOM log dump control. */
            }
            else { setup_log_dump_ctrl_idle(LOG_DUMP_RESULT_CODE_FAILED_PREPARE); } /* error -> Do not change state. (Notify only) */
        }
        else { setup_log_dump_ctrl_idle(LOG_DUMP_RESULT_CODE_FAILED_IN_DEACTIVE); } /* no -> Do not change state. (Notify only) */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_ACTIVE )
    {   /* ### Active ### */
        /* NOP */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_FATAL )
    {   /* ### Fatal ### */
        setup_log_dump_ctrl_fatal(LOG_DUMP_RESULT_CODE_FAILED_IN_FATAL); /* Do not change state. (Notify only) */
    }
    else
    {   /* ### Unknown ### */
        SYSCMMD_ABORT("SYSuCOM log dump unknown state."); /* System abort!! */
    }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<< {State=%s(%10lu/%3d), Progress=%3d/255}\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Start"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
    );
    return;
}

/**
 * @fn void log_dump( unsigned char * data_frame )
 * @brief  SYSuCOM log dump.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  data_frame[in] : Data frame. (NULL is not allowed)
 * @return -
 */
static void log_dump( unsigned char * data_frame )
{
    e_log_dump_ctrl_state_type state = get_log_dump_ctrl_state(); /* SYSuCOM log dump state. */

    /****start****/
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">> {State=%s(%10lu/%3d), Progress=%3d/255} (DataFrame:0x%02x 0x%02x 0x%02x)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Main"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
        , (int) data_frame[0], (int) data_frame[1], (int) data_frame[2]
    );

    if ( 0 ) {}
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_IDLE )
    {   /* ### Idle ### */
        /* NOP */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_ACTIVE )
    {   /* ### Active ### */
        const int       fn              = ((const int) data_frame[1]);
        unsigned char * data            = &data_frame[2];
        const size_t    one_access_size = ((const size_t) 100);

        /* Check frame. */
        if ( (fn == (get_log_dump_ctrl_fn() + 1)) || (fn == ((int) 0xff)) )
        {   /* Valid frame. -> SYSuCOM log dump. */
            if ( !log_append(get_log_dump_ctrl_fd(), data, ((size_t) one_access_size)) )
            {   /* success -> Done? */
                if ( set_log_dump_ctrl_fn(fn) == ((int) 0xff) ) { setup_log_dump_ctrl_idle(LOG_DUMP_RESULT_CODE_DONE); } /* yes -> Setup SYSuCOM log dump control. */
                else { notify_keep_alive(); } /* no -> Notify keep alive to SYSuCOM log dump watch thread. */
            }
            else { setup_log_dump_ctrl_fatal(LOG_DUMP_RESULT_CODE_FAILED_WRITE); } /* error -> Setup SYSuCOM log dump control. */
        }
        else { setup_log_dump_ctrl_fatal(LOG_DUMP_RESULT_CODE_INVALID_FRAME); } /* Invalid frame. -> Setup SYSuCOM log dump control. */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_FATAL )
    {   /* ### Fatal ### */
        /* NOP */
    }
    else
    {   /* ### Unknown ### */
        SYSCMMD_ABORT("SYSuCOM log dump unknown state."); /* System abort!! */
    }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<< {State=%s(%10lu/%3d), Progress=%3d/255}\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Main"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
    );
    return;
}

/**
 * @fn void log_dump_timeout( unsigned long seq_no )
 * @brief  SYSuCOM log dump timeout.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  seq_no[in] : Sequence number.
 * @return -
 */
static void log_dump_timeout( unsigned long seq_no )
{
    e_log_dump_ctrl_state_type state = get_log_dump_ctrl_state(); /* SYSuCOM log dump state. */

    /****start****/
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">> {State=%s(%10lu/%3d), Progress=%3d/255} (SequenceNumber:%lu)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Timeout"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
        , seq_no
    );

    if ( 0 ) {}
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_IDLE )
    {   /* ### Idle ### */
        /* NOP */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_ACTIVE )
    {   /* ### Active ### */
        /* Chack sequence number. */
        if ( seq_no == get_log_dump_ctrl_seq_no() ) { setup_log_dump_ctrl_fatal(LOG_DUMP_RESULT_CODE_TIMEOUT); } /* Match. -> Setup SYSuCOM log dump control. */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_FATAL )
    {   /* ### Fatal ### */
        /* NOP */
    }
    else
    {   /* ### Unknown ### */
        SYSCMMD_ABORT("SYSuCOM log dump unknown state."); /* System abort!! */
    }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<< {State=%s(%10lu/%3d), Progress=%3d/255}\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Timeout"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
    );
    return;
}

/**
 * @fn void log_dump_reset( void )
 * @brief  SYSuCOM log dump reset.
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
static void log_dump_reset( void )
{
    e_log_dump_ctrl_state_type state = get_log_dump_ctrl_state(); /* SYSuCOM log dump state. */

    /****start****/
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">> {State=%s(%10lu/%3d), Progress=%3d/255}\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Reset"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
    );

    if ( 0 ) {}
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_IDLE )
    {   /* ### Idle ### */
        /* NOP */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_ACTIVE )
    {   /* ### Active ### */
        setup_log_dump_ctrl_idle(LOG_DUMP_RESULT_CODE_UNEXPECTED_RESET); /* Setup SYSuCOM log dump control. */
    }
    else if ( state == LOG_DUMP_CTRL_STATE_TYPE_FATAL )
    {   /* ### Fatal ### */
        setup_log_dump_ctrl_idle(LOG_DUMP_RESULT_CODE_DO_NOT_NOTIFY); /* Setup SYSuCOM log dump control. */
    }
    else
    {   /* ### Unknown ### */
        SYSCMMD_ABORT("SYSuCOM log dump unknown state."); /* System abort!! */
    }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<< {State=%s(%10lu/%3d), Progress=%3d/255}\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmSYSuCOMLogDump_Reset"
        , log_dump_ctrl_state_type_to_string(get_log_dump_ctrl_state()), get_log_dump_ctrl_seq_no(), get_log_dump_ctrl_fd(), (get_log_dump_ctrl_fn() + 1)
    );
    return;
}

/**
 * @fn int SysCmmSYSuCOMLogDump( SysCmmFrame * pFrame, SysCmmState state )
 * @brief  SYSuCOM log dump. (Be sure to call from the receive thread)
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  pFrame[in/out] : Transfer frame.
 * @param  state[in] : System state.
 * @return It's 0 in case of success.
 */
int SysCmmSYSuCOMLogDump( SysCmmFrame * pFrame, SysCmmState state )
{
    /****start****/

    /* Arguments is checked. */
    if ( pFrame == NULL) { SYSCMMD_ABORT("SYSuCOM log dump invalid arguments."); } /* Invalid arguments. -> System abort!! */

    if ( pFrame->header.cc != 0x0000 ) { log_dump(pFrame->dataFrame); } /* Real transfer frame. -> SYSuCOM log dump. */
    else
    {   /* Dummy transfer frame. */
        unsigned long param = 0UL; /* Parameter. */
        memcpy(&param, &pFrame->dataFrame[2], sizeof(param));
        if ( 0 ) {}
        else if ( pFrame->dataFrame[1] == 0 ) { log_dump_start((state == SYSCMM_STATE_TYPE_ACTIVE)); } /* SYSuCOM log dump start. */
        else if ( pFrame->dataFrame[1] == 1 ) { log_dump_timeout(param); } /* SYSuCOM log dump timeout. */
        else if ( pFrame->dataFrame[1] == 2 ) { log_dump_reset(); } /* SYSuCOM log dump reset. */
    }
    return 0;
}

/**
 * @fn void SysCmmSYSuCOMLogDumpReset( void )
 * @brief  SYSuCOM log dump reset. (Be sure to call from the receive thread)
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmSYSuCOMLogDumpReset( void )
{
    /****start****/

    /* SYSuCOM log dump reset. */
    log_dump_reset();
    return;
}

#endif /* C_SYSCMM_SYSUCOM_LOG_DUMP */
/**
 * END OF FILE
 */
