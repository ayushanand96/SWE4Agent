/*
 * syscmm_input.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_INPUT
#define C_SYSCMM_INPUT

/**
 * include
 */
#include "../src/syscmm_input.h"

/**
 * function
 */
/**
 * @fn int SysCmmInput( unsigned short code, signed char value )
 * @brief  Input request.
 * @date   2018/04/20
 * @author Kenji Masuda
 * @param  code[in] : Input code. (SYSuCOM)
 * @param  value[in] : Input value. (SYSuCOM)
 * @return It's 0 in case of success.
 */
int SysCmmInput( unsigned short code, signed char value )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) code;
    (void) value;

    return 0;
}

#endif /* C_SYSCMM_INPUT */
/**
 * END OF FILE
 */
