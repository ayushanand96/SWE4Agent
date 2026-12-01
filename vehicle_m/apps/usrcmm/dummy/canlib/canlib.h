/*
 * canlib.h
 *
 * Copyright(c) 2020 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_CANLIB
#define H_CANLIB

/**
 * macro
 */
/**
 * @brief Dummy return value.
 */
#define CANLIB_SUCCESS (0)
#define CANLIB_FAILURE (-1)

/**
 * enum
 */
/**
 * @brief Can type.
 */
enum
{
    CANLIB_CANTYPE_STANDARD = 0,
    CANLIB_CANTYPE_EXTENDED,
    CANLIB_CANTYPE_BOTH,
    CANLIB_CANTYPE_PSEUDO,
    CANLIB_CANTYPE_HIGHPRIORITY,
    CANLIB_CANTYPE_MAX,
};

/**
 * struct
 */
/**
 * @brief Structure for can frame.
 */
#define CAN_MAX_DLEN (8)
typedef unsigned int canid_t;
struct can_frame
{
    canid_t       can_id;
    unsigned char can_dlc;
    unsigned char __pad;
    unsigned char __res0;
    unsigned char __res1;
    unsigned char data[CAN_MAX_DLEN] __attribute__((aligned(8)));
};

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @fn int canlib_createInterface( int cantype, void (* callback)(int type, struct can_frame candata, void * userdata), void * userdata )
 * @brief  Dummy function.
 * @date   2020.09.28
 * @author Kenji Masuda
 * @param  cantype[in] : Dummy parameter.
 * @param  callback[in] : Dummy parameter.
 * @param  userdata[in] : Dummy parameter.
 * @return Always 0.
 */
static
int canlib_createInterface( int cantype, void (* callback)(int type, struct can_frame candata, void * userdata), void * userdata )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) cantype;
    (void) callback;
    (void) userdata;

    return 0;
}

/**
 * @fn int canlib_write( int index, struct can_frame * candata, size_t size )
 * @brief  Dummy function.
 * @date   2020.09.28
 * @author Kenji Masuda
 * @param  index[in] : Dummy parameter.
 * @param  candata[in] : Dummy parameter.
 * @param  size[in] : Dummy parameter.
 * @return Always CANLIB_SUCCESS.
 */
static
int canlib_write( int index, struct can_frame * candata, size_t size )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) index;
    (void) candata;
    (void) size;

    return CANLIB_SUCCESS;
}
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_CANLIB */
