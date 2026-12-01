/*
 * syscmm_SYSuCOM_log_dump.h
 *
 * Copyright(c) 2018 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_SYSUCOM_LOG_DUMP
#define H_SYSCMM_SYSUCOM_LOG_DUMP

/**
 * include
 */
#include "syscmm_common.h"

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
#ifdef LINUX_TEST
static int SysCmmSYSuCOMLogDump( SysCmmFrame * pFrame, SysCmmState state ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmSYSuCOMLogDump( SysCmmFrame * pFrame, SysCmmState state );

/**
 * @fn void SysCmmSYSuCOMLogDumpReset( void )
 * @brief  SYSuCOM log dump reset. (Be sure to call from the receive thread)
 * @date   2018.09.18
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
#ifdef LINUX_TEST
static void SysCmmSYSuCOMLogDumpReset( void ) { return; }
static
#endif /* LINUX_TEST */
void SysCmmSYSuCOMLogDumpReset( void );

#endif /* H_SYSCMM_SYSUCOM_LOG_DUMP */
/**
 * END OF FILE
 */
