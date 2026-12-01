/*
 * dummy_main.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_DUMMY_MAIN
#define C_DUMMY_MAIN

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syscmmdlib.h>

/**
 * extern
 */
extern int daemon_main( int argc, const char * argv[] );

/**
 * function
 */
/**
 * @fn int main( int argc, const char *argv[] )
 * @brief  Main function.
 * @date   2015.05.15
 * @author Kenji Masuda
 * @param  argc[in] : Command-line argument.
 * @param  argv[in] : The number of command-line arguments.
 * @return 0
 */
int main( int argc, const char *argv[] )
{
    /****start****/

    daemon_main(1, NULL);
    return 0;
}

#endif /* C_DUMMY_MAIN */
/**
 * END OF FILE
 */
