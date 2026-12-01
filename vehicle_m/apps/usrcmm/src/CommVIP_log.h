/*
 * CommVIP_log.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_COMMVIP_LOG
#define H_COMMVIP_LOG

/**
 * include
 */
#include <stdint.h>
#include <commvip_if.h>

/**
 * macro
 */
/**
 * @brief Enable log output CommVIP command.
 */
#define LOGGING_COMMVIP_ENABLE

/**
 * @brief Call CommVipOpen function and log output.
 */
#ifdef LOGGING_COMMVIP_ENABLE
#define wrap_CommVipOpen(a)       \
({                                \
    int __ret = CommVipOpen((a)); \
    logging_CommVIP(__func__      \
        , "Start"                 \
        , NULL                    \
        , __ret                   \
    );                            \
    (__ret);                      \
})
#else /* LOGGING_COMMVIP_ENABLE */
#define wrap_CommVipOpen(...) CommVipOpen(__VA_ARGS__)
#endif /* LOGGING_COMMVIP_ENABLE */

/**
 * @brief Call CommVipSend function and log output.
 */
#ifdef LOGGING_COMMVIP_ENABLE
#define wrap_CommVipSend(a)       \
({                                \
    int __ret = CommVipSend((a)); \
    logging_CommVIP(__func__      \
        , "Send"                  \
        , (a)                     \
        , __ret                   \
    );                            \
    (__ret);                      \
})
#else /* LOGGING_COMMVIP_ENABLE */
#define wrap_CommVipSend(...) CommVipSend(__VA_ARGS__)
#endif /* LOGGING_COMMVIP_ENABLE */

/**
 * @brief Log output CommVIP command as they are received.
 */
#ifdef LOGGING_COMMVIP_ENABLE
#define logging_callback_from_CommVIP(a) logging_CommVIP(__func__, "Receive", (a), 0)
#else /* LOGGING_COMMVIP_ENABLE */
#define logging_callback_from_CommVIP(...) ((void) (0))
#endif /* LOGGING_COMMVIP_ENABLE */

/**
 * function
 */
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
void logging_CommVIP( const char * msg, const char * msg2, const COMMVIP_IF_CMD_DATA * p_CommVIP_cmd, const int val );

#endif /* H_COMMVIP_LOG */
/**
 * END OF FILE
 */
