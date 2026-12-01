/**************************************************************************************************
 * PASA Confidentiality Notice:
 * This source code and information contained herewith may be legally privileged and confidential
 * Any dissemination, distribution or copy of this source code is strictly prohibited.
 *
 * Copyright (C) 2026, Panasonic Automotive Systems Company of America. All Rights Reserved.
 **************************************************************************************************/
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

int CommVipOpen(PRX_CB_FNCT_PTR prx_cb_fnct);
int CommVipSend(COMMVIP_IF_CMD_DATA * pbuf);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_COMMVIP_IF */
