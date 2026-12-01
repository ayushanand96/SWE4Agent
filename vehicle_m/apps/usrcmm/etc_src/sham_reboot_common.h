/*
 * sham_reboot_common.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SHAM_REBOOT_COMMON
#define H_SHAM_REBOOT_COMMON

/**
 * macro
 */
/**
 * @brief System property. (Sham reboot mode)
 */
#define SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE                ("persist.autopf_sham_reboot_mode")
#define SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DEFAULT_VALUE  ("disable")
#define SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DISABLE_VALUE  (SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_DEFAULT_VALUE)
#define SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_WARM_VALUE     ("reset_warm")
#define SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_COLD_VALUE     ("reset_cold")
#define SYSTEM_PROPERTY_AUTOPF_SHAM_REBOOT_MODE_SHUTDOWN_VALUE ("shutdown")

#endif /* H_SHAM_REBOOT_COMMON */
/**
 * END OF FILE
 */
