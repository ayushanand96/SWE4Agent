/*
 * PVM_ns_clock_if.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_PVM_NS_CLOCK_IF
#define H_PVM_NS_CLOCK_IF

/**
 * include
 */
#include <stdint.h>

/**
 * macro
 */
/**
 * @brief VSOCK port number of PVM-ns_clock.
 */
#define PVM_NS_CLOCK_VSOCK_PORT_NO (0x70000021)

/**
 * struct
 */
/**
 * @brief Structure for PVM-ns_clock time.
 */
typedef struct _tag_T_DTIME_GPSTIME
{
    uint16_t year;
    uint8_t  month;
    uint8_t  date;
    uint8_t  hour;
    uint8_t  minute;
    uint8_t  second;
    uint8_t  week;
} T_DTIME_GPSTIME;

/**
 * @brief Structure for PVM-ns_clock time message.
 */
#define DTIME_GPS_STATUS_INVALID (0x00)
#define DTIME_GPS_STATUS_CORRECT (0x01)
typedef struct _tag_T_DTIME_MSG_GPSTIME
{
    T_DTIME_GPSTIME utc;
    uint8_t         tdsts;
    uint8_t         reserve[3];
} T_DTIME_MSG_GPSTIME;

#endif /* H_PVM_NS_CLOCK_IF */
/**
 * END OF FILE
 */
