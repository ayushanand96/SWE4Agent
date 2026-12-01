/*
 * daemonlib.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_DAEMONLIB
#define H_DAEMONLIB

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @fn void notify_ADSPDaemon_ActivationStatus( int status )
 * @brief  Dummy function.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  status[in] : Dummy parameter.
 * @return -
 */
static void notify_ADSPDaemon_ActivationStatus( int status )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) status;

    return;
}
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_DAEMONLIB */
