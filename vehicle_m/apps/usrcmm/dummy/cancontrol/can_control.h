/*
 * can_control.h
 *
 * Copyright(c) 2020 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_CAN_CONTROL
#define H_CAN_CONTROL

/**
 * macro
 */
/**
 * @brief Dummy return value.
 */
#define CANCTRL_SUCCESS (0)
#define CANCTRL_FAILURE (-1)

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @fn int notifyCanCtrlCranking( void )
 * @brief  Dummy function.
 * @date   2020.09.28
 * @author Kenji Masuda
 * @param  -
 * @return Always CANCTRL_SUCCESS.
 */
static
int notifyCanCtrlCranking( void )
{
    /****start****/

    return CANCTRL_SUCCESS;
}

/**
 * @fn int notifyCanCtrlAccState( int status )
 * @brief  Dummy function.
 * @date   2020.09.28
 * @author Kenji Masuda
 * @param  status[in] : Dummy parameter.
 * @return Always CANCTRL_SUCCESS.
 */
static
int notifyCanCtrlAccState( int status )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) status;

    return CANCTRL_SUCCESS;
}
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_CAN_CONTROL */
