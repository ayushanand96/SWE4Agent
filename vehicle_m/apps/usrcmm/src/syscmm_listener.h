/*
 * syscmm_listener.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_LISTENER
#define H_SYSCMM_LISTENER

#ifdef __cplusplus
/**
 * include
 */
#include <sysutils/FrameworkListener.h>
#include <sysutils/FrameworkCommand.h>
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
extern "C"
{
#include "syscmm_wait.h"
}
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

/**
 * class
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @brief Boot information management class.
 */
class syscmm_boot_infomation
{
public:
    syscmm_boot_infomation( void );
    virtual ~syscmm_boot_infomation( void ) {}
    int set( unsigned char raw_boot, unsigned char raw_mode_anti_theft, unsigned char raw_mode_inline_diag, unsigned char raw_boot_soc, unsigned char raw_boot_soc_errno, unsigned char raw_version_up_mode, unsigned long * p_raw_debug_info );
    int set( unsigned char raw_mode_anti_theft, unsigned char raw_mode_inline_diag );
    int unset( unsigned char unset_factor_is_cranking );
    int get( unsigned char * p_raw_boot, unsigned char * p_raw_mode_anti_theft, unsigned char * p_raw_mode_inline_diag, unsigned char * p_raw_boot_soc, unsigned char * p_raw_boot_soc_errno, unsigned char * p_raw_version_up_mode );
    unsigned char get_unset_factor( void );
    int set_acc_state( unsigned char acc_state );
    unsigned char get_acc_state( void );

private:
    pthread_mutex_t m_lock; /* Boot information read / write exclusive control. */

    unsigned char m_enable; /* Shows boot information Enable / Disable. */
    unsigned char m_raw_boot;
    unsigned char m_raw_mode_anti_theft;
    unsigned char m_raw_mode_inline_diag;
    unsigned char m_raw_boot_soc;
    unsigned char m_raw_boot_soc_errno;
    unsigned char m_raw_version_up_mode;

    unsigned char m_unset_factor_is_cranking; /* Unset factor. */

    unsigned char m_acc_state; /* Physical ACC state. */
};

#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @brief Class for upper layer communication.
 */
class syscmm_listener : public FrameworkListener
{
public:
    static pthread_mutex_t m_lock;
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    syscmm_boot_infomation m_boot_infomation; /* Boot information. */
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

    static syscmm_listener * instance( void );
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    static const char * convert_activation_boot_type( unsigned char boot );
    static const char * convert_activation_mode_type( unsigned char mode );
    static const char * convert_activation_scene( unsigned char scene );
    static const char * convert_device_reset_op( unsigned char op );
    static void * reboot_thread( void * p_user_data );
    int send_broadcast_not_wait( int code, char * msg );
    int send_broadcast_wait( int code, char * msg, unsigned long usec );
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

private:
    static syscmm_listener * m_instance;
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    SysCmmWaitCtrl m_wait;
    int m_response;
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

    static void print_string( SocketClient * cli, const char *fmt, ... );
    static void print_args( SocketClient * cli, int argc, char ** argv );
    static void print_connect_app_list( char * msg, void * user_data );
    static void send_result( SocketClient * cli, int ret );
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
    void send_broadcast( int code, char * msg );
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

    syscmm_listener( void );
    virtual ~syscmm_listener( void ) {}

    class syscmm_normal_cmd : public FrameworkCommand
    {
    public:
        syscmm_normal_cmd( void );
        virtual ~syscmm_normal_cmd( void ) {}
        int runCommand( SocketClient *c, int argc, char ** argv );
    };

    class syscmm_debug_cmd : public FrameworkCommand
    {
    public:
        syscmm_debug_cmd( void );
        virtual ~syscmm_debug_cmd( void ) {}
        int runCommand( SocketClient *c, int argc, char ** argv );
    };
};
#else /* __cplusplus */
/**
 * function
 */
/**
 * @fn int SysCmmListenerStart( void )
 * @brief  Registration of a command is started.
 * @date   2015.05.28
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerStart( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerStart( void );

/**
 * @fn int SysCmmListenerNotifyActivation( unsigned char boot, unsigned char mode, unsigned long usec )
 * @brief  Notification to the upper layer. (Activation)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  boot[in] : Activation boot type.
 * @param  mode[in] : Activation mode type.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyActivation( unsigned char boot, unsigned char mode, unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyActivation( unsigned char boot, unsigned char mode, unsigned long usec );

/**
 * @fn int SysCmmListenerNotifyDeactivationRefresh( unsigned long usec )
 * @brief  Notification to the upper layer. (Deactivation:refresh)
 * @date   2018.09.03
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyDeactivationRefresh( unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyDeactivationRefresh( unsigned long usec );

/**
 * @fn int SysCmmListenerNotifyDeactivation( unsigned long usec )
 * @brief  Notification to the upper layer. (Deactivation)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyDeactivation( unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyDeactivation( unsigned long usec );

/**
 * @fn int SysCmmListenerNotifyCranking( unsigned long usec )
 * @brief  Notification to the upper layer. (Cranking)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyCranking( unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyCranking( unsigned long usec );

/**
 * @fn int SysCmmListenerNotifyStop_NotReady( void )
 * @brief  Notification to the upper layer. (Stop)
 * @date   2016.03.31
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyStop_NotReady( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyStop_NotReady( void );

/**
 * @fn int SysCmmListenerNotifyStop( unsigned long usec )
 * @brief  Notification to the upper layer. (Stop)
 * @date   2015.07.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyStop( unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyStop( unsigned long usec );

/**
 * @fn int SysCmmListenerNotifyAccSw( int sw, unsigned long usec )
 * @brief  Notification to the upper layer. (ACC switch)
 * @date   2015.11.25
 * @author Kenji Masuda
 * @param  sw[in] : Physical ACC state.
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyAccSw( int sw, unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyAccSw( int sw, unsigned long usec );

/**
 * @fn int SysCmmListenerNotifyWakeUp( unsigned long usec )
 * @brief  Notification to the upper layer. (WakeUp)
 * @date   2016.01.09
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyWakeUp( unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyWakeUp( unsigned long usec );

/**
 * @fn int SysCmmListenerNotifyBootInfomation( unsigned char rawBoot, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag, unsigned char rawBootSoC, unsigned char rawEootSoCErrNo, unsigned char rawVersionUpMode, unsigned long * pRawDebugInfo )
 * @brief  Boot information notification.
 * @date   2016.03.14
 * @author Kenji Masuda
 * @param  rawBoot[in] : Activation boot type. (Raw data from the "SYS".)
 * @param  rawModeAntiTheft[in] : Activation mode type. (In the case of Anti-Theft is true.)
 * @param  rawModeInlineDiag[in] : Activation mode type. (In the case of Inline-Diag is true.)
 * @param  rawBootSoC[in] : "SYS" is determined "SoC" Activation boot type.
 * @param  rawEootSoCErrNo[in] : Factors that "SYS" was not able to determine the "SoC" Activation boot type.
 * @param  rawVersionUpMode[in] : Version up mode.
 * @param  pRawDebugInfo[in] : Debug information for "SYS".
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyBootInfomation( unsigned char rawBoot, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag, unsigned char rawBootSoC, unsigned char rawEootSoCErrNo, unsigned char rawVersionUpMode, unsigned long * pRawDebugInfo ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyBootInfomation( unsigned char rawBoot, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag, unsigned char rawBootSoC, unsigned char rawEootSoCErrNo, unsigned char rawVersionUpMode, unsigned long * pRawDebugInfo );

/**
 * @fn int SysCmmListenerNotifyVersionUpModeChangeResponse( int isOk )
 * @brief  Version up mode change response.
 * @date   2016.03.23
 * @author Kenji Masuda
 * @param  isOk[in] : Version up mode change result. (In the case of success is true.)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyVersionUpModeChangeResponse( int isOk ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyVersionUpModeChangeResponse( int isOk );

/**
 * @fn int SysCmmListenerCompareBootInfomationVersionUpMode( unsigned char versionUpMode )
 * @brief  Compare the version up mode.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  versionUpMode[in] : Version up mode.
 * @return Non-zero if it does not match.
 */
#ifdef LINUX_TEST
static int SysCmmListenerCompareBootInfomationVersionUpMode( unsigned char versionUpMode ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerCompareBootInfomationVersionUpMode( unsigned char versionUpMode );

/**
 * @fn int SysCmmListenerCheckIsColdBoot( void )
 * @brief  Check if cold boot.
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  -
 * @return It's true in case of cold boot.
 */
#ifdef LINUX_TEST
static int SysCmmListenerCheckIsColdBoot( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerCheckIsColdBoot( void );

/**
 * @fn int SysCmmListenerNotifyOverCurrent( unsigned long usec )
 * @brief  Notification to the upper layer. (Over-current)
 * @date   2016.05.22
 * @author Kenji Masuda
 * @param  usec[in] : Time until timeout. (us)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyOverCurrent( unsigned long usec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyOverCurrent( unsigned long usec );

/**
 * @fn int SysCmmListenerNotifySystemClearResponce( unsigned char result, unsigned char type )
 * @brief  System clear response.
 * @date   2016.06.05
 * @author Kenji Masuda
 * @param  result[in] : System clear result.
 * @param  type[in] : System clear type.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifySystemClearResponce( unsigned char result, unsigned char type ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifySystemClearResponce( unsigned char result, unsigned char type );

/**
 * @fn int SysCmmListenerNotifyVerificationModeChangeRequest( unsigned char verificationModeType, unsigned char transitionType )
 * @brief  Verification mode change request.
 * @date   2016.06.05
 * @author Kenji Masuda
 * @param  verificationModeType[in] : Verification mode type.
 * @param  transitionType[in] : Transition type.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyVerificationModeChangeRequest( unsigned char verificationModeType, unsigned char transitionType ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyVerificationModeChangeRequest( unsigned char verificationModeType, unsigned char transitionType );

/**
 * @fn int SysCmmListenerNotifyBootStart( void )
 * @brief  Notification to the upper layer. (Boot up)
 * @date   2017.03.28
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyBootStart( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyBootStart( void );

/**
 * @fn int SysCmmListenerNotifyBootComplete( void )
 * @brief  Notification to the upper layer. (Boot complete)
 * @date   2017.03.28
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyBootComplete( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyBootComplete( void );

/**
 * @fn int SysCmmListenerNotifySceneChange( unsigned char scene )
 * @brief  Scene change notice.
 * @date   2018.08.27
 * @author Kenji Masuda
 * @param  scene[in] : Activation scene.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifySceneChange( unsigned char scene ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifySceneChange( unsigned char scene );

/**
 * @fn int SysCmmListenerNotifySceneChangeAndUpdateActivationModeType( unsigned char scene, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag )
 * @brief  Scene change notice and update activation mode type.
 * @date   2019.03.19
 * @author Kenji Masuda
 * @param  scene[in] : Activation scene.
 * @param  rawModeAntiTheft[in] : Activation mode type. (In the case of Anti-Theft is true.)
 * @param  rawModeInlineDiag[in] : Activation mode type. (In the case of Inline-Diag is true.)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifySceneChangeAndUpdateActivationModeType( unsigned char scene, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifySceneChangeAndUpdateActivationModeType( unsigned char scene, unsigned char rawModeAntiTheft, unsigned char rawModeInlineDiag );

/**
 * @fn int SysCmmListenerNotifyKeyoffTimer( unsigned short sec )
 * @brief  Key-off timer notice.
 * @date   2018.08.29
 * @author Kenji Masuda
 * @param  sec[in] : Elapsed time. (sec)
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyKeyoffTimer( unsigned short sec ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyKeyoffTimer( unsigned short sec );

/**
 * @fn int SysCmmListenerNotifyRefreshRequest( void )
 * @brief  Refresh request.
 * @date   2018.08.31
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyRefreshRequest( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyRefreshRequest( void );

/**
 * @fn int SysCmmListenerNotifySYSuCOMLogDumpResponse( int resultCode )
 * @brief  SYSuCOM log dump response.
 * @date   2018.09.10
 * @author Kenji Masuda
 * @param  resultCode[in] : Result code.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifySYSuCOMLogDumpResponse( int resultCode ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifySYSuCOMLogDumpResponse( int resultCode );

/**
 * @fn int SysCmmListenerNotifyCrash( void )
 * @brief  Notification to the upper layer. (Crash)
 * @date   2019.03.14
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmListenerNotifyCrash( void ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmListenerNotifyCrash( void );
#endif /* __cplusplus */

#endif /* H_SYSCMM_LISTENER */
/**
 * END OF FILE
 */
