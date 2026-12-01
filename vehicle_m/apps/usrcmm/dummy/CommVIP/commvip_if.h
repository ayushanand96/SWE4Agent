/*
 * commvip_if.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_COMMVIP_IF
#define H_COMMVIP_IF

/**
 * include
 */
#include <stdint.h>

/**
 * macro
 */
/**
 * @brief CommVIP command data maximum length.
 */
#define CMD_SIZE_CMDDATA_MAX (508)

/**
 * struct
 */
/**
 * @brief Structure for CommVIP command.
 */
typedef struct st_COMMVIP_IF_CMD_DATA
{
    uint8_t  category;
    uint8_t  opc;
    uint8_t  extend_opc;
    uint16_t d_length;
    uint8_t  data[CMD_SIZE_CMDDATA_MAX];
} COMMVIP_IF_CMD_DATA;

/**
 * typedef
 */
/**
 * @brief Type of callback function.
 */
typedef void (* PRX_CB_FNCT_PTR)( COMMVIP_IF_CMD_DATA * pmsg );

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @fn int CommVipOpen( PRX_CB_FNCT_PTR prx_cb_fnct )
 * @brief  Dummy function.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  prx_cb_fnct[in] : Dummy parameter.
 * @return Always 0.
 */
static
int CommVipOpen( PRX_CB_FNCT_PTR prx_cb_fnct )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) prx_cb_fnct;

    return 0;
}

/**
 * @fn int CommVipSend( COMMVIP_IF_CMD_DATA * pbuf )
 * @brief  Dummy function.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  pbuf[in] : Dummy parameter.
 * @return Always 0.
 */
static
int CommVipSend( COMMVIP_IF_CMD_DATA * pbuf )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pbuf;

    return 0;
}
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_COMMVIP_IF */
