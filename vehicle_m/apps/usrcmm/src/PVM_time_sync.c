/*
 * PVM_tyme_sync.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_PVM_TIME_SYNC
#define C_PVM_TIME_SYNC

/**
 * include
 */
#ifndef LINUX_TEST
#include <sys/socket.h>
#include <linux/vm_sockets.h>
#endif /* LINUX_TEST */
#include "PVM_ns_clock_if.h" /* Interface information with PVM-ns_clock. */
#include "PVM_time_sync.h"

/**
 * macro
 */
/**
 * @brief Log output.
 */
#define PVM_TIME_SYNC_LOG_PRINT(...)         SYSCMMD_LIB_DAEMON_DEBUG_PRINT(__VA_ARGS__)
#ifdef LINUX_TEST
#define PVM_TIME_SYNC_LOG_PRINT_LO(...)      PVM_TIME_SYNC_LOG_PRINT(__VA_ARGS__)
#define PVM_TIME_SYNC_LOG_ACCUMULATE(a, ...) printk(a "\n", ## __VA_ARGS__)
#else /* LINUX_TEST */
#define PVM_TIME_SYNC_LOG_PRINT_LO(...)
#define PVM_TIME_SYNC_LOG_ACCUMULATE(...)    SYSCMMD_LIB_DAEMON_DEBUG_PRINT_ACCUMULATE(__VA_ARGS__)
#endif /* LINUX_TEST */
#define PVM_TIME_SYNC_ABORT(a)               SYSCMMD_ABORT(a)

/**
 * @brief The maximum number of consecutive errors in time synchronization to PVM-ns_clock.
 */
#define TIME_SYNC_TO_PVM_NS_CLOCK_CONSECUTIVE_ERROR_MAX_NUM (2)

/**
 * function
 */
/**
 * @fn int create_PVM_ns_clock_time_msg( const unsigned char * p_rtc, T_DTIME_MSG_GPSTIME * p_PVM_ns_clock_time_msg )
 * @brief  Create PVM-ns_clock time message.
 * @date   2025.02.20
 * @author Kenji Masuda
 * @param  p_rtc[in] : VIP-RTC.
 * @param  p_PVM_ns_clock_time_msg[out] : PVM-ns_clock time message.
 * @return It's 0 in case of success.
 */
static
int create_PVM_ns_clock_time_msg( const unsigned char * p_rtc, T_DTIME_MSG_GPSTIME * p_PVM_ns_clock_time_msg )
{
    /****start****/

    /* Arguments is checked. */
    if ( (p_rtc != NULL)
        && (p_PVM_ns_clock_time_msg != NULL)
    )
    {   /* Valid arguments. -> Create PVM-ns_clock time message. */
        (void) memset(p_PVM_ns_clock_time_msg, 0x00, sizeof(*p_PVM_ns_clock_time_msg));
        p_PVM_ns_clock_time_msg->utc.year   = ((((unsigned short) p_rtc[0]) << 0) & ((unsigned short) 0x00FF)) | ((((unsigned short) p_rtc[1]) << 8) & ((unsigned short) 0xFF00));
        p_PVM_ns_clock_time_msg->utc.month  = p_rtc[2];
        p_PVM_ns_clock_time_msg->utc.date   = p_rtc[3];
        p_PVM_ns_clock_time_msg->utc.hour   = p_rtc[4];
        p_PVM_ns_clock_time_msg->utc.minute = p_rtc[5];
        p_PVM_ns_clock_time_msg->utc.second = p_rtc[6];
        p_PVM_ns_clock_time_msg->utc.week   = p_rtc[7];
        p_PVM_ns_clock_time_msg->tdsts      = DTIME_GPS_STATUS_CORRECT; /* Always correct. */
        return 0; /* Successful. */
    }
    return -1; /* Failure. */
}

/**
 * @fn void time_sync_to_PVM_ns_clock( const unsigned char * p_rtc )
 * @brief  Time Synchronization to PVM-ns_clock.
 * @date   2025.02.20
 * @author Kenji Masuda
 * @param  p_rtc[in] : VIP-RTC.
 * @return -
 */
//static
void time_sync_to_PVM_ns_clock( const unsigned char * p_rtc )
{
#define LOCAL_LOCK(a)                                                  \
({                                                                     \
    if ( pthread_mutex_lock((a)) )                                     \
    {   /* Error. -> System abort!! */                                 \
        PVM_TIME_SYNC_ABORT("time_sync_to_PVM_ns_clock lock failed."); \
    }                                                                  \
    (0);                                                               \
})
#define LOCAL_UNLOCK(a)                                                  \
({                                                                       \
    if ( pthread_mutex_unlock((a)) )                                     \
    {   /* Error. -> System abort!! */                                   \
        PVM_TIME_SYNC_ABORT("time_sync_to_PVM_ns_clock unlock failed."); \
    }                                                                    \
    (0);                                                                 \
})
    static
    pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

    static
    int fd_PVM_ns_clock = -1;

    static
    unsigned int consecutive_error_num = 0; /* The number of consecutive errors in time synchronization to PVM-ns_clock. */

    int synchronized = 0;

    /****start****/

    LOCAL_LOCK(&lock); /* ## LOCK ## */

    /* Not connected? */
    if ( fd_PVM_ns_clock < 0 )
    {   /* Yes. -> Create socket. */
#ifdef LINUX_TEST
        int                fd   = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
        struct sockaddr_un addr = { .sun_family = AF_UNIX, .sun_path = "./PVM-ns_clock-test_server/PVM-ns_clock-test_server-unix_domain", };
#else /* LINUX_TEST */
        int                fd   = socket(AF_VSOCK, SOCK_STREAM | SOCK_CLOEXEC, 0);
        struct sockaddr_vm addr = { .svm_family = AF_VSOCK, .svm_port = PVM_NS_CLOCK_VSOCK_PORT_NO, .svm_cid = VMADDR_CID_HOST, };
#endif /* LINUX_TEST */
        if ( fd >= 0 )
        {   /* Success. -> Connect. */
            if ( !connect(fd, (struct sockaddr *) &addr, sizeof(addr)) )
            {   /* Success. */
                fd_PVM_ns_clock = fd;
                PVM_TIME_SYNC_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (Connected)\n"
                    , (int) syscall(SYS_gettid), (int) getpid(), __func__);
            }
            else
            {   /* Error. */
                PVM_TIME_SYNC_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (Connect PVM-ns_clock failed) (%d)\n"
                    , (int) syscall(SYS_gettid), (int) getpid(), __func__, errno);

                /* Close socket. (Start over next time) */
                (void) close(fd);
            }
        }
        else
        {   /* Error. */
            PVM_TIME_SYNC_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (Create socket failed) (%d)\n"
                , (int) syscall(SYS_gettid), (int) getpid(), __func__, errno);
        }
    }

    /* Connected? */
    if ( fd_PVM_ns_clock >= 0 )
    {   /* Yes. -> Create PVM-ns_clock time message. */
        T_DTIME_MSG_GPSTIME PVM_ns_clock_time_msg = { 0, }; /* PVM-ns_clock time message. */
        if ( !(_Bool)create_PVM_ns_clock_time_msg(p_rtc, &PVM_ns_clock_time_msg) )
        {   /* Success. -> Send PVM-ns_clock time message to PVM-ns_clock. */
            ssize_t len = send(fd_PVM_ns_clock, &PVM_ns_clock_time_msg, sizeof(PVM_ns_clock_time_msg), MSG_NOSIGNAL);
            if ( (len > 0) && ((size_t) len) == sizeof(PVM_ns_clock_time_msg) )
            {   /* Success. */
                synchronized = 1;
                PVM_TIME_SYNC_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (%04d/%02d/%02d-%02d:%02d:%02d[%d] (%d))\n"
                    , (int) syscall(SYS_gettid), (int) getpid(), __func__
                    , (int) PVM_ns_clock_time_msg.utc.year, (int) PVM_ns_clock_time_msg.utc.month, (int) PVM_ns_clock_time_msg.utc.date
                    , (int) PVM_ns_clock_time_msg.utc.hour, (int) PVM_ns_clock_time_msg.utc.minute, (int) PVM_ns_clock_time_msg.utc.second
                    , (int) PVM_ns_clock_time_msg.utc.week
                    , (int) PVM_ns_clock_time_msg.tdsts
                );
            }
            else
            {   /* Error. */
                PVM_TIME_SYNC_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (Send to PVM-ns_clock failed) (%d)\n"
                    , (int) syscall(SYS_gettid), (int) getpid(), __func__, errno);

                /* Close socket. (Start over next time) */
                (void) close(fd_PVM_ns_clock);
                fd_PVM_ns_clock = -1;
            }
        }
        else
        {   /* Error. */
            PVM_TIME_SYNC_LOG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (Create PVM-ns_clock time message failed)\n"
                , (int) syscall(SYS_gettid), (int) getpid(), __func__);

            /* Do not close socket because there is no need. */
        }
    }

    /* Evaluate the results. */
    if ( !synchronized )
    {
        int phase = 0;
        if ( consecutive_error_num > TIME_SYNC_TO_PVM_NS_CLOCK_CONSECUTIVE_ERROR_MAX_NUM ) /* This is unsigned. */
        {
            phase = 3;
        }
        else if ( consecutive_error_num >= TIME_SYNC_TO_PVM_NS_CLOCK_CONSECUTIVE_ERROR_MAX_NUM ) /* This is unsigned. */
        {   /* Time Synchronization to PVM-ns_clock has failed repeatedly. */
            consecutive_error_num++;
            phase = 2;
            PVM_TIME_SYNC_LOG_ACCUMULATE("Time Synchronization to PVM-ns_clock. (%u or more consecutive failures)", consecutive_error_num);
        }
        else
        {
            consecutive_error_num++;
            phase = 1;
        }
        PVM_TIME_SYNC_LOG_PRINT_LO("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (Result is NG (PHASE-%d)) (%u%s consecutive failures)\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__, phase, consecutive_error_num, ((phase == 3) ? " or more" : ""));
    }
    else
    {
        consecutive_error_num = 0;
        PVM_TIME_SYNC_LOG_PRINT_LO("[D]" DEBUG_PRINT_TITLE_FORMAT "Time Synchronization to PVM-ns_clock. (Result is OK) (%u consecutive failures)\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__, consecutive_error_num);
    }

    LOCAL_UNLOCK(&lock); /* ## UNLOCK ## */
    return;
#undef LOCAL_LOCK
#undef LOCAL_UNLOCK
}

#endif /* C_PVM_TIME_SYNC */
/**
 * END OF FILE
 */
