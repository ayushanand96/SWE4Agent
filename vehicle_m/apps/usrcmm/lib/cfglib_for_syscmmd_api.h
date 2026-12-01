/*
 * cfglib_for_syscmmd_api.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_CFGLIB_FOR_SYSCMMD_API
#define H_CFGLIB_FOR_SYSCMMD_API
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * struct
 */
/**
 * @brief Structure for 64-bit last time values.
 */
struct last_timeval64
{
    long long tv_sec;
    long long tv_usec;
};

/**
 * function
 */
/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_VUP_MODE( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_VUP_MODE) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_VUP_MODE( void );

/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_RESET_STATE( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_RESET_STATE) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_RESET_STATE( void );

/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_WAKEUP( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_ACCOFF_WAKEUP) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_WAKEUP( void );

/**
 * @fn signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_CONTINUE( void )
 * @brief  From Non-volatile memory (AUTOPF_OTA_SYS_ACCOFF_CONTINUE) to reading.
 * @date   2016.04.11
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_OTA_SYS_ACCOFF_CONTINUE( void );

/**
 * @fn int cfglib_read_AUTOPF_LAST_SYSTEM_TIME_SETTING( unsigned char * p_timetype, struct last_timeval64 * p_timeval )
 * @brief  From Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING) to reading.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  p_timetype[out] : Time type.
 * @param  p_timeval[out] : Time of day.
 * @return It's 0 in case of success.
 */
int cfglib_read_AUTOPF_LAST_SYSTEM_TIME_SETTING( unsigned char * p_timetype, struct last_timeval64 * p_timeval );

/**
 * @fn signed char cfglib_read_AUTOPF_VEHICLE_SECURITY_STATUS( void )
 * @brief  From Non-volatile memory (AUTOPF_VEHICLE_SECURITY_STATUS) to reading.
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_VEHICLE_SECURITY_STATUS( void );

/**
 * @fn signed char cfglib_read_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( void )
 * @brief  From Non-volatile memory (AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT) to reading.
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  -
 * @return Read value. (In the case of failure it is -1)
 */
signed char cfglib_read_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( void );

/**
 * @fn int cfglib_write_AUTOPF_LAST_SYSTEM_TIME_SETTING( const unsigned char timetype, const struct last_timeval64 timeval )
 * @brief  Write to Non-volatile memory (AUTOPF_LAST_SYSTEM_TIME_SETTING).
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  timetype[in] : Time type.
 * @param  timeval[in] : Time of day.
 * @return It's 0 in case of success.
 */
int cfglib_write_AUTOPF_LAST_SYSTEM_TIME_SETTING( const unsigned char timetype, const struct last_timeval64 timeval );

/**
 * @fn int cfglib_write_AUTOPF_VEHICLE_ANTITHEFT_STATUS( const signed char value )
 * @brief  Write to Non-volatile memory (AUTOPF_VEHICLE_ANTITHEFT_STATUS).
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  value[in] : Write value. (Always 0 or more)
 * @return It's 0 in case of success.
 */
int cfglib_write_AUTOPF_VEHICLE_ANTITHEFT_STATUS( const signed char value );

/**
 * @fn int cfglib_write_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( const signed char value )
 * @brief  Write to Non-volatile memory (AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT).
 * @date   2019.10.09
 * @author Kenji Masuda
 * @param  value[in] : Write value. (Always 0 or more)
 * @return It's 0 in case of success.
 */
int cfglib_write_AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT( const signed char value );

/* ## When the non-volatile memory ID added, add the processing here. */
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* H_CFGLIB_FOR_SYSCMMD_API */
/**
 * END OF FILE
 */
