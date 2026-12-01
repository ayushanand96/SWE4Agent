/*
 * syscmm_SYSuCOM_log.c
 *
 * Copyright (C) 2016 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_SYSUCOM_LOG
#define C_SYSCMM_SYSUCOM_LOG

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define LOG_TAG "SYSuCOM"
#include <log/log.h>
#include "syscmm_SYSuCOM_log.h"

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
    unsigned long logDataTmp[18]; /* Log data temporary. */

    /****start****/

    /* An argument is checked. */
    if ( pLogData == NULL ) { return -1; }  /* error */

    /* Copy to temporary. (SIGBUS measures) */
    memcpy(logDataTmp, pLogData, sizeof(logDataTmp));
    pLogData = logDataTmp;

    /* SYSuCOM log output. */
    ALOGD("{"
          "%08x %08x %08x %08x" /*  0 ~  3 */
          " "
          "%08x %08x %08x %08x" /*  4 ~  7 */
          " "
          "%08x %08x %08x %08x" /*  8 ~ 11 */
          " "
          "%08x %08x %08x %08x" /* 12 ~ 15 */
          " "
          "%08x %08x"           /* 16 ~ 17 */
          "}"
        , (int) pLogData[0],  (int) pLogData[1],  (int) pLogData[2],  (int) pLogData[3]  /*  0 ~  3 */
        , (int) pLogData[4],  (int) pLogData[5],  (int) pLogData[6],  (int) pLogData[7]  /*  4 ~  7 */
        , (int) pLogData[8],  (int) pLogData[9],  (int) pLogData[10], (int) pLogData[11] /*  8 ~ 11 */
        , (int) pLogData[12], (int) pLogData[13], (int) pLogData[14], (int) pLogData[15] /* 12 ~ 15 */
        , (int) pLogData[16], (int) pLogData[17]                                         /* 16 ~ 17 */
    );
    return 0;
}

/**
 * @fn void SysCmmSYSuCOMDiagCodesImpl( unsigned char * dataFrame, size_t dl )
 * @brief  Write SYSuCOM diag codes.
 * @date   2022.03.10
 * @author Kenji Masuda
 * @param  dataFrame[in] : Data frame.
 * @param  dl[in] : Data frame length.
 * @return -
 */
#include <pthread.h>
#include <diag_codes/sys_diag_codeslib.h>
#include <syslogh/sysloghlib.h>
#define SysCmmSYSuCOMDiagCodesDebugLog(...)                   \
({                                                            \
    sysloghlib_write(SYSLOGH_SYSCMM_HISTORY, 0, __VA_ARGS__); \
    (0);                                                      \
})
static
pthread_mutex_t SysCmmSYSuCOMDiagCodesLock = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() ((void) pthread_mutex_lock(&SysCmmSYSuCOMDiagCodesLock))
#define UNLOCK() ((void) pthread_mutex_unlock(&SysCmmSYSuCOMDiagCodesLock))
static
unsigned short currentSYSuCOMBootCount = ((unsigned short) 0); /* Current SYSuCOM boot count. */
static
void SysCmmSYSuCOMDiagCodesImpl( unsigned char * dataFrame, size_t dl )
{
    int ret = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) ret;

    LOCK(); /* ## LOCK ## */

    if ( (dataFrame != NULL) && (dl > ((size_t) 0)) )
    {   /* Write SYSuCOM diag codes. */
        if ( !sys_diag_codeslib_write(&dataFrame[1], (unsigned short) (dl - ((size_t) 1)), currentSYSuCOMBootCount) ) { ret = 0; } /* success */
    }

//    SysCmmSYSuCOMDiagCodesDebugLog("SYSuCOM diag codes was notified. (Write : WriteSize=%zu BootCount=%d Result=%d)", dl, (int) currentSYSuCOMBootCount, ret);
    UNLOCK(); /* ## UNLOCK ## */
    return;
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

    /* Write SYSuCOM diag codes. */
    SysCmmSYSuCOMDiagCodesImpl(dataFrame, dl);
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
    int ret = 0;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) ret;

    LOCK(); /* ## LOCK ## */

    /* Set 0 to current SYSuCOM boot count. */
    currentSYSuCOMBootCount = 0;

//    SysCmmSYSuCOMDiagCodesDebugLog("SYSuCOM diag codes was notified. (Suspend flow to service diag : Result=%d)", ret);
    UNLOCK(); /* ## UNLOCK ## */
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
    unsigned short SYSuCOMbootCount = ((unsigned short) 0); /* SYSuCOM boot count. */
    int            ret              = -1;

    /****start****/
    LOCK(); /* ## LOCK ## */

    if ( (dataFrame != NULL) && (dl >= ((size_t) 0x1B)) )
    {   /* Get SYSuCOM boot count. */
        (void) memcpy(&SYSuCOMbootCount, &dataFrame[0x17], sizeof(SYSuCOMbootCount));
    }

    /* Set current SYSuCOM boot count. */
    currentSYSuCOMBootCount = SYSuCOMbootCount;

    /* Recovery all SYSuCOM related service diag data. */
    if ( !sys_diag_codeslib_recovery() ) { ret = 0; } /* success */

//    SysCmmSYSuCOMDiagCodesDebugLog("SYSuCOM diag codes was notified. (Resume flow to service diag : BootCount=%d Result=%d)", (int) SYSuCOMbootCount, ret);
    SysCmmSYSuCOMDiagCodesDebugLog("SYSuCOM boot count Update. (%d)", (int) SYSuCOMbootCount);
    UNLOCK(); /* ## UNLOCK ## */
    return;
}

#endif /* C_SYSCMM_SYSUCOM_LOG */
/**
 * END OF FILE
 */
