/*
 * handle_pseudo_data_frame.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_HANDLE_PSEUDO_DATA_FRAME
#define C_HANDLE_PSEUDO_DATA_FRAME

/**
 * include
 */
#include <syscmm_pseudo_data_frame_format.h>
#include <commvip_if.h>

#include "emulate_common.h"
#include "emulate_SYSuCOM.h"

#include "handle_pseudo_data_frame.h"

#include "CommVIP_log.h"

#include "VIP_RTC.h"

#include "PVM_time_sync.h"

/**
 * function
 */
/**
 * @fn void cb_from_CommVIP1( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
 * @brief  Callback function from CommVIP.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @return -
 */
static
void cb_from_CommVIP1( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
{
    PseudoDataFrame pseudo_data_frame = { 0, }; /* Pseudo data frame. */

    /****start****/
    logging_callback_from_CommVIP(p_CommVIP_cmd);
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "p_CommVIP_cmd=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , p_CommVIP_cmd
    );

    /* Make pseudo data frame (CommVIP). */
    if ( (p_CommVIP_cmd != NULL) && (p_CommVIP_cmd->d_length <= sizeof(p_CommVIP_cmd->data))
        && (!(_Bool)MakePseudoDataFrame_CommVIP(&pseudo_data_frame, p_CommVIP_cmd->category
            , p_CommVIP_cmd->opc, p_CommVIP_cmd->extend_opc, p_CommVIP_cmd->d_length, p_CommVIP_cmd->data))
    )
    {   /* Success. */
        /* # Note : SYSuCOM transfer frame of SYSCMM_FT_STATUS is treated as pseudo frame. */
        /* Send back pseudo frame. */
        if ( (_Bool)emulate_SYSuCOM_send_back(SYSCMM_FT_STATUS
            , sizeof(pseudo_data_frame), (const unsigned char *) &pseudo_data_frame)
        )
        {   /* Error. */
            EMULATE_DEVICE_ERROR("Callback from CommVIP failure. (Could not send back received CommVIP command)");
        }
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Callback from CommVIP failure. (Invalid received CommVIP command)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
    );
    return;
}

/**
 * @fn void cb_from_CommVIP2( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
 * @brief  Callback function from CommVIP.
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @return -
 */
static
void cb_from_CommVIP2( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
{
    PseudoDataFrame pseudo_data_frame_array[PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM_MAX] = { { 0, }, }; /* Pseudo data frame array. */
    unsigned int    num                                                                   = 0U; /* Number of parts. */

    /****start****/
    logging_callback_from_CommVIP(p_CommVIP_cmd);
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "p_CommVIP_cmd=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , p_CommVIP_cmd
    );

    /* Make pseudo data frame (CommVIP-Long-Part) array. */
    if ( (p_CommVIP_cmd != NULL) && (p_CommVIP_cmd->d_length <= sizeof(p_CommVIP_cmd->data))
        && ((num = MakePseudoDataFrame_CommVIPLong_Part(pseudo_data_frame_array
            , p_CommVIP_cmd->category, p_CommVIP_cmd->opc, p_CommVIP_cmd->extend_opc, p_CommVIP_cmd->d_length, p_CommVIP_cmd->data
            )
        ) > 0U)
    )
    {   /* Success. */
        unsigned int i = 0U;
        for ( ; i < num; i++ )
        {
            /* # Note : SYSuCOM transfer frame of SYSCMM_FT_STATUS is treated as pseudo frame. */
            /* Send back pseudo frame. */
            if ( (_Bool)emulate_SYSuCOM_send_back(SYSCMM_FT_STATUS
                , sizeof(pseudo_data_frame_array[i]), (const unsigned char *) &pseudo_data_frame_array[i])
            )
            {   /* Error. */
                EMULATE_DEVICE_ERROR("Callback from CommVIP failure. (Could not send back received CommVIP command) (Long data)");
                break;
            }
        }
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Callback from CommVIP failure. (Invalid received CommVIP command) (Long data)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
    );
    return;
}

/**
 * @fn void sp_handle_cb_from_CommVIP_time_notice( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
 * @brief  Special handling for callback from CommVIP. (Time notice)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @return -
 */
static
void sp_handle_cb_from_CommVIP_time_notice( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
{
    long long t = 0LL;

    /****start****/
    logging_callback_from_CommVIP(p_CommVIP_cmd);
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "p_CommVIP_cmd=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , p_CommVIP_cmd
    );

    /* Check CommVIP command. */
    if ( (p_CommVIP_cmd != NULL) && (p_CommVIP_cmd->d_length == 8) ) /* This is unsigned. */
    {   /* OK. */
        /* Convert VIP-RTC to time. */
        if ( (t = rtc2time(p_CommVIP_cmd->data)) >= 0LL )
        {   /* Success. -> Make SYSCMM_CMDTYP_ANDROID_TIME_NOTICE data frame. */
            unsigned char df[5] = { 0, };
            df[0] = SYSCMM_CMDTYP_ANDROID_TIME_NOTICE;
            (void) memcpy(&df[1], (unsigned char *) &t, 4);

            /* Send back SYSCMM_CMDTYP_ANDROID_TIME_NOTICE frame. */
            if ( (_Bool)emulate_SYSuCOM_send_back(SYSCMM_FT_MASTER_ANDROID, sizeof(df), df) )
            {   /* Error. */
                EMULATE_DEVICE_ERROR("Callback from CommVIP failure. (Could not send back received CommVIP command) (Time notice)");
            }
        }
        else
        {   /* This VIP-RTC cannot be processed. */
            EMULATE_DEVICE_PRINT_HI("[D]" DEBUG_PRINT_TITLE_FORMAT "VIP-RTC:[0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,0x%02x,0x%02x] cannot be set to time.\n"
                , (int) syscall(SYS_gettid), (int) getpid(), __func__
                , p_CommVIP_cmd->data[0], p_CommVIP_cmd->data[1], p_CommVIP_cmd->data[2], p_CommVIP_cmd->data[3]
                , p_CommVIP_cmd->data[4], p_CommVIP_cmd->data[5], p_CommVIP_cmd->data[6], p_CommVIP_cmd->data[7]
            );
        }
    }
    else
    {   /* NG. */
        EMULATE_DEVICE_ERROR("Callback from CommVIP failure. (Invalid received CommVIP command) (Time notice)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
    );
    return;
}

/**
 * @fn int sp_handle_cb_from_CommVIP( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
 * @brief  Special handling for callback from CommVIP.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @return It's true in case of handled.
 */
static
int sp_handle_cb_from_CommVIP( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
{
    /****start****/

    /* Arguments is checked. */
    if ( p_CommVIP_cmd == NULL )
    {   /* Invalid arguments. */
        return 0; /* Did not handle. */
    }

    /* Special handling for callback from CommVIP? */
    if ( 0 ) {}
    else if ( (p_CommVIP_cmd->category == 0x00) && (p_CommVIP_cmd->opc == 0x0D) && (p_CommVIP_cmd->extend_opc == 0x00) ) /* This is unsigned. */
    {   /* Time notice. */
        sp_handle_cb_from_CommVIP_time_notice(p_CommVIP_cmd);
        return 1; /* Handled. */
    }
    else { /* Do nothing. */ }

    /* Did not handle. */
    return 0;
}

/**
 * @fn void cb_from_CommVIP( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
 * @brief  Callback function from CommVIP.
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @return -
 */
static
void cb_from_CommVIP( COMMVIP_IF_CMD_DATA * p_CommVIP_cmd )
{
    unsigned int length = (p_CommVIP_cmd != NULL) ? p_CommVIP_cmd->d_length : 0U;

    /****start****/

    /*
     * CONFIG_LEGACY_VIP_TIME_ROUTING
     *
     * When this macro is NOT defined (the default for GVM builds), the VIP
     * GET_REQUEST special-handling path below is compiled out.  This is the
     * correct behaviour for the GVM platform: time GET_REQUESTs that originate
     * from the VIP must be forwarded to, and answered by, the GVM Time
     * Component (running as a dedicated NS_Application service).  Allowing
     * usrcmm to intercept and reply to those requests here would bypass the
     * GVM Time Component entirely, resulting in stale or incorrect time data
     * being returned to the VIP.
     *
     * Define CONFIG_LEGACY_VIP_TIME_ROUTING only on platforms where usrcmm is
     * the authoritative time handler and the GVM Time Component is not present
     * (e.g., legacy VIP-only builds without a separate GVM time service).
     */
#ifdef CONFIG_LEGACY_VIP_TIME_ROUTING
    /* Special handling for callback from CommVIP. */
    if ( sp_handle_cb_from_CommVIP(p_CommVIP_cmd) )
    {   /* If special handling was performed, This function ends here. */
        return;
    }
#endif /* CONFIG_LEGACY_VIP_TIME_ROUTING */

    if ( LONG_DATA_MUST_BE_USED(length) )
    {
        cb_from_CommVIP2(p_CommVIP_cmd);
    }
    else
    {
        cb_from_CommVIP1(p_CommVIP_cmd);
    }
    return;
}

/**
 * @fn int handle_pseudo_data_frame_CommVIP( const PseudoDataFrame * p_pseudo_data_frame )
 * @brief  Handling pseudo data frame (CommVIP).
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p_pseudo_data_frame[in] : Pseudo data frame (CommVIP).
 * @return It's 0 in case of success.
 */
static
int handle_pseudo_data_frame_CommVIP( const PseudoDataFrame * p_pseudo_data_frame )
{
    COMMVIP_IF_CMD_DATA CommVIP_cmd = { 0, };

    int ret = -1;

    /****start****/

    /* Make CommVIP command. */
    if ( !(_Bool)AnalysisPseudoDataFrame_CommVIP(p_pseudo_data_frame
        , CommVIP_cmd.category, CommVIP_cmd.opc, CommVIP_cmd.extend_opc, CommVIP_cmd.d_length, CommVIP_cmd.data, sizeof(CommVIP_cmd.data))
    )
    {   /* Success. -> Send to CommVIP. */
        if ( !(_Bool)wrap_CommVipSend(&CommVIP_cmd) )
        {   /* Success. */
            ret = 0;
        }
        else
        {   /* Error. */
            EMULATE_DEVICE_ERROR("Handling pseudo data frame (CommVIP) failure. (Could not send to CommVIP)");
        }
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Handling pseudo data frame (CommVIP) failure. (Could not make CommVIP command)");
    }
    return ret;
}

/**
 * @fn int handle_pseudo_data_frame_CommVIPLong( const PseudoDataFrame_CommVIPLong * p_pseudo_data_frame )
 * @brief  Handling pseudo data frame (CommVIP-Long).
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p_pseudo_data_frame[in] : Pseudo data frame (CommVIP-Long).
 * @return It's 0 in case of success.
 */
static
int handle_pseudo_data_frame_CommVIPLong( const PseudoDataFrame_CommVIPLong * p_pseudo_data_frame )
{
    COMMVIP_IF_CMD_DATA CommVIP_cmd = { 0, };

    int ret = -1;

    /****start****/

    /* Make CommVIP command. */
    if ( !(_Bool)AnalysisPseudoDataFrame_CommVIPLong(p_pseudo_data_frame
        , CommVIP_cmd.category, CommVIP_cmd.opc, CommVIP_cmd.extend_opc, CommVIP_cmd.d_length, CommVIP_cmd.data, sizeof(CommVIP_cmd.data))
    )
    {   /* Success. -> Send to CommVIP. */
        if ( !(_Bool)wrap_CommVipSend(&CommVIP_cmd) )
        {   /* Success. */
            ret = 0;
        }
        else
        {   /* Error. */
            EMULATE_DEVICE_ERROR("Handling pseudo data frame (CommVIP-Long) failure. (Could not send to CommVIP)");
        }
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Handling pseudo data frame (CommVIP-Long) failure. (Could not make CommVIP command)");
    }
    return ret;
}

/**
 * @fn int handle_pseudo_data_frame_CommVIPLong_Part( const PseudoDataFrame * p_pseudo_data_frame )
 * @brief  Handling pseudo data frame (CommVIP-Long-Part).
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p_pseudo_data_frame[in] : Pseudo data frame (CommVIP-Long-Part).
 * @return It's 0 in case of success.
 */
static
int handle_pseudo_data_frame_CommVIPLong_Part( const PseudoDataFrame * p_pseudo_data_frame )
{
    static
    PseudoDataFrame_CommVIPLong pseudo_data_frame_CommVIPLong_tmp[4] = { 0, }; /* Pseudo data frame (CommVIP-Long) temporary. */

    PseudoDataFrame_CommVIPLong * p_pseudo_data_frame_CommVIPLong = NULL; /* Pseudo data frame (CommVIP-Long). */

    int ret = -1;

    /****start****/

    /* Get pseudo data frame (CommVIP-Long). */
    if ( ((p_pseudo_data_frame_CommVIPLong = ChoosePseudoDataFrame_CommVIPLong(pseudo_data_frame_CommVIPLong_tmp
            , sizeof(pseudo_data_frame_CommVIPLong_tmp) / sizeof(pseudo_data_frame_CommVIPLong_tmp[0])
            , p_pseudo_data_frame
            )
        ) != NULL)
    )
    {   /* Success. -> Make pseudo data frame (CommVIP-Long). */
        int incomplete = MakePseudoDataFrame_CommVIPLong(p_pseudo_data_frame_CommVIPLong, p_pseudo_data_frame);
        if ( incomplete < 0 )
        {   /* Error. */
            EMULATE_DEVICE_ERROR("Handling pseudo data frame (CommVIP-Long-Part) failure. (Could not make pseudo data frame (CommVIP-Long))");
        }
        else
        {   /* Success. */
            if ( (_Bool)incomplete )
            {   /* Still incomplete. */
                ret = 0;
            }
            else
            {   /* Completed. -> Handling pseudo data frame (CommVIP-Long). */
                ret = handle_pseudo_data_frame_CommVIPLong(p_pseudo_data_frame_CommVIPLong);

                /* Clear pseudo data frame (CommVIP-Long). */
                (void) memset(p_pseudo_data_frame_CommVIPLong, 0x00, sizeof(*p_pseudo_data_frame_CommVIPLong));
            }
        }
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Handling pseudo data frame (CommVIP-Long-Part) failure. (Pseudo data frame (CommVIP-Long) is not available)");
    }
    return ret;
}

/**
 * @fn int handle_pseudo_data_frame( size_t dl, unsigned char * df )
 * @brief  Handling pseudo data frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int handle_pseudo_data_frame( size_t dl, unsigned char * df )
{
    static
    int (* const (func_tbl[PSEUDO_DATA_FRAME_TYPE_NUM]))( const PseudoDataFrame * p_pseudo_data_frame ) = /* Handler function table. */
    {
        NULL, /* Unknown. */
        handle_pseudo_data_frame_CommVIP, /* CommVIP. */
        handle_pseudo_data_frame_CommVIPLong_Part, /* CommVIP-Long-Part. */
/* ## Please change here when editing pseudo data frame type. */
    };

    PseudoDataFrameType pseudo_data_frame_type = PSEUDO_DATA_FRAME_TYPE_UNKNOWN; /* Pseudo data frame type. */
    PseudoDataFrame     pseudo_data_frame      = { 0, }; /* Pseudo data frame. */

    int ret = -1;

    /****start****/
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "dl=%zu, df=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , dl, df
    );

    /* Get pseudo data frame. */
    if ( (pseudo_data_frame_type = GetPseudoDataFrame(&pseudo_data_frame, dl, df)) != PSEUDO_DATA_FRAME_TYPE_UNKNOWN )
    {   /* Success. -> Handling pseudo data frame. */
        int (* const (func))( const PseudoDataFrame * p_pseudo_data_frame ) = func_tbl[pseudo_data_frame_type];
        if ( func != NULL ) { ret = func(&pseudo_data_frame); }

        EMULATE_DEVICE_PRINT_LO("[D]" DEBUG_PRINT_TITLE_FORMAT "Handled pseudo data frame. (%s Result:%d)\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__
            , PseudoDataFrameTypeString(pseudo_data_frame_type), ret
        );
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Handling pseudo data frame failure. (Invalid pseudo data frame)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ret
    );
    return ret;
}

/**
 * @fn int handle_SYSCMM_CMDTYP_SYSUCOM_BOOT_START_data_frame( size_t dl, unsigned char * df )
 * @brief  Handling SYSCMM_CMDTYP_SYSUCOM_BOOT_START data frame.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int handle_SYSCMM_CMDTYP_SYSUCOM_BOOT_START_data_frame( size_t dl, unsigned char * df )
{
    COMMVIP_IF_CMD_DATA CommVIP_cmd = { .category = 0x00, .opc = 0x0C, .extend_opc = 0x00, .d_length = 1, };

    int ret = -1;

    /****start****/
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "dl=%zu, df=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , dl, df
    );

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) dl;
    (void) df;

    /* Send to CommVIP. */
    if ( !(_Bool)wrap_CommVipSend(&CommVIP_cmd) )
    {   /* Success. */
        ret = 0;
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Handling SYSCMM_CMDTYP_SYSUCOM_BOOT_START data frame failure. (Could not send to CommVIP)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ret
    );
    return ret;
}

/**
 * @fn int heartbeat( void )
 * @brief  Heart beat.
 * @date   2025.05.12
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static
int heartbeat( void )
{
    COMMVIP_IF_CMD_DATA CommVIP_cmd = { .category = 0x00, .opc = 0xF1, .extend_opc = 0x00, .d_length = 1, };

    int ret = -1;

    /****start****/

    /* Send to CommVIP. */
    if ( !(_Bool)wrap_CommVipSend(&CommVIP_cmd) )
    {   /* Success. */
        ret = 0;
    }

    return ret;
}

/**
 * @fn int handle_SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE_data_frame( size_t dl, unsigned char * df )
 * @brief  Handling SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int handle_SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE_data_frame( size_t dl, unsigned char * df )
{
    COMMVIP_IF_CMD_DATA CommVIP_cmd = { .category = 0x00, .opc = 0x0E, .extend_opc = 0x00, .d_length = 8, };

    unsigned char time_src = 0; /* Time notification source. (0:None, 1:SYSuCOM, 2:SoC) */

    long long t = 0LL; /* Time. */

    int ret = -1;

    /****start****/
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "dl=%zu, df=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , dl, df
    );

    /* Check SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame. */
    if ( (df != NULL) && (dl == 6) ) /* This is unsigned. */
    {   /* OK. */
        /* Get time notification source from SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame. */
        time_src = df[1];

        /* Get time from SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame. */
        (void) memcpy((unsigned char *) &t, &df[2], 4);

        /* Convert time to VIP-RTC. */
        /* # Note : Regardless of time notification source type, it will be synchronized with the system time. (Other than not synchronized) */
        if ( (time_src > 0) && !(_Bool)time2rtc(t, CommVIP_cmd.data) /* This is unsigned. */
        )
        {   /* Success. -> Send to CommVIP. */
            /* # Note : Use CommVIP command before calling CommVipSend. (CommVIP command may change in CommVipSend) */
            time_sync_to_PVM_ns_clock((const unsigned char *) &CommVIP_cmd.data); /* Time Synchronization to PVM-ns_clock. */
            if ( !(_Bool)wrap_CommVipSend(&CommVIP_cmd) )
            {   /* Success. -> Heart beat. */
/* # Note : Heart beat is performed unconditionally. */
//                if ( !heartbeat() )
//                {   /* Success. */
                    ret = 0;
//                }
//                else
//                {   /* Error. */
//                    EMULATE_DEVICE_ERROR("Handling SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame failure. (Heart failure)");
//                }
            }
            else
            {   /* Error. */
                EMULATE_DEVICE_ERROR("Handling SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame failure. (Could not send to CommVIP)");
            }
        }
        else
        {   /* This time cannot be processed. */
            EMULATE_DEVICE_PRINT_HI("[D]" DEBUG_PRINT_TITLE_FORMAT "UTC:[%lld(%d)] cannot be set to VIP-RTC.\n"
                , (int) syscall(SYS_gettid), (int) getpid(), __func__
                , t
                , (int) time_src
            );

            /* Successful. */
            ret = 0;
        }

        /* # Note : Heart beat is performed unconditionally. */
        /* Heart beat. */
        if ( 0 != heartbeat() )
        {   /* Error. */
            ret = -1; /* The return value is error. */
            EMULATE_DEVICE_ERROR("Handling SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame failure. (Heart failure)");
        }
    }
    else
    {   /* NG. */
        EMULATE_DEVICE_ERROR("Handling SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame failure. (Could not make CommVIP command)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ret
    );
    return ret;
}

/**
 * @fn int start_handle_pseudo_data_frame( void )
 * @brief  Start handling pseudo data frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int start_handle_pseudo_data_frame( void )
{
    int ret = -1;

    /****start****/
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
    );

    /* Open CommVIP. */
    if ( !(_Bool)wrap_CommVipOpen(cb_from_CommVIP) )
    {   /* Success. */
        ret = 0;
    }
    else
    {   /* Error. */
        EMULATE_DEVICE_ERROR("Start handling pseudo data frame failure. (Could not open CommVIP)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ret
    );
    return ret;
}

#endif /* C_HANDLE_PSEUDO_DATA_FRAME */
/**
 * END OF FILE
 */
