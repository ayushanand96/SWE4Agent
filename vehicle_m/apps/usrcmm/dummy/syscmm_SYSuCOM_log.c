/*
 * syscmm_SYSuCOM_log.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_SYSUCOM_LOG
#define C_SYSCMM_SYSUCOM_LOG

/**
 * include
 */
#include <stddef.h>
#include "../src/syscmm_SYSuCOM_log.h"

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
int SysCmmSYSuCOMLog( unsigned long * pLogData )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pLogData;

    return 0;
}

/**
 * @fn int SysCmmSYSuCOMDiagCodes( unsigned char * dataFrame, size_t dl )
 * @brief  Write SYSuCOM diag codes.
 * @date   2018.08.24
 * @author Kenji Masuda
 * @param  dataFrame[in] : Data frame.
 * @param  dl[in] : Data frame length.
 * @return It's 0 in case of success.
 */
int SysCmmSYSuCOMDiagCodes( unsigned char * dataFrame, size_t dl )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) dataFrame;
    (void) dl;

    return 0;
}

/**
 * @fn void SysCmmSYSuCOMDiagCodesCtrlSuspend( void )
 * @brief  Suspend updating SYSuCOM related service diag data.
 * @date   2022.03.10
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmSYSuCOMDiagCodesCtrlSuspend( void )
{
    /****start****/

    return;
}

/**
 * @fn void SysCmmSYSuCOMDiagCodesCtrlResume( unsigned char * dataFrame, size_t dl )
 * @brief  Resume updating SYSuCOM related service diag data.
 * @date   2022.03.10
 * @author Kenji Masuda
 * @param  dataFrame[in] : Data frame.
 * @param  dl[in] : Data frame length.
 * @return -
 */
void SysCmmSYSuCOMDiagCodesCtrlResume( unsigned char * dataFrame, size_t dl )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) dataFrame;
    (void) dl;

    return;
}

#endif /* C_SYSCMM_SYSUCOM_LOG */
/**
 * END OF FILE
 */
