/*
 * VIP_RTC.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_VIP_RTC
#define C_VIP_RTC

/* # Note : VIP-RTC can handle the period from 2000/01/01-00:00:00 to 2099/12/31-23:59:59. */

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined (LINUX_TEST) || defined (__LP64__)
#define time64_t time_t
#define gmtime64_r(...) gmtime_r(__VA_ARGS__)
#define timegm64(...) timegm(__VA_ARGS__)
#include <time.h>
#else /* defined (LINUX_TEST) || defined (__LP64__) */
#include <time64.h>
#endif /* defined (LINUX_TEST) || defined (__LP64__) */
#include "VIP_RTC.h"

/**
 * function
 */
/**
 * @fn int chk_time( long long t )
 * @brief  Check time.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  t[in] : Time.
 * @return It's true in case of OK.
 */
static
inline
int chk_time( long long t )
{
    /****start****/

    /* Check time. */
    if ( (0x386D4380LL <= t) && (t <= 0xF48656FFLL) )
    {   /* OK. */
        return 1;
    }
    return 0; /* NG. */
}

/* -+-+-+- */

/**
 * @fn int chk_tm_year( int tm_year )
 * @brief  Check calendar-time. (year)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_year[in] : Calendar-time. (year)
 * @return It's true in case of OK.
 */
static
inline
int chk_tm_year( int tm_year )
{
    /****start****/

    return (100 <= tm_year) && (tm_year <= 199);
}

/**
 * @fn int chk_tm_mon( int tm_mon )
 * @brief  Check calendar-time. (mon)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_mon[in] : Calendar-time. (mon)
 * @return It's true in case of OK.
 */
static
inline
int chk_tm_mon( int tm_mon )
{
    /****start****/

    return (0 <= tm_mon) && (tm_mon <= 11);
}

/**
 * @fn int chk_tm_mday( int tm_mday )
 * @brief  Check calendar-time. (mday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_mday[in] : Calendar-time. (mday)
 * @return It's true in case of OK.
 */
static
inline
int chk_tm_mday( int tm_mday )
{
    /****start****/

    return (1 <= tm_mday) && (tm_mday <= 31);
}

/**
 * @fn int chk_tm_hour( int tm_hour )
 * @brief  Check calendar-time. (hour)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_hour[in] : Calendar-time. (hour)
 * @return It's true in case of OK.
 */
static
inline
int chk_tm_hour( int tm_hour )
{
    /****start****/

    return (0 <= tm_hour) && (tm_hour <= 23);
}

/**
 * @fn int chk_tm_min( int tm_min )
 * @brief  Check calendar-time. (min)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_min[in] : Calendar-time. (min)
 * @return It's true in case of OK.
 */
static
inline
int chk_tm_min( int tm_min )
{
    /****start****/

    return (0 <= tm_min) && (tm_min <= 59);
}

/**
 * @fn int chk_tm_sec( int tm_sec )
 * @brief  Check calendar-time. (sec)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_sec[in] : Calendar-time. (sec)
 * @return It's true in case of OK.
 */
static
inline
int chk_tm_sec( int tm_sec )
{
    /****start****/

    return (0 <= tm_sec) && (tm_sec <= 59);
}

/**
 * @fn int chk_tm_wday( int tm_wday )
 * @brief  Check calendar-time. (wday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_wday[in] : Calendar-time. (wday)
 * @return It's true in case of OK.
 */
static
inline
int chk_tm_wday( int tm_wday )
{
    /****start****/

    return (0 <= tm_wday) && (tm_wday <= 6);
}

/**
 * @fn int chk_tm( const struct tm * p_tm )
 * @brief  Check calendar-time.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_tm[in] : Calendar-time.
 * @return It's true in case of OK.
 */
static
inline
int chk_tm( const struct tm * p_tm )
{
    /****start****/

    /* Arguments is checked. */
    if ( p_tm != NULL )
    {   /* Valid arguments. -> Check calendar-time. */
        if ( (1)
            && chk_tm_year(p_tm->tm_year) && chk_tm_mon(p_tm->tm_mon) && chk_tm_mday(p_tm->tm_mday)
            && chk_tm_hour(p_tm->tm_hour) && chk_tm_min(p_tm->tm_min) && chk_tm_sec(p_tm->tm_sec)
            && chk_tm_wday(p_tm->tm_wday)
        )
        {   /* OK. */
            return 1;
        }
    }
    return 0; /* NG. */
}

/* -+-+-+- */

/**
 * @fn int chk_rtc_year( unsigned short rtc_year )
 * @brief  Check VIP-RTC. (year)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_year[in] : VIP-RTC. (year)
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc_year( unsigned short rtc_year )
{
    /****start****/

    return (((unsigned short) 2000) <= rtc_year) && (rtc_year <= ((unsigned short) 2099));
}

/**
 * @fn int chk_rtc_mon( unsigned char rtc_mon )
 * @brief  Check VIP-RTC. (mon)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_mon[in] : VIP-RTC. (mon)
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc_mon( unsigned char rtc_mon )
{
    /****start****/

    return (((unsigned char) 1) <= rtc_mon) && (rtc_mon <= ((unsigned char) 12));
}

/**
 * @fn int chk_rtc_mday( unsigned char rtc_mday )
 * @brief  Check VIP-RTC. (mday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_mday[in] : VIP-RTC. (mday)
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc_mday( unsigned char rtc_mday )
{
    /****start****/

    return (((unsigned char) 1) <= rtc_mday) && (rtc_mday <= ((unsigned char) 31));
}

/**
 * @fn int chk_rtc_hour( unsigned char rtc_hour )
 * @brief  Check VIP-RTC. (hour)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_hour[in] : VIP-RTC. (hour)
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc_hour( unsigned char rtc_hour )
{
    /****start****/

    return (((unsigned char) 0) <= rtc_hour) && (rtc_hour <= ((unsigned char) 23));
}

/**
 * @fn int chk_rtc_min( unsigned char rtc_min )
 * @brief  Check VIP-RTC. (min)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_min[in] : VIP-RTC. (min)
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc_min( unsigned char rtc_min )
{
    /****start****/

    return (((unsigned char) 0) <= rtc_min) && (rtc_min <= ((unsigned char) 59));
}

/**
 * @fn int chk_rtc_sec( unsigned char rtc_sec )
 * @brief  Check VIP-RTC. (sec)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_sec[in] : VIP-RTC. (sec)
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc_sec( unsigned char rtc_sec )
{
    /****start****/

    return (((unsigned char) 0) <= rtc_sec) && (rtc_sec <= ((unsigned char) 59));
}

/**
 * @fn int chk_rtc_wday( unsigned char rtc_wday )
 * @brief  Check VIP-RTC. (wday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_wday[in] : VIP-RTC. (wday)
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc_wday( unsigned char rtc_wday )
{
    /****start****/

    return (((unsigned char) 1) <= rtc_wday) && (rtc_wday <= ((unsigned char) 7));
}

/**
 * @fn int chk_rtc( const unsigned char * p_rtc )
 * @brief  Check VIP-RTC.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_rtc[in] : VIP-RTC.
 * @return It's true in case of OK.
 */
static
inline
int chk_rtc( const unsigned char * p_rtc )
{
    /****start****/

    /* Arguments is checked. */
    if ( p_rtc != NULL )
    {   /* Valid arguments. -> Check VIP-RTC. */
        unsigned short rtc_year = ((((unsigned short) p_rtc[1]) << 8) & ((unsigned short) 0xFF00)) |
                                  ((((unsigned short) p_rtc[0]) << 0) & ((unsigned short) 0x00FF));
        if ( (1)
            && chk_rtc_year(rtc_year) && chk_rtc_mon(p_rtc[2]) && chk_rtc_mday(p_rtc[3])
            && chk_rtc_hour(p_rtc[4]) && chk_rtc_min(p_rtc[5]) && chk_rtc_sec(p_rtc[6])
            && chk_rtc_wday(p_rtc[7])
        )
        {   /* OK. */
            return 1;
        }
    }
    return 0; /* NG. */
}

/* -+-+-+- */

/**
 * @fn int time2tm( long long t, struct tm * p_tm )
 * @brief  Convert time to calendar-time.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  t[in] : Time.
 * @param  p_tm[out] : Calendar-time.
 * @return It's 0 in case of success.
 */
static
inline
int time2tm( long long t, struct tm * p_tm )
{
    /****start****/

    /* Arguments is checked. */
    if ( (p_tm != NULL)
    )
    {   /* Valid arguments. -> Convert time to calendar-time. */
        time64_t t2 = t;
        if ( gmtime64_r(&t2, p_tm) != NULL )
        {   /* Success. */
            return 0; /* Successful. */
        }
    }
    return -1; /* Failure. */
}

/* -+-+-+- */

/**
 * @fn unsigned short tm2rtc_year( int tm_year )
 * @brief  Convert Calendar-time to VIP-RTC. (year)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_year[in] : Calendar-time. (year)
 * @return VIP-RTC. (year)
 */
static
inline
unsigned short tm2rtc_year( int tm_year )
{
    /****start****/

    return ((unsigned short) tm_year) + ((unsigned short) 1900);
}

/**
 * @fn unsigned char tm2rtc_mon( int tm_mon )
 * @brief  Convert Calendar-time to VIP-RTC. (mon)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_mon[in] : Calendar-time. (mon)
 * @return VIP-RTC. (mon)
 */
static
inline
unsigned char tm2rtc_mon( int tm_mon )
{
    /****start****/

    return ((unsigned char) tm_mon) + ((unsigned char) 1);
}

/**
 * @fn unsigned char tm2rtc_mday( int tm_mday )
 * @brief  Convert Calendar-time to VIP-RTC. (mday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_mday[in] : Calendar-time. (mday)
 * @return VIP-RTC. (mday)
 */
static
inline
unsigned char tm2rtc_mday( int tm_mday )
{
    /****start****/

    return tm_mday;
}

/**
 * @fn unsigned char tm2rtc_hour( int tm_hour )
 * @brief  Convert Calendar-time to VIP-RTC. (hour)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_hour[in] : Calendar-time. (hour)
 * @return VIP-RTC. (hour)
 */
static
inline
unsigned char tm2rtc_hour( int tm_hour )
{
    /****start****/

    return tm_hour;
}

/**
 * @fn unsigned char tm2rtc_min( int tm_min )
 * @brief  Convert Calendar-time to VIP-RTC. (min)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_min[in] : Calendar-time. (min)
 * @return VIP-RTC. (min)
 */
static
inline
unsigned char tm2rtc_min( int tm_min )
{
    /****start****/

    return tm_min;
}

/**
 * @fn unsigned char tm2rtc_sec( int tm_sec )
 * @brief  Convert Calendar-time to VIP-RTC. (sec)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_sec[in] : Calendar-time. (sec)
 * @return VIP-RTC. (sec)
 */
static
inline
unsigned char tm2rtc_sec( int tm_sec )
{
    /****start****/

    return tm_sec;
}

/**
 * @fn unsigned char tm2rtc_wday( int tm_wday )
 * @brief  Convert Calendar-time to VIP-RTC. (wday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  tm_wday[in] : Calendar-time. (wday)
 * @return VIP-RTC. (wday)
 */
static
inline
unsigned char tm2rtc_wday( int tm_wday )
{
    /****start****/

    return (tm_wday == 0) ? ((unsigned char) 7) : ((unsigned char) tm_wday);
}

/**
 * @fn int tm2rtc( const struct tm * p_tm, unsigned char * p_rtc )
 * @brief  Convert calendar-time to VIP-RTC.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_tm[in] : Calendar-time.
 * @param  p_rtc[out] : VIP-RTC.
 * @return It's 0 in case of success.
 */
static
inline
int tm2rtc( const struct tm * p_tm, unsigned char * p_rtc )
{
    /****start****/

    /* Arguments is checked. */
    if ( (p_tm != NULL)
        && (p_rtc != NULL)
    )
    {   /* Valid arguments. -> Convert calendar-time to VIP-RTC. */
        unsigned short year = tm2rtc_year(p_tm->tm_year);
        p_rtc[0] = (year >> 0) & ((unsigned short) 0x00FF);
        p_rtc[1] = (year >> 8) & ((unsigned short) 0x00FF);
        p_rtc[2] = tm2rtc_mon(p_tm->tm_mon);
        p_rtc[3] = tm2rtc_mday(p_tm->tm_mday);
        p_rtc[4] = tm2rtc_hour(p_tm->tm_hour);
        p_rtc[5] = tm2rtc_min(p_tm->tm_min);
        p_rtc[6] = tm2rtc_sec(p_tm->tm_sec);
        p_rtc[7] = tm2rtc_wday(p_tm->tm_wday);
        return 0; /* Successful. */
    }
    return -1; /* Failure. */
}

/* -+-+-+- */

/**
 * @fn int rtc2tm_year( unsigned short rtc_year )
 * @brief  Convert VIP-RTC to Calendar-time. (year)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_year[in] : VIP-RTC. (year)
 * @return Calendar-time. (year)
 */
static
inline
int rtc2tm_year( unsigned short rtc_year )
{
    /****start****/

    return rtc_year - ((unsigned short) 1900);
}

/**
 * @fn int rtc2tm_mon( unsigned char rtc_mon )
 * @brief  Convert VIP-RTC to Calendar-time. (mon)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_mon[in] : VIP-RTC. (mon)
 * @return Calendar-time. (mon)
 */
static
inline
int rtc2tm_mon( unsigned char rtc_mon )
{
    /****start****/

    return rtc_mon - ((unsigned char) 1);
}

/**
 * @fn int rtc2tm_mday( unsigned char rtc_mday )
 * @brief  Convert VIP-RTC to Calendar-time. (mday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_mday[in] : VIP-RTC. (mday)
 * @return Calendar-time. (mday)
 */
static
inline
int rtc2tm_mday( unsigned char rtc_mday )
{
    /****start****/

    return rtc_mday;
}

/**
 * @fn int rtc2tm_hour( unsigned char rtc_hour )
 * @brief  Convert VIP-RTC to Calendar-time. (hour)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_hour[in] : VIP-RTC. (hour)
 * @return Calendar-time. (hour)
 */
static
inline
int rtc2tm_hour( unsigned char rtc_hour )
{
    /****start****/

    return rtc_hour;
}

/**
 * @fn int rtc2tm_min( unsigned char rtc_min )
 * @brief  Convert VIP-RTC to Calendar-time. (min)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_min[in] : VIP-RTC. (min)
 * @return Calendar-time. (min)
 */
static
inline
int rtc2tm_min( unsigned char rtc_min )
{
    /****start****/

    return rtc_min;
}

/**
 * @fn int rtc2tm_sec( unsigned char rtc_sec )
 * @brief  Convert VIP-RTC to Calendar-time. (sec)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_sec[in] : VIP-RTC. (sec)
 * @return Calendar-time. (sec)
 */
static
inline
int rtc2tm_sec( unsigned char rtc_sec )
{
    /****start****/

    return rtc_sec;
}

/**
 * @fn int rtc2tm_wday( unsigned char rtc_wday )
 * @brief  Convert VIP-RTC to Calendar-time. (wday)
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  rtc_wday[in] : VIP-RTC. (wday)
 * @return Calendar-time. (wday)
 */
static
inline
int rtc2tm_wday( unsigned char rtc_wday )
{
    /****start****/

    return (rtc_wday == ((unsigned char) 7)) ? 0 : ((int) rtc_wday);
}

/**
 * @fn int rtc2tm( const unsigned char * p_rtc, struct tm * p_tm )
 * @brief  Convert VIP-RTC to calendar-time.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_tm[in] : Calendar-time.
 * @param  p_rtc[out] : VIP-RTC.
 * @return It's 0 in case of success.
 */
static
inline
int rtc2tm( const unsigned char * p_rtc, struct tm * p_tm )
{
    /****start****/

    /* Arguments is checked. */
    if ( (p_rtc != NULL)
        && (p_tm != NULL)
    )
    {   /* Valid arguments. -> Convert VIP-RTC to calendar-time. */
        unsigned short rtc_year = ((((unsigned short) p_rtc[0]) << 0) & ((unsigned short) 0x00FF)) |
                                  ((((unsigned short) p_rtc[1]) << 8) & ((unsigned short) 0xFF00));
        p_tm->tm_year = rtc2tm_year(rtc_year);
        p_tm->tm_mon  = rtc2tm_mon(p_rtc[2]);
        p_tm->tm_mday = rtc2tm_mday(p_rtc[3]);
        p_tm->tm_hour = rtc2tm_hour(p_rtc[4]);
        p_tm->tm_min  = rtc2tm_min(p_rtc[5]);
        p_tm->tm_sec  = rtc2tm_sec(p_rtc[6]);
        p_tm->tm_wday = rtc2tm_wday(p_rtc[7]);
        return 0; /* Successful. */
    }
    return -1; /* Failure. */
}

/* -+-+-+- */

/**
 * @fn long long tm2time( const struct tm * p_tm )
 * @brief  Convert calendar-time to time.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_tm[in] : Calendar-time.
 * @return Time.
 */
static
inline
long long tm2time( const struct tm * p_tm )
{
    /****start****/

    /* Arguments is checked. */
    if ( (p_tm != NULL)
    )
    {   /* Valid arguments. -> Convert calendar-time to time. */
        struct tm tm2 = (*p_tm); /* Use temporary because calendar-time is modified in timegm64. */
        time64_t  t2  = timegm64(&tm2);
        long long t   = t2;
        return t; /* Successful. */
    }
    return -1LL; /* Failure. */
}

/* -+-+-+- */

/**
 * @fn int time2rtc( long long t, unsigned char * p_rtc )
 * @brief  Convert time to VIP-RTC.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  t[in] : Time.
 * @param  p_rtc[out] : VIP-RTC.
 * @return It's 0 in case of success.
 */
//static
int time2rtc( long long t, unsigned char * p_rtc )
{
    /****start****/

    if ( chk_time(t)
    )
    {
        struct tm tm = { 0, };
        if ( !(_Bool)time2tm(t, &tm)
            && chk_tm(&tm)
        )
        {
            if ( (p_rtc != NULL)
                && !(_Bool)tm2rtc(&tm, p_rtc)
                && chk_rtc(p_rtc)
            )
            {
                return 0; /* Successful. */
            }
        }
    }
    return -1; /* Failure. */
}

/* -+-+-+- */

/**
 * @fn long long rtc2time( const unsigned char * p_rtc )
 * @brief  Convert VIP-RTC to time.
 * @date   2024.09.10
 * @author Kenji Masuda
 * @param  p_rtc[in] : VIP-RTC.
 * @return Time.
 */
//static
long long rtc2time( const unsigned char * p_rtc )
{
    /****start****/

    if ( chk_rtc(p_rtc)
    )
    {
        struct tm tm = { 0, };
        if ( !(_Bool)rtc2tm(p_rtc, &tm)
            && chk_tm(&tm)
        )
        {
            long long t = tm2time(&tm);
            if ( chk_time(t)
            )
            {
                return t; /* Successful. */
            }
        }
    }
    return -1LL; /* Failure. */
}

#endif /* C_VIP_RTC */
/**
 * END OF FILE
 */
