/*
 * usrcmm_format.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_USRCMM_FORMAT
#define H_USRCMM_FORMAT

/**
 * include
 */
#include <unistd.h>
#include "usrcmm_ids_status.h"
#include "usrcmm_ids_block.h"

/**
 * macro
 */
/**
 * @brief User data frame maximum length.
 */
#define USR_DATA_FRAME_MAX_LEN ((size_t) (512))

/**
 * @brief User data frame type.
 */
/*-------------------------------------*/
#define USR_DATA_FRAME_TYPE_NORMAL  (0) /* Normal command. */
#define USR_DATA_FRAME_TYPE_STATUS  (1) /* Status command. */
#define USR_DATA_FRAME_TYPE_GANET   (2) /* GA-Net command. */
#define USR_DATA_FRAME_TYPE_UNKNOWN (3) /* Unknown command. */
/*-------------------------------------*/
#define usr_data_frame_type_to_string(_usr_ft)                   \
({                                                               \
    const char * __string = "???";                               \
    switch ( (_usr_ft) )                                         \
    {                                                            \
    case USR_DATA_FRAME_TYPE_NORMAL: __string = "Nomal";  break; \
    case USR_DATA_FRAME_TYPE_STATUS: __string = "Status"; break; \
    case USR_DATA_FRAME_TYPE_GANET:  __string = "GA-Net"; break; \
    default :                                                    \
        /* NOP */                                                \
        break;                                                   \
    }                                                            \
    (__string);                                                  \
})
/*-------------------------------------*/

/**
 * typedef
 */
/**
 * @brief Type of Callback function.
 */
typedef void (* cbFuncType) (void *, unsigned char *, unsigned short, unsigned char);

/**
 * struct
 */
/**
 * @brief User data frame for normal command header.
 */
typedef struct _UsrDataFrame_Normal_Header
{
    unsigned short from;
    unsigned short to;
    unsigned int   command;
    unsigned int   reserved;
    unsigned short resultTo;
    unsigned char  resourceId;
    unsigned char  length;
} __attribute__ ((packed)) UsrDataFrame_Normal_Header;

/**
 * @brief User data frame for normal command.
 */
typedef struct _UsrDataFrame_Normal
{
    UsrDataFrame_Normal_Header header;
    unsigned char              data[USR_DATA_FRAME_MAX_LEN - sizeof(UsrDataFrame_Normal_Header)];
} __attribute__ ((packed)) UsrDataFrame_Normal;

/**
 * @brief User data frame for status command header.
 */
typedef struct _UsrDataFrame_Status_Header
{
    unsigned int   statusId;
    unsigned short size;
    unsigned short reserved;
    unsigned char  updated;
} __attribute__ ((packed)) UsrDataFrame_Status_Header;

/**
 * @brief User data frame for status command.
 */
typedef struct _UsrDataFrame_Status
{
    UsrDataFrame_Status_Header header;
    unsigned char              data[USR_DATA_FRAME_MAX_LEN - sizeof(UsrDataFrame_Status_Header)];
} __attribute__ ((packed)) UsrDataFrame_Status;

/**
 * @brief User data frame for GA-Net command header.
 */
typedef struct _UsrDataFrame_GaNet_header
{
    unsigned short to;
    unsigned short from;
    unsigned char  tp;
    unsigned char  tl;
    unsigned char  ln;
    unsigned char  ls;
    unsigned char  st;
} __attribute__ ((packed)) UsrDataFrame_GaNet_header;

/**
 * @brief User data frame for GA-Net command.
 */
typedef struct _UsrDataFrame_GaNet
{
    UsrDataFrame_GaNet_header header;
    unsigned char             data[USR_DATA_FRAME_MAX_LEN - sizeof(UsrDataFrame_GaNet_header)];
} __attribute__ ((packed)) UsrDataFrame_GaNet;

#endif /* H_USRCMM_FORMAT */
/**
 * END OF FILE
 */
