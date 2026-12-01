/*
 * sensor_buffer.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SENSOR_BUFFER
#define H_SENSOR_BUFFER

/**
 * macro
 */
/**
 * @brief Dummy return value.
 */
#define SENSOR_BUFFER_SUCCESS (0)

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @fn int notifySensorBufferAccState( int status )
 * @brief  Dummy function.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  status[in] : Dummy parameter.
 * @return Always SENSOR_BUFFER_SUCCESS.
 */
static int notifySensorBufferAccState( int status )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) status;

    return SENSOR_BUFFER_SUCCESS;
}
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_SENSOR_BUFFER */
