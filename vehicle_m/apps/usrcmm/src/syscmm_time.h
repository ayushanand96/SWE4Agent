/*
 * syscmm_time.h
 *
 * Copyright(c) 2019 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_TIME
#define H_SYSCMM_TIME

/**
 * include
 */
#include "syscmm_common.h"
//#include <sys/time.h>

/**
 * enum
 */
/**
 * @brief Time notification source type.
 */
/*----------------------------------------------------------*/
typedef enum _e_time_src_type
{
    TIME_SRC_TYPE_NONE = 0, /* None */
    TIME_SRC_TYPE_SYS,      /* SYSuCOM */
    TIME_SRC_TYPE_USER,     /* SoC */
    TIME_SRC_TYPE_NUM,
} e_time_src_type;
/*----------------------------------------------------------*/
#define time_src_type_to_string(_type)                     \
({                                                         \
    const char * __string = "???";                         \
    switch ( (_type) )                                     \
    {                                                      \
    case TIME_SRC_TYPE_NONE : __string = "None";    break; \
    case TIME_SRC_TYPE_SYS :  __string = "SYSuCOM"; break; \
    case TIME_SRC_TYPE_USER : __string = "SoC";     break; \
    default :                                              \
        /* NOP */                                          \
        break;                                             \
    }                                                      \
    (__string);                                            \
})
/*----------------------------------------------------------*/
typedef e_time_src_type SysCmmTimeSrc;
/*----------------------------------------------------------*/

/**
 * @brief Request time notification source type.
 */
/*----------------------------------------------------------*/
typedef enum _e_time_src_req_type
{
    TIME_SRC_REQ_TYPE_SYS = 0,    /* RTC (SYSuCOM) */
    TIME_SRC_REQ_TYPE_USER_DEF,   /* RTC (SoC:Default time) */
    TIME_SRC_REQ_TYPE_USER,       /* RTC (SoC) */
    TIME_SRC_REQ_TYPE_USER_LOCAL, /* RTC (SoC:Local time) */
    TIME_SRC_REQ_TYPE_USER_GPS,   /* RTC (SoC:GPS) */
    TIME_SRC_REQ_TYPE_NUM,
} e_time_src_req_type;
/*----------------------------------------------------------*/
#define time_src_req_type_to_string(_type)                                   \
({                                                                           \
    const char * __string = "???";                                           \
    switch ( (_type) )                                                       \
    {                                                                        \
    case TIME_SRC_REQ_TYPE_SYS :        __string = "SYSuCOM";         break; \
    case TIME_SRC_REQ_TYPE_USER_DEF :   __string = "SoC_DefaultTime"; break; \
    case TIME_SRC_REQ_TYPE_USER :       __string = "SoC";             break; \
    case TIME_SRC_REQ_TYPE_USER_LOCAL : __string = "SoC_LocalTime";   break; \
    case TIME_SRC_REQ_TYPE_USER_GPS :   __string = "SoC_GPS";         break; \
    default :                                                                \
        /* NOP */                                                            \
        break;                                                               \
    }                                                                        \
    (__string);                                                              \
})
/*----------------------------------------------------------*/
typedef e_time_src_req_type SysCmmTimeSrcReq;
/*----------------------------------------------------------*/

/**
 * struct
 */
/**
 * @brief Structure for 64-bit time values.
 */
struct timeval64
{
    long long tv_sec;
    long long tv_usec;
};

/**
 * function
 */
/**
 * @fn int SysCmmTimeSet( SysCmmTimeSrcReq timeSrcReq, const struct timeval64 * pTimeVal, const struct timezone * pTimeZone )
 * @brief  Set time.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  timeSrcReq[in] : Request time notification source.
 * @param  pTimeVal[in] : Time of day. (Only when necessary)
 * @param  pTimeZone[in] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int SysCmmTimeSet( SysCmmTimeSrcReq timeSrcReq, const struct timeval64 * pTimeVal, const struct timezone * pTimeZone );

/**
 * @fn int SysCmmTimeGet( SysCmmTimeSrc * pTimeSrc, struct timeval64 * pTimeVal, struct timezone * pTimeZone )
 * @brief  Get time.
 * @date   2019.06.24
 * @author Kenji Masuda
 * @param  pTimeSrc[out] : Time notification source. (Only when necessary)
 * @param  pTimeVal[out] : Time of day. (Only when necessary)
 * @param  pTimeZone[out] : Time zone. (Only when necessary)
 * @return It's 0 in case of success.
 */
int SysCmmTimeGet( SysCmmTimeSrc * pTimeSrc, struct timeval64 * pTimeVal, struct timezone * pTimeZone );

#endif /* H_SYSCMM_TIME */
/**
 * END OF FILE
 */
