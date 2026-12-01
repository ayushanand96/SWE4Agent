/*
 * sys_diag_codeslib.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYS_DIAG_CODESLIB
#define H_SYS_DIAG_CODESLIB

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @fn int sys_diag_codeslib_write( const unsigned char * sys_diag_codes, unsigned short sys_diag_codes_size, unsigned short sys_boot_count )
 * @brief  Dummy function.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  sys_diag_codes[in] : Dummy parameter.
 * @param  sys_diag_codes_size[in] : Dummy parameter.
 * @param  sys_boot_count[in] : Dummy parameter.
 * @return Always 0.
 */
static
int sys_diag_codeslib_write( const unsigned char * sys_diag_codes, unsigned short sys_diag_codes_size, unsigned short sys_boot_count )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) sys_diag_codes;
    (void) sys_diag_codes_size;
    (void) sys_boot_count;

    return 0;
}

/**
 * @fn int sys_diag_codeslib_recovery( void )
 * @brief  Dummy function.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static
int sys_diag_codeslib_recovery( void )
{
    /****start****/

    return 0;
}
#ifdef __cplusplus
}
#endif

#endif /* H_SYS_DIAG_CODESLIB */
/**
 * END OF FILE
 */
