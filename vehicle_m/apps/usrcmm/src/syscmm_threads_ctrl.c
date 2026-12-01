/*
 * syscmm_threads_ctrl.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_THREDS_CTRL
#define C_SYSCMM_THREDS_CTRL

/**
 * include
 */
#include "syscmm_sys_communication.h"
#include "syscmm_app_communication.h"
#include "syscmm_accc_communication.h"
#include "syscmm_can_communication.h"
#include "syscmm_thread_keepalive.h"
#include "syscmm_thread_send.h"
#include "syscmm_thread_recv.h"
#include "syscmm_thread_recv_th.h"
#include "syscmm_listener.h"
#include "syscmm_threads_ctrl.h"

/**
 * function (Local)
 */
/**
 * @fn int threads_ctrl_init( void )
 * @brief  Threads control initialization. (Please be sure to call before you can use these features!)
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
typedef enum _e_threads_state_type
{
    THREADS_STATE_TYPE_IDLE = 0
   ,THREADS_STATE_TYPE_TO_ACTIVE /* transient phenomena */
   ,THREADS_STATE_TYPE_ACTIVE
   ,THREADS_STATE_TYPE_TO_SUSPEND /* transient phenomena */
   ,THREADS_STATE_TYPE_GO_SUSPEND /* transient phenomena */
   ,THREADS_STATE_TYPE_SUSPEND
   ,THREADS_STATE_TYPE_NUM
} e_threads_state_type;
/*----------------------------------------------------------*/
typedef enum _e_thread_recv_th_state_type
{
    THREAD_RECV_TH_STATE_TYPE_IDLE = 0
   ,THREAD_RECV_TH_STATE_TYPE_ACTIVE
   ,THREAD_RECV_TH_STATE_TYPE_TO_SUSPEND
   ,THREAD_RECV_TH_STATE_TYPE_SUSPEND
   ,THREAD_RECV_TH_STATE_TYPE_NUM
} e_thread_recv_th_state_type;
/*----------------------------------------------------------*/
typedef struct _stc_threads_ctrl
{
    int                         fd_sys;
    int                         fd_app_server;
    int                         fd_accc;
    int                         fd_can;
    int                         state_thread_keepalive;
    int                         state_thread_send;
    int                         state_thread_recv;
    e_thread_recv_th_state_type state_thread_recv_th;
    e_threads_state_type        state;
} stc_threads_ctrl;
/*----------------------------------------------------------*/
static stc_threads_ctrl threads_ctrl;
/*----------------------------------------------------------*/
#define get_threads_ctrl() (&threads_ctrl) /* Get the threads control information. */
/*----------------------------------------------------------*/
#define threads_ctrl_system_init()                                                                                           \
({                                                                                                                           \
    SysCmmFrameInit(); p_threads_ctrl->fd_sys        = -1; /* Control initialization. (Sys communication.) */                \
    SysCmmAppInit();   p_threads_ctrl->fd_app_server = -1; /* Control initialization. (Application server communication.) */ \
    SysCmmAcccInit();  p_threads_ctrl->fd_accc       = -1; /* Control initialization. (Accc communication.) */               \
    SysCmmCanInit();   p_threads_ctrl->fd_can        = -1; /* Control initialization. (Can communication.) */                \
    0;                                                                                                                       \
})
/*----------------------------------------------------------*/
#define threads_ctrl_sys_start() ((get_threads_ctrl()->fd_sys < 0) ? (((get_threads_ctrl()->fd_sys = SysCmmFrameStart(UARTDEV_NAME)) >= 0) ? 0 : -1) : 0) /* Control start. (Sys communication.) */
#define threads_ctrl_sys_stop() ((get_threads_ctrl()->fd_sys >= 0) ? ((get_threads_ctrl()->fd_sys = -1), SysCmmFrameStop()) : 0) /* Control stop. (Sys communication.) */
/*----------------------------------------------------------*/
#define threads_ctrl_app_server_start() ((get_threads_ctrl()->fd_app_server < 0) ? (((get_threads_ctrl()->fd_app_server = SysCmmAppStart(SYSC_APP_LISTEN_SOCKET)) >= 0) ? 0 : -1) : 0) /* Control start. (Application server communication.) */
#define threads_ctrl_app_server_stop() ((get_threads_ctrl()->fd_app_server >= 0) ? ((get_threads_ctrl()->fd_app_server = -1), SysCmmAppStop()) : 0) /* Control stop. (Application server communication.) */
/*----------------------------------------------------------*/
#define threads_ctrl_accc_start() ((get_threads_ctrl()->fd_accc < 0) ? (((get_threads_ctrl()->fd_accc = SysCmmAcccStart(ACCCDEV_NAME)) >= 0) ? 0 : -1) : 0) /* Control start. (Accc communication.) */
#define threads_ctrl_accc_stop() ((get_threads_ctrl()->fd_accc >= 0) ? ((get_threads_ctrl()->fd_accc = -1), SysCmmAcccStop()) : 0) /* Control stop. (Accc communication.) */
/*----------------------------------------------------------*/
#define threads_ctrl_can_start() ((get_threads_ctrl()->fd_can < 0) ? (((get_threads_ctrl()->fd_can = SysCmmCanStart(CAN_DRIVER)) >= 0) ? 0 : -1) : 0) /* Control start. (Can communication.) */
#define threads_ctrl_can_stop() ((get_threads_ctrl()->fd_can >= 0) ? ((get_threads_ctrl()->fd_can = -1), SysCmmCanStop()) : 0) /* Control stop. (Can communication.) */
/*----------------------------------------------------------*/
#define threads_ctrl_thread_keepalive_start() (!(_Bool)SysCmmKeepAliveThreadStart(SYSCMM_KEEPALIVE_INTERVAL_US) ? (get_threads_ctrl()->state_thread_keepalive = 1, 0) : -1) /* Thread start. (SysCmmKeepAliveThread) */
#define threads_ctrl_thread_keepalive_stop() (!(_Bool)SysCmmKeepAliveThreadStop() ? (get_threads_ctrl()->state_thread_keepalive = 0, 0) : -1) /* Thread stop. (SysCmmKeepAliveThread) */
/*----------------------------------------------------------*/
#define threads_ctrl_thread_send_start() (!(_Bool)SysCmmSendThreadStart() ? (get_threads_ctrl()->state_thread_send = 1, 0) : -1) /* Thread start. (SysCmmSendThread) */
#define threads_ctrl_thread_send_stop() (!(_Bool)SysCmmSendThreadStop() ? (get_threads_ctrl()->state_thread_send = 0, 0) : -1) /* Thread stop. (SysCmmSendThread) */
/*----------------------------------------------------------*/
#define threads_ctrl_thread_recv_start() (!(_Bool)SysCmmRecvThreadStart() ? (get_threads_ctrl()->state_thread_recv = 1, 0) : -1) /* Thread start. (SysCmmRecvThread) */
#define threads_ctrl_thread_recv_stop() (!SysCmmRecvThreadStop() ? (get_threads_ctrl()->state_thread_recv = 0, 0) : -1) /* Thread stop. (SysCmmRecvThread) */
/*----------------------------------------------------------*/
#define threads_ctrl_thread_recv_th_start() (!(_Bool)SysCmmRecvTopHalfThreadRestart(get_threads_ctrl()->fd_sys, get_threads_ctrl()->fd_app_server, 1, get_threads_ctrl()->fd_accc, get_threads_ctrl()->fd_can) ? (get_threads_ctrl()->state_thread_recv_th = THREAD_RECV_TH_STATE_TYPE_ACTIVE, 0) : -1) /* Thread start. (SysCmmRecvTopHalfThread) */
#define threads_ctrl_thread_recv_th_to_stop() (!(_Bool)SysCmmRecvTopHalfThreadRestart(get_threads_ctrl()->fd_sys, get_threads_ctrl()->fd_app_server, 0, get_threads_ctrl()->fd_accc, -1) ? (get_threads_ctrl()->state_thread_recv_th = THREAD_RECV_TH_STATE_TYPE_TO_SUSPEND, 0) : -1) /* Thread to stop. (SysCmmRecvTopHalfThread) */
#define threads_ctrl_thread_recv_th_stop() (!(_Bool)SysCmmRecvTopHalfThreadRestart(-1, get_threads_ctrl()->fd_app_server, 0, get_threads_ctrl()->fd_accc, -1) ? (get_threads_ctrl()->state_thread_recv_th = THREAD_RECV_TH_STATE_TYPE_SUSPEND, 0) : -1) /* Thread stop. (SysCmmRecvTopHalfThread) */
/*----------------------------------------------------------*/
static int threads_ctrl_init( void )
{
    stc_threads_ctrl * p_threads_ctrl = get_threads_ctrl();

    /****start****/

    /* Status check */
         if ( p_threads_ctrl->state == THREADS_STATE_TYPE_IDLE )       { }            /* State transition. */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_ACTIVE )  { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_ACTIVE )     { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_GO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_SUSPEND )    { return -1; } /* error */
    else { /* Do nothing. */ }

    /* Threads control initialization. */
#if 1 /* 1 : Inter-CPU communication start immediately. */
    if (   (1)
        && !threads_ctrl_system_init()
        && !(_Bool)threads_ctrl_thread_recv_start() /* Always start. (It is not controlled after this.) */
        && !(_Bool)threads_ctrl_sys_start()
        && !(_Bool)threads_ctrl_app_server_start() /* Always start. (It is not controlled after this.) */
        && !(_Bool)threads_ctrl_accc_start() /* Always start. (It is not controlled after this.) */
        && !(_Bool)threads_ctrl_can_start() /* Always start. (It is not controlled after this.) */
        && !(_Bool)SysCmmListenerStart() /* Always start. (It is not controlled after this.) */
        && !(_Bool)threads_ctrl_thread_recv_th_start()
        && !(_Bool)threads_ctrl_thread_send_start()
        && !(_Bool)threads_ctrl_thread_keepalive_start()
    )
    {   /* success */
        p_threads_ctrl->state = THREADS_STATE_TYPE_ACTIVE;
        return 0;
    }
#else /* 1 : Inter-CPU communication start immediately. */
    if (   (1)
        && !threads_ctrl_system_init()
        && !threads_ctrl_thread_recv_start() /* Always start. (It is not controlled after this.) */
        && !threads_ctrl_sys_stop()
        && !threads_ctrl_app_server_start() /* Always start. (It is not controlled after this.) */
        && !threads_ctrl_accc_start() /* Always start. (It is not controlled after this.) */
        && !threads_ctrl_can_start() /* Always start. (It is not controlled after this.) */
        && !SysCmmListenerStart() /* Always start. (It is not controlled after this.) */
        && !threads_ctrl_thread_send_stop()
        && !threads_ctrl_thread_keepalive_stop()
        && !threads_ctrl_thread_recv_th_stop()
    )
    {   /* success */
        p_threads_ctrl->state = THREADS_STATE_TYPE_SUSPEND;
        return 0;
    }
#endif /* 1 : Inter-CPU communication start immediately. */
    else { return -1; }/* error */
}
/*----------------------------------------------------------*/

/**
 * @fn int threads_ctrl_start_preparation( void )
 * @brief  To threads start. (Be sure to lock when you call!)
 * @date   2015.10.20
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int threads_ctrl_start_preparation( void )
{
    stc_threads_ctrl * p_threads_ctrl = get_threads_ctrl();

    /****start****/

    /* Status check */
         if ( p_threads_ctrl->state == THREADS_STATE_TYPE_IDLE )       { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_ACTIVE )  { return  0; } /* Already */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_ACTIVE )     { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_GO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_SUSPEND )    { }            /* State transition. */
    else { /* Do nothing. */ }

    /* Threads start. */
#if 1 /* 1 : Inter-CPU communication start immediately. */
    if (   (1)
        && !(_Bool)threads_ctrl_sys_start()
        && !(_Bool)threads_ctrl_thread_recv_th_start()
        && !(_Bool)threads_ctrl_thread_keepalive_start()
    )
#else /* 1 : Inter-CPU communication start immediately. */
    if (   (1)
        && !threads_ctrl_sys_start()
        && !threads_ctrl_thread_recv_th_to_stop()
        && !threads_ctrl_thread_send_start()
        && !threads_ctrl_thread_keepalive_start()
    )
#endif /* 1 : Inter-CPU communication start immediately. */
    {   /* success */
        p_threads_ctrl->state = THREADS_STATE_TYPE_TO_ACTIVE;
        return 0;
    }
    else { return -1; }/* error */
}

/**
 * @fn int threads_ctrl_start( void )
 * @brief  Threads start. (Be sure to lock when you call!)
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int threads_ctrl_start( void )
{
    stc_threads_ctrl * p_threads_ctrl = get_threads_ctrl();

    /****start****/

    /* Status check */
         if ( p_threads_ctrl->state == THREADS_STATE_TYPE_IDLE )       { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_ACTIVE )  { }            /* State transition. */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_ACTIVE )     { return  0; } /* Already */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_GO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_SUSPEND )    { return -1; } /* error */
    else { /* Do nothing. */ }

    /* Threads start. */
#if 1 /* 1 : Inter-CPU communication start immediately. */
    if (   (1)
        && !(_Bool)threads_ctrl_thread_send_start()
    )
#else /* 1 : Inter-CPU communication start immediately. */
    if (   (1)
//        && !threads_ctrl_sys_start()
        && !threads_ctrl_thread_recv_th_start()
//        && !threads_ctrl_thread_send_start()
//        && !threads_ctrl_thread_keepalive_start()
    )
#endif /* 1 : Inter-CPU communication start immediately. */
    {   /* success */
        p_threads_ctrl->state = THREADS_STATE_TYPE_ACTIVE;
        return 0;
    }
    else { return -1; }/* error */
}

/**
 * @fn int threads_ctrl_stop_preparation( void )
 * @brief  To threads stop. (Be sure to lock when you call!)
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int threads_ctrl_stop_preparation( void )
{
    stc_threads_ctrl * p_threads_ctrl = get_threads_ctrl();

    /****start****/

    /* Status check */
         if ( p_threads_ctrl->state == THREADS_STATE_TYPE_IDLE )       { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_ACTIVE )  { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_ACTIVE )     { }            /* State transition. */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_SUSPEND ) { return  0; } /* Already */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_GO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_SUSPEND )    { return -1; } /* error */
    else { /* Do nothing. */ }

    /* Threads start. */
    if (   (1)
        && !(_Bool)threads_ctrl_thread_keepalive_stop()
        && !(_Bool)threads_ctrl_thread_recv_th_to_stop()
    )
    {   /* success */
        p_threads_ctrl->state = THREADS_STATE_TYPE_TO_SUSPEND;
        return 0;
    }
    else { return -1; }/* error */
}

/**
 * @fn int threads_ctrl_stop_preparation_phase2( void )
 * @brief  Go threads stop. (Be sure to lock when you call!)
 * @date   2015.10.20
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int threads_ctrl_stop_preparation_phase2( void )
{
    stc_threads_ctrl * p_threads_ctrl = get_threads_ctrl();

    /****start****/

    /* Status check */
         if ( p_threads_ctrl->state == THREADS_STATE_TYPE_IDLE )       { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_ACTIVE )  { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_ACTIVE )     { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_SUSPEND ) { }            /* State transition. */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_GO_SUSPEND ) { return  0; } /* Already */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_SUSPEND )    { return -1; } /* error */
    else { /* Do nothing. */ }

    /* Threads start. */
    if (   (1)
        && !(_Bool)threads_ctrl_thread_send_stop()
        && !(_Bool)threads_ctrl_thread_recv_th_stop()
    )
    {   /* success */
        p_threads_ctrl->state = THREADS_STATE_TYPE_GO_SUSPEND;
        return 0;
    }
    else { return -1; }/* error */
}

/**
 * @fn int threads_ctrl_stop( void )
 * @brief  Threads stop. (Be sure to lock when you call!)
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int threads_ctrl_stop( void )
{
    stc_threads_ctrl * p_threads_ctrl = get_threads_ctrl();

    /****start****/

    /* Status check */
         if ( p_threads_ctrl->state == THREADS_STATE_TYPE_IDLE )       { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_ACTIVE )  { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_ACTIVE )     { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_TO_SUSPEND ) { return -1; } /* error */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_GO_SUSPEND ) { }            /* State transition. */
    else if ( p_threads_ctrl->state == THREADS_STATE_TYPE_SUSPEND )    { return  0; } /* Already */
    else { /* Do nothing. */ }

    /* Threads start. */
    if (   (1)
//        && !threads_ctrl_thread_send_stop()
//        && !threads_ctrl_thread_recv_th_stop()
        && !(_Bool)threads_ctrl_sys_stop()
    )
    {   /* success */
        p_threads_ctrl->state = THREADS_STATE_TYPE_SUSPEND;
        return 0;
    }
    else { return -1; }/* error */
}

/**
 * @fn int threads_ctrl_get_state( e_threads_state_type * p_state, int * p_fd_sys, int * p_fd_app_server, int * p_fd_accc, int * p_fd_can, int * p_state_thread_keepalive, int * p_state_thread_send, int * p_state_thread_recv, e_thread_recv_th_state_type * p_state_thread_recv_th )
 * @brief  Get the thread control state. (Be sure to lock when you call!)
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  p_state[out] : Thread control state.
 * @param  p_fd_sys[out] : File descriptor. (Sys communication.)
 * @param  p_fd_app_server[out] : File descriptor. (Application server communication.)
 * @param  p_fd_accc[out] : File descriptor. (Accc communication.)
 * @param  p_fd_can[out] :File descriptor. (Can communication.)
 * @param  p_state_thread_keepalive[out] : Thread state. (SysCmmKeepAliveThread)
 * @param  p_state_thread_send[out] : Thread state. (SysCmmSendThread)
 * @param  p_state_thread_recv[out] : Thread state. (SysCmmRecvThread)
 * @param  p_state_thread_recv_th[out] : Thread state. (SysCmmRecvTopHalfThread)
 * @return It's 0 in case of success.
 */
static int threads_ctrl_get_state( e_threads_state_type * p_state, int * p_fd_sys, int * p_fd_app_server, int * p_fd_accc, int * p_fd_can, int * p_state_thread_keepalive, int * p_state_thread_send, int * p_state_thread_recv, e_thread_recv_th_state_type * p_state_thread_recv_th )
{
    stc_threads_ctrl * p_threads_ctrl = get_threads_ctrl();

    /****start****/

    /* Status check */
    if ( p_threads_ctrl->state == THREADS_STATE_TYPE_IDLE ) { return -1; } /* error */

    /* Get the thread control state. */
    if ( p_state != NULL)                  { (*p_state)                  = p_threads_ctrl->state;                  }
    if ( p_fd_sys != NULL)                 { (*p_fd_sys)                 = p_threads_ctrl->fd_sys;                 }
    if ( p_fd_app_server != NULL)          { (*p_fd_app_server)          = p_threads_ctrl->fd_app_server;          }
    if ( p_fd_accc != NULL)                { (*p_fd_accc)                = p_threads_ctrl->fd_accc;                }
    if ( p_fd_can != NULL)                 { (*p_fd_can)                 = p_threads_ctrl->fd_can;                 }
    if ( p_state_thread_keepalive != NULL) { (*p_state_thread_keepalive) = p_threads_ctrl->state_thread_keepalive; }
    if ( p_state_thread_send != NULL)      { (*p_state_thread_send)      = p_threads_ctrl->state_thread_send;      }
    if ( p_state_thread_recv != NULL)      { (*p_state_thread_recv)      = p_threads_ctrl->state_thread_recv;      }
    if ( p_state_thread_recv_th != NULL)   { (*p_state_thread_recv_th)   = p_threads_ctrl->state_thread_recv_th;   }
    return 0;
}

/**
 * function
 */
/**
 * @fn int SysCmmThreadsCtrlInit( void )
 * @brief  Threads control initialization.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define LOCK() ((_syscmm_mutex_lock(&SysCmmThreadsCtrlLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&SysCmmThreadsCtrlLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static pthread_mutex_t SysCmmThreadsCtrlLock = PTHREAD_MUTEX_INITIALIZER;
/*----------------------------------------------------------*/
int SysCmmThreadsCtrlInit( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), "THREADS_CTRL(Init)");

    /* Threads control initialization. */
    ret = threads_ctrl_init();

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "[%s]\n", (int) syscall(SYS_gettid), (int) getpid()
//#if 1 /* 1 : Inter-CPU communication start immediately. */
        , "THREADS_CTRL(Init)", (ret < 0 ? "*******":"~~~~~~~"));
//#else /* 1 : Inter-CPU communication start immediately. */
//        , "THREADS_CTRL(Init)", (ret < 0 ? "*******":"_______"));
//#endif /* 1 : Inter-CPU communication start immediately. */
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmThreadsCtrlStartPreparation( void )
 * @brief  To threads start.
 * @date   2015.10.20
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStartPreparation( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), "THREADS_CTRL(Start ready)");

    /* To threads start. */
    ret = threads_ctrl_start_preparation();

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "[%s]\n", (int) syscall(SYS_gettid), (int) getpid()
        , "THREADS_CTRL(Start ready)", (ret < 0 ? "*******":"______/"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmThreadsCtrlStart( void )
 * @brief  Threads start.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStart( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), "THREADS_CTRL(Start)");

    /* Threads start. (1st try) */
    if ( 0 != (ret = threads_ctrl_start()) )
    {   /* error -> To threads stop. */
        threads_ctrl_stop_preparation();

        /* Go threads stop. */
        threads_ctrl_stop_preparation_phase2();

        /* Threads stop. */
        threads_ctrl_stop();

        /* To threads start. */
        threads_ctrl_start_preparation();

        /* Threads start. (2nd try) */
        ret = threads_ctrl_start();
    }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "[%s]\n", (int) syscall(SYS_gettid), (int) getpid()
        , "THREADS_CTRL(Start)", (ret < 0 ? "*******":"|~~~~~~"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmThreadsCtrlStopPreparation( void )
 * @brief  To threads stop.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStopPreparation( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), "THREADS_CTRL(Stop ready)");

    /* To threads stop. */
    ret = threads_ctrl_stop_preparation();

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "[%s]\n", (int) syscall(SYS_gettid), (int) getpid()
        , "THREADS_CTRL(Stop ready)", (ret < 0 ? "*******":"~~~~~~-"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmThreadsCtrlStopPreparationPhase2( void )
 * @brief  Go threads stop.
 * @date   2015.10.20
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStopPreparationPhase2( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), "THREADS_CTRL(Stop ready2)");

    /* Go threads stop. */
    ret = threads_ctrl_stop_preparation_phase2();

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "[%s]\n", (int) syscall(SYS_gettid), (int) getpid()
        , "THREADS_CTRL(Stop ready2)", (ret < 0 ? "*******":"-------"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmThreadsCtrlStop( void )
 * @brief  Threads stop.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlStop( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), "THREADS_CTRL(Stop)");

    /* Threads stop. (1st try) */
    if ( 0 != (ret = threads_ctrl_stop()) )
    {   /* error -> To threads start. */
        threads_ctrl_start_preparation();

        /* Threads start. */
        threads_ctrl_start();

        /* To threads stop. */
        threads_ctrl_stop_preparation();

        /* Go threads stop. */
        threads_ctrl_stop_preparation_phase2();

        /* Threads stop. (2nd try) */
        ret = threads_ctrl_stop();
    }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "[%s]\n", (int) syscall(SYS_gettid), (int) getpid()
        , "THREADS_CTRL(Stop)", (ret < 0 ? "*******":"|______"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmThreadsCtrlGetState( const char ** pStateString, int * pFdSys, int * pFdAppServer, int * pFdAccc, int * pFdCan, int * pStateKeepaliveThread, int * pStateSendThread, int * pStateRecvThread, const char ** pStateRecvTopHalfThreadString )
 * @brief  Get the thread control state.
 * @date   2015.08.24
 * @author Kenji Masuda
 * @param  pStateString[out] : Thread control state. (String)
 * @param  pFdSys[out] : File descriptor. (Sys communication.)
 * @param  pFdAppServer[out] : File descriptor. (Application server communication.)
 * @param  pFdAccc[out] : File descriptor. (Accc communication.)
 * @param  pFdCan[out] :File descriptor. (Can communication.)
 * @param  pStateKeepaliveThread[out] : Thread state. (SysCmmKeepAliveThread)
 * @param  pStateSendThread[out] : Thread state. (SysCmmSendThread)
 * @param  pStateRecvThread[out] : Thread state. (SysCmmRecvThread)
 * @param  pStateRecvTopHalfThreadString[out] : Thread state. (SysCmmRecvTopHalfThread) (String)
 * @return It's 0 in case of success.
 */
int SysCmmThreadsCtrlGetState( const char ** pStateString, int * pFdSys, int * pFdAppServer, int * pFdAccc, int * pFdCan, int * pStateKeepaliveThread, int * pStateSendThread, int * pStateRecvThread, const char ** pStateRecvTopHalfThreadString )
{
    int                         ret                    = -1;
    e_threads_state_type        state                  = THREADS_STATE_TYPE_NUM;
    e_thread_recv_th_state_type stateRecvTopHalfThread = THREAD_RECV_TH_STATE_TYPE_NUM;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */

    ret = threads_ctrl_get_state( &state, pFdSys, pFdAppServer, pFdAccc, pFdCan, pStateKeepaliveThread, pStateSendThread, pStateRecvThread, &stateRecvTopHalfThread);

    UNLOCK(); /* ## UNLOCK ## */

    /* Convert thread control state to string. */
    if ( !(_Bool)ret && (pStateString != NULL) )
    {
        switch ( state )
        {
        case THREADS_STATE_TYPE_IDLE :       (*pStateString) = "Idle";       break;
        case THREADS_STATE_TYPE_TO_ACTIVE :  (*pStateString) = "To active";  break;
        case THREADS_STATE_TYPE_ACTIVE :     (*pStateString) = "Active";     break;
        case THREADS_STATE_TYPE_TO_SUSPEND : (*pStateString) = "To suspend"; break;
        case THREADS_STATE_TYPE_GO_SUSPEND : (*pStateString) = "Go suspend"; break;
        case THREADS_STATE_TYPE_SUSPEND :    (*pStateString) = "Suspend";    break;
        default :                            (*pStateString) = "Unknown";    break;
        }
    }

    /* Convert Thread state (SysCmmRecvTopHalfThread) to string. */
    if ( !(_Bool)ret && (pStateRecvTopHalfThreadString != NULL) )
    {
        switch ( stateRecvTopHalfThread )
        {
        case THREAD_RECV_TH_STATE_TYPE_IDLE :       (*pStateRecvTopHalfThreadString) = "Idle";       break;
        case THREAD_RECV_TH_STATE_TYPE_ACTIVE :     (*pStateRecvTopHalfThreadString) = "Active";     break;
        case THREAD_RECV_TH_STATE_TYPE_TO_SUSPEND : (*pStateRecvTopHalfThreadString) = "To suspend"; break;
        case THREAD_RECV_TH_STATE_TYPE_SUSPEND :    (*pStateRecvTopHalfThreadString) = "Suspend";    break;
        default :                                   (*pStateRecvTopHalfThreadString) = "Unknown";    break;
        }
    }
    return ret;
}

#endif /* C_SYSCMM_THREDS_CTRL */
/**
 * END OF FILE
 */
