/*
 * wrapper_cfglib.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_WRAPPER_CFGLIB
#define H_WRAPPER_CFGLIB

/**
 * include
 */
//#define CFG_DUMMY_MODE
#ifdef LINUX_TEST
#ifdef CFG_DUMMY_MODE
#else /* CFG_DUMMY_MODE */
#define CFG_DUMMY_MODE
#endif /* CFG_DUMMY_MODE */
#endif /* LINUX_TEST */
#ifdef CFG_DUMMY_MODE
/* -+-+-+- */
static
inline
int cfglib_read( unsigned short id, unsigned short size, unsigned char * data ) /* Dummy function. */
{
    /****start****/

    (void) id;
    return (strncpy((char *) data, "0", size), 0);
}
/* -+-+-+- */
static
inline
int cfglib_write( unsigned short id, unsigned short size, unsigned char * data ) /* Dummy function. */
{
    /****start****/

    (void) id;
    (void) size;
    (void) data;
    return 0;
}
/* -+-+-+- */
#else /* CFG_DUMMY_MODE */
#include <cfg/cfglib.h>
#endif /* CFG_DUMMY_MODE */

/**
 * macro
 */
/**
 * @brief Invalid cfg ID base. (Any cfg IDs greater than or equal to this value will not be used)
 */
#define INVALID_CFG_ID_BASE ((unsigned short) 0xFFF0)

/**
 * @brief Invalid cfg ID? (It's true in case of invalid cfg ID)
 */
#define CHK_INVALID_CFG_ID(_id) ((_id) >= INVALID_CFG_ID_BASE)

/**
 * @brief Define undefined cfg IDs as invalid cfg IDs.
 */
/* -+-+-+- */
#ifndef AUTOPF_OTA_SYS_VUP_MODE
#define AUTOPF_OTA_SYS_VUP_MODE (INVALID_CFG_ID_BASE | ((unsigned short) 0)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_OTA_SYS_VUP_MODE */
/* -+-+-+- */
#ifndef AUTOPF_OTA_SYS_RESET_STATE
#define AUTOPF_OTA_SYS_RESET_STATE (INVALID_CFG_ID_BASE | ((unsigned short) 1)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_OTA_SYS_RESET_STATE */
/* -+-+-+- */
#ifndef AUTOPF_OTA_SYS_ACCOFF_WAKEUP
#define AUTOPF_OTA_SYS_ACCOFF_WAKEUP (INVALID_CFG_ID_BASE | ((unsigned short) 2)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_OTA_SYS_ACCOFF_WAKEUP */
/* -+-+-+- */
#ifndef AUTOPF_OTA_SYS_ACCOFF_CONTINUE
#define AUTOPF_OTA_SYS_ACCOFF_CONTINUE (INVALID_CFG_ID_BASE | ((unsigned short) 3)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_OTA_SYS_ACCOFF_CONTINUE */
/* -+-+-+- */
#ifndef AUTOPF_LAST_SYSTEM_TIME_SETTING
#define AUTOPF_LAST_SYSTEM_TIME_SETTING (INVALID_CFG_ID_BASE | ((unsigned short) 4)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_LAST_SYSTEM_TIME_SETTING */
/* -+-+-+- */
#ifndef AUTOPF_VEHICLE_SECURITY_STATUS
#define AUTOPF_VEHICLE_SECURITY_STATUS (INVALID_CFG_ID_BASE | ((unsigned short) 5)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_VEHICLE_SECURITY_STATUS */
/* -+-+-+- */
#ifndef AUTOPF_VEHICLE_ANTITHEFT_STATUS
#define AUTOPF_VEHICLE_ANTITHEFT_STATUS (INVALID_CFG_ID_BASE | ((unsigned short) 6)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_VEHICLE_ANTITHEFT_STATUS */
/* -+-+-+- */
#ifndef AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT
#define AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT (INVALID_CFG_ID_BASE | ((unsigned short) 7)) /* Defined in invalid cfg ID. */
#endif /* AUTOPF_IS_SYSTEM_CLEAR_THEN_BOOT */
/* -+-+-+- */

/**
 * function
 */
/**
 * @fn int wrapper_cfglib_read( unsigned short id, unsigned short size, unsigned char * data )
 * @brief  Config read.
 * @date   2024.09.03
 * @author Kenji Masuda
 * @param  id[in] : ID.
 * @param  size[in] : Buffer size.
 * @param  data[out] : Buffer.
 * @return It's 0 in case of success.
 */
static
inline
int wrapper_cfglib_read( unsigned short id, unsigned short size, unsigned char * data )
{
    /****start****/

    /* Invalid cfg ID? */
    if ( CHK_INVALID_CFG_ID(id) )
    {   /* Yes. -> Use dummy value. */
        return (strncpy((char *) data, "0", size), 0);
    }
    else
    {   /* No. -> Config read. */
        return cfglib_read(id, size, data);
    }
}
#ifdef cfglib_read
#undef cfglib_read
#endif /* cfglib_read */
#define cfglib_read(...) \
    wrapper_cfglib_read(__VA_ARGS__) /* Calling cfglib_read function via wrapper function. */

/**
 * @fn int wrapper_cfglib_write( unsigned short id, unsigned short size, unsigned char * data )
 * @brief  Config write.
 * @date   2024.09.03
 * @author Kenji Masuda
 * @param  id[in] : ID.
 * @param  size[in] : Buffer size.
 * @param  data[in] : Buffer.
 * @return It's 0 in case of success.
 */
static
inline
int wrapper_cfglib_write( unsigned short id, unsigned short size, unsigned char * data )
{
    /****start****/

    /* Invalid cfg ID? */
    if ( CHK_INVALID_CFG_ID(id) )
    {   /* Yes. -> Do nothing. */
        return 0;
    }
    else
    {   /* No. -> Config write. */
        return cfglib_write(id, size, data);
    }
}
#ifdef cfglib_write
#undef cfglib_write
#endif /* cfglib_write */
#define cfglib_write(...) \
    wrapper_cfglib_write(__VA_ARGS__) /* Calling cfglib_write function via wrapper function. */

#endif /* H_WRAPPER_CFGLIB */
/**
 * END OF FILE
 */
