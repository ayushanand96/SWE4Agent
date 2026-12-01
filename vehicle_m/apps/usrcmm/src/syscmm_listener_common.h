/*
 * syscmm_listener_common.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_LISTENER_COMMON
#define H_SYSCMM_LISTENER_COMMON

/**
 * macro
 */
/**
 * @brief Response code. (Command message.)
 */
#define RESPONSE_CODE_MESSAGE_START    (100) /* Start number. */
#define RESPONSE_CODE_MESSAGE_DISP     (100)
#define RESPONSE_CODE_MESSAGE_NOT_DISP (101)

/**
 * @brief Response code. (Command execution result.)
 */
#define RESPONSE_CODE_COMMAND_RESULT_START (200) /* Start number. */
#define RESPONSE_CODE_COMMAND_RESULT_OK    (200)
#define RESPONSE_CODE_COMMAND_RESULT_NG    (400)

/**
 * @brief Response code. (Notification code.)
 */
/*----------------------------------------------------------*/
#define RESPONSE_CODE_NOTIFY_START        (600) /* Start number. */
#define RESPONSE_CODE_NOTIFY_ACTIVATION   (600)
#define RESPONSE_CODE_NOTIFY_DEACTIVATION (601)
#define RESPONSE_CODE_NOTIFY_CRANKING     (602)
#define RESPONSE_CODE_NOTIFY_STOP         (603)
#define RESPONSE_CODE_NOTIFY_ACC_ON       (604)
#define RESPONSE_CODE_NOTIFY_ACC_OFF      (605)
#define RESPONSE_CODE_NOTIFY_WAKE_UP      (606)
#define RESPONSE_CODE_NOTIFY_VUP_RES_OK   (607)
#define RESPONSE_CODE_NOTIFY_VUP_RES_NG   (608)
#define RESPONSE_CODE_NOTIFY_OVER_CURRENT (609) /* Over-current */
#define RESPONSE_CODE_NOTIFY_CLEAR_RES_OK (610)
#define RESPONSE_CODE_NOTIFY_CLEAR_RES_NG (611)
#define RESPONSE_CODE_NOTIFY_VERIFY_REQ   (612)
#define RESPONSE_CODE_NOTIFY_SCENE_CHG    (613)
#define RESPONSE_CODE_NOTIFY_KEYOFF_TIMER (614)
#define RESPONSE_CODE_NOTIFY_REFRESH_REQ  (615)
#define RESPONSE_CODE_NOTIFY_LOG_DUMP_RES (616)
/*----------------------------------------------------------*/
#define response_code_notify_to_string(_response_code_notify)                                   \
({                                                                                              \
    const char * string = "Unknown";                                                            \
    switch ( (_response_code_notify) )                                                          \
    {                                                                                           \
    case RESPONSE_CODE_NOTIFY_ACTIVATION :   string = "Activation";                      break; \
    case RESPONSE_CODE_NOTIFY_DEACTIVATION : string = "Deactivation";                    break; \
    case RESPONSE_CODE_NOTIFY_CRANKING :     string = "Cranking";                        break; \
    case RESPONSE_CODE_NOTIFY_STOP :         string = "Stop";                            break; \
    case RESPONSE_CODE_NOTIFY_ACC_ON :       string = "ACC-ON";                          break; \
    case RESPONSE_CODE_NOTIFY_ACC_OFF :      string = "ACC-OFF";                         break; \
    case RESPONSE_CODE_NOTIFY_WAKE_UP :      string = "WakeUp";                          break; \
    case RESPONSE_CODE_NOTIFY_VUP_RES_OK :   string = "VersionUpModeChangeResponse(OK)"; break; \
    case RESPONSE_CODE_NOTIFY_VUP_RES_NG :   string = "VersionUpModeChangeResponse(NG)"; break; \
    case RESPONSE_CODE_NOTIFY_OVER_CURRENT : string = "Over-current";                    break; \
    case RESPONSE_CODE_NOTIFY_CLEAR_RES_OK : string = "SystemClearResponse(OK)";         break; \
    case RESPONSE_CODE_NOTIFY_CLEAR_RES_NG : string = "SystemClearResponse(NG)";         break; \
    case RESPONSE_CODE_NOTIFY_VERIFY_REQ :   string = "VerificationModeChangeRequest";   break; \
    case RESPONSE_CODE_NOTIFY_SCENE_CHG :    string = "SceneChange";                     break; \
    case RESPONSE_CODE_NOTIFY_KEYOFF_TIMER : string = "Key-offTimer";                    break; \
    case RESPONSE_CODE_NOTIFY_REFRESH_REQ :  string = "RefreshRequest";                  break; \
    case RESPONSE_CODE_NOTIFY_LOG_DUMP_RES : string = "SYSuCOMLogDumpResponse";          break; \
    default :                                string = "Unknown";                         break; \
    }                                                                                           \
    (string);                                                                                   \
})
/*----------------------------------------------------------*/

#endif /* H_SYSCMM_LISTENER_COMMON */
/**
 * END OF FILE
 */
