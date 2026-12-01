/*
 * syscmm_analyze.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_ANALYZE
#define C_SYSCMM_ANALYZE

/**
 * include
 */
#include "syscmm_thread_send.h"
#include "syscmm_analyze.h"

/**
 * function (Local)
 */
/**
 * @fn void analyze_state_to_string( e_state_type state, const char ** p_string_state )
 * @brief  Convert state to a string.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  state[in] : System state.
 * @param  p_string_event[out] : System state. (String)
 * @return -
 */
static void analyze_state_to_string( e_state_type state, const char ** p_string_state )
{
    /****strart****/

    /* Convert state to a string. */
    switch ( state )
    {
    case SYSCMM_STATE_TYPE_IDLE:     (*p_string_state) = "Idle";     break;
    case SYSCMM_STATE_TYPE_BOOTING:  (*p_string_state) = "Booting";  break;
    case SYSCMM_STATE_TYPE_WAITING:  (*p_string_state) = "Waiting";  break;
    case SYSCMM_STATE_TYPE_INACTIVE: (*p_string_state) = "Inactive"; break;
    case SYSCMM_STATE_TYPE_ACTIVE:   (*p_string_state) = "Active";   break;
    default:                         (*p_string_state) = "Unknow";   break;
    }
    return;
}

/**
 * @fn int analyze_event_to_successful( e_event_type event, int is_recv )
 * @brief  Is successful event?
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  is_recv[in] : It is a true case of received.
 * @return It's 0 in case of success.
 */
static int analyze_event_to_successful( e_event_type event, int is_recv )
{
    int ret = 0;

    /****strart****/

    /* Is this the received event? */
    if ( is_recv )
    {   /* yes -> Is successful event? */
        switch ( event )
        {
        case SYSCMM_EVENT_TYPE_BOOT_START:    ret =  0; break;
        case SYSCMM_EVENT_TYPE_BOOT_COMPLETE: ret =  0; break;
        case SYSCMM_EVENT_TYPE_STOP:          ret =  0; break;
        case SYSCMM_EVENT_TYPE_ACTIVATE:      ret =  0; break;
        case SYSCMM_EVENT_TYPE_DEACTIVATE:    ret =  0; break;
        case SYSCMM_EVENT_TYPE_REPORT:        ret =  0; break;
        case SYSCMM_EVENT_TYPE_REPORT_SYSTEM: ret =  0; break;
        case SYSCMM_EVENT_TYPE_KEEPALIVE:     ret = -1; break; /* NG (from KeepAlive Thread Only) */
        case SYSCMM_EVENT_TYPE_TIME:          ret =  0; break;
        case SYSCMM_EVENT_TYPE_WAKE_UP:       ret = -1; break; /* NG (from ACCC Only) */
        case SYSCMM_EVENT_TYPE_ACC_ON_STAT:   ret = -1; break; /* NG (from ACCC Only) */
        case SYSCMM_EVENT_TYPE_CRANKING:      ret = -1; break; /* NG (from ACCC Only) */
        case SYSCMM_EVENT_TYPE_CHECK_STATUS:  ret =  0; break;
        case SYSCMM_EVENT_TYPE_CAN:           ret =  0; break;
        case SYSCMM_EVENT_TYPE_REBOOT_WARM:   ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_REBOOT_COLD:   ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_VUP_REQ:       ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_OVER_CURRENT:  ret = -1; break; /* NG (from ACCC Only (Over-current)) */
        case SYSCMM_EVENT_TYPE_CRASH:         ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_SEND:          ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_ACK:           ret =  0; break;
        case SYSCMM_EVENT_TYPE_NOP:           ret =  0; break;
        default:                              ret = -1; break; /* NG */
        }
    }
    else
    {   /* no -> Is successful event? */
        switch ( event )
        {
        case SYSCMM_EVENT_TYPE_BOOT_START:    ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_BOOT_COMPLETE: ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_STOP:          ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_ACTIVATE:      ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_DEACTIVATE:    ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_REPORT:        ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_REPORT_SYSTEM: ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_KEEPALIVE:     ret = -1; break; /* NG (from KeepAlive Thread Only) */
        case SYSCMM_EVENT_TYPE_TIME:          ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_WAKE_UP:       ret = -1; break; /* NG (from ACCC Only) */
        case SYSCMM_EVENT_TYPE_ACC_ON_STAT:   ret = -1; break; /* NG (from ACCC Only) */
        case SYSCMM_EVENT_TYPE_CRANKING:      ret = -1; break; /* NG (from ACCC Only) */
        case SYSCMM_EVENT_TYPE_CHECK_STATUS:  ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_CAN:           ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_REBOOT_WARM:   ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_REBOOT_COLD:   ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_VUP_REQ:       ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_OVER_CURRENT:  ret = -1; break; /* NG (from ACCC Only (Over-current)) */
        case SYSCMM_EVENT_TYPE_CRASH:         ret = -1; break; /* NG (from Upper Only) */
        case SYSCMM_EVENT_TYPE_SEND:          ret =  0; break;
        case SYSCMM_EVENT_TYPE_ACK:           ret = -1; break; /* NG */
        case SYSCMM_EVENT_TYPE_NOP:           ret = -1; break; /* NG */
        default:                              ret = -1; break; /* NG */
        }
    }
    return ret;
}

/**
 * @fn void analyze_event_to_string( e_event_type event, const char ** p_string_event )
 * @brief  Convert event to a string.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  p_string_event[out] : Event type. (String)
 * @return -
 */
static void analyze_event_to_string( e_event_type event, const char ** p_string_event )
{
    /****strart****/

    /* Convert event to a string. */
    switch ( event )
    {
    case SYSCMM_EVENT_TYPE_BOOT_START:    (*p_string_event) = "BootStart";    break;
    case SYSCMM_EVENT_TYPE_BOOT_COMPLETE: (*p_string_event) = "BootComplete"; break;
    case SYSCMM_EVENT_TYPE_STOP:          (*p_string_event) = "Stop";         break;
    case SYSCMM_EVENT_TYPE_ACTIVATE:      (*p_string_event) = "Activate";     break;
    case SYSCMM_EVENT_TYPE_DEACTIVATE:    (*p_string_event) = "Deactivate";   break;
    case SYSCMM_EVENT_TYPE_REPORT:        (*p_string_event) = "Report";       break;
    case SYSCMM_EVENT_TYPE_REPORT_SYSTEM: (*p_string_event) = "Report";       break;
    case SYSCMM_EVENT_TYPE_KEEPALIVE:     (*p_string_event) = "KeepAlive";    break;
    case SYSCMM_EVENT_TYPE_TIME:          (*p_string_event) = "Time";         break;
    case SYSCMM_EVENT_TYPE_WAKE_UP:       (*p_string_event) = "WakeUp";       break;
    case SYSCMM_EVENT_TYPE_ACC_ON_STAT:   (*p_string_event) = "ACC_ON_STAT";  break;
    case SYSCMM_EVENT_TYPE_CRANKING:      (*p_string_event) = "Cranking";     break;
    case SYSCMM_EVENT_TYPE_CHECK_STATUS:  (*p_string_event) = "CheckStatus";  break;
    case SYSCMM_EVENT_TYPE_CAN :          (*p_string_event) = "Can";          break;
    case SYSCMM_EVENT_TYPE_REBOOT_WARM :  (*p_string_event) = "Reboot";       break;
    case SYSCMM_EVENT_TYPE_REBOOT_COLD :  (*p_string_event) = "Reboot";       break;
    case SYSCMM_EVENT_TYPE_VUP_REQ :      (*p_string_event) = "VUP-Request";  break;
    case SYSCMM_EVENT_TYPE_OVER_CURRENT:  (*p_string_event) = "Over-current"; break; /* Over-current */
    case SYSCMM_EVENT_TYPE_CRASH:         (*p_string_event) = "Crash";        break;
    case SYSCMM_EVENT_TYPE_SEND:          (*p_string_event) = "Send";         break;
    case SYSCMM_EVENT_TYPE_ACK :          (*p_string_event) = "Ack";          break;
    case SYSCMM_EVENT_TYPE_NOP:           (*p_string_event) = "Nop";          break;
    default:                              (*p_string_event) = "Unknown";      break;
    }
    return;
}

/**
 * @fn e_event_type analyze_android_command_type_master_to_event( unsigned char android_command_type, const char ** p_string_android_command_type )
 * @brief  I will convert the transfer frame in the event.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  android_command_type[in] : Android command type.
 * @param  p_string_android_command_type[out] : Android command type. (String)
 * @return Event type.
 */
static e_event_type analyze_android_command_type_master_to_event( unsigned char android_command_type, const char ** p_string_android_command_type )
{
    e_event_type event = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */

    /****strart****/

    /* I will convert the transfer frame to request event. */
    switch ( android_command_type )
    {
    case SYSCMM_CMDTYP_ANDROID_STOP_REQ:         event = SYSCMM_EVENT_TYPE_STOP;         (*p_string_android_command_type) = "ANDROID_STOP_REQ";         break;
    case SYSCMM_CMDTYP_ANDROID_ACTIVATION_REQ:   event = SYSCMM_EVENT_TYPE_ACTIVATE;     (*p_string_android_command_type) = "ANDROID_ACTIVATION_REQ";   break;
    case SYSCMM_CMDTYP_ANDROID_DEACTIVATION_REQ: event = SYSCMM_EVENT_TYPE_DEACTIVATE;   (*p_string_android_command_type) = "ANDROID_DEACTIVATION_REQ"; break;
    case SYSCMM_CMDTYP_ANDROID_STATUS_REQ:       event = SYSCMM_EVENT_TYPE_CHECK_STATUS; (*p_string_android_command_type) = "ANDROID_STATUS_REQ";       break;
    case SYSCMM_CMDTYP_ANDROID_KEY_VALUE:        event = SYSCMM_EVENT_TYPE_REPORT;       (*p_string_android_command_type) = "ANDROID_KEY_VALUE";        break;
    case SYSCMM_CMDTYP_ANDROID_TIME_NOTICE:      event = SYSCMM_EVENT_TYPE_TIME;         (*p_string_android_command_type) = "ANDROID_TIME_NOTICE";      break;
    case SYSCMM_CMDTYP_ANDROID_CAN_REPORT:       event = SYSCMM_EVENT_TYPE_REPORT;       (*p_string_android_command_type) = "ANDROID_CAN_REPORT";       break;
    case SYSCMM_CMDTYP_ANDROID_ACC_SWITCH:       event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_ACC_SWITCH";       break;
    case SYSCMM_CMDTYP_ANDROID_BOOT_INFOMATION:  event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_BOOT_INFOMATION";  break;
    case SYSCMM_CMDTYP_ANDROID_VUP_RES:          event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_VUP_RES";          break;
    case SYSCMM_CMDTYP_ANDROID_CLEAR_RES:        event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_CLEAR_RES";        break;
    case SYSCMM_CMDTYP_ANDROID_VERIFY_REQ:       event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_VERIFY_REQ";       break;
    case SYSCMM_CMDTYP_ANDROID_LOG_OUTPUT_REQ:   event = SYSCMM_EVENT_TYPE_REPORT;       (*p_string_android_command_type) = "ANDROID_SYSuCOM_LOG";      break;
    case SYSCMM_CMDTYP_ANDROID_DIAG_CODES:       event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_SYSuCOM_DIAG";     break;
    case SYSCMM_CMDTYP_ANDROID_SCENE_CHG:        event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_SCENE_CHG";        break;
    case SYSCMM_CMDTYP_ANDROID_KEYOFF_TIMER:     event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_KEYOFF_TIMER";     break;
    case SYSCMM_CMDTYP_ANDROID_REFRESH_REQ:      event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_REFRESH_REQ";      break;
    case SYSCMM_CMDTYP_ANDROID_LOG_DUMP_RES:     event = SYSCMM_EVENT_TYPE_REPORT_SYSTEM;(*p_string_android_command_type) = "ANDROID_SYSuCOM_LOG_DUMP"; break;
    case SYSCMM_CMDTYP_ANDROID_INPUT_REQ:        event = SYSCMM_EVENT_TYPE_REPORT;       (*p_string_android_command_type) = "ANDROID_INPUT_REQ";        break;
    default:                                     event = SYSCMM_EVENT_TYPE_NOP;          (*p_string_android_command_type) = "Unknown";                  break;
    }
    return event;
}

/**
 * @fn e_event_type analyze_android_command_type_slave_to_event( unsigned char android_command_type, const char ** p_string_android_command_type )
 * @brief  I will convert the transfer frame in the event.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  android_command_type[in] : Android command type.
 * @param  p_string_android_command_type[out] : Android command type. (String)
 * @return Event type.
 */
static e_event_type analyze_android_command_type_slave_to_event( unsigned char android_command_type, const char ** p_string_android_command_type )
{
    e_event_type event = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */

    /****strart****/

    /* I will convert the transfer frame to request event. */
    switch ( android_command_type )
    {
    case SYSCMM_CMDTYP_SYSUCOM_BOOT_START:       event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_BOOT_START";       break;
    case SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP:        event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_BOOT_COMP";        break;
    case SYSCMM_CMDTYP_SYSUCOM_ACTIVATION_RES:   event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_ACTIVATION_RES";   break;
    case SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_RES: event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_DEACTIVATION_RES"; break;
    case SYSCMM_CMDTYP_SYSUCOM_STATUS_NOTIFY:    event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_STATUS_NOTIFY";    break;
    case SYSCMM_CMDTYP_SYSUCOM_STOP_COMP:        event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_STOP_COMP";        break;
    case SYSCMM_CMDTYP_SYSUCOM_CAN_START_REQ:    event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_CAN_START_REQ";    break;
    case SYSCMM_CMDTYP_SYSUCOM_CAN_STOP_REQ:     event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_CAN_STOP_REQ";     break;
    case SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE:        event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_KEEPALIVE";        break;
    case SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_OK:  event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_DEACTIVATION_OK";  break;
    case SYSCMM_CMDTYP_SYSUCOM_SYSTEM_RESET:     event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_SYSTEM_RESET";     break;
    case SYSCMM_CMDTYP_SYSUCOM_VUP_REQ:          event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_VUP_REQ";          break;
    case SYSCMM_CMDTYP_SYSUCOM_CLEAR_REQ:        event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_CLEAR_REQ";        break;
    case SYSCMM_CMDTYP_SYSUCOM_VERIFY_RES:       event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_VERIFY_RES";       break;
    case SYSCMM_CMDTYP_SYSUCOM_ABORT_DELAY_REQ:  event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_ABORT_DELAY_REQ";  break;
    case SYSCMM_CMDTYP_SYSUCOM_SCENE_CHG_REQ:    event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_SCENE_CHG_REQ";    break;
    case SYSCMM_CMDTYP_SYSUCOM_SYSTEM_SLEEP:     event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_SYSTEM_SLEEP";     break;
    case SYSCMM_CMDTYP_SYSUCOM_REFRESH_RES:      event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_REFRESH_RES";      break;
    case SYSCMM_CMDTYP_SYSUCOM_LOG_DUMP_REQ:     event = SYSCMM_EVENT_TYPE_SEND; (*p_string_android_command_type) = "SYSUCOM_SYSuCOM_LOG_DUMP"; break;
    default:                                     event = SYSCMM_EVENT_TYPE_NOP;  (*p_string_android_command_type) = "Unknown";                  break;
    }
    return event;
}

/**
 * @fn e_event_type analyze_frame_to_event( unsigned char ft, unsigned char android_command_type, const char ** p_string_event, const char ** p_string_ft, const char ** p_string_android_command_type )
 * @brief  I will convert the transfer frame in the event.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  ft[in] : Frame type.
 * @param  android_command_type[in] : Android command type.
 * @param  p_string_event[out] : Frame event. (String)
 * @param  p_string_ft[out] : Frame type. (String)
 * @param  p_string_android_command_type[out] : Android command type. (String)
 * @return Event type.
 */
static e_event_type analyze_frame_to_event( unsigned char ft, unsigned char android_command_type, const char ** p_string_event, const char ** p_string_ft, const char ** p_string_android_command_type )
{
    e_event_type event = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */

    /****strart****/

    /* I an empty string as the initial value. */
    (*p_string_android_command_type) = "Useless";

    /* I will convert the transfer frame to request event. */
    switch ( ft )
    {
    case SYSCMM_FT_MASTER_NORMAL:  event = SYSCMM_EVENT_TYPE_REPORT;                                               (*p_string_ft) = "MASTER_NORMAL";  break;
    case SYSCMM_FT_SLAVE_NORMAL:   event = SYSCMM_EVENT_TYPE_SEND;                                                 (*p_string_ft) = "SLAVE_NORMAL";   break;
    case SYSCMM_FT_STATUS:         event = SYSCMM_EVENT_TYPE_REPORT;                                               (*p_string_ft) = "STATUS";         break;
    case SYSCMM_FT_MASTER_ANDROID:
        event = analyze_android_command_type_master_to_event(android_command_type, p_string_android_command_type); (*p_string_ft) = "MASTER_ANDROID"; break;
    case SYSCMM_FT_SLAVE_ANDROID:
        event = analyze_android_command_type_slave_to_event(android_command_type, p_string_android_command_type);  (*p_string_ft) = "SLAVE_ANDROID";  break;
    case SYSCMM_FT_MASTER_STATUS:  event = SYSCMM_EVENT_TYPE_REPORT;                                               (*p_string_ft) = "MASTER_STATUS";  break;
    case SYSCMM_FT_SLAVE_STATUS:   event = SYSCMM_EVENT_TYPE_SEND;                                                 (*p_string_ft) = "SLAVE_STATUS";   break;
    case SYSCMM_FT_MASTER_CAN:     event = SYSCMM_EVENT_TYPE_CAN;                                                  (*p_string_ft) = "MASTER_CAN";     break;
    case SYSCMM_FT_SLAVE_CAN:      event = SYSCMM_EVENT_TYPE_SEND;                                                 (*p_string_ft) = "SLAVE_CAN";      break;
    case SYSCMM_FT_MASTER_GANET:   event = SYSCMM_EVENT_TYPE_REPORT;                                               (*p_string_ft) = "MASTER_GANET";   break;
    case SYSCMM_FT_SLAVE_GANET:    event = SYSCMM_EVENT_TYPE_SEND;                                                 (*p_string_ft) = "SLAVE_GANET";    break;
    case SYSCMM_FT_MASTER_ACK:     event = SYSCMM_EVENT_TYPE_ACK;                                                  (*p_string_ft) = "MASTER_ACK";     break;
    case SYSCMM_FT_SLAVE_ACK:      event = SYSCMM_EVENT_TYPE_SEND;                                                 (*p_string_ft) = "SLAVE_ACK";      break;
    default:                       event = SYSCMM_EVENT_TYPE_NOP;                                                  (*p_string_ft) = "Unknown";        break;
    }

    /* Convert event to a string. */
    analyze_event_to_string(event, p_string_event);
    return event;
}

/**
 * function
 */
/**
 * @fn int SysCmmAnalyseFrame( SysCmmEvent * pEvent, SysCmmState state, unsigned char ft, unsigned char androidCommandType, const char ** pStringState, const char ** pStringEvent, const char ** pStringFrameType, const char ** pStringAndroidCommandType, int isRecv )
 * @brief  I will convert the transfer frame in the event.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  pEvent[out] : Event type.
 * @param  state[in] : System state.
 * @param  ft[in] : Frame type.
 * @param  androidCommandType[in] : Android command type.
 * @param  pStringState[out] : System state. (String)
 * @param  pStringEvent[out] : Event type. (String)
 * @param  pStringFrameType[out] : Frame type. (String)
 * @param  pStringAndroidCommandType[out] : Android command type. (String)
 * @param  isRecv[in] : This is true in the case of the received frame.
 * @return It is a true case of supposed events.
 */
int SysCmmAnalyseFrame( SysCmmEvent * pEvent, SysCmmState state, unsigned char ft, unsigned char androidCommandType, const char ** pStringState, const char ** pStringEvent, const char ** pStringFrameType, const char ** pStringAndroidCommandType, int isRecv )
{
    int          ret                      = -1;
    e_event_type event                    = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
    const char * stringState              = "Not be parsed";
    const char * stringEvent              = "Not be parsed";
    const char * stringFrameType          = "Not be parsed";
    const char * stringAndroidCommandType = "Not be parsed";

    /****start****/

    /* An argument is checked. */
    if ( pStringState == NULL )              { pStringState              = &stringState; }              /* replacement */
    if ( pStringEvent == NULL )              { pStringEvent              = &stringEvent; }              /* replacement */
    if ( pStringFrameType == NULL )          { pStringFrameType          = &stringFrameType; }          /* replacement */
    if ( pStringAndroidCommandType == NULL ) { pStringAndroidCommandType = &stringAndroidCommandType; } /* replacement */

    /* Convert state to a string. */
    analyze_state_to_string((e_state_type) state, pStringState);

    /* I will convert the transfer frame in the event. */
    event = analyze_frame_to_event(ft, androidCommandType, pStringEvent, pStringFrameType, pStringAndroidCommandType);

    /* Is successful event? */
    if ( !(_Bool)analyze_event_to_successful(event, isRecv) ) { ret = 0; }

    /* Event type return. */
    if ( pEvent != NULL ) { (*pEvent) = (SysCmmEvent) event; }

    return ret;
}

/**
 * @fn int SysCmmJudgACK( unsigned char ft )
 * @brief  Is it ACK?
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  ft[in] : Frame type.
 * @return It is a true case of "ACK".
 */
int SysCmmJudgACK( unsigned char ft )
{
    int ret = 0;

    /****strart****/

    /* Is it ACK? */
    switch ( ft )
    {
    case SYSCMM_FT_MASTER_NORMAL:  ret = 0; break;
    case SYSCMM_FT_SLAVE_NORMAL:   ret = 0; break;
    case SYSCMM_FT_STATUS:         ret = 0; break;
    case SYSCMM_FT_MASTER_ANDROID: ret = 0; break;
    case SYSCMM_FT_SLAVE_ANDROID:  ret = 0; break;
    case SYSCMM_FT_MASTER_STATUS:  ret = 0; break;
    case SYSCMM_FT_SLAVE_STATUS:   ret = 0; break;
    case SYSCMM_FT_MASTER_CAN:     ret = 0; break;
    case SYSCMM_FT_SLAVE_CAN:      ret = 0; break;
    case SYSCMM_FT_MASTER_GANET:   ret = 0; break;
    case SYSCMM_FT_SLAVE_GANET:    ret = 0; break;
    case SYSCMM_FT_MASTER_ACK:     ret = 1; break; /* Is "ACK" */
    case SYSCMM_FT_SLAVE_ACK:      ret = 1; break; /* Is "ACK" */
    default:                       ret = 0; break;
    }
    return ret;
}

/**
 * @fn int SysCmmSendAck( unsigned short cc )
 * @brief  Send the "ACK".
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return It's 0 in case of success.
 */
int SysCmmSendAck( unsigned short cc )
{
#define ACK_PRIORITY (SYSCMM_SEND_PRY_ACK)
    int         ret = 0;
    SysCmmFrame frame;

    /****strart****/

    /* First, it's filled with 0. */
    memset(&frame, 0x00, sizeof(frame));

    frame.header.cc = cc;
    frame.header.ft = SYSCMM_FT_SLAVE_ACK;

    /* Queuing! */
    if ( !(_Bool)SysCmmSendRequest(&frame, ACK_PRIORITY, SYSCMM_SEND_RETRY_CNT_ACK) ) { ret = 0; } /* success */
    return ret;
#undef ACK_PRIORITY
}

/**
 * @fn const char * SysCmmEventToString( SysCmmEvent event )
 * @brief  Convert event to a string.
 * @date   2015.05.20
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @return Event type. (String)
 */
const char * SysCmmEventToString( SysCmmEvent event )
{
    const char * stringEvent = "Not be parsed";

    /****start****/

    /* Convert event to a string. */
    analyze_event_to_string(event, &stringEvent);
    return stringEvent;
}

/**
 * @fn void SysCmmSendIntervalWait( unsigned char ft, unsigned char androidCommandType )
 * @brief  Wait for the specified time. (Before sending.)
 * @date   2015.10.26
 * @author Kenji Masuda
 * @param  ft[in] : Frame type.
 * @param  androidCommandType[in] : Android command type.
 * @return -
 */
void SysCmmSendIntervalWait( unsigned char ft, unsigned char androidCommandType )
{
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_NORMAL                   ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_NORMAL",                   0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_START       ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_START",       0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP        ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP",        0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES   ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES",   0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES", 0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY    ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY",    0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP        ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP",        0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ    ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ",    0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ     ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ",     0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE        ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE",        0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK  ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK",  0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET     ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET",     0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ          ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ",          0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ        ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ",        0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES       ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES",       0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ  ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ",  0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ    ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ",    0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP     ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP",     0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES      ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES",      0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ     ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ",     0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_STATUS                   ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_STATUS",                   0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_CAN                      ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_CAN",                      0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_GANET                    ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_GANET",                    0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ACK                      ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ACK",                      0)))
#define SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER                          ((useconds_t)(settings_get_from_key("SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER",                          0)))
    useconds_t us = 0;

    /****strart****/

    /* To determine the time to wait */
    switch ( ft )
    {
    case SYSCMM_FT_MASTER_NORMAL:  us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_NORMAL:   us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_NORMAL; break;
    case SYSCMM_FT_STATUS:         us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_MASTER_ANDROID: us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_ANDROID:
        switch ( androidCommandType )
        {
        case SYSCMM_CMDTYP_SYSUCOM_BOOT_START:       us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_START;       break;
        case SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP:        us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP;        break;
        case SYSCMM_CMDTYP_SYSUCOM_ACTIVATION_RES:   us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES;   break;
        case SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_RES: us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES; break;
        case SYSCMM_CMDTYP_SYSUCOM_STATUS_NOTIFY:    us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY;    break;
        case SYSCMM_CMDTYP_SYSUCOM_STOP_COMP:        us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP;        break;
        case SYSCMM_CMDTYP_SYSUCOM_CAN_START_REQ:    us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ;    break;
        case SYSCMM_CMDTYP_SYSUCOM_CAN_STOP_REQ:     us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ;     break;
        case SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE:        us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE;        break;
        case SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_OK:  us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK;  break;
        case SYSCMM_CMDTYP_SYSUCOM_SYSTEM_RESET:     us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET;     break;
        case SYSCMM_CMDTYP_SYSUCOM_VUP_REQ:          us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ;          break;
        case SYSCMM_CMDTYP_SYSUCOM_CLEAR_REQ:        us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ;        break;
        case SYSCMM_CMDTYP_SYSUCOM_VERIFY_RES:       us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES;       break;
        case SYSCMM_CMDTYP_SYSUCOM_ABORT_DELAY_REQ:  us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ;  break;
        case SYSCMM_CMDTYP_SYSUCOM_SCENE_CHG_REQ:    us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ;    break;
        case SYSCMM_CMDTYP_SYSUCOM_SYSTEM_SLEEP:     us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP;     break;
        case SYSCMM_CMDTYP_SYSUCOM_REFRESH_RES:      us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES;      break;
        case SYSCMM_CMDTYP_SYSUCOM_LOG_DUMP_REQ:     us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ;     break;
        default:                                     us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;                          break; /* The frame should not be send! */
        }
        break;
    case SYSCMM_FT_MASTER_STATUS: us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_STATUS:  us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_STATUS; break;
    case SYSCMM_FT_MASTER_CAN:    us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_CAN:     us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_CAN;    break;
    case SYSCMM_FT_MASTER_GANET:  us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_GANET:   us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_GANET;  break;
    case SYSCMM_FT_MASTER_ACK:    us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_ACK:     us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ACK;    break;
    default:                      us = SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    }

    /* Wait for the specified time. */
    if ( (_Bool)us ) { usleep_safe(us); }
    return;
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_NORMAL
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_START
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_STATUS
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_CAN
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_GANET
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_SLAVE_ACK
#undef SYSCMM_SEND_INTERVAL_US_SYSCMM_FT_OTHER
}

/**
 * @fn int SysCmmJudgSendRetryFailureToAbort( unsigned char ft, unsigned char androidCommandType )
 * @brief  To stop the KeepAlive when retry failed?
 * @date   2015.10.29
 * @author Kenji Masuda
 * @param  ft[in] : Frame type.
 * @param  androidCommandType[in] : Android command type.
 * @return -
 */
int SysCmmJudgSendRetryFailureToAbort( unsigned char ft, unsigned char androidCommandType )
{
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_NORMAL                   ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_NORMAL",                   0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_START       ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_START",       0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP        ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP",        0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES   ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES",   0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES", 0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY    ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY",    0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP        ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP",        0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ    ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ",    0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ     ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ",     0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE        ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE",        0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK  ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK",  0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET     ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET",     0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ          ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ",          0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ        ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ",        0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES       ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES",       0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ  ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ",  0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ    ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ",    0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP     ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP",     0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES      ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES",      0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ     ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ",     0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_STATUS                   ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_STATUS",                   0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_CAN                      ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_CAN",                      0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_GANET                    ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_GANET",                    0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ACK                      ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ACK",                      0)))
#define SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER                          ((int)(settings_get_from_key("SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER",                          0)))
    int isAbort = 0;

    /****strart****/

    /* To stop the KeepAlive when retry failed? */
    switch ( ft )
    {
    case SYSCMM_FT_MASTER_NORMAL:  isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_NORMAL:   isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_NORMAL; break;
    case SYSCMM_FT_STATUS:         isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_MASTER_ANDROID: isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_ANDROID:
        switch ( androidCommandType )
        {
        case SYSCMM_CMDTYP_SYSUCOM_BOOT_START:       isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_START;       break;
        case SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP:        isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP;        break;
        case SYSCMM_CMDTYP_SYSUCOM_ACTIVATION_RES:   isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES;   break;
        case SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_RES: isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES; break;
        case SYSCMM_CMDTYP_SYSUCOM_STATUS_NOTIFY:    isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY;    break;
        case SYSCMM_CMDTYP_SYSUCOM_STOP_COMP:        isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP;        break;
        case SYSCMM_CMDTYP_SYSUCOM_CAN_START_REQ:    isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ;    break;
        case SYSCMM_CMDTYP_SYSUCOM_CAN_STOP_REQ:     isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ;     break;
        case SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE:        isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE;        break;
        case SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_OK:  isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK;  break;
        case SYSCMM_CMDTYP_SYSUCOM_SYSTEM_RESET:     isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET;     break;
        case SYSCMM_CMDTYP_SYSUCOM_VUP_REQ:          isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ;          break;
        case SYSCMM_CMDTYP_SYSUCOM_CLEAR_REQ:        isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ;        break;
        case SYSCMM_CMDTYP_SYSUCOM_VERIFY_RES:       isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES;       break;
        case SYSCMM_CMDTYP_SYSUCOM_ABORT_DELAY_REQ:  isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ;  break;
        case SYSCMM_CMDTYP_SYSUCOM_SCENE_CHG_REQ:    isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ;    break;
        case SYSCMM_CMDTYP_SYSUCOM_SYSTEM_SLEEP:     isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP;     break;
        case SYSCMM_CMDTYP_SYSUCOM_LOG_DUMP_REQ:     isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ;     break;
        case SYSCMM_CMDTYP_SYSUCOM_REFRESH_RES:      isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES;      break;
        default:                                     isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;                          break; /* The frame should not be send! */
        }
        break;
    case SYSCMM_FT_MASTER_STATUS: isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_STATUS:  isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_STATUS; break;
    case SYSCMM_FT_MASTER_CAN:    isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_CAN:     isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_CAN;    break;
    case SYSCMM_FT_MASTER_GANET:  isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_GANET:   isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_GANET;  break;
    case SYSCMM_FT_MASTER_ACK:    isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    case SYSCMM_FT_SLAVE_ACK:     isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ACK;    break;
    default:                      isAbort = SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER;        break; /* The frame should not be send! */
    }

    return isAbort;
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_NORMAL
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_START
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_BOOT_COMP
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ACTIVATION_RES
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_RES
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STATUS_NOTIFY
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_STOP_COMP
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_START_REQ
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CAN_STOP_REQ
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_KEEPALIVE
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_DEACTIVATION_OK
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_RESET
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VUP_REQ
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_CLEAR_REQ
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_VERIFY_RES
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_ABORT_DELAY_REQ
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SCENE_CHG_REQ
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_SYSTEM_SLEEP
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_REFRESH_RES
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ANDROID_LOG_DUMP_REQ
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_STATUS
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_CAN
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_GANET
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_SLAVE_ACK
#undef SYSCMM_ENABLE_RETRY_FAILURE_TO_ABORT_SYSCMM_FT_OTHER
}

#endif /* C_SYSCMM_ANALYZE */
/**
 * END OF FILE
 */
