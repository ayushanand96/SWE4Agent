/*
 * syscmm_wakelock.h
 *
 * Copyright(c) 2021 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_WAKELOCK
#define H_SYSCMM_WAKELOCK

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmWakeLock( const char * name, int sw )
 * @brief  Wake lock control.
 * @date   2021.06.28
 * @author Kenji Masuda
 * @param  name[in] : Wake lock name.
 * @param  sw[in] : If true, get wake lock.
 * @return It's 0 in case of success.
 */
int SysCmmWakeLock( const char * name, int sw );

#endif /* H_SYSCMM_WAKELOCK */
/**
 * END OF FILE
 */
