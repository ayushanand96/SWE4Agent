/*
 * wrapper_belog_settingslib.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_WRAPPER_BELOG_SETTINGSLIB
#define H_WRAPPER_BELOG_SETTINGSLIB

/**
 * macro
 */
/**
 * @brief Enable reset BeLog writable.
 */
#define ENABLE_RESET_BELOG_WRITABLE
#ifdef LINUX_TEST
#ifdef ENABLE_RESET_BELOG_WRITABLE
#undef ENABLE_RESET_BELOG_WRITABLE
#endif /* ENABLE_RESET_BELOG_WRITABLE */
#endif /* LINUX_TEST */

/**
 * @brief Reset BeLog writable.
 */
#ifdef ENABLE_RESET_BELOG_WRITABLE
#include "syscmm_common.h"
#include <belog/belog_settingslib.h>
#define belog_settingslib_reset_belog_writable()        \
({                                                      \
    /* Change BeLog writable. */                        \
    if ( (_Bool)belog_settingslib_chg_belog_writable(1) )      \
    {   /* Error. -> System abort!! */                  \
        SYSCMMD_ABORT("Reset BeLog writable failure."); \
    }                                                   \
    (0);                                                \
})
#else /* ENABLE_RESET_BELOG_WRITABLE */
#define belog_settingslib_reset_belog_writable() (0) /* Dummy. */
#endif /* ENABLE_RESET_BELOG_WRITABLE */

#endif /* H_WRAPPER_BELOG_SETTINGSLIB */
/**
 * END OF FILE
 */
