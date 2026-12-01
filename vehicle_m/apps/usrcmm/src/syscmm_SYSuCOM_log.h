/*
 * syscmm_SYSuCOM_log.h
 *
 * Copyright (C) 2016 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_SYSUCOM_LOG
#define H_SYSCMM_SYSUCOM_LOG

/**
 * function
 */
/**
 * @fn int SysCmmSYSuCOMLog( unsigned long * pLogData )
 * @brief  SYSuCOM log output.
 * @date   2016.11.28
 * @author Kenji Masuda
 * @param  pLogData[in] : Log data.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmSYSuCOMLog( unsigned long * pLogData ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmSYSuCOMLog( unsigned long * pLogData );

/**
 * @fn int SysCmmSYSuCOMDiagCodes( unsigned char * dataFrame, size_t dl )
 * @brief  Write SYSuCOM diag codes.
 * @date   2018.08.24
 * @author Kenji Masuda
 * @param  dataFrame[in] : Data frame.
 * @param  dl[in] : Data frame length.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
static int SysCmmSYSuCOMDiagCodes( unsigned char * dataFrame, size_t dl ) { return 0; }
static
#endif /* LINUX_TEST */
int SysCmmSYSuCOMDiagCodes( unsigned char * dataFrame, size_t dl );

/**
 * @fn void SysCmmSYSuCOMDiagCodesCtrlSuspend( void )
 * @brief  Suspend updating SYSuCOM related service diag data.
 * @date   2022.03.10
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
#ifdef LINUX_TEST
static void SysCmmSYSuCOMDiagCodesCtrlSuspend( void ) { return; }
static
#endif /* LINUX_TEST */
void SysCmmSYSuCOMDiagCodesCtrlSuspend( void );

/**
 * @fn void SysCmmSYSuCOMDiagCodesCtrlResume( unsigned char * dataFrame, size_t dl )
 * @brief  Resume updating SYSuCOM related service diag data.
 * @date   2022.03.10
 * @author Kenji Masuda
 * @param  dataFrame[in] : Data frame.
 * @param  dl[in] : Data frame length.
 * @return -
 */
#ifdef LINUX_TEST
static void SysCmmSYSuCOMDiagCodesCtrlResume( unsigned char * dataFrame, size_t dl ) { return; }
static
#endif /* LINUX_TEST */
void SysCmmSYSuCOMDiagCodesCtrlResume( unsigned char * dataFrame, size_t dl );

#endif /* H_SYSCMM_SYSUCOM_LOG */
/**
 * END OF FILE
 */
