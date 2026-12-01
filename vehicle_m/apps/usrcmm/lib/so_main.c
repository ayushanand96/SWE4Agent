/*
 * so_main.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SO_MAIN
#define C_SO_MAIN

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "syscmmdlib.h"

/**
 * function (local)
 */
/**
 * @fn void so_main( void )
 * @brief  constructor.
 * @date   2015.04.16
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
static void __attribute__((constructor)) so_main( void )
{
    /****start****/

    print_information("Library has been loaded.");

    queue_init();

    settings_init();
    settings_set_from_file(CONFIG_SETTINGS_FILE_NAME_RO);
    settings_set_from_file(CONFIG_SETTINGS_FILE_NAME_RW);

    return;
}

#endif /* C_SO_MAIN */
/**
 * END OF FILE
 */
