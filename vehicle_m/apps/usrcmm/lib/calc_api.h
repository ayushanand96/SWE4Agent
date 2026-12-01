/*
 * calc_api.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_CALC_API
#define H_CALC_API
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * function
 */
/**
 * @fn int calc_bcc( const unsigned char * buf, unsigned long size, unsigned char * p_result )
 * @brief  I will calculate the bcc.
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @param  buf[in/out] : Calculation result.
 * @return  0 : Success
 * @return -1 : Error
 */
int calc_bcc( const unsigned char * buf, unsigned long size, unsigned char * p_result );

/**
 * @fn unsigned short calc_cc( void )
 * @brief  Calculate command counter.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return Command counter.
 */
unsigned short calc_cc( void );

/**
 * @fn void usleep_safe( useconds_t usec )
 * @brief  It will sleep for a specified time.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  usec[in] : Time to be sleep.
 * @return -
 */
void usleep_safe( useconds_t usec );

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* H_CALC_API */
/**
 * END OF FILE
 */
