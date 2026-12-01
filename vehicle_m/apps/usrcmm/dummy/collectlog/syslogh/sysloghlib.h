/*
 * sysloghlib.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSLOGHLIB
#define H_SYSLOGHLIB

/**
 * @brief Dummy ID.
 */
#define SYSLOGH_SYSCMM_HISTORY (0)

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @fn void sysloghlib_write( unsigned short id, int sync, const char * fmt, ... )
 * @brief  Dummy function.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  id[in] : Dummy parameter.
 * @param  sync[in] : Dummy parameter.
 * @param  fmt[in] : Dummy parameter.
 * @param  ...[in] : Dummy parameter.
 * @return -
 */
static void sysloghlib_write( unsigned short id, int sync, const char * fmt, ... )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) id;
    (void) sync;
    (void) fmt;

    return;
}

/**
 * @fn void sysloghlib_reset( unsigned short id, int sync )
 * @brief  Dummy function.
 * @date   2017.10.13
 * @author Kenji Masuda
 * @param  id[in] : Dummy parameter.
 * @param  sync[in] : Dummy parameter.
 * @return -
 */
static void sysloghlib_reset( unsigned short id, int sync )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) id;
    (void) sync;

    return;
}
#ifdef __cplusplus
}
#endif

#endif /* H_SYSLOGHLIB */
/**
 * END OF FILE
 */
