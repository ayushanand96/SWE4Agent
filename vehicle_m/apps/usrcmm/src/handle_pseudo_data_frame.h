/*
 * handle_pseudo_data_frame.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_HANDLE_PSEUDO_DATA_FRAME
#define H_HANDLE_PSEUDO_DATA_FRAME

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int handle_pseudo_data_frame( size_t dl, unsigned char * df )
 * @brief  Handling pseudo data frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int handle_pseudo_data_frame( size_t dl, unsigned char * df );

/**
 * @fn int handle_SYSCMM_CMDTYP_SYSUCOM_BOOT_START_data_frame( size_t dl, unsigned char * df )
 * @brief  Handling SYSCMM_CMDTYP_SYSUCOM_BOOT_START data frame.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int handle_SYSCMM_CMDTYP_SYSUCOM_BOOT_START_data_frame( size_t dl, unsigned char * df );

/**
 * @fn int handle_SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE_data_frame( size_t dl, unsigned char * df )
 * @brief  Handling SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int handle_SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE_data_frame( size_t dl, unsigned char * df );

/**
 * @fn int start_handle_pseudo_data_frame( void )
 * @brief  Start handling pseudo data frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int start_handle_pseudo_data_frame( void );

#endif /* H_HANDLE_PSEUDO_DATA_FRAME */
/**
 * END OF FILE
 */
