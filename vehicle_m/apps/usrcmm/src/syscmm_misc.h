/*
 * syscmm_misc.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_MISC
#define H_SYSCMM_MISC

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn void SysCmmSupportXOShutdown( void )
 * @brief  Processing for XO shutdown.
 * @date   2015.12.10
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmSupportXOShutdown( void );

/**
 * @fn void SysCmmSupportXOShutdownReturn( void )
 * @brief  Processing for XO shutdown return.
 * @date   2015.12.10
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmSupportXOShutdownReturn( void );

/**
 * @fn void SysCmmSupportWakeLock( void )
 * @brief  Get Wake lock.
 * @date   2015.12.15
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmSupportWakeLock( void );

/**
 * @fn void SysCmmSupportUSBDebugPort( int no )
 * @brief  Start USB debug port.
 * @date   2018.06.19
 * @author Kenji Masuda
 * @param  no[in] : USB debug port number.
 * @return -
 */
void SysCmmSupportUSBDebugPort( int no );

#endif /* H_SYSCMM_MISC */
/**
 * END OF FILE
 */
