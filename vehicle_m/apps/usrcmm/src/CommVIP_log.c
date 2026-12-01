/*
 * CommVIP_log.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_COMMVIP_LOG
#define C_COMMVIP_LOG

/**
 * include
 */
#include "syscmm_common.h"
#include "CommVIP_log.h"

/**
 * macro
 */
/**
 * @brief Log output.
 */
#define COMMVIP_LOG_PRINT(...)         SYSCMMD_LIB_DAEMON_DEBUG_PRINT(__VA_ARGS__)
#define COMMVIP_LOG_DUMP(...)          SYSCMMD_LIB_DAEMON_DEBUG_DUMP(__VA_ARGS__)
#ifdef LINUX_TEST
#define COMMVIP_LOG_ACCUMULATE(a, ...) printk(a "\n", ## __VA_ARGS__)
#else /* LINUX_TEST */
#define COMMVIP_LOG_ACCUMULATE(...)    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE(__VA_ARGS__)
#endif /* LINUX_TEST */
#define COMMVIP_LOG_ABORT(a)           SYSCMMD_ABORT(a)

/**
 * function
 */
/**
 * @fn int should_logging_extra_CommVIP( const char * msg, const char * msg2, const COMMVIP_IF_CMD_DATA * p_CommVIP_cmd, const int val )
 * @brief  Should be logged with logging_extra_CommVIP function?
 * @date   2024.07.24
 * @author Kenji Masuda
 * @param  msg[in] : Message.
 * @param  msg2[in] : Message.
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @param  val[in] : Value.
 * @return It's true in case of should be logged.
 */
static
int should_logging_extra_CommVIP( const char * msg, const char * msg2, const COMMVIP_IF_CMD_DATA * p_CommVIP_cmd, const int val )
{
    int should = 0;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) msg;
    (void) msg2;
    (void) p_CommVIP_cmd;
    (void) val;

#ifdef LINUX_TEST
    should = 1;
#endif /* LINUX_TEST */
    return should;
}

/**
 * @fn void logging_extra_CommVIP( const char * msg, const char * msg2, const COMMVIP_IF_CMD_DATA * p_CommVIP_cmd, const int val )
 * @brief  Log output CommVIP command.
 * @date   2024.07.24
 * @author Kenji Masuda
 * @param  msg[in] : Message.
 * @param  msg2[in] : Message.
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @param  val[in] : Value.
 * @return -
 */
static
void logging_extra_CommVIP( const char * msg, const char * msg2, const COMMVIP_IF_CMD_DATA * p_CommVIP_cmd, const int val )
{
    /****start****/

    /* Should be logged? */
    if ( !should_logging_extra_CommVIP(msg, msg2, p_CommVIP_cmd, val) )
    {   /* No. -> do nothing. */
        return;
    }

    if ( p_CommVIP_cmd != NULL )
    {
        COMMVIP_LOG_ACCUMULATE("CommVIP communication. (Command=0x%02x, 0x%02x, 0x%02x, %3d) (Result=%d) (%s)"
            , (unsigned int) p_CommVIP_cmd->category, (unsigned int) p_CommVIP_cmd->opc, (unsigned int) p_CommVIP_cmd->extend_opc
            , (unsigned int) p_CommVIP_cmd->d_length
            , val
            , ((msg2 != NULL) ? msg2 : "None")
        );
    }
    else
    {
        COMMVIP_LOG_ACCUMULATE("CommVIP communication. (Command=None) (Result=%d) (%s)"
            , val
            , ((msg2 != NULL) ? msg2 : "None")
        );
    }
    return;
}

/**
 * @fn void logging_CommVIP( const char * msg, const char * msg2, const COMMVIP_IF_CMD_DATA * p_CommVIP_cmd, const int val )
 * @brief  Log output CommVIP command.
 * @date   2024.07.24
 * @author Kenji Masuda
 * @param  msg[in] : Message.
 * @param  msg2[in] : Message.
 * @param  p_CommVIP_cmd[in] : CommVIP command.
 * @param  val[in] : Value.
 * @return -
 */
//static
void logging_CommVIP( const char * msg, const char * msg2, const COMMVIP_IF_CMD_DATA * p_CommVIP_cmd, const int val )
{
#define LOCAL_LOCK(a)                                      \
({                                                         \
    if ( pthread_mutex_lock((a)) )                         \
    {   /* Error. */                                       \
        COMMVIP_LOG_ABORT("logging_CommVIP lock failed."); \
    }                                                      \
    (0);                                                   \
})
#define LOCAL_UNLOCK(a)                                      \
({                                                           \
    if ( pthread_mutex_unlock((a)) )                         \
    {   /* Error. */                                         \
        COMMVIP_LOG_ABORT("logging_CommVIP unlock failed."); \
    }                                                        \
    (0);                                                     \
})
    static
    pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

    /****start****/

    LOCAL_LOCK(&lock); /* ## LOCK ## */

//    COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "******************************************************************************\n"
//        , (int) syscall(SYS_gettid), (int) getpid(), __func__);
//    COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s\n"
//        , (int) syscall(SYS_gettid), (int) getpid(), __func__
//        , (msg ? msg : "None")
//    );
    if ( p_CommVIP_cmd != NULL )
    {
        int is_valid_data = (0 < p_CommVIP_cmd->d_length) /* This is unsigned. */
            && (p_CommVIP_cmd->d_length <= sizeof(p_CommVIP_cmd->data)); /* Valid data? */

//        COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s : category=%u, opc=%u, extend_opc=%u, d_length=%u, data=(%s)\n"
//            , (int) syscall(SYS_gettid), (int) getpid(), __func__
//            , (msg2 ? msg2 : "None")
//            , (unsigned int) p_CommVIP_cmd->category, (unsigned int) p_CommVIP_cmd->opc, (unsigned int) p_CommVIP_cmd->extend_opc
//            , (unsigned int) p_CommVIP_cmd->d_length
//            , (is_valid_data ? "See below" : "None")
//        );
        COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s / %s / (%d) / Command=(category=0x%02x, opc=0x%02x, extend_opc=0x%02x, d_length=%u, data=(%s))\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__
            , ((msg2 != NULL) ? msg2 : "None")
            , ((msg != NULL) ? msg : "None")
            , val
            , (int) p_CommVIP_cmd->category, (int) p_CommVIP_cmd->opc, (int) p_CommVIP_cmd->extend_opc
            , (unsigned int) p_CommVIP_cmd->d_length
            , ((_Bool)is_valid_data ? "See below" : "None")
        );
        if ( is_valid_data ) { COMMVIP_LOG_DUMP(p_CommVIP_cmd->data, p_CommVIP_cmd->d_length); }
    }
    else
    {
//        COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s\n"
//            , (int) syscall(SYS_gettid), (int) getpid(), __func__
//            , (msg2 ? msg2 : "None")
//        );
        COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s / %s / (%d)\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__
            , ((msg2 != NULL) ? msg2 : "None")
            , ((msg != NULL) ? msg : "None")
            , val
        );
    }
//    COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "(%d)\n"
//        , (int) syscall(SYS_gettid), (int) getpid(), __func__
//        , val
//    );
//    COMMVIP_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "******************************************************************************\n"
//        , (int) syscall(SYS_gettid), (int) getpid(), __func__);

    LOCAL_UNLOCK(&lock); /* ## UNLOCK ## */

    logging_extra_CommVIP(msg, msg2, p_CommVIP_cmd, val);
    return;
#undef LOCAL_LOCK
#undef LOCAL_UNLOCK
}

#endif /* C_COMMVIP_LOG */
/**
 * END OF FILE
 */
