/*
 * syscmm_state_machine.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_STATE_MACHINE
#define C_SYSCMM_STATE_MACHINE

/**
 * include
 */
#include "syscmm_thread_keepalive.h"
#include "syscmm_thread_send.h"
#include "syscmm_threads_ctrl.h"
#include "syscmm_app_communication.h"
#include "syscmm_accc_communication.h"
#include "syscmm_listener.h"
#include "syscmm_time.h"
#include "syscmm_SYSuCOM_log.h"
#include "syscmm_SYSuCOM_log_dump.h"
#include "syscmm_input.h"
#include "syscmm_state_machine.h"

/**
 * macro
 */
/**
 * @brief Response waiting time from the upper layer.
 */
#define UPPER_RESPONSE_WAIT_TIME (SYSCMM_UPPER_RESPONSE_WAIT_TIME_US)

/**
 * @brief Notification to the upper layer.
 */
#define SysCmmStateMachineNotifyCranking()       (SysCmmListenerNotifyCranking(UPPER_RESPONSE_WAIT_TIME))
#define SysCmmStateMachineNotifyActivation(a, b) (SysCmmListenerNotifyActivation((a),(b),UPPER_RESPONSE_WAIT_TIME))
#define SysCmmStateMachineNotifyDeactivation()   (SysCmmListenerNotifyDeactivation(UPPER_RESPONSE_WAIT_TIME))
#define SysCmmStateMachineNotifyStop_NotReady()  (SysCmmListenerNotifyStop_NotReady())
#define SysCmmStateMachineNotifyStop()           (SysCmmListenerNotifyStop(UPPER_RESPONSE_WAIT_TIME))
#define SysCmmStateMachineNotifyAccSw(a)         (SysCmmListenerNotifyAccSw((a),0))
#define SysCmmStateMachineNotifyWakeUp()         (SysCmmListenerNotifyWakeUp(0))
#define SysCmmStateMachineNotifyOverCurrent()    (SysCmmListenerNotifyOverCurrent(0))
#define SysCmmStateMachineNotifyBootStart()      (SysCmmListenerNotifyBootStart())
#define SysCmmStateMachineNotifyBootComplete()   (SysCmmListenerNotifyBootComplete())

/**
 * @brief Boot information notification.
 */
#define SysCmmStateMachineNotifyBootInfomation(_pFrame)                                                                                           \
({                                                                                                                                                \
    unsigned char raw_boot             = (unsigned char) ((_pFrame)->dataFrame[2]);                                                               \
    unsigned char raw_mode_anti_theft  = (unsigned char) ((unsigned char) ((_pFrame)->dataFrame[3] >> 0) & ((unsigned char) 0x0F));               \
    unsigned char raw_mode_inline_diag = (unsigned char) ((unsigned char) ((_pFrame)->dataFrame[3] >> 4) & ((unsigned char) 0x0F));               \
    unsigned char raw_boot_soc         = (unsigned char) ((unsigned char) ((_pFrame)->dataFrame[4] >> 4) & ((unsigned char) 0x0F));               \
    unsigned char raw_boot_soc_errno   = (unsigned char) ((_pFrame)->dataFrame[5]);                                                               \
    unsigned char raw_version_up_mode  = (unsigned char) ((_pFrame)->dataFrame[6]);                                                               \
    unsigned long raw_debug_info[5];                                                                                                              \
    memset(raw_debug_info, 0x00, sizeof(raw_debug_info));                                                                                         \
    raw_debug_info[0] = ((unsigned long *) (&((_pFrame)->dataFrame[7])))[0];                                                                      \
    raw_debug_info[1] = ((unsigned long *) (&((_pFrame)->dataFrame[7])))[1];                                                                      \
    raw_debug_info[2] = ((unsigned long *) (&((_pFrame)->dataFrame[7])))[2];                                                                      \
    raw_debug_info[3] = ((unsigned long *) (&((_pFrame)->dataFrame[7])))[3];                                                                      \
    raw_debug_info[4] = (unsigned long) ((_pFrame)->dataFrame[1]);                                                                                \
    SysCmmListenerNotifyBootInfomation(raw_boot, raw_mode_anti_theft, raw_mode_inline_diag, raw_boot_soc, raw_boot_soc_errno, raw_version_up_mode \
        , raw_debug_info                                                                                                                          \
    );                                                                                                                                            \
})

/**
 * @brief Serious error in the state machine!!
 */
#define SysCmmStateMachineAbort(_pState) (SYSCMMD_ABORT("Serious error in the state machine!!"),((void)(_pState)))

/**
 * @brief State transition. (System state, ACCC system state, KeepAlive state bulk)
 */
/*----------------------------------------------------------*/
#define SysCmmStateMachineStateChangeThreadsCtrlStartPreparation(_pState)      (SysCmmThreadsCtrlStartPreparation() ?      (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmStateMachineStateChangeThreadsCtrlStart(_pState)                 ((_Bool)SysCmmThreadsCtrlStart() ?                 (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmStateMachineStateChangeThreadsCtrlStopPreparation(_pState)       (SysCmmThreadsCtrlStopPreparation() ?       (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmStateMachineStateChangeThreadsCtrlStopPreparationPhase2(_pState) (SysCmmThreadsCtrlStopPreparationPhase2() ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmStateMachineStateChangeThreadsCtrlStop(_pState)                  ((_Bool)SysCmmThreadsCtrlStop() ?                  (SysCmmStateMachineAbort((_pState)), -1) : 0)
/*----------------------------------------------------------*/
#define SysCmmStateMachineStateChange(_pState, _state, _acccState, _on)                                                               \
({                                                                                                                                    \
    int ret = 0;                                                                                                                      \
    if ( (_Bool)(_on) && !(_Bool)SysCmmThreadsCtrlStartPreparation() )                                                                              \
    {                                                                                                                                 \
        if ( !(_Bool)ret ) { ret = _SysCmmStateMachineStateChange((_pState), (_state), (_acccState), (_on)); }                               \
        if ( !(_Bool)ret ) { ret = SysCmmStateMachineStateChangeThreadsCtrlStart((_pState)); }                                               \
    }                                                                                                                                 \
    else                                                                                                                              \
    {                                                                                                                                 \
        if ( !(_Bool)ret && (_Bool)(_on) )  { ret = SysCmmStateMachineStateChangeThreadsCtrlStart((_pState)); }                                     \
        if ( !(_Bool)ret )           { ret = _SysCmmStateMachineStateChange((_pState), (_state), (_acccState), (_on)); }                     \
        if ( !(_Bool)ret && !(_Bool)(_on) ) { ret = SysCmmStateMachineStateChangeThreadsCtrlStop((_pState)); }                                      \
    }                                                                                                                                 \
    ret;                                                                                                                              \
})
/*----------------------------------------------------------*/
#define _SysCmmStateMachineStateChange(_pState, _state, _acccState, _on)                                                              \
({                                                                                                                                    \
    int ret = -1;                                                                                                                     \
    if ( !(_Bool)SysCmmAcccSendSetState((_acccState)) ) { (((*(_pState)) = (_state)),(ret = SysCmmKeepAliveThreadCtrl((_pState), (_on)))); } \
    else { SysCmmStateMachineAbort((_pState)); }                                                                                      \
    ret;                                                                                                                              \
})
/*----------------------------------------------------------*/

/**
 * @brief KeepAlive thread is start / stop.
 */
#define SysCmmKeepAliveThreadCtrl(_pState, _on) (0) /* Is not performed control of SysCmmKeepAliveThread only. */

/**
 * @brief Notification to Sys.
 */
/*----------------------------------------------------------*/
#define SysCmmAndroidFrame_CreateAndSend_BOOT_START(_pState, _code)       ((_Bool)SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_BOOT_START,       (unsigned char) (_code), 0, SYSCMM_SEND_PRY_ANDROID_BOOT_START,       SYSCMM_SEND_RETRY_CNT_ANDROID_BOOT_START      ) ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmAndroidFrame_CreateAndSend_BOOT_COMP(_pState, _code)        ((_Bool)SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP,        (unsigned char) (_code), 0, SYSCMM_SEND_PRY_ANDROID_BOOT_COMP,        SYSCMM_SEND_RETRY_CNT_ANDROID_BOOT_COMP       ) ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmAndroidFrame_CreateAndSend_STOP_COMP(_pState, _code)        (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_STOP_COMP,        (unsigned char) (_code), 0, SYSCMM_SEND_PRY_ANDROID_STOP_COMP,        SYSCMM_SEND_RETRY_CNT_ANDROID_STOP_COMP       ) ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmAndroidFrame_CreateAndSend_ACTIVATION_RES(_pState, _code)   (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_ACTIVATION_RES,   (unsigned char) (_code), 0, SYSCMM_SEND_PRY_ANDROID_ACTIVATION_RES,   SYSCMM_SEND_RETRY_CNT_ANDROID_ACTIVATION_RES  ) ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmAndroidFrame_CreateAndSend_DEACTIVATION_RES(_pState, _code) (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_RES, (unsigned char) (_code), 0, SYSCMM_SEND_PRY_ANDROID_DEACTIVATION_RES, SYSCMM_SEND_RETRY_CNT_ANDROID_DEACTIVATION_RES) ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
#define SysCmmAndroidFrame_CreateAndSend_SYSTEM_RESET(_pState, _code)     (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_SYSTEM_RESET,     (unsigned char) (_code), 0, SYSCMM_SEND_PRY_ANDROID_SYSTEM_RESET,     SYSCMM_SEND_RETRY_CNT_ANDROID_SYSTEM_RESET    ) ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
/*----------------------------------------------------------*/
#define SysCmmAndroidFrame_CreateAndSend_AfterStop_STOP_COMP(_pState, _code)        (SysCmmStateMachineStateChangeThreadsCtrlStopPreparation((_pState)) || SysCmmAndroidFrame_CreateAndSend_STOP_COMP((_pState), (_code)) || SysCmmStateMachineStateChangeThreadsCtrlStopPreparationPhase2((_pState)))
#define SysCmmAndroidFrame_CreateAndSend_AfterStop_DEACTIVATION_RES(_pState, _code) (SysCmmStateMachineStateChangeThreadsCtrlStopPreparation((_pState)) || SysCmmAndroidFrame_CreateAndSend_DEACTIVATION_RES((_pState), (_code)) || SysCmmStateMachineStateChangeThreadsCtrlStopPreparationPhase2((_pState)))
/*----------------------------------------------------------*/
#define SysCmmAndroidFrame_CreateAndSend_NotAbort_BOOT_COMP(_code)         (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP,     (unsigned char) (_code), 0,               SYSCMM_SEND_PRY_ANDROID_BOOT_COMP,     SYSCMM_SEND_RETRY_CNT_ANDROID_BOOT_COMP    ) ? -1 : 0)
#define SysCmmAndroidFrame_CreateAndSend_NotAbort_KEEPALIVE(_code, _param) ((_Bool)SysCmmAndroidFrame_CreateAndSend(6, SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE,     (unsigned char) (_code), (long) (_param), SYSCMM_SEND_PRY_ANDROID_KEEPALIVE,     SYSCMM_SEND_RETRY_CNT_ANDROID_KEEPALIVE    ) ? -1 : 0)
#define SysCmmAndroidFrame_CreateAndSend_NotAbort_STATUS_NOTIFY(_code)     (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_STATUS_NOTIFY, (unsigned char) (_code), 0,               SYSCMM_SEND_PRY_ANDROID_STATUS_NOTIFY, SYSCMM_SEND_RETRY_CNT_ANDROID_STATUS_NOTIFY) ? -1 : 0)
/*----------------------------------------------------------*/
#ifdef LINUX_TEST
#define SysCmmAndroidFrame_CreateAndSend_QUICK_WARM_BOOT(_pState) (0)
#else /* LINUX_TEST */
#define SYSCMM_ENABLE_QUICK_WARM_BOOT (settings_get_from_key("SYSCMM_ENABLE_QUICK_WARM_BOOT", 0))
#define SysCmmAndroidFrame_CreateAndSend_QUICK_WARM_BOOT(_pState)  \
({                                                                 \
    if ( SYSCMM_ENABLE_QUICK_WARM_BOOT )                           \
    {                                                              \
        SysCmmAndroidFrame_CreateAndSend_BOOT_START((_pState), 0); \
        SysCmmAndroidFrame_CreateAndSend_BOOT_COMP((_pState), 0);  \
    }                                                              \
    (0);                                                           \
})
#endif /* LINUX_TEST */
/*----------------------------------------------------------*/

/**
 * @brief Version up mode change response / request.
 */
/*----------------------------------------------------------*/
#define SysCmmStateMachineVersionUpModeChangeResponse(_isOk) (SysCmmListenerNotifyVersionUpModeChangeResponse((_isOk)))
/*----------------------------------------------------------*/
#define SysCmmStateMachineVersionUpModeChangeRequest(_pState) \
    (_SysCmmStateMachineVersionUpModeChangeRequest(0) ? (SysCmmStateMachineAbort((_pState)), -1) : 0)
/*----------------------------------------------------------*/
#define SysCmmStateMachineVersionUpModeChangeRequestAndReboot(_pState)                                                    \
({                                                                                                                        \
    int isMismatch = SysCmmListenerCompareBootInfomationVersionUpMode(cfglib_read_AUTOPF_OTA_SYS_VUP_MODE());             \
    (isMismatch ? (_SysCmmStateMachineVersionUpModeChangeRequest(1) ? (SysCmmStateMachineAbort((_pState)), -1) : 0) : 0); \
})
/*----------------------------------------------------------*/
#define _SysCmmStateMachineVersionUpModeChangeRequest(_isReboot)                                                                    \
({                                                                                                                                  \
    signed char   autopf_ota_sys_vup_mode        = cfglib_read_AUTOPF_OTA_SYS_VUP_MODE();                                           \
    signed char   autopf_ota_sys_reset_state     = cfglib_read_AUTOPF_OTA_SYS_RESET_STATE();                                        \
    signed char   autopf_ota_sys_accoff_wakeup   = cfglib_read_AUTOPF_OTA_SYS_ACCOFF_WAKEUP();                                      \
    signed char   autopf_ota_sys_accoff_continue = cfglib_read_AUTOPF_OTA_SYS_ACCOFF_CONTINUE();                                    \
    unsigned char code                           = (unsigned char) ((autopf_ota_sys_vup_mode == -1) ? 0 : autopf_ota_sys_vup_mode); \
    unsigned char param[4]                       =                                                                                  \
    {                                                                                                                               \
        (unsigned char) ((autopf_ota_sys_reset_state == -1) ? 0 : autopf_ota_sys_reset_state),                                      \
        (unsigned char) ((autopf_ota_sys_accoff_wakeup == -1) ? 0 : autopf_ota_sys_accoff_wakeup),                                  \
        (unsigned char) ((autopf_ota_sys_accoff_continue == -1) ? 0 : autopf_ota_sys_accoff_continue),                              \
        (unsigned char) (0x00)                                                                                                      \
    };                                                                                                                              \
    if ( (_isReboot) ) { param[0] = (unsigned char) 0x01; } /* To force reboot. */                                                  \
    SysCmmAndroidFrame_CreateAndSend(5, SYSCMM_CMDTYP_SYSUCOM_VUP_REQ, code, (long) (*((long *) param))                             \
        , SYSCMM_SEND_PRY_ANDROID_VUP_REQ, SYSCMM_SEND_RETRY_CNT_ANDROID_VUP_REQ);                                                  \
})
/*----------------------------------------------------------*/

/**
 * function (Local)
 */
/**
 * @fn void SysCmmAndroidFrame_Init( SysCmmFrame * pFrame )
 * @brief  Transfer frame ("SYSCMM_FT_SLAVE_ANDROID") content initialization.
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  pFrame[out] : Transfer frame.
 * @return -
 */
static void SysCmmAndroidFrame_Init( SysCmmFrame * pFrame )
{
    /****start****/

    memset(pFrame, 0, sizeof(*pFrame));
    pFrame->header.cc       = calc_cc();
    pFrame->header.ft       = SYSCMM_FT_SLAVE_ANDROID;
    pFrame->header.si.num   = 1;
    pFrame->header.si.times = 1;
    return ;
}

/**
 * @fn void SysCmmAndroidFrame_SetType( SysCmmFrame * pFrame, unsigned char type )
 * @brief  Transfer frame ("SYSCMM_FT_SLAVE_ANDROID") is set the type.
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  pFrame[out] : Transfer frame.
 * @param  type[in] : type.
 * @return -
 */
static void SysCmmAndroidFrame_SetType( SysCmmFrame * pFrame, unsigned char type )
{
    /****start****/

    pFrame->dataFrame[0] = (UINT_08) type;
    return;
}

/**
 * @fn void SysCmmAndroidFrame_SetCode( SysCmmFrame * pFrame, unsigned char code )
 * @brief  Transfer frame ("SYSCMM_FT_SLAVE_ANDROID") is set the code.
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  pFrame[out] : Transfer frame.
 * @param  code[in] : code.
 * @return -
 */
static void SysCmmAndroidFrame_SetCode( SysCmmFrame * pFrame, unsigned char code )
{
    /****start****/

    pFrame->dataFrame[1] = (UINT_08) code;
    return;
}

/**
 * @fn void SysCmmAndroidFrame_SetData( SysCmmFrame * pFrame, long data )
 * @brief  Transfer frame ("SYSCMM_FT_SLAVE_ANDROID") is set the parameter.
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  pFrame[out] : Transfer frame.
 * @param  data[in] : parameter.
 * @return -
 */
static void SysCmmAndroidFrame_SetData( SysCmmFrame * pFrame, long data )
{
    /****start****/

    memcpy(&(pFrame->dataFrame[2]), (UINT_08 *) &data, sizeof(data));
    return;
}

/**
 * @fn void SysCmmAndroidFrame_Create( SysCmmFrame * pFrame, unsigned char dl, unsigned char type, unsigned char code, long data )
 * @brief  Creating transfer frame content.
 * @date   2015/08/31
 * @author Kenji Masuda
 * @param  pFrame[out] : Transfer frame.
 * @param  dl[in] : Data length.
 * @param  type[in] : type.
 * @param  code[in] : code.
 * @param  data[in] : parameter.
 * @return -
 */
static void SysCmmAndroidFrame_Create( SysCmmFrame * pFrame, unsigned char dl, unsigned char type, unsigned char code, long data )
{
    /****start****/

    SysCmmAndroidFrame_Init(pFrame);
    pFrame->header.dl = (UINT_08) dl;
    SysCmmAndroidFrame_SetType(pFrame, type);
    SysCmmAndroidFrame_SetCode(pFrame, code);
    SysCmmAndroidFrame_SetData(pFrame, data);
    return;
}

/**
 * @fn int SysCmmAndroidFrame_CreateAndSend( unsigned char dl, unsigned char type, unsigned char code, long param, unsigned long priority, unsigned long retry )
 * @brief  Creating transfer frame content. -> Send transfer frame.
 * @date   2015/08/31
 * @author Kenji Masuda
 * @param  dl[in] : Data length.
 * @param  type[in] : type.
 * @param  code[in] : code.
 * @param  param[in] : parameter.
 * @param  priority[in] : Priority.
 * @param  retry[in] : The number of retries.
 * @return It's 0 in case of success.
 */
static int SysCmmAndroidFrame_CreateAndSend( unsigned char dl, unsigned char type, unsigned char code, long param, unsigned long priority, unsigned long retry )
{
    SysCmmFrame frame;

    /****start****/

    /* Creating transfer frame content. */
    SysCmmAndroidFrame_Create(&frame, dl, type, code, param);

    /* Send transfer frame. */
    return SysCmmSendRequest(&frame, priority, retry);
}

/**
 * @fn int SysCmmStateChangeExec_ACCC_INPUT_STATE( SysCmmState * pState )
 * @brief  State transition. (trigger ACCC_INPUT_STATE...)
 * @date   2015.11.02
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_WakeUp / SysCmmAction_ACC_ON_STAT / SysCmmAction_Cranking) */
static int SysCmmStateChangeExec_ACCC_INPUT_STATE( SysCmmState * pState )
{
    /****start****/

    /* ACC control device input status check. */
    switch ( SysCmmAcccSendGetInputState() )
    {
    case ACCC_INPUT_STATE_TYPE_WAIT :
    case ACCC_INPUT_STATE_TYPE_READY :
        if ( ((*pState) == SYSCMM_STATE_TYPE_WAITING) )
        {   /* State transition. (trigger ACCC_INPUT_STATE_TYPE_WAIT or ACCC_INPUT_STATE_TYPE_READY) */
            (void) SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_INACTIVE, ACCC_STATE_TYPE_ACTIVE_PHASE2, 1);

            /* Notification to the upper layer. (WakeUp) */
            (void) SysCmmStateMachineNotifyWakeUp();

            /* Send transfer frame. (Quick warm boot commands) */
            (void) SysCmmAndroidFrame_CreateAndSend_QUICK_WARM_BOOT(pState);
        }
        break;
    case ACCC_INPUT_STATE_TYPE_CRANKING :
        if ( !((*pState) == SYSCMM_STATE_TYPE_WAITING) )
        {   /* Notification to the upper layer. (Cranking) */
            SysCmmSkipSend(1);  /* Start skip transmission. */
            (void) SysCmmStateMachineNotifyCranking();

            /* State transition. (trigger ACCC_INPUT_STATE_TYPE_CRANKING) */
            (void) SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_WAITING, ACCC_STATE_TYPE_CRANKING, 0);
            SysCmmSkipSend(0); /* Stop skip transmission. */
        }
        break;
    default :
        break;
    }
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_WakeUp / SysCmmAction_ACC_ON_STAT / SysCmmAction_Cranking) */
static
int SysCmmStateChangeExec_ACCC_INPUT_STATE( SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pState;

    return 0;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_WakeUp / SysCmmAction_ACC_ON_STAT / SysCmmAction_Cranking) */

/**
 * @fn int SysCmmStateChangeExec_SYSCMM_EVENT_TYPE_BOOT_START( SysCmmState * pState )
 * @brief  State transition. (trigger SYSCMM_EVENT_TYPE_BOOT_START)
 * @date   2015.11.02
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmStateChangeExec_SYSCMM_EVENT_TYPE_BOOT_START( SysCmmState * pState )
{
    /****start****/

    /* State transition. (trigger SYSCMM_EVENT_TYPE_BOOT_START) */
    (void) SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_BOOTING, ACCC_STATE_TYPE_ACTIVE, 1);
    return 0;
}

/**
 * @fn int SysCmmStateChangeExec_SYSCMM_EVENT_TYPE_BOOT_COMPLETE( SysCmmState * pState )
 * @brief  State transition. (trigger SYSCMM_EVENT_TYPE_BOOT_COMPLETE)
 * @date   2015.11.02
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmStateChangeExec_SYSCMM_EVENT_TYPE_BOOT_COMPLETE( SysCmmState * pState )
{
    /****start****/

    /* State transition. (trigger SYSCMM_EVENT_TYPE_BOOT_COMPLETE) */
    if ( !(_Bool)SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_ACTIVE, ACCC_STATE_TYPE_ACTIVE, 1) )
    {   /* success -> State transition. (trigger ACCC_INPUT_STATE...) */
        (void) SysCmmStateChangeExec_ACCC_INPUT_STATE(pState);
    }
    return 0;
}

#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop_NotReady) */
/**
 * @fn int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_STOP_NotReady( SysCmmState * pState )
 * @brief  State transition. (trigger SYSCMM_EVENT_TYPE_STOP)
 * @date   2016.03.31
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_STOP_NotReady( SysCmmState * pState )
{
    /****start****/

    /* Notification to the upper layer. (Stop) */
    (void) SysCmmStateMachineNotifyStop_NotReady();

    /* Success frame transmission. */
    if ( !SysCmmAndroidFrame_CreateAndSend_AfterStop_STOP_COMP(pState, 0) )
    {   /* success -> State transition. (trigger SYSCMM_EVENT_TYPE_STOP) */
        (void) SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_IDLE, ACCC_STATE_TYPE_ACTIVE_PHASE1, 0);
    }
    return 0;
}

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop_NotReady) */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop) */
/**
 * @fn int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_STOP( SysCmmState * pState )
 * @brief  State transition. (trigger SYSCMM_EVENT_TYPE_STOP)
 * @date   2015.11.02
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_STOP( SysCmmState * pState )
{
    /****start****/

    /* Notification to the upper layer. (Stop) */
    (void) SysCmmStateMachineNotifyStop();

    /* Success frame transmission. */
    if ( !SysCmmAndroidFrame_CreateAndSend_AfterStop_STOP_COMP(pState, 0) )
    {   /* success -> State transition. (trigger SYSCMM_EVENT_TYPE_STOP) */
        (void) SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_IDLE, ACCC_STATE_TYPE_ACTIVE_PHASE1, 0);
    }
    return 0;
}

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop) */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate) */
/**
 * @fn int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_ACTIVATE( SysCmmState * pState, unsigned char boot, unsigned char mode )
 * @brief  State transition. (trigger SYSCMM_EVENT_TYPE_ACTIVATE)
 * @date   2015.11.02
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @param  boot[in] : Activation boot type.
 * @param  mode[in] : Activation mode type.
 * @return It's 0 in case of success.
 */
static int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_ACTIVATE( SysCmmState * pState, unsigned char boot, unsigned char mode )
{
    /****start****/

    /* State transition. (trigger SYSCMM_EVENT_TYPE_ACTIVATE) */
    if ( !SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_ACTIVE, ACCC_STATE_TYPE_ACTIVE, 1) )
    {   /* success -> Notification to the upper layer. (Activation) */
        (void) SysCmmStateMachineNotifyActivation(boot, mode);

        /* Success frame transmission. */
        (void) SysCmmAndroidFrame_CreateAndSend_ACTIVATION_RES(pState, 0);
    }
    return 0;
}

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate) */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate) */
/**
 * @fn int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_DEACTIVATE_Refresh( SysCmmState * pState )
 * @brief  State transition. (trigger SYSCMM_EVENT_TYPE_DEACTIVATE)
 * @date   2018.09.03
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_DEACTIVATE_Refresh( SysCmmState * pState )
{
#define SysCmmStateMachineNotifyDeactivationRefresh() (SysCmmListenerNotifyDeactivationRefresh(UPPER_RESPONSE_WAIT_TIME))
    int response = -1;

    /****start****/

    /* Notification to the upper layer. (Deactivation:refresh) */
    if ( !(response = SysCmmStateMachineNotifyDeactivationRefresh()) )
    {   /* success -> Success frame transmission. (Refresh) */
        if ( !SysCmmAndroidFrame_CreateAndSend_AfterStop_DEACTIVATION_RES(pState, 0x40) )
        {   /* success -> State transition. (trigger SYSCMM_EVENT_TYPE_DEACTIVATE) */
            (void) SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_IDLE, ACCC_STATE_TYPE_ACTIVE_PHASE1, 0);
        }
    }
    else { (void) SysCmmAndroidFrame_CreateAndSend_DEACTIVATION_RES(pState, ((-15 <= response && response < 0) ? (response * -1) : 1)); } /* Failure frame transmission. */
    return 0;
#undef SysCmmStateMachineNotifyDeactivationRefresh
}

/**
 * @fn int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_DEACTIVATE( SysCmmState * pState )
 * @brief  State transition. (trigger SYSCMM_EVENT_TYPE_DEACTIVATE)
 * @date   2015.11.02
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_DEACTIVATE( SysCmmState * pState )
{
    int response = -1;

    /****start****/

    /* Notification to the upper layer. (Deactivation) */
    if ( !(response = SysCmmStateMachineNotifyDeactivation()) )
    {   /* success -> Success frame transmission. */
        if ( !SysCmmAndroidFrame_CreateAndSend_AfterStop_DEACTIVATION_RES(pState, 0) )
        {   /* success -> State transition. (trigger SYSCMM_EVENT_TYPE_DEACTIVATE) */
            (void) SysCmmStateMachineStateChange(pState, SYSCMM_STATE_TYPE_WAITING, ACCC_STATE_TYPE_DEACTIVE, 0);
        }
    }
    else { (void) SysCmmAndroidFrame_CreateAndSend_DEACTIVATION_RES(pState, ((-15 <= response && response < 0) ? (response * -1) : 1)); } /* Failure frame transmission. */
    return 0;
}

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate) */
/**
 * @fn int SysCmmAction_BootStart( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_BOOT_START".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmAction_BootStart( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;
    int ret2 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    /* Notification to the upper layer. */
    if ( !SysCmmStateChangeExec_SYSCMM_EVENT_TYPE_BOOT_START(pState) ) { ret1 = 0; } /* ## Updating the one result. */

    (void) pFrame;
    ret2 = SysCmmAndroidFrame_CreateAndSend_BOOT_START(pState, ((ret1 != 0) ? 1 : 0));

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
//        && (ret2 == 0)
    ) { ret = 0; }

    SysCmmStateMachineNotifyBootStart();
    return ret;
}

/**
 * @fn int SysCmmAction_BootComplete( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_BOOT_COMPLETE".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmAction_BootComplete( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;
    int ret2 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    /* Notification to the upper layer. */
    if ( !SysCmmStateChangeExec_SYSCMM_EVENT_TYPE_BOOT_COMPLETE(pState) ) { ret1 = 0; } /* ## Updating the one result. */

    (void) pFrame;
    ret2 = SysCmmAndroidFrame_CreateAndSend_BOOT_COMP(pState, ((ret1 != 0) ? 1 : 0));

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
//        && (ret2 == 0)
    ) { ret = 0; }

    SysCmmStateMachineNotifyBootComplete();
    return ret;
}

/**
 * @fn int SysCmmAction_Stop_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_STOP". (Response impossible!!)
 * @date   2015/07/23
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop_NotReady) */
static int SysCmmAction_Stop_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    (void) pFrame;

    /* During the boot? */
    if ( ((*pState) == SYSCMM_STATE_TYPE_BOOTING) )
    {   /* yes -> Notification to the upper layer. */
        (void) SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_STOP_NotReady(pState);
    }
    else
    {   /* no -> It received an unexpected event. */
        (void) SysCmmAndroidFrame_CreateAndSend_STOP_COMP(pState, 2);
    }
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop_NotReady) */
static
int SysCmmAction_Stop_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Stop_NotReady)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop_NotReady) */

/**
 * @fn int SysCmmAction_Stop( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_STOP".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop) */
static int SysCmmAction_Stop( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;
    int ret2 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    /* Notification to the upper layer. */
    if ( !SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_STOP(pState) ) { ret1 = 0; } /* ## Updating the one result. */

    (void) pFrame;
    ret2 = 0;

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
//        && (ret2 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop) */
static
int SysCmmAction_Stop( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Stop)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Stop) */

/**
 * @fn int SysCmmAction_Activate_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_ACTIVATE". (Response impossible!!)
 * @date   2015/07/23
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate_NotReady) */
static int SysCmmAction_Activate_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    (void) pFrame;
    (void) SysCmmAndroidFrame_CreateAndSend_ACTIVATION_RES(pState, 2);
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate_NotReady) */
static
int SysCmmAction_Activate_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Activate_NotReady)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate_NotReady) */

/**
 * @fn int SysCmmAction_Activate( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_ACTIVATE".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate) */
static int SysCmmAction_Activate( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;
    int ret2 = -1;
    int ret3 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    /* Notification to the upper layer. */
    if ( 1 ) { ret1 = 0; } /* ## Updating the one result. */
    if ( !SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_ACTIVATE(pState, pFrame->dataFrame[2], pFrame->dataFrame[1]) ) { ret2 = 0; } /* ## Updating the one result. */
    if ( !ret2 ) { SysCmmSYSuCOMLogDumpReset(); }

    ret3 = 0;

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
//        && (ret2 == 0)
//        && (ret3 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate) */
static
int SysCmmAction_Activate( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Activate)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Activate) */

/**
 * @fn int SysCmmAction_Deactivate_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_DEACTIVATE". (Response impossible!!)
 * @date   2015/07/23
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate_NotReady) */
static int SysCmmAction_Deactivate_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    (void) pFrame;
    (void) SysCmmAndroidFrame_CreateAndSend_DEACTIVATION_RES(pState, 2);
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate_NotReady) */
static
int SysCmmAction_Deactivate_NotReady( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Deactivate_NotReady)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate_NotReady) */

/**
 * @fn int SysCmmAction_Deactivate( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_DEACTIVATE".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate) */
static int SysCmmAction_Deactivate( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;
    int ret2 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    /* Notification to the upper layer. */
    if ( pFrame->dataFrame[1] == ((unsigned char) 0x01) )
    {
        if ( !SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_DEACTIVATE_Refresh(pState) ) { ret1 = 0; } /* ## Updating the one result. */
    }
    else
    if ( !SysCmmStateChangeExec_ACCC_INPUT_STATE_and_SYSCMM_EVENT_TYPE_DEACTIVATE(pState) ) { ret1 = 0; } /* ## Updating the one result. */

    (void) pFrame;
    ret2 = 0;

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
//        && (ret2 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate) */
static
int SysCmmAction_Deactivate( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Deactivate)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Deactivate) */

/**
 * @fn int SysCmmAction_ReportAndroid( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_REPORT".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportAndroid) */
static int SysCmmAction_ReportAndroid( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    SysCmmDataFrame_AndroidIndicatation * pCmd = (SysCmmDataFrame_AndroidIndicatation *)(&pFrame->dataFrame[0]);
    int                                   ret  = 0;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pState;

    switch ( pCmd->type )
    {
    case SYSCMM_CMDTYP_ANDROID_KEY_VALUE : /* Send key event. */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "SYSCMM_CMDTYP_ANDROID_KEY_VALUE is not supported!! (0x%02x,0x%02x,0x%02x)\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__
            , pFrame->dataFrame[0], pFrame->dataFrame[1], pFrame->dataFrame[2]
        );
        break;
    case SYSCMM_CMDTYP_ANDROID_ACC_SWITCH : /* ACC switch switching notification. */
        ret = SysCmmStateMachineNotifyAccSw(!!pFrame->dataFrame[1]);
        break;
    case SYSCMM_CMDTYP_ANDROID_BOOT_INFOMATION : /* Boot information notification. */
        ret = SysCmmStateMachineNotifyBootInfomation(pFrame);

        /* Version up mode change request. */
        if ( !ret ) { ret = SysCmmStateMachineVersionUpModeChangeRequestAndReboot(pState); }

        if ( !ret )
        {   /* Reset AUTOPF_VEHICLE_ANTITHEFT_STATUS? */
            int vehicle_security_status = ((cfglib_read_AUTOPF_VEHICLE_SECURITY_STATUS() == (signed char) 1) ? 1 : 0);
            if (   (1)
                && (vehicle_security_status == 1)
                && SysCmmListenerCheckIsColdBoot()
            )
            {   /* yes -> Reset AUTOPF_VEHICLE_ANTITHEFT_STATUS. */
                if ( cfglib_write_AUTOPF_VEHICLE_ANTITHEFT_STATUS(0) ) { SYSCMMD_ABORT("AUTOPF_VEHICLE_ANTITHEFT_STATUS reset failure."); } /* error -> System abort!! */
            }
        }

        /* Resume updating SYSuCOM related service diag data. */
        SysCmmSYSuCOMDiagCodesCtrlResume(((unsigned char *) pFrame->dataFrame), ((size_t) pFrame->header.dl));
        break;
    case SYSCMM_CMDTYP_ANDROID_VUP_RES : /* Version up mode change response. */
        ret = SysCmmStateMachineVersionUpModeChangeResponse(!pFrame->dataFrame[1]);
        break;
    /*----------------------------------------------------------*/
    /* System clear response (or request).                      */
    /*----------------------------------------------------------*/
    case SYSCMM_CMDTYP_ANDROID_CLEAR_RES :
#define SysCmmStateMachineSystemClearResponce(_result, _type) (SysCmmListenerNotifySystemClearResponce((_result), (_type)))
#define SysCmmStateMachineSystemClearRequest(_pState, _type)                                                                           \
({                                                                                                                                     \
    unsigned char code     = (unsigned char) (_type);                                                                                  \
    unsigned char param[4] = { 0, 0, 0, 0 };                                                                                           \
    (SysCmmAndroidFrame_CreateAndSend(3, SYSCMM_CMDTYP_SYSUCOM_CLEAR_REQ, code, (long) (*((long *) param))                             \
        , SYSCMM_SEND_PRY_ANDROID_CLEAR_REQ, SYSCMM_SEND_RETRY_CNT_ANDROID_CLEAR_REQ) ? (SysCmmStateMachineAbort((_pState)), -1) : 0); \
})
        if ( pFrame->header.cc == 0x0000 ) { ret = SysCmmStateMachineSystemClearRequest(pState, pFrame->dataFrame[1]); } /* System clear request. (Upper -> Sys) */
        else { ret = SysCmmStateMachineSystemClearResponce(pFrame->dataFrame[1], pFrame->dataFrame[2]); } /* System clear response. (Upper <- Sys) */
        break;
#undef SysCmmStateMachineSystemClearResponce
#undef SysCmmStateMachineSystemClearRequest
    /*----------------------------------------------------------*/
    /*----------------------------------------------------------*/
    /* Verification mode change request (or response).          */
    /*----------------------------------------------------------*/
    case SYSCMM_CMDTYP_ANDROID_VERIFY_REQ :
#define SysCmmStateMachineVerificationModeChangeRequest(_verificationModeType, _transitionType) (SysCmmListenerNotifyVerificationModeChangeRequest((_verificationModeType),(_transitionType)))
#define SysCmmStateMachineVerificationModeChangeResponse(_pState, _transitionResult, _verificationModeType, _transitionType)             \
({                                                                                                                                       \
    unsigned char code     = (unsigned char) (_transitionResult);                                                                        \
    unsigned char param[4] = { (unsigned char) (_verificationModeType), (unsigned char) (_transitionType), 0, 0 };                       \
    (SysCmmAndroidFrame_CreateAndSend(5, SYSCMM_CMDTYP_SYSUCOM_VERIFY_RES, code, (long) (*((long *) param))                              \
        , SYSCMM_SEND_PRY_ANDROID_VERIFY_RES, SYSCMM_SEND_RETRY_CNT_ANDROID_VERIFY_RES) ? (SysCmmStateMachineAbort((_pState)), -1) : 0); \
})
        if ( pFrame->header.cc != 0x0000 ) { ret = SysCmmStateMachineVerificationModeChangeRequest(pFrame->dataFrame[1], pFrame->dataFrame[2]); } /* Verification mode change request. (Upper <- Sys) */
        else { ret = SysCmmStateMachineVerificationModeChangeResponse(pState, pFrame->dataFrame[1], pFrame->dataFrame[2], pFrame->dataFrame[3]); } /* Verification mode change response. (Upper -> Sys) */
        break;
#undef SysCmmStateMachineVerificationModeChangeRequest
#undef SysCmmStateMachineVerificationModeChangeResponse
    /*----------------------------------------------------------*/
    case SYSCMM_CMDTYP_ANDROID_LOG_OUTPUT_REQ : /* SYSuCOM log output request. */
        ret = SysCmmSYSuCOMLog(((unsigned long *) &pFrame->dataFrame[1]));
        break;
    case SYSCMM_CMDTYP_ANDROID_DIAG_CODES : /* SYSuCOM diag codes notice. */
        ret = SysCmmSYSuCOMDiagCodes(((unsigned char *) pFrame->dataFrame), ((size_t) pFrame->header.dl));
        break;
    /*----------------------------------------------------------*/
    /* Scene change notice.                                     */
    /*----------------------------------------------------------*/
    /* Scene change request.                                    */
    /*----------------------------------------------------------*/
    /* System sleep request.                                    */
    /*----------------------------------------------------------*/
    case SYSCMM_CMDTYP_ANDROID_SCENE_CHG :
#define SysCmmStateMachineSceneChange(_scene) (SysCmmListenerNotifySceneChange((_scene)))
#define SysCmmStateMachineSceneChangeAndUpdateActivationModeType(_pFrame)                                \
({                                                                                                       \
    SysCmmListenerNotifySceneChangeAndUpdateActivationModeType((unsigned char) ((_pFrame)->dataFrame[1]) \
        , (unsigned char) ((unsigned char) ((_pFrame)->dataFrame[2] >> 0) & ((unsigned char) 0x0F))      \
        , (unsigned char) ((unsigned char) ((_pFrame)->dataFrame[2] >> 4) & ((unsigned char) 0x0F))      \
    );                                                                                                   \
})
#define SysCmmStateMachineSceneChangeRequest(_pState, _scene)                                                                                  \
({                                                                                                                                             \
    unsigned char code = (unsigned char) (_scene);                                                                                             \
    (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_SCENE_CHG_REQ, code, 0L                                                         \
        , SYSCMM_SEND_PRY_ANDROID_SCENE_CHG_REQ, SYSCMM_SEND_RETRY_CNT_ANDROID_SCENE_CHG_REQ) ? (SysCmmStateMachineAbort((_pState)), -1) : 0); \
})
#define SysCmmStateMachineSystemSleep(_pState, _scene)                                                                                       \
({                                                                                                                                           \
    unsigned char code = (unsigned char) (_scene);                                                                                           \
    (SysCmmAndroidFrame_CreateAndSend(2, SYSCMM_CMDTYP_SYSUCOM_SYSTEM_SLEEP, code, 0L                                                        \
        , SYSCMM_SEND_PRY_ANDROID_SYSTEM_SLEEP, SYSCMM_SEND_RETRY_CNT_ANDROID_SYSTEM_SLEEP) ? (SysCmmStateMachineAbort((_pState)), -1) : 0); \
})
        if ( pFrame->header.cc == 0x0000 )
        {
            if ( pFrame->dataFrame[2] ) { ret = SysCmmStateMachineSystemSleep(pState, pFrame->dataFrame[1]); } /* System sleep request. (Upper -> Sys) */
            else { ret = SysCmmStateMachineSceneChangeRequest(pState, pFrame->dataFrame[1]); } /* Scene change request. (Upper -> Sys) */
        }
        else if ( pFrame->header.dl >= ((UINT_08) 3) ) { ret = SysCmmStateMachineSceneChangeAndUpdateActivationModeType(pFrame); } /* Scene change notice and update activation mode type. (Upper <- Sys) */
        else { ret = SysCmmStateMachineSceneChange(pFrame->dataFrame[1]); } /* Scene change notice. (Upper <- Sys) */
        break;
#undef SysCmmStateMachineSceneChange
#undef SysCmmStateMachineSceneChangeRequest
#undef SysCmmStateMachineSystemSleep
    /*----------------------------------------------------------*/
    /*----------------------------------------------------------*/
    /* Key-off timer notice.                                    */
    /*----------------------------------------------------------*/
    case SYSCMM_CMDTYP_ANDROID_KEYOFF_TIMER :
#define SysCmmStateMachineKeyoffTimer(_sec_msb, _sec_lsb)                                                          \
({                                                                                                                 \
    unsigned short __sec = (((unsigned short) (((unsigned short) (_sec_msb)) << 8)) & ((unsigned short) 0xFF00)) | \
                           (((unsigned short) (((unsigned short) (_sec_lsb)) << 0)) & ((unsigned short) 0x00FF));  \
    (SysCmmListenerNotifyKeyoffTimer(__sec));                                                                      \
})
        ret = SysCmmStateMachineKeyoffTimer(pFrame->dataFrame[2], pFrame->dataFrame[1]);
        break;
#undef SysCmmStateMachineKeyoffTimer
    /*----------------------------------------------------------*/
    /*----------------------------------------------------------*/
    /* Refresh request (or response).                           */
    /*----------------------------------------------------------*/
    case SYSCMM_CMDTYP_ANDROID_REFRESH_REQ :
#define SysCmmStateMachineRefreshRequest() (SysCmmListenerNotifyRefreshRequest())
#define SysCmmStateMachineRefreshResponse(_pState, _isRefreshNecessary, _hour, _minute)                                                    \
({                                                                                                                                         \
    unsigned char code = (unsigned char) (_isRefreshNecessary);                                                                            \
    (SysCmmAndroidFrame_CreateAndSend(4, SYSCMM_CMDTYP_SYSUCOM_REFRESH_RES, code                                                           \
        , (((long) ((unsigned char) (_hour))) << 0) | (((long) ((unsigned char) (_minute))) << 8)                                          \
        , SYSCMM_SEND_PRY_ANDROID_REFRESH_RES, SYSCMM_SEND_RETRY_CNT_ANDROID_REFRESH_RES) ? (SysCmmStateMachineAbort((_pState)), -1) : 0); \
})
        if ( pFrame->header.cc != 0x0000 ) { ret = SysCmmStateMachineRefreshRequest(); } /* Refresh request. (Upper <- Sys) */
        else { ret = SysCmmStateMachineRefreshResponse(pState, pFrame->dataFrame[1], pFrame->dataFrame[2], pFrame->dataFrame[3]); } /* Refresh response. (Upper -> Sys) */
        break;
#undef SysCmmStateMachineRefreshRequest
#undef SysCmmStateMachineRefreshResponse
    /*----------------------------------------------------------*/
    case SYSCMM_CMDTYP_ANDROID_LOG_DUMP_RES : /* SYSuCOM log dump response. */
        ret = SysCmmSYSuCOMLogDump(pFrame, *pState);
        break;
    case SYSCMM_CMDTYP_ANDROID_INPUT_REQ : /* Input request. */
        ret = SysCmmInput(((((unsigned short) pFrame->dataFrame[1]) << 8) & ((unsigned short) 0x0F00)) | ((((unsigned short) pFrame->dataFrame[3]) << 0) & ((unsigned short) 0x00FF)), (signed char) pFrame->dataFrame[2]);
        break;
    default:
        /* NOP */
        break;
    }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportAndroid) */
static
int SysCmmAction_ReportAndroid( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_ReportAndroid)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportAndroid) */

/**
 * @fn int SysCmmAction_ReportNormal( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_REPORT".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportNormal) */
static int SysCmmAction_ReportNormal( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pState;

    SysCmmAppBroadcastToClient(NULL, pFrame);
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportNormal) */
static
int SysCmmAction_ReportNormal( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_ReportNormal)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportNormal) */

/**
 * @fn int SysCmmAction_ReportStatus( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_REPORT".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmAction_ReportStatus( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pState;

    SysCmmAppBroadcastToClient(NULL, pFrame);
    return 0;
}

/**
 * @fn int SysCmmAction_ReportGaNet( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_REPORT".
 * @date   2016.04.26
 * @author Sho Tsuji
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportGaNet) */
static int SysCmmAction_ReportGaNet( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pState;

    SysCmmAppBroadcastToClient(NULL, pFrame);
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportGaNet) */
static
int SysCmmAction_ReportGaNet( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_ReportGaNet)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ReportGaNet) */

/**
 * @fn int SysCmmAction_Report( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_REPORT".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmAction_Report( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret = -1;

    /****start****/

    switch ( pFrame->header.ft )
    {
    case SYSCMM_FT_MASTER_ANDROID: /* android command */
        ret = SysCmmAction_ReportAndroid(event, pFrame, pState);
        break;
    case SYSCMM_FT_MASTER_NORMAL: /* normal command */
        ret = SysCmmAction_ReportNormal(event, pFrame, pState);
        break;
    case SYSCMM_FT_MASTER_STATUS: /* status response command */
        pFrame->header.ft = SYSCMM_FT_STATUS; /* no break */ /* # Note : In the case of Trinity, Commented to deviate from Coverity. */
    case SYSCMM_FT_STATUS: /* status command */
        ret = SysCmmAction_ReportStatus(event, pFrame, pState);
        break;
    case SYSCMM_FT_MASTER_GANET: /* ga-net command */
        ret = SysCmmAction_ReportGaNet(event, pFrame, pState);
        break;
    default :
        /* NOP */
        break;
    }
    return ret;
}

/**
 * @fn int SysCmmAction_KeepAlive( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_KEEPALIVE".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmAction_KeepAlive( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int              ret     = -1;
    int              ret1    = -1;
    int              ret2    = -1;
    struct timeval64 timeVal = { .tv_sec = 0, .tv_usec = 0 };
    SysCmmTimeSrc    timeSrc = TIME_SRC_TYPE_NONE;

    unsigned long rawTimeVal_tv_sec = 0UL;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;
    (void) pState;

    /* Get Current time. */
    if ( !(_Bool)SysCmmTimeGet(&timeSrc, &timeVal, NULL) ) { ret1 = 0; } /* ## Updating the one result. */
    else { memset(&timeVal, 0x00, sizeof(timeVal)); } /* error */

    rawTimeVal_tv_sec = (unsigned long) timeVal.tv_sec;

    /* KeepAlive notification. */
    ret2 = SysCmmAndroidFrame_CreateAndSend_NotAbort_KEEPALIVE(timeSrc, rawTimeVal_tv_sec);

    /* Result is determined. */
    if (   1
        && (ret1 == 0)
        && (ret2 == 0)
    ) { ret = 0; }
    return ret;
}

/**
 * @fn int SysCmmAction_Time( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_TIME".
 * @date   2015.06.25
 * @author Sho Tsuji
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmAction_Time( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int              ret     = -1;
    int              ret1    = -1;
    struct timeval64 timeVal = { .tv_sec = 0, .tv_usec = 0 };

    unsigned long rawTimeVal_tv_sec = 0UL;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pState;

    /* Notification time acquisition from SYS. */
    memcpy((UINT_08 *) &rawTimeVal_tv_sec, &(pFrame->dataFrame[1]), sizeof(rawTimeVal_tv_sec));

    timeVal.tv_sec = rawTimeVal_tv_sec;

    /* Set Current time. */
    if ( !(_Bool)SysCmmTimeSet(TIME_SRC_REQ_TYPE_SYS, (const struct timeval64 *) &timeVal, NULL) ) { ret1 = 0; } /* ## Updating the one result. */

    /* Result is determined. */
    if (   1
        && (ret1 == 0)
    ) { ret = 0; }
    return ret;
}

/**
 * @fn int SysCmmAction_WakeUp( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_WAKE_UP".
 * @date   2015.07.07
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_WakeUp) */
static int SysCmmAction_WakeUp( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;

    if ( !SysCmmStateChangeExec_ACCC_INPUT_STATE(pState) ) { ret1 = 0; } /* ## Updating the one result. */

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_WakeUp) */
static
int SysCmmAction_WakeUp( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_WakeUp)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_WakeUp) */

/**
 * @fn int SysCmmAction_ACC_ON_STAT( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_ACC_ON_STAT".
 * @date   2015.07.07
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ACC_ON_STAT) */
static int SysCmmAction_ACC_ON_STAT( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;

    if ( !SysCmmStateChangeExec_ACCC_INPUT_STATE(pState) ) { ret1 = 0; } /* ## Updating the one result. */

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ACC_ON_STAT) */
static
int SysCmmAction_ACC_ON_STAT( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_ACC_ON_STAT)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_ACC_ON_STAT) */

/**
 * @fn int SysCmmAction_Cranking( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_CRANKING".
 * @date   2015.07.07
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Cranking) */
static int SysCmmAction_Cranking( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;

    if ( !SysCmmStateChangeExec_ACCC_INPUT_STATE(pState) ) { ret1 = 0; } /* ## Updating the one result. */

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Cranking) */
static
int SysCmmAction_Cranking( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Cranking)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Cranking) */

/**
 * @fn int SysCmmAction_CheckStatus( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_CHECK_STATUS".
 * @date   2015/05/15
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_CheckStatus) */
static int SysCmmAction_CheckStatus( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int           ret    = -1;
    int           ret1   = -1;
    int           ret2   = -1;
    int           ret3   = -1;
    int           ret4   = -1;
    unsigned char status = 0x01; /* Not ready */

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;

    /* It will convert the system status. */
    switch ( *pState )
    {
    case SYSCMM_STATE_TYPE_IDLE:
    case SYSCMM_STATE_TYPE_BOOTING:
        /* NOP */
        break;
    case SYSCMM_STATE_TYPE_WAITING:
    case SYSCMM_STATE_TYPE_INACTIVE:
    case SYSCMM_STATE_TYPE_ACTIVE:
        status = 0x00; /* Ready */
        break;
    default:
        /* NOP */
        break;
    }

    (void) pFrame;
    ret1 = 0;
    ret2 = 0;
    ret3 = SysCmmAndroidFrame_CreateAndSend_NotAbort_STATUS_NOTIFY(status);

    /* Send transfer frame. (SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP) */
    if ( !ret1 && !ret2 && !ret3 && !status )
    { ret4 = SysCmmAndroidFrame_CreateAndSend_NotAbort_BOOT_COMP(0); }
    else { ret4 = 0; } /* ## Updating the one result. */
    (void) pFrame;

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
//        && (ret2 == 0)
//        && (ret3 == 0)
//        && (ret4 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_CheckStatus) */
static
int SysCmmAction_CheckStatus( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_CheckStatus)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_CheckStatus) */

/**
 * @fn int SysCmmAction_Can( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_CAN".
 * @date   2015.06.25
 * @author Sho Tsuji
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Can) */
/*----------------------------------------------------------*/
#include "syscmm_can_communication.h"
/*----------------------------------------------------------*/
static int SysCmmAction_Can( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pState;

    /* Request to write to can driver. */
    ret1 = SysCmmCanRequestFromSys(pFrame->dataFrame);

    /* Result is determined. */
    if (   1
        && (ret1 == 0)
    ) { ret = 0; }
    return ret;
}
/*----------------------------------------------------------*/
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Can) */
static
int SysCmmAction_Can( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Can)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Can) */

/**
 * @fn int SysCmmAction_RebootWarm( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_REBOOT_WARM".
 * @date   2016.02.09
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_RebootWarm) */
static int SysCmmAction_RebootWarm( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;

    (void) SysCmmAndroidFrame_CreateAndSend_SYSTEM_RESET(pState, 1);
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_RebootWarm) */
static
int SysCmmAction_RebootWarm( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_RebootWarm)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_RebootWarm) */

/**
 * @fn int SysCmmAction_RebootCold( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_REBOOT_COLD".
 * @date   2016.02.09
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_RebootCold) */
static int SysCmmAction_RebootCold( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;

    (void) SysCmmAndroidFrame_CreateAndSend_SYSTEM_RESET(pState, 0);
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_RebootCold) */
static
int SysCmmAction_RebootCold( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_RebootCold)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_RebootCold) */

/**
 * @fn int SysCmmAction_VersionUpModeChangeRequest( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_VUP_REQ".
 * @date   2016.03.23
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_VersionUpModeChangeRequest) */
static int SysCmmAction_VersionUpModeChangeRequest( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;

    (void) SysCmmStateMachineVersionUpModeChangeRequest(pState);

    if ( cfglib_read_AUTOPF_OTA_SYS_RESET_STATE() == 1 )
    {
        signed char autopf_ota_sys_vup_mode = cfglib_read_AUTOPF_OTA_SYS_VUP_MODE();
        if (   (0)
            || (autopf_ota_sys_vup_mode == (signed char) 6)
            || (autopf_ota_sys_vup_mode == (signed char) 7)
            || (autopf_ota_sys_vup_mode == (signed char) 8)
        )
        {   /* Set AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT. */
            if ( cfglib_write_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT(1) ) { SYSCMMD_ABORT("AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT set failure."); } /* error -> System abort!! */
        }
    }
    return 0;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_VersionUpModeChangeRequest) */
static
int SysCmmAction_VersionUpModeChangeRequest( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_VersionUpModeChangeRequest)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_VersionUpModeChangeRequest) */

/**
 * @fn int SysCmmAction_OverCurrent( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_OVER_CURRENT".
 * @date   2016.05.22
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_OverCurrent) */
static int SysCmmAction_OverCurrent( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    int ret  = -1;
    int ret1 = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;
    (void) pState;

    /* Notification to the upper layer. (Over-current) */
    (void) SysCmmStateMachineNotifyOverCurrent();
    ret1 = 0; /* ## Updating the one result. */

    /* Result is determined. */
    if (   1
//        && (ret1 == 0)
    ) { ret = 0; }
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_OverCurrent) */
static
int SysCmmAction_OverCurrent( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_OverCurrent)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_OverCurrent) */

/**
 * @fn int SysCmmAction_Crash( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_CRASH".
 * @date   2016.07.21
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Crash) */
/*----------------------------------------------------------*/
#ifdef LINUX_TEST
#define property_set(a,b) (0)
#else /* LINUX_TEST */
#include <cutils/properties.h>
#endif /* LINUX_TEST */
/*----------------------------------------------------------*/
static int SysCmmAction_Crash( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    static int is_system_reset_request = 0;
    static int is_accepted             = 0;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pFrame;

    /* Notification to the upper layer. (Crash) */
    if ( !is_accepted ) { SysCmmListenerNotifyCrash(); }

    if ( ((*pState) == SYSCMM_STATE_TYPE_IDLE) )
    {   /* System shutdown. */
        (void) property_set("sys.powerctl", "shutdown");
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "System shutdown. %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!is_accepted ? "(First accepted)" : ""));
    }
    else if (   (0)
             || ((*pState) == SYSCMM_STATE_TYPE_BOOTING)
             || ((*pState) == SYSCMM_STATE_TYPE_INACTIVE)
             || ((*pState) == SYSCMM_STATE_TYPE_ACTIVE)
    )
    {   /* System reset request. */
        if ( (!is_system_reset_request) && (!SysCmmAndroidFrame_CreateAndSend_SYSTEM_RESET(pState, 1)) )
        {   /* success */
            is_system_reset_request = 1;
            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "System reset request. %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!is_accepted ? "(First accepted)" : ""));
        }
        else { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "do nothing. %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!is_accepted ? "(First accepted)" : "")); } /* do nothing. */
    }
    else if (   (0)
             || ((*pState) == SYSCMM_STATE_TYPE_WAITING)
    )
    {   /* do nothing. */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "do nothing. %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!is_accepted ? "(First accepted)" : ""));
    }

    is_accepted = 1; /* Accepted. */
    return 0;
}
/*----------------------------------------------------------*/
#ifdef LINUX_TEST
#undef property_set
#endif /* LINUX_TEST */
/*----------------------------------------------------------*/
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Crash) */
static
int SysCmmAction_Crash( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event; (void) pFrame; (void) pState;

    SYSCMMD_ABORT("Not-supported function is called. (SysCmmAction_Crash)");
    return -1;
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. (SysCmmAction_Crash) */

/**
 * @fn int SysCmmAction_Ack( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
 * @brief  Action at the time of the events "SYSCMM_EVENT_TYPE_ACK".
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @param  pState[in/out] : System state.
 * @return It's 0 in case of success.
 */
static int SysCmmAction_Ack( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) event;
    (void) pState;

    SysCmmAppUnicastToClient(pFrame->header.cc, NULL, pFrame);
    return 0;
}

/**
 * @fn int SysCmmAction_Run( SysCmmState * pState, SysCmmEvent event, SysCmmFrame * pFrame )
 * @brief  The state machine for communication between the CPU.
 * @date   2015.05.15
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
typedef int (*SysCmmAction)( SysCmmEvent event, SysCmmFrame * pFrame, SysCmmState * pState );
/*----------------------------------------------------------*/
static SysCmmAction syscmmSmTable[SYSCMM_STATE_TYPE_NUM][SYSCMM_EVENT_TYPE_NUM] =
{
/*    BOOT_START              BOOT_COMPLETE              STOP                        ACTIVATE                        DEACTIVATE                        REPORT               REPORT_SYSTEM        KEEPALIVE               TIME               WAKE_UP              ACC_ON_STAT               CRANKING               CHECK_STATUS              CAN               REBOOT_WARM              REBOOT_COLD              VUP_REQ                                  OVER_CURRENT              CRASH               SEND ACK                 NOP */
    { SysCmmAction_BootStart, 0,                         SysCmmAction_Stop_NotReady, SysCmmAction_Activate_NotReady, SysCmmAction_Deactivate_NotReady, SysCmmAction_Report, SysCmmAction_Report, 0,                      SysCmmAction_Time, 0,                   0,                        0,                     SysCmmAction_CheckStatus, SysCmmAction_Can, SysCmmAction_RebootWarm, SysCmmAction_RebootCold, SysCmmAction_VersionUpModeChangeRequest, SysCmmAction_OverCurrent, SysCmmAction_Crash, 0,   SysCmmAction_Ack,   0, }, /* IDLE */
    { 0,                      SysCmmAction_BootComplete, SysCmmAction_Stop_NotReady, SysCmmAction_Activate_NotReady, SysCmmAction_Deactivate_NotReady, SysCmmAction_Report, SysCmmAction_Report, SysCmmAction_KeepAlive, SysCmmAction_Time, 0,                   0,                        0,                     SysCmmAction_CheckStatus, SysCmmAction_Can, SysCmmAction_RebootWarm, SysCmmAction_RebootCold, SysCmmAction_VersionUpModeChangeRequest, SysCmmAction_OverCurrent, SysCmmAction_Crash, 0,   SysCmmAction_Ack,   0, }, /* BOOTING */
    { 0,                      0,                         SysCmmAction_Stop_NotReady, SysCmmAction_Activate,          SysCmmAction_Deactivate_NotReady, SysCmmAction_Report, SysCmmAction_Report, SysCmmAction_KeepAlive, SysCmmAction_Time, SysCmmAction_WakeUp, SysCmmAction_ACC_ON_STAT, SysCmmAction_Cranking, SysCmmAction_CheckStatus, SysCmmAction_Can, SysCmmAction_RebootWarm, SysCmmAction_RebootCold, SysCmmAction_VersionUpModeChangeRequest, SysCmmAction_OverCurrent, SysCmmAction_Crash, 0,   SysCmmAction_Ack,   0, }, /* WAITING */
    { 0,                      0,                         SysCmmAction_Stop,          SysCmmAction_Activate,          SysCmmAction_Deactivate,          SysCmmAction_Report, SysCmmAction_Report, SysCmmAction_KeepAlive, SysCmmAction_Time, SysCmmAction_WakeUp, SysCmmAction_ACC_ON_STAT, SysCmmAction_Cranking, SysCmmAction_CheckStatus, SysCmmAction_Can, SysCmmAction_RebootWarm, SysCmmAction_RebootCold, SysCmmAction_VersionUpModeChangeRequest, SysCmmAction_OverCurrent, SysCmmAction_Crash, 0,   SysCmmAction_Ack,   0, }, /* INACTIVE */
    { 0,                      0,                         SysCmmAction_Stop,          SysCmmAction_Activate,          SysCmmAction_Deactivate,          SysCmmAction_Report, SysCmmAction_Report, SysCmmAction_KeepAlive, SysCmmAction_Time, SysCmmAction_WakeUp, SysCmmAction_ACC_ON_STAT, SysCmmAction_Cranking, SysCmmAction_CheckStatus, SysCmmAction_Can, SysCmmAction_RebootWarm, SysCmmAction_RebootCold, SysCmmAction_VersionUpModeChangeRequest, SysCmmAction_OverCurrent, SysCmmAction_Crash, 0,   SysCmmAction_Ack,   0, }, /* ACTIVE */
};
/*----------------------------------------------------------*/
static int SysCmmAction_Run( SysCmmState * pState, SysCmmEvent event, SysCmmFrame * pFrame )
{
    int          ret  = 0;
    SysCmmAction func = NULL;

    /****start****/

    if ( (pState != NULL) && (pFrame != NULL) && (*pState) < SYSCMM_STATE_TYPE_NUM && event < SYSCMM_EVENT_TYPE_NUM && (func = syscmmSmTable[(*pState)][event]) != NULL )
    {
        ret = func(event, pFrame, pState);
    }
    return ret;
}
/*----------------------------------------------------------*/

/**
 * function
 */
/**
 * @fn int SysCmmStateMachine( SysCmmState * pState, SysCmmEvent event, SysCmmFrame * pFrame )
 * @brief  The state machine for communication between the CPU.
 * @date   2015.04.21
 * @author Kenji Masuda
 * @param  pState[in/out] : System state.
 * @param  event[in] : Event type.
 * @param  pFrame[in/out] : Transfer frame.
 * @return It's 0 in case of success.
 */
int SysCmmStateMachine( SysCmmState * pState, SysCmmEvent event, SysCmmFrame * pFrame )
{
    /****start****/

    return SysCmmAction_Run(pState, event, pFrame);
}

#endif /* C_SYSCMM_STATE_MACHINE */
/**
 * END OF FILE
 */
