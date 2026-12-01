/*
 * sham_reboot_for_extern.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SHAM_REBOOT_FOR_EXTERN
#define H_SHAM_REBOOT_FOR_EXTERN

/**
 * include
 */
#include "sham_reboot_common.h"

/**
 * macro
 */
/**
 * @brief Native service (sham_reboot) start.
 */
#define sham_reboot_start()                                                                                                             \
({                                                                                                                                      \
    int __ret = -1;                                                                                                                     \
    char __property_value[PROPERTY_VALUE_MAX] = SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DEFAULT_VALUE;                                  \
                                                                                                                                        \
    /* Is command (sham_reboot) exist? */                                                                                               \
    if ( !access("/vendor/bin/sham_reboot", F_OK) )                                                                                     \
    {   /* yes -> Get sham reboot mode. */                                                                                              \
        memset(__property_value, 0x00, sizeof(__property_value));                                                                       \
        property_get(SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE, __property_value, SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DEFAULT_VALUE); \
                                                                                                                                        \
        /* Sham reboot disabled? */                                                                                                     \
        if ( !strcmp(__property_value, SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DISABLE_VALUE) ) {} /* yes -> NOP */                     \
        else                                                                                                                            \
        {   /* no -> Native service (sham_reboot) start. */                                                                             \
            (void) property_set("ctl.start", "sham_reboot");                                                                            \
            __ret = 0;                                                                                                                  \
                                                                                                                                        \
            while (1) { sleep(10000); }                                                                                                 \
            /***********************************/                                                                                       \
            /* warning! This is not performed. */                                                                                       \
            /***********************************/                                                                                       \
        }                                                                                                                               \
    }                                                                                                                                   \
    (__ret);                                                                                                                            \
})

#endif /* H_SHAM_REBOOT_FOR_EXTERN */
/**
 * END OF FILE
 */
