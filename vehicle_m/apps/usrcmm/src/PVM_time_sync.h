/*
 * PVM_tyme_sync.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_PVM_TIME_SYNC
#define H_PVM_TIME_SYNC

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn void time_sync_to_PVM_ns_clock( const unsigned char * p_rtc )
 * @brief  Time Synchronization to PVM-ns_clock.
 * @date   2025.02.20
 * @author Kenji Masuda
 * @param  p_rtc[in] : VIP-RTC.
 * @return -
 */
void time_sync_to_PVM_ns_clock( const unsigned char * p_rtc );

#endif /* H_PVM_TIME_SYNC */
/**
 * END OF FILE
 */
