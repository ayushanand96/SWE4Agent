/*
 * syscmm_accc_communication.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_ACCC_COMMUNICATION
#define C_SYSCMM_ACCC_COMMUNICATION

/**
 * include
 */
#include <usr/include/linux/accc_interface.h>
#include "syscmm_analyze.h"
#include "syscmm_accc_communication.h"

#include "compat_accc.h" /* Compatible with ACCC. */

/**
 * function (Local)
 */
/**
 * @fn const char * accc_cnv_syscmm_accc_state_type_string( e_syscmm_accc_state_type state )
 * @brief  Convert ACCC system state to a string.
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  state[in] : ACCC system state.
 * @return ACCC system state. (String)
 */
static const char * accc_cnv_syscmm_accc_state_type_string( e_syscmm_accc_state_type state )
{
    const char * string_state = "Not be parsed";

    /****start****/

    switch ( state )
    {
    case ACCC_STATE_TYPE_DEACTIVE :      string_state = "Deactive";       break;
    case ACCC_STATE_TYPE_ACTIVE_PHASE1 : string_state = "Active(Phase1)"; break;
    case ACCC_STATE_TYPE_ACTIVE_PHASE2 : string_state = "Active(Phase2)"; break;
    case ACCC_STATE_TYPE_ACTIVE :        string_state = "Active";         break;
    case ACCC_STATE_TYPE_CRANKING :      string_state = "Cranking";       break;
    case ACCC_STATE_TYPE_UNKNOWN :       string_state = "Unknown";        break;
    default :                            string_state = "Unknown";        break;
    }
    return string_state;
}

/**
 * @fn const char * accc_cnv_syscmm_accc_input_state_type_string( e_syscmm_accc_input_state_type input_state )
 * @brief  Convert ACCC system input state to a string.
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  input_state[in] : ACCC system input state.
 * @return ACCC system input state. (String)
 */
static const char * accc_cnv_syscmm_accc_input_state_type_string( e_syscmm_accc_input_state_type input_state )
{
    const char * string_input_state = "Not be parsed";

    /****start****/

    switch ( input_state )
    {
    case ACCC_INPUT_STATE_TYPE_WAIT :     string_input_state = "Wait";     break;
    case ACCC_INPUT_STATE_TYPE_READY :    string_input_state = "Ready";    break;
    case ACCC_INPUT_STATE_TYPE_CRANKING : string_input_state = "Cranking"; break;
    case ACCC_INPUT_STATE_TYPE_UNKNOWN :  string_input_state = "Unknown";  break;
    default :                             string_input_state = "Unknown";  break;
    }
    return string_input_state;
}

/**
 * @fn void accc_ctrl_init( void )
 * @brief  ACC control device communication initialization. (Please be sure to call before you can use these features!)
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#define TRY_COMMUNICATION_MAX_NUM (SYSCMM_TRY_ACCC_COMMUNICATION_MAX_NUM)
#define RETRY_COMMUNICATION_WAIT_TIME_US (SYSCMM_RETRY_ACCC_COMMUNICATION_WAIT_TIME_US)
/*----------------------------------------------------------*/
typedef struct _stc_accc_ctrl
{
    int             fd;
    pthread_mutex_t lock;
    int             initialized;
} stc_accc_ctrl;
/*----------------------------------------------------------*/
static stc_accc_ctrl accc_ctrl;
/*----------------------------------------------------------*/
#define get_accc_ctrl() (&accc_ctrl) /* Get the serial port management information. */
/*----------------------------------------------------------*/
#define LOCK() _LOCK_CTRL(1) /* A critical section begins it. */
#define UNLOCK() _LOCK_CTRL(0) /* A critical section ends. */
#define _LOCK_CTRL( _is_lock )                                                                                                      \
({                                                                                                                                  \
    int ret = 0;                                                                                                                    \
    stc_accc_ctrl * p_accc_ctrl = get_accc_ctrl();                                                                                  \
    if ( !p_accc_ctrl->initialized ) { ret = -1; }                                                                                  \
    else if ( ((_is_lock) ? _syscmm_mutex_lock(&p_accc_ctrl->lock) : _syscmm_mutex_unlock(&p_accc_ctrl->lock)) != 0 ) { ret = -1; } \
    ret;                                                                                                                            \
})
/*----------------------------------------------------------*/
static void accc_ctrl_init( void )
{
    stc_accc_ctrl * p_accc_ctrl = get_accc_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( p_accc_ctrl->initialized ) { return; } /* yes */

    /* First, it's filled with 0. */
    memset(p_accc_ctrl, 0x00, sizeof(*p_accc_ctrl));

    /* lock is initialized. */
    if ( !_syscmm_mutex_init(&p_accc_ctrl->lock, NULL) )
    {   /* success -> A file descriptor is initialized. */
        p_accc_ctrl->fd = -1;

        /* To initialization finish. */
        p_accc_ctrl->initialized = 1;
    }
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn int accc_ctrl_open( const char * accc_dev_name )
 * @brief  A file (ACC control device) is opened. (Be sure to lock when you call!)
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  accc_dev_name[in] : The name of the ACC control device.
 * @return File descriptor.
 */
static int accc_ctrl_open( const char * accc_dev_name )
{
    int             ret         = -1;
    stc_accc_ctrl * p_accc_ctrl = get_accc_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !p_accc_ctrl->initialized ) { return -1; } /* no */

    /* Is it already opened? */
    if ( p_accc_ctrl->fd >= 0 ) { return -1; } /* yes */

    /* An argument is checked. */
    if ( accc_dev_name == NULL ) { return -1; } /* error */

    /* A file (ACC control device) is opened. */
    ret = p_accc_ctrl->fd = accc_open(accc_dev_name, O_RDWR);
    return ret;
}

/**
 * @fn int accc_ctrl_close( void )
 * @brief  A file (ACC control device) is closed. (Be sure to lock when you call!)
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int accc_ctrl_close( void )
{
    stc_accc_ctrl * p_accc_ctrl = get_accc_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !p_accc_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_accc_ctrl->fd >= 0 )
    {   /* yes -> A file (ACC control device) is closed. */
        accc_close(p_accc_ctrl->fd);
        p_accc_ctrl->fd = -1;
        return 0;
    }
    return -1;
}

/**
 * @fn int accc_ctrl_communication( void * buf, size_t count, int is_read )
 * @brief  A file (ACC control device) is read (or written). (Be sure to lock when you call!)
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  buf[in/out] : Data.
 * @param  count[in] : The size of the data.
 * @param  is_read[in] : When reading, it's true.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define accc_ctrl_read_or_write(_fd, _buf, _size, _is_read) ((_is_read) ? accc_read_safe((_fd), (char *) (_buf), (_size), TRY_COMMUNICATION_MAX_NUM, RETRY_COMMUNICATION_WAIT_TIME_US) : accc_write_safe((_fd), (char *) (_buf), (_size), TRY_COMMUNICATION_MAX_NUM, RETRY_COMMUNICATION_WAIT_TIME_US))
/*----------------------------------------------------------*/
static int accc_ctrl_communication( void * buf, size_t count, int is_read )
{
    int             ret         = -1;
    stc_accc_ctrl * p_accc_ctrl = get_accc_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !p_accc_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_accc_ctrl->fd >= 0 )
    {   /* yes -> A file (ACC control device) is read (or written). */
        ret = ((accc_ctrl_read_or_write(p_accc_ctrl->fd, buf, count, is_read) == (ssize_t)count) ? 0 : -1);
    }
    return ret;
}
/*----------------------------------------------------------*/
#define accc_ctrl_read(a,b) accc_ctrl_communication((void *)(a), (size_t)(b), 1)
#define accc_ctrl_write(a,b) accc_ctrl_communication((void *)(a), (size_t)(b), 0)
/*----------------------------------------------------------*/

/**
 * @fn e_event_type accc_ctrl_recv_event( void )
 * @brief  Event received from the ACC control device. (Return is converted to event type.) (Be sure to lock when you call!)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return Event type.
 */
static e_event_type accc_ctrl_recv_event( void )
{
    e_event_type   event = SYSCMM_EVENT_TYPE_NOP;
    stc_accc_event accc_event;

    /****start****/

    /* Event received from ACC control device. */
    if ( !accc_ctrl_read(&accc_event, sizeof(accc_event)) )
    {   /* success -> Return is converted to event type. */
        switch ( accc_event.type )
        {
        case ACCC_EVENT_TYPE_NOP :         event = SYSCMM_EVENT_TYPE_NOP;         break;
        case ACCC_EVENT_TYPE_WAKE_UP :     event = SYSCMM_EVENT_TYPE_WAKE_UP;     break;
        case ACCC_EVENT_TYPE_ACC_ON_STAT : event = SYSCMM_EVENT_TYPE_ACC_ON_STAT; break;
        case ACCC_EVENT_TYPE_CRANKING :    event = SYSCMM_EVENT_TYPE_CRANKING;    break;
        case ACCC_EVENT_TYPE_OVER_CURRENT: event = SYSCMM_EVENT_TYPE_OVER_CURRENT;break; /* Over-current */
        default :                          event = SYSCMM_EVENT_TYPE_NOP;         break;
        }
    }
    return event;
}

/**
 * @fn int accc_ctrl_send_set_request( e_accc_group_id id, unsigned char on )
 * @brief  Request (Set State) sent to ACC control device. (Be sure to lock when you call!)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  id[in] : Group ID.
 * @param  on[in] : Status of the group.
 * @return It's 0 in case of success.
 */
static int accc_ctrl_send_set_request( e_accc_group_id id, unsigned char on )
{
    int              ret = -1;
    stc_accc_request request;

    /****start****/

    /* First, it's filled with 0. */
    memset(&request, 0x00, sizeof(request));

    /* Request created. */
    request.type = ACCC_REQUEST_TYPE_SET_GROUP;
    request.data_set_group.id = (e_accc_group_id) id;
    request.data_set_group.on = on;

    /* Request (State change) sent to ACC control device. */
    if ( !accc_ctrl_write(&request, sizeof(request)) ) { ret =  0; } /* success */
    return ret;
}

/**
 * @fn int accc_ctrl_send_get_request( e_accc_group_id id, unsigned char * p_on )
 * @brief  Request (Get State) sent to ACC control device. (Be sure to lock when you call!)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  id[in] : Group ID.
 * @param  p_on[out] : Status of the group.
 * @return It's 0 in case of success.
 */
static int accc_ctrl_send_get_request( e_accc_group_id id, unsigned char * p_on )
{
    int              ret = -1;
    stc_accc_request request;

    /****start****/

    /* First, it's filled with 0. */
    memset(&request, 0x00, sizeof(request));

    /* Request created. */
    request.type = ACCC_REQUEST_TYPE_GET_GROUP;
    request.data_get_group.id = (e_accc_group_id) id;

    /* Request (State acquisition) sent to ACC control device. */
    if ( p_on && !accc_ctrl_write(&request, sizeof(request)) ) { (*p_on) = !!request.data_get_group.on; ret = 0; } /* success */
    return ret;
}

/**
 * @fn e_syscmm_accc_state_type accc_ctrl_send_state_get_request( void )
 * @brief  Request (Get State) sent to ACC control device. (Return is converted to ACCC system state.) (Be sure to lock when you call!)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return ACCC system state.
 */
static e_syscmm_accc_state_type accc_ctrl_send_state_get_request( void )
{
    e_syscmm_accc_state_type state          = ACCC_STATE_TYPE_UNKNOWN;
    unsigned char            val_S602A_STAT = 0;
    unsigned char            val_S602A_PWR  = 0;
    unsigned char            val_ACC        = 0;
    unsigned char            val_CRANKING   = 0;

    /****start****/

    /* Request (Get State) sent to ACC control device. */
    if (    !accc_ctrl_send_get_request(ACCC_GROUP_ID_S602A_STAT, &val_S602A_STAT)
         && !accc_ctrl_send_get_request(ACCC_GROUP_ID_S602A_PWR,  &val_S602A_PWR)
         && !accc_ctrl_send_get_request(ACCC_GROUP_ID_ACC,        &val_ACC)
         && !accc_ctrl_send_get_request(ACCC_GROUP_ID_CRANKING,   &val_CRANKING)
    )
    {   /* success ->Return is converted to ACCC system state. */
             if ( !val_S602A_STAT && !val_S602A_PWR && !val_ACC && !val_CRANKING ) { state = ACCC_STATE_TYPE_DEACTIVE;      }
        else if (  val_S602A_STAT && !val_S602A_PWR && !val_ACC && !val_CRANKING ) { state = ACCC_STATE_TYPE_ACTIVE_PHASE1; }
        else if (  val_S602A_STAT &&  val_S602A_PWR && !val_ACC && !val_CRANKING ) { state = ACCC_STATE_TYPE_ACTIVE_PHASE2; }
        else if (  val_S602A_STAT &&  val_S602A_PWR &&  val_ACC && !val_CRANKING ) { state = ACCC_STATE_TYPE_ACTIVE;        }
        else if ( !val_S602A_STAT && !val_S602A_PWR && !val_ACC &&  val_CRANKING ) { state = ACCC_STATE_TYPE_CRANKING;      }
    }
    return state;
}

/**
 * @fn e_syscmm_accc_input_state_type accc_ctrl_send_input_state_get_request( void )
 * @brief  Request (Get State) sent to ACC control device. (Return is converted to ACCC system input state.) (Be sure to lock when you call!)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return ACCC system input state.
 */
static e_syscmm_accc_input_state_type accc_ctrl_send_input_state_get_request( void )
{
    e_syscmm_accc_input_state_type input_state             = ACCC_INPUT_STATE_TYPE_UNKNOWN;
    unsigned char                  val_INPUT_ACC_ON_STAT   = 0;
    unsigned char                  val_INPUT_CRANKING      = 0;
    unsigned char                  val_INPUT_S602A_WAKE_UP = 0;

    /****start****/

    /* Request (Get State) sent to ACC control device. */
    if (    !accc_ctrl_send_get_request(ACCC_GROUP_ID_INPUT_ACC_ON_STAT,   &val_INPUT_ACC_ON_STAT)
         && !accc_ctrl_send_get_request(ACCC_GROUP_ID_INPUT_CRANKING,      &val_INPUT_CRANKING)
         && !accc_ctrl_send_get_request(ACCC_GROUP_ID_INPUT_S602A_WAKE_UP, &val_INPUT_S602A_WAKE_UP)
    )
    {   /* success -> Return is converted to ACCC system input state. */
             if ( val_INPUT_ACC_ON_STAT && !val_INPUT_CRANKING ) { input_state = ACCC_INPUT_STATE_TYPE_READY;    }
        else if ( val_INPUT_CRANKING )                           { input_state = ACCC_INPUT_STATE_TYPE_CRANKING; }
        else                                                     { input_state = ACCC_INPUT_STATE_TYPE_WAIT;     }
    }
    return input_state;
}

/**
 * function
 */
/**
 * @fn void SysCmmAcccInit( void )
 * @brief  ACC control device communication initialization.
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmAcccInit( void )
{
    /****start****/
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* ACC control device communication initialization. */
    accc_ctrl_init();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return ;
}

/**
 * @fn int SysCmmAcccStart( const char * name )
 * @brief  ACC control device communication start.
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  name[in] : The name of the ACC control device.
 * @return File descriptor.
 */
int SysCmmAcccStart( const char * name )
{
    int ret = -1;

    /****start****/

    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "name=%s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, name);

    /* A file (ACC control device) is opened. */
    ret = accc_ctrl_open(name);

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmAcccStop( void )
 * @brief  ACC control device communication end.
 * @date   2015.07.03
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmAcccStop( void )
{
    int ret = -1;

    /****start****/

    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* A file (ACC control device) is closed. */
    ret = accc_ctrl_close();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn SysCmmEvent SysCmmAcccRecvEvent( void )
 * @brief  Event received from the ACC control device.
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return Event type.
 */
SysCmmEvent SysCmmAcccRecvEvent( void )
{
    SysCmmEvent event = SYSCMM_EVENT_TYPE_NOP;

    /****start****/

    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Event received from ACC control device. */
    event = accc_ctrl_recv_event();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "event=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) event, SysCmmEventToString(event));
    UNLOCK(); /* ## UNLOCK ## */

    /* Add a marker for bootkpi. */
    if ( event == SYSCMM_EVENT_TYPE_WAKE_UP ) { _syscmm_bootkpi_marker_entry("Syscmm wake up"); }
    return event;
}

/**
 * @fn int SysCmmAcccSendSetState( SysCmmAcccState state )
 * @brief  Request (Set State) sent to ACC control device.
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  state[in] : ACCC system state.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define to_ACCC_STATE_TYPE_DEACTIVE()                        \
(!( !accc_ctrl_send_set_request(ACCC_GROUP_ID_CRANKING,   0) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_ACC,        0) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_PWR,  0) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_STAT, 0) \
))
#define to_ACCC_STATE_TYPE_ACTIVE_PHASE1()                   \
(!( !accc_ctrl_send_set_request(ACCC_GROUP_ID_CRANKING,   0) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_STAT, 1) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_ACC,        0) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_PWR,  0) \
))
#define to_ACCC_STATE_TYPE_ACTIVE_PHASE2()                   \
(!( !accc_ctrl_send_set_request(ACCC_GROUP_ID_CRANKING,   0) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_STAT, 1) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_PWR,  1) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_ACC,        0) \
))
#define to_ACCC_STATE_TYPE_ACTIVE()                          \
(!( !accc_ctrl_send_set_request(ACCC_GROUP_ID_CRANKING,   0) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_STAT, 1) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_S602A_PWR,  1) \
 && !accc_ctrl_send_set_request(ACCC_GROUP_ID_ACC,        1) \
))
#define to_ACCC_STATE_TYPE_CRANKING()                        \
(!( !accc_ctrl_send_set_request(ACCC_GROUP_ID_CRANKING,   1) \
))
/*----------------------------------------------------------*/
int SysCmmAcccSendSetState( SysCmmAcccState state )
{
    int ret = -1;

    /****start****/

    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "state=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
//        , (int) state, accc_cnv_syscmm_accc_state_type_string((e_syscmm_accc_state_type) state));

    /* Request (Set State) sent to ACC control device. */
    switch ( state )
    {
    case ACCC_STATE_TYPE_DEACTIVE :      ret = to_ACCC_STATE_TYPE_DEACTIVE();      break;
    case ACCC_STATE_TYPE_ACTIVE_PHASE1 : ret = to_ACCC_STATE_TYPE_ACTIVE_PHASE1(); break;
    case ACCC_STATE_TYPE_ACTIVE_PHASE2 : ret = to_ACCC_STATE_TYPE_ACTIVE_PHASE2(); break;
    case ACCC_STATE_TYPE_ACTIVE :        ret = to_ACCC_STATE_TYPE_ACTIVE();        break;
    case ACCC_STATE_TYPE_CRANKING :      ret = to_ACCC_STATE_TYPE_CRANKING();      break;
    default :
        /* NOP */
        break;
    }

//    /* Request (Get State) sent to ACC control device. (Return is converted to ACCC system state.) */
//    state = (SysCmmAcccState) accc_ctrl_send_state_get_request();
//
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "state=%d(%s), ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
//        , state, accc_cnv_syscmm_accc_state_type_string(state)
//        , ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn SysCmmAcccState SysCmmAcccSendGetState( void )
 * @brief  Request (Get State) sent to ACC control device. (Return is converted to ACCC system state.)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
SysCmmAcccState SysCmmAcccSendGetState( void )
{
    SysCmmAcccState state = ACCC_STATE_TYPE_UNKNOWN;

    /****start****/

    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Request (Get State) sent to ACC control device. (Return is converted to ACCC system state.) */
    state = (SysCmmAcccState) accc_ctrl_send_state_get_request();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "state=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) state, accc_cnv_syscmm_accc_state_type_string((e_syscmm_accc_state_type) state));
    UNLOCK(); /* ## UNLOCK ## */
    return state;
}

/**
 * @fn SysCmmAcccInputState SysCmmAcccSendGetInputState( void )
 * @brief  Request (Get State) sent to ACC control device. (Return is converted to ACCC system input state.)
 * @date   2015.07.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
SysCmmAcccInputState SysCmmAcccSendGetInputState( void )
{
    SysCmmAcccInputState inputState = ACCC_INPUT_STATE_TYPE_UNKNOWN;

    /****start****/

    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Request (Get State) sent to ACC control device. (Return is converted to ACCC system input state.) */
    inputState = (SysCmmAcccInputState) accc_ctrl_send_input_state_get_request();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "input state=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) inputState, accc_cnv_syscmm_accc_input_state_type_string((e_syscmm_accc_input_state_type) inputState));
    UNLOCK(); /* ## UNLOCK ## */
    return inputState;
}

#endif /* C_SYSCMM_ACCC_COMMUNICATION */
/**
 * END OF FILE
 */
