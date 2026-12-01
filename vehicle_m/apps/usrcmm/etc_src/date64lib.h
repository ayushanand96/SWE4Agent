/*
 * date64lib.h
 *
 * Copyright(c) 2022 Panasonic Automotive Systems Co., Ltd.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_DATE64LIB
#define H_DATE64LIB

/**
 * include
 */
#include <sys/time.h>

/**
 * function
 */
/**
 * @fn int settimeofday64( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec, const struct timezone * p_timezone );
 * @brief  Set time of day.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[in] : Time of day. (Seconds) (Only when necessary)
 * @param  p_timeval_tv_usec[in] : Time of day. (Microsecond) (Only when necessary)
 * @param  p_timezone[in] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int settimeofday64( const long long * p_timeval_tv_sec, const long long * p_timeval_tv_usec, const struct timezone * p_timezone );

/**
 * @fn int gettimeofday64( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec, struct timezone * p_timezone )
 * @brief  Get time of day.
 * @date   2022.11.28
 * @author Kenji Masuda
 * @param  p_timeval_tv_sec[out] : Time of day. (Seconds) (Only when necessary)
 * @param  p_timeval_tv_usec[out] : Time of day. (Microsecond) (Only when necessary)
 * @param  p_timezone[out] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int gettimeofday64( long long * p_timeval_tv_sec, long long * p_timeval_tv_usec, struct timezone * p_timezone );

#endif /* H_DATE64LIB */
/**
 * END OF FILE
 */
