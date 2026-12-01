/*
 * sdclib.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SDCLIB
#define H_SDCLIB

/**
 * include
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
#include "../../src/syscmm_listener_client.h"
#ifdef __cplusplus
}
#endif /* __cplusplus */

/**
 * macro
 */
/**
 * @brief Notify to daemon.
 *
 * The parameters are as follows.
 *  a : Number of command-line arguments.
 *  b : Command-line arguments.
 *  c : Time out. (Seconds)
 *
 */
#define sdclib_notify(a, b, c) to_syscmm_listener((a), (b), NULL, (c))

#endif /* H_SDCLIB */
/**
 * END OF FILE
 */
