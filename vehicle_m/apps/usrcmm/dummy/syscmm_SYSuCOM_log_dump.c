/*
 * syscmm_SYSuCOM_log_dump.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_SYSUCOM_LOG_DUMP
#define C_SYSCMM_SYSUCOM_LOG_DUMP

/**
 * include
 */
#include "../src/syscmm_SYSuCOM_log_dump.h"

/**
 * function
 */
/**
 * @fn int SysCmmSYSuCOMLogDump( SysCmmFrame * pFrame, SysCmmState state )
 * @brief  SYSuCOM log dump. (Be sure to call from the receive thread)
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  pFrame[in/out] : Transfer frame.
 * @param  state[in] : System state.
 * @return It's 0 in case of success.
 */
int SysCmmSYSuCOMLogDump( SysCmmFrame * pFrame, SysCmmState state )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pFrame;
    (void) state;

    return 0;
}

/**
 * @fn void SysCmmSYSuCOMLogDumpReset( void )
 * @brief  SYSuCOM log dump reset. (Be sure to call from the receive thread)
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmSYSuCOMLogDumpReset( void )
{
    /****start****/

    return;
}

#endif /* C_SYSCMM_SYSUCOM_LOG_DUMP */
/**
 * END OF FILE
 */
