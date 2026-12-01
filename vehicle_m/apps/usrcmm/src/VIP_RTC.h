/*
 * VIP_RTC.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_VIP_RTC
#define H_VIP_RTC

/**
 * function
 */
/**
 * @fn int time2rtc( long long t, unsigned char * p_rtc )
 * @brief  Convert time to VIP-RTC.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  t[in] : Time.
 * @param  p_rtc[out] : VIP-RTC.
 * @return It's 0 in case of success.
 */
int time2rtc( long long t, unsigned char * p_rtc );

/**
 * @fn long long rtc2time( const unsigned char * p_rtc )
 * @brief  Convert VIP-RTC to time.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_rtc[in] : VIP-RTC.
 * @return Time.
 */
long long rtc2time( const unsigned char * p_rtc );

#endif /* H_VIP_RTC */
/**
 * END OF FILE
 */
