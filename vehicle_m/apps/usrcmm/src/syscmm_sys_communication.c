/*
 * syscmm_sys_communication.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_SYS_COMMUNICATION
#define C_SYSCMM_SYS_COMMUNICATION

/**
 * include
 */
#include "syscmm_wait_ack.h"
#include "syscmm_analyze.h"
#include "syscmm_state_machine.h"
#include "syscmm_sys_communication.h"

#include "compat_SYSuCOM.h" /* Compatible with SYSuCOM. */

/**
 * macro
 */
/**
 * @brief Is it ACK?
 */
#define judg_ack(_p_frame) SysCmmJudgACK((_p_frame)->header.ft)

/**
 * @brief Wait for the specified time. (Before sending.)
 */
#define send_interval_wait(_p_frame) SysCmmSendIntervalWait((_p_frame)->header.ft, (_p_frame)->data_frame[0])

/**
 * @brief Log output suppression?
 */
#define SYSCMM_LOG_OUTPUT_SUPPRESSION ((int) (settings_get_from_key("SYSCMM_LOG_OUTPUT_SUPPRESSION", 1)))
#define judg_log_output_suppression( _p_frame )                       \
({                                                                    \
    int         is_log_output_suppression = 0;                        \
    stc_frame * __p_frame                 = (stc_frame *) (_p_frame); \
                                                                      \
    /* Log output suppression? */                                     \
    if ( (__p_frame != NULL) && ((_Bool)SYSCMM_LOG_OUTPUT_SUPPRESSION) )     \
    {   /* yes -> Is suppression target? */                           \
        if (   (0)                                                    \
            || (__p_frame->header.ft == SYSCMM_FT_MASTER_CAN)         \
            || (__p_frame->header.ft == SYSCMM_FT_SLAVE_CAN)          \
            || (__p_frame->header.ft == SYSCMM_FT_MASTER_ACK)         \
            || (__p_frame->header.ft == SYSCMM_FT_SLAVE_ACK)          \
            || ((__p_frame->header.ft == SYSCMM_FT_MASTER_ANDROID) && (__p_frame->data_frame[0] == SYSCMM_CMDTYP_ANDROID_LOG_OUTPUT_REQ)) \
            || ((__p_frame->header.ft == SYSCMM_FT_MASTER_ANDROID) && (__p_frame->data_frame[0] == SYSCMM_CMDTYP_ANDROID_DIAG_CODES)) \
            || ((__p_frame->header.ft == SYSCMM_FT_MASTER_NORMAL) && (__p_frame->data_frame[4] == ((UINT_08) 0x13)) && (__p_frame->data_frame[5] == ((UINT_08) 0x23))) \
            || ((__p_frame->header.ft == SYSCMM_FT_MASTER_NORMAL) && (__p_frame->data_frame[4] == ((UINT_08) 0x14)) && (__p_frame->data_frame[5] == ((UINT_08) 0x23))) \
        )                                                             \
        {   /* yes */                                                 \
            is_log_output_suppression = 1;                            \
        }                                                             \
    }                                                                 \
    (is_log_output_suppression);                                      \
})

/**
 * @brief Enable Direct ACK response.
 */
#define SYSCMM_ENABLE_DIRECT_ACK_RESPONSE

/**
 * @brief Dump the transfer frame. (For debugging)
 */
/* # Note : In the case of Trinity, transfer frame may be pseudo frame.
            In the case of pseudo frame, it will be dumped separately later.
            Therefore, it is sufficient to dump only the first half of transfer frame here.
            For this reason, SYSCMMD_LIB_DAEMON_DEBUG_DUMP2 is used.
*/
#define SYSCMMD_LIB_DAEMON_DEBUG_DUMP_SYS_FRAME(_buf, _len)                                                                                                       \
({                                                                                                                                                                \
    stc_frame *   __p_frame                      = ((stc_frame *) (_buf));                                                                                        \
    unsigned char __frame_tmp[sizeof(stc_frame)] = "";                                                                                                            \
    size_t        __frame_tmp_len                = ((size_t) 0);                                                                                                  \
                                                                                                                                                                  \
    if ( (__p_frame != NULL) && (((size_t) __p_frame->header.dl) <= sizeof(__p_frame->data_frame)) )                                                              \
    {   /* Select valid information. */                                                                                                                           \
        (void) memcpy(__frame_tmp + __frame_tmp_len, (unsigned char *) &__p_frame->header, sizeof(__p_frame->header));          __frame_tmp_len += sizeof(__p_frame->header);       \
        (void) memcpy(__frame_tmp + __frame_tmp_len, __p_frame->data_frame, ((size_t) __p_frame->header.dl)); __frame_tmp_len += ((size_t) __p_frame->header.dl); \
        (void) memcpy(__frame_tmp + __frame_tmp_len, &__p_frame->bcc, sizeof(__p_frame->bcc));                __frame_tmp_len += sizeof(__p_frame->bcc);          \
                                                                                                                                                                  \
        /* Dump the transfer frame. */                                                                                                                            \
        SYSCMMD_LIB_DAEMON_DEBUG_DUMP2(__frame_tmp, __frame_tmp_len, 1);                                                                                          \
    }                                                                                                                                                             \
    (0);                                                                                                                                                          \
})

/**
 * struct
 */
/**
 * @brief Transfer frame header for structure.
 */
typedef struct _stc_frame_header
{
    unsigned short cc;
    unsigned char  ft;
    unsigned char  si;
    unsigned char  dl;
} __attribute__ ((packed)) stc_frame_header;

/**
 * @brief Structure for the transfer frame.
 */
typedef struct _stc_frame
{
    stc_frame_header header;
    unsigned char    data_frame[(((size_t) 0x100) - (sizeof(stc_frame_header) + sizeof(unsigned char)))];
    unsigned char    bcc;
} __attribute__ ((packed)) stc_frame;

/**
 * @brief Structure for the transfer frame. (ACK)
 */
typedef struct _stc_ack
{
    unsigned short cc;
    unsigned char  ft;
    unsigned char  an;
    unsigned char  bcc;
} __attribute__ ((packed)) stc_ack;

/**
 * function (Local)
 */
/**
 * @fn unsigned short sys_calc_cc( void )
 * @brief  Calculate command counter.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return Command counter.
 */
static unsigned short sys_calc_cc( void )
{
    unsigned short cc = calc_cc(); /* Calculate command counter. */

    /****start****/

    return cc;
}

/**
 * @fn void sys_set_cc( stc_frame * p_frame )
 * @brief  Set command counter.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  p_frame[in] : Transfer frame.
 * @return -
 */
static void sys_set_cc( stc_frame * p_frame )
{
    /****start****/

    /* Set command counter. */
    p_frame->header.cc = sys_calc_cc();
    return;
}

/**
 * @fn unsigned char sys_calc_bcc( stc_frame * p_frame )
 * @brief  Calculate block check character.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  p_frame[in] : Transfer frame.
 * @return Block check character.
 */
static unsigned char sys_calc_bcc( stc_frame * p_frame )
{
    unsigned char bcc   = 0x00;
    stc_ack *     p_ack = (stc_ack *) (void *) p_frame;

    /****start****/

    /* Is it ACK? */
    if ( judg_ack(p_frame) )
    {   /* yes -> Calculate block check character. */
        calc_bcc((const unsigned char *) p_ack, (unsigned long) (sizeof(p_ack->cc) + sizeof(p_ack->ft) + sizeof(p_ack->an)), &bcc);
    }
    else
    {   /* no -> Calculate block check character. */
        calc_bcc((const unsigned char *) &p_frame->header, (unsigned long) sizeof(p_frame->header), &bcc);
        calc_bcc((const unsigned char *) &p_frame->data_frame[0], (unsigned long) (p_frame->header.dl), &bcc);
    }
    return bcc;
}

/**
 * @fn void sys_set_bcc( stc_frame * p_frame )
 * @brief  Set block check character.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  p_frame[in] : Transfer frame.
 * @return -
 */
static void sys_set_bcc( stc_frame * p_frame )
{
    unsigned char bcc   = sys_calc_bcc(p_frame);
    stc_ack *     p_ack = (stc_ack *) (void *) p_frame;

    /****start****/

    /* Set block check character. */
    if ( judg_ack(p_frame) ) { p_ack->bcc   = bcc; }
    else                     { p_frame->bcc = bcc; }
    return;
}

/**
 * @fn int sys_calc_bcc_chk( stc_frame * p_frame )
 * @brief  Check block check character.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  p_frame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
static int sys_calc_bcc_chk( stc_frame * p_frame )
{
    unsigned char bcc   = sys_calc_bcc(p_frame);
    stc_ack *     p_ack = (stc_ack *) (void *) p_frame;

    /****start****/

    /* Check block check character. */
    if ( judg_ack(p_frame) ) { return ((p_ack->bcc   == bcc) ? 0 : -1); }
    else                     { return ((p_frame->bcc == bcc) ? 0 : -1); }
}

/**
 * @fn void sys_ctrl_init( void )
 * @brief  Serial port management information for sys communication is initialized. (Please be sure to call before you can use these features!)
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#define ACK_WAIT_TIME_US (SYSCMM_SEND_RETRY_INTERVAL_US)
#define SEND_INTERVAL_TIME_US (300)
#define TRY_COMMUNICATION_MAX_NUM (SYSCMM_TRY_SYS_COMMUNICATION_MAX_NUM)
#define RETRY_COMMUNICATION_WAIT_TIME_US (SYSCMM_RETRY_SYS_COMMUNICATION_WAIT_TIME_US)
/*----------------------------------------------------------*/
typedef struct _stc_sys_ctrl
{
    int             fd;
    pthread_mutex_t lock;
    unsigned long   state;
    int             initialized;
} stc_sys_ctrl;
/*----------------------------------------------------------*/
static stc_sys_ctrl sys_ctrl;
/*----------------------------------------------------------*/
#define get_sys_ctrl() (&sys_ctrl) /* Get the serial port management information. */
/*----------------------------------------------------------*/
#define LOCK() _LOCK_CTRL(1) /* A critical section begins it. */
#define UNLOCK() _LOCK_CTRL(0) /* A critical section ends. */
#define _LOCK_CTRL( _is_lock )                                                                                                    \
({                                                                                                                                \
    int ret = 0;                                                                                                                  \
    stc_sys_ctrl * p_sys_ctrl = get_sys_ctrl();                                                                                   \
    if ( !(_Bool)p_sys_ctrl->initialized ) { ret = -1; }                                                                                 \
    else if ( ((_Bool)(_is_lock) ? _syscmm_mutex_lock(&p_sys_ctrl->lock) : _syscmm_mutex_unlock(&p_sys_ctrl->lock)) != 0 ) { ret = -1; } \
    else { /* Do nothing. */ }                                                                                                    \
    ret;                                                                                                                          \
})
/*----------------------------------------------------------*/
#define GET_STATE(_state) _STATE_CTRL(_state, 1) /* State is get. */
#define SET_STATE(_state) _STATE_CTRL(_state, 0) /* State is set. */
#define _STATE_CTRL(_state, _is_get)                                                        \
({                                                                                          \
    unsigned long ret = 0;                                                                  \
    stc_sys_ctrl * p_sys_ctrl = get_sys_ctrl();                                             \
    if ( !(_Bool)p_sys_ctrl->initialized ) { ret = -1; }                                           \
    else { ((_is_get) ? ((_state) = p_sys_ctrl->state) : (p_sys_ctrl->state = (_state))); } \
    ret;                                                                                    \
})
/*----------------------------------------------------------*/
static void sys_ctrl_init( void )
{
    stc_sys_ctrl * p_sys_ctrl = get_sys_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( (_Bool)p_sys_ctrl->initialized ) { return; } /* yes */

    /* First, it's filled with 0. */
    memset(p_sys_ctrl, 0x00, sizeof(*p_sys_ctrl));

    /* lock is initialized. */
    if ( !_syscmm_mutex_init(&p_sys_ctrl->lock, NULL) )
    {   /* success -> A file descriptor is initialized. */
        p_sys_ctrl->fd = -1;

        /* State is initialized. */
        p_sys_ctrl->state = 0;

        /* To initialization finish. */
        p_sys_ctrl->initialized = 1;
    }
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn int sys_ctrl_clock_start( void )
 * @brief  Serial port clock start. (Be sure to lock when you call!)
 * @date   2018.03.09
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#define sys_ctrl_clock_start() /* Must be implemented for each architecture. (If you do not need it, leave it as is) */

/**
 * @fn int sys_ctrl_clock_stop( void )
 * @brief  Serial port clock stop. (Be sure to lock when you call!)
 * @date   2018.03.09
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
#define sys_ctrl_clock_stop() /* Must be implemented for each architecture. (If you do not need it, leave it as is) */

/**
 * @fn int sys_ctrl_config( int fd )
 * @brief  The state of the serial port is changed. (Be sure to lock when you call!)
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
static int sys_ctrl_config( int fd )
{
#ifdef LINUX_TEST
    return 0;
#else /* LINUX_TEST */
    int             ret = -1;
    struct termios2 termios;

    /****start****/

    /* First, it's filled with 0. */
    memset(&termios, 0x00, sizeof(termios));

/* ## Here, you will decide the status of the serial port ## Start */
    memset( &termios, 0, sizeof(termios) );
    termios.c_cflag     = BOTHER | CS8 | CLOCAL | CREAD ;
    termios.c_oflag     = 0;
    termios.c_iflag     = 0;
    termios.c_cc[VTIME] = 0;
    termios.c_cc[VMIN]  = 0;
    termios.c_ispeed    = 1200000;
    termios.c_ospeed    = 1200000;
/* ## Here, you will decide the status of the serial port ## End */
    /* The state of the serial port is changed. */
    if ( !SYSuCOM_ioctl(fd, TCSETS2, &termios) )
    {   /* success -> It should be clear rx. */
        if ( !SYSuCOM_tcflush(fd, TCIFLUSH) ) { ret = 0; } /* success */
    }
    return ret;
#endif /* LINUX_TEST */
}

/**
 * @fn int sys_ctrl_open( const char * uart_port_name )
 * @brief  A file (Serial port for sys communication) is opened. (Be sure to lock when you call!)
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  uart_port_name[in] : The name of the uart port.
 * @return File descriptor.
 */
static int sys_ctrl_open( const char * uart_port_name )
{
    int            fd         = -1;
    int            ret        = -1;
    stc_sys_ctrl * p_sys_ctrl = get_sys_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_sys_ctrl->initialized ) { return -1; } /* no */

    /* Is it already opened? */
    if ( p_sys_ctrl->fd >= 0 ) { return -1; } /* yes */

    /* An argument is checked. */
    if ( uart_port_name == NULL ) { return -1; } /* error */

    /* A file (Serial port for sys communication) is opened. */
    if ( (fd = SYSuCOM_open(uart_port_name, O_RDWR)) >= 0 )
    {   /* success -> A serial port is adjusted. */
        if ( !(_Bool)sys_ctrl_config(fd) )
        {   /* success */
            sys_ctrl_clock_start(); /* Serial port clock start. */
            ret = (p_sys_ctrl->fd = fd);
        }
        else { SYSuCOM_close(fd); } /* error */
    }
    return ret;
}

/**
 * @fn int sys_ctrl_close( void )
 * @brief  A file (Serial port for sys communication) is closed. (Be sure to lock when you call!)
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int sys_ctrl_close( void )
{
    int            ret        = -1;
    stc_sys_ctrl * p_sys_ctrl = get_sys_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_sys_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_sys_ctrl->fd >= 0 )
    {   /* yes -> A file (Serial port for sys communication) is closed. */
        sys_ctrl_clock_stop(); /* Serial port clock stop. */
        SYSuCOM_close(p_sys_ctrl->fd);
        p_sys_ctrl->fd = -1;
        ret = 0;
    }
    return ret;
}

/**
 * @fn int sys_ctrl_communication( void * buf, size_t count, int is_read )
 * @brief  A file (Serial port for sys communication) is read (or written). (Be sure to lock when you call!)
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  buf[in/out] : Data.
 * @param  count[in] : The size of the data.
 * @param  is_read[in] : When reading, it's true.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define sys_ctrl_read_or_write(_fd, _buf, _size, _is_read) ((_is_read) ? SYSuCOM_read_safe((_fd), (char *) (_buf), (_size), TRY_COMMUNICATION_MAX_NUM, RETRY_COMMUNICATION_WAIT_TIME_US) : SYSuCOM_write_safe((_fd), (char *) (_buf), (_size), TRY_COMMUNICATION_MAX_NUM, RETRY_COMMUNICATION_WAIT_TIME_US))
/*----------------------------------------------------------*/
static int sys_ctrl_communication( void * buf, size_t count, int is_read )
{
    int            ret        = -1;
    stc_sys_ctrl * p_sys_ctrl = get_sys_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_sys_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_sys_ctrl->fd >= 0 )
    {   /* yes -> A file (Serial port for sys communication) is read (or written). */
        ret = ((sys_ctrl_read_or_write(p_sys_ctrl->fd, buf, count, is_read) == (ssize_t)count) ? 0 : -1);
    }
    return ret;
}
/*----------------------------------------------------------*/
#define sys_ctrl_read(a,b) sys_ctrl_communication((void *)(a), (size_t)(b), 1)
#define sys_ctrl_write(a,b) sys_ctrl_communication((void *)(a), (size_t)(b), 0)
/*----------------------------------------------------------*/

/**
 * @fn int sys_ctrl_recv_frame( stc_frame * p_frame )
 * @brief  Read the transfer frame. (Be sure to lock when you call!)
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  p_frame[out] : Transfer frame.
 * @return It's 0 in case of success.
 */
static int sys_ctrl_recv_frame( stc_frame * p_frame )
{
    int ret = -1;

    /****start****/

    /* An argument is checked. */
    if ( p_frame == NULL ) { return -1; } /* error */

    /* First, it's filled with 0. */
    memset(p_frame, 0x00, sizeof(*p_frame));

    /* Header is read. */
    if ( !(_Bool)sys_ctrl_read(&p_frame->header, sizeof(p_frame->header)) )
    {   /* success -> Is it ACK? */
        if ( judg_ack(p_frame) )
        {   /* yes -> Reading completion. */
            ret = 0;
        }
        else
        {   /* no -> Data is read. */
/* ## To modify here the transfer frame header, if necessary ## Start */
/* ## To modify here the transfer frame header, if necessary ## End */
            if ( (p_frame->header.dl <= sizeof(p_frame->data_frame)) && !(_Bool)sys_ctrl_read(&p_frame->data_frame[0], p_frame->header.dl) )
            {   /* success -> bcc is read. */
                if ( !(_Bool)sys_ctrl_read(&p_frame->bcc, 1) )
                {   /* success -> Reading completion. */
                    ret = 0;
                }
            }
        }
    }
#ifdef SYSCMM_ENABLE_DIRECT_ACK_RESPONSE

    if ( !(_Bool)ret )
    {   /* Check event type. */
        if ( (_Bool)SysCmmFrameJudgSuccessfulRecvEvent(p_frame->header.ft, p_frame->data_frame[0]) ) { ret = -1; } /* error */
        else
        {   /* success -> Check block check character. */
            if ( !(_Bool)sys_calc_bcc_chk(p_frame) )
            {   /* success -> Is it ACK? */
                if ( !judg_ack(p_frame) )
                {   /* no (Normal frame) -> Check command counter. */
                    if ( !(0x0001 <= p_frame->header.cc && p_frame->header.cc <= 0x7FFF) ) { ret = -1; } /* error */ /* This is unsigned. */
                    else
                    {   /* success -> Direct ACK response. */
                        stc_frame ack_frame;
                        memset(&ack_frame, 0x00, sizeof(ack_frame));
                        ack_frame.header.cc = p_frame->header.cc;
                        ack_frame.header.ft = SYSCMM_FT_SLAVE_ACK;
                        sys_set_bcc(&ack_frame);
                        if ( (_Bool)sys_ctrl_write(&ack_frame, sizeof(ack_frame.header)) ) { ret = -1; } /* error */
                        else {} /* success -> NOP */
                    }
                }
                else {} /* yes (ACK response) -> success -> NOP */
            }
            else { ret = -1; } /* error */
        }
    }
#endif /* SYSCMM_ENABLE_DIRECT_ACK_RESPONSE */
    return ret;
}

/**
 * @fn int sys_ctrl_send_frame( stc_frame * p_frame )
 * @brief  Write the transfer frame. (Be sure to lock when you call!)
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  p_frame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
static int sys_ctrl_send_frame( stc_frame * p_frame )
{
    int           ret   = -1;
    useconds_t    usec  = SEND_INTERVAL_TIME_US;
    size_t        count = 0;
    unsigned char buf[sizeof(stc_frame)];

    /****start****/

    /* An argument is checked. */
    if ( p_frame == NULL || (!judg_ack(p_frame) && (p_frame->header.dl > sizeof(p_frame->data_frame))) ) { return -1; } /* error */

    /* It should be clear tx. (Just in case, if necessary) */
    /* NOP */

    /* First, it's filled with 0. */
    memset(buf, 0x00, sizeof(buf));

    /* Is it ACK? */
    if ( judg_ack(p_frame) )
    {   /* yes */
        memcpy(&buf[count], (unsigned char *) &p_frame->header, sizeof(p_frame->header));
        count += sizeof(p_frame->header);

        /* Write the transfer frame. */
        if ( !(_Bool)sys_ctrl_write(buf, count) ) { ret = 0; } /* success */

        /* I wait a moment. */
//        usleep_safe(usec);
    }
    else
    {   /* no */
        memcpy(&buf[count], (unsigned char *) &p_frame->header, sizeof(p_frame->header));
        count += sizeof(p_frame->header);
        memcpy(&buf[count], &p_frame->data_frame[0], p_frame->header.dl);
        count += p_frame->header.dl;
        memcpy(&buf[count], &p_frame->bcc, 1);
        count += 1; /* This is unsigned. */

        /* I wait a moment. */
//        usleep_safe(usec);

        /* Write the transfer frame. */
//        if (   !sys_ctrl_write(&buf[0], sizeof(p_frame->header))
//            && (usleep_safe(usec),1) /* I wait a moment. */
//            && !sys_ctrl_write(&buf[sizeof(p_frame->header)], count - sizeof(p_frame->header))
//        ) { ret = 0; } /* success */
        if ( !(_Bool)sys_ctrl_write(buf, count) ) { ret = 0; } /* success */
    }
    return ret;
}

/**
 * function
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn int SysCmmFrameSysCtrlChangeNotify( int sw )
 * @brief  Serial port control state change notification.
 * @date   2015.12.21
 * @author Kenji Masuda
 * @param  sw[in] : Start serial port control in the case of true.
 * @return It's 0 in case of success.
 */
#ifdef LINUX_TEST
#define SENSOR_BUFFER_SUCCESS  (0)
#define SENSOR_BUFFER_FAILURE (-1)
static int notifySensorBufferAccState( int status )
{
    int ret = SENSOR_BUFFER_SUCCESS;

    /****start****/

    printk("########## (%d(%s), %d(%s)) [%s]\n", (int) status, (status ? "ON":"OFF"), ret, (ret != SENSOR_BUFFER_SUCCESS ? "Error":"Success"), __func__);
    return ret;
}
#define CANCTRL_SUCCESS  (0)
#define CANCTRL_FAILURE (-1)
static int notifyCanCtrlAccState( int status )
{
    int ret = CANCTRL_SUCCESS;

    /****start****/

    printk("########## (%d(%s), %d(%s)) [%s]\n", (int) status, (status ? "ON":"OFF"), ret, (ret != CANCTRL_SUCCESS ? "Error":"Success"), __func__);
    return ret;
}
#define sys_ctrl_wake_lock(a) /* Control wake lock for SYSuCOM port. (Dummy) */
#else /* LINUX_TEST */
#include <sensor_buffer.h>
#include <can_control.h>
#include "syscmm_wakelock.h"
static void sys_ctrl_wake_lock( int sw )
{
//    const char * cmd    = (sw ? "echo SYSuCOM_port > /sys/power/wake_lock" : "echo SYSuCOM_port > /sys/power/wake_unlock");
//    int          status = -1;

    /****start****/

    /* Control wake lock for SYSuCOM port. */
//    status = system(cmd);
//    if ( !(WIFEXITED(status) && (((int) WEXITSTATUS(status)) == 0)) )
    if ( SysCmmWakeLock("SYSuCOM_port""\n", sw) )
    {   /* error -> System abort!! */
        SYSCMMD_ABORT("Control wake lock for SYSuCOM port failed.");
    }
    return;
}
#endif /* LINUX_TEST */
static void notifySensorBufferAccStateWrap( int status ) /* Notification to Sensorbufd. (Wrapper) */
{
    /****start****/

    /* Notification to Sensorbufd. */
    if ( notifySensorBufferAccState(status) != SENSOR_BUFFER_SUCCESS )
    {   /* error */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>$ Notification to Sensorbufd failed. : %s\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__, (status ? "ON" : "OFF"));
    }
    return;
}
static int notifySensorBufferCtrlStatus = 0; /* Sensorbufd notification status. (0:Deactive, 1:Active, 2:Processed active) */
static void notifySensorBufferCtrl( int sw )
{
    /****start****/

    /* Check Sensorbufd notification status. */
    if ( 0 ) {}
    else if ( notifySensorBufferCtrlStatus == 0 )
    {   /* Sensorbufd notification status is deactive. */
        if ( sw )
        {   /* ON -> Notify ON to Sensorbufd. */
            notifySensorBufferAccStateWrap(1);

            /* To active. */
            notifySensorBufferCtrlStatus = 1;
        }
        else
        {   /* OFF -> Can not happen. -> System abort!! */
            SYSCMMD_ABORT("It can not happen with Sensorbufd notification control. (Sensorbufd notification status goes deactive from deactive)");
        }
    }
    else if ( notifySensorBufferCtrlStatus == 1 )
    {   /* Sensorbufd notification status is active. */
        if ( sw )
        {   /* ON -> Can not happen. -> System abort!! */
            SYSCMMD_ABORT("It can not happen with Sensorbufd notification control. (Sensorbufd notification status goes active from active)");
        }
        else
        {   /* OFF -> To deactive. */
            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>$ OFF was not notified to Sensorbufd.\n"
                , (int) syscall(SYS_gettid), (int) getpid(), __func__);
            notifySensorBufferCtrlStatus = 0;
        }
    }
    else if ( notifySensorBufferCtrlStatus == 2 )
    {   /* Sensorbufd notification status is processed active. */
        if ( sw )
        {   /* ON -> Can not happen. -> System abort!! */
            SYSCMMD_ABORT("It can not happen with Sensorbufd notification control. (Sensorbufd notification status goes processed active from processed active)");
        }
        else
        {   /* OFF -> To deactive. */
            notifySensorBufferCtrlStatus = 0;
        }
    }
    return;
}
static void notifySensorBufferCtrl_InSend( stc_frame * p_frame )
{
    /****start****/

    /* Arguments is checked. */
    if ( p_frame == NULL )
    { /* Invalid arguments. -> System abort!! */
        SYSCMMD_ABORT("It can not happen with Sensorbufd notification control. (Invalid arguments in notifySensorBufferCtrl_InSend)");
        return;
    }

    /* Target command? */
    if ( 0 ) {}
    else if (   (1)
             && (p_frame->header.ft == SYSCMM_FT_SLAVE_ANDROID)
             && (p_frame->header.dl == 2)
             && (p_frame->data_frame[0] == SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_RES)
             && (p_frame->data_frame[1] == 0x80)
    )
    {   /* yes -> Check Sensorbufd notification status. */
        if ( 0 ) {}
        else if ( notifySensorBufferCtrlStatus == 0 )
        {   /* Sensorbufd notification status is deactive. -> Can not happen. -> System abort!! */
            SYSCMMD_ABORT("It can not happen with Sensorbufd notification control. (Because it is deactive, so it can not happen)");
        }
        else if ( notifySensorBufferCtrlStatus == 1 )
        {   /* Sensorbufd notification status is active. -> Notify OFF to Sensorbufd. */
            notifySensorBufferAccStateWrap(0);

            /* To processed active. */
            notifySensorBufferCtrlStatus = 2;
        }
        else if ( notifySensorBufferCtrlStatus == 2 )
        {   /* Sensorbufd notification status is processed active. */
            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT ">>$ OFF notified to Sensorbufd.\n"
                , (int) syscall(SYS_gettid), (int) getpid(), __func__);
        }
    }
    return;
}
static int SysCmmFrameSysCtrlChangeNotify( int sw )
{
    int ret = 0;

    /****start****/

    /* Control wake lock for SYSuCOM port. */
    sys_ctrl_wake_lock(!!sw);

    /* Notification to Sensorbufd. */
//    if ( notifySensorBufferAccState(!!sw) != SENSOR_BUFFER_SUCCESS ) { ret = -1; } /* error */
    notifySensorBufferCtrl(!!sw);

    /* Notification to CanCtrl. */
    if ( notifyCanCtrlAccState(!!sw) != CANCTRL_SUCCESS ) { ret = -1; } /* error */

/* ## Interim measures for the cranking ## Start */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
    /* Serial port stop notification? */
    if ( !sw )
    {   /* yes -> Force clears the response waiting. */
        int        cc           = 0;
        int        num          = 0;
        static int totalCallNum = 0;
        static int totalNum     = 0;

        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        totalCallNum++;

        /* Get connected app client socket. (LOOP) */
        for ( cc = (int) 0x00008001; cc <= (int) 0x0000FFFF; cc++ )
        {   /* Get connected app client socket. (Clear response waiting here.) */
            if ( connect_app_queue_get_fd(cc) >= 0 ) /* ## Note for the irregular call!! */
            {   /* success -> Incrementing the response waiting clear number. */
                num++;
                SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Can not wait for a response to cc=0x%04x.\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, cc);
            }
        }

        totalNum += num;
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Total %d (%d total so far), did not wait for a response. (%d times call)\n"
            , (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) num, (int) totalNum, (int) totalCallNum);
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-.-\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    }

#endif /* LINUX_TEST */
/* ## Interim measures for the cranking ## End */
/* ## Here, please add the action that is required at the time of open / close of the serial port. ## */

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "sw=%s, ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (sw ? "ON":"OFF"), ret, (ret < 0 ? "Error":"Success"));
    return ret;
}
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @brief Dummy functions.
 */
/* -+-+-+- */
static
void notifySensorBufferCtrl_InSend( stc_frame * p_frame )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p_frame;

    return;
}
/* -+-+-+- */
static
int SysCmmFrameSysCtrlChangeNotify( int sw )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) sw;

    return 0;
}
/* -+-+-+- */
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

/**
 * @fn void SysCmmFrameInit( void )
 * @brief  Initialize the transfer frame transmission and reception.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmFrameInit( void )
{
    /****start****/
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Serial port management information for sys communication is initialized. */
    sys_ctrl_init();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return ;
}

/**
 * @fn int SysCmmFrameStart( const char * name )
 * @brief  Transfer frame transmission and reception start.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  name[in] : Serial port name.
 * @return File descriptor.
 */
int SysCmmFrameStart( const char * name )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "name=%s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, name);

    /* A file (Serial port for sys communication) is opened. */
    ret = sys_ctrl_open(name);

    /* Serial port control state change notification. (ON) */
    if ( ret >= 0 ) { SysCmmFrameSysCtrlChangeNotify(1); }

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmFrameStop( void )
 * @brief  Transfer frame transmission and reception stop.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmFrameStop( void )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* A file (Serial port for sys communication) is closed. */
    ret = sys_ctrl_close();

    /* Serial port control state change notification. (OFF) */
    if ( !(_Bool)ret ) { SysCmmFrameSysCtrlChangeNotify(0); }

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmFrameRecv( SysCmmFrame * pFrame )
 * @brief  Read the transfer frame.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
int SysCmmFrameRecv( SysCmmFrame * pFrame )
{
    int       ret = -1;
    stc_frame frame;

    /****start****/

    /* An argument is checked. */
    if ( pFrame == NULL ) { return -1; } /* error */

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Read the transfer frame. */
    ret = sys_ctrl_recv_frame(&frame);

#ifdef CONFIG_ENABLE_DAEMON_DEBUG
//    {
//    SysCmmState   state                    = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
//    SysCmmEvent   event                    = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
//    const char *  stringState              = "Not be parsed";
//    const char *  stringEvent              = "Not be parsed";
//    const char *  stringFrameType          = "Not be parsed";
//    const char *  stringAndroidCommandType = "Not be parsed";
//    int           bcc_chk_ret              = sys_calc_bcc_chk(&frame);
//    unsigned char bcc                      = sys_calc_bcc(&frame);
//    int           judg_ack_ret             = judg_ack(&frame);
//    int           event_chk_ret            = SysCmmAnalyseRecvFrame(&event, (GET_STATE(state),state), frame.header.ft, frame.data_frame[0], &stringState, &stringEvent, &stringFrameType, &stringAndroidCommandType);
//    SYSCMMD_LIB_DAEMON_DEBUG_DUMP(&frame, sizeof(frame));
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "RECV        >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (ret < 0 ? "Error":"Success"));
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "BCC   Check >> %s Calc:(0x%02x) Raw:(0x%02x)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!bcc_chk_ret ? "OK" : "NG"), bcc, (judg_ack_ret ? ((stc_ack *)&frame)->bcc : frame.bcc));
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT Check >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!event_chk_ret ? "OK" : "NG"));
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "STATE       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringState);
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringEvent);
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "FRAME       >> cc:(0x%04x), dl:(%03d), ft:(%s:[%s]), androidCmdType:(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
//        , (int) frame.header.cc, (judg_ack_ret ? 0 : (int) frame.header.dl), stringFrameType, (judg_ack_ret ? "ACK" : "NML"), stringAndroidCommandType);
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
//    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
    UNLOCK(); /* ## UNLOCK ## */

    /* Set header. */
    pFrame->header.cc = frame.header.cc;
    pFrame->header.ft = frame.header.ft;
    *((unsigned char *) &pFrame->header.si) = frame.header.si;
    pFrame->header.dl = frame.header.dl;

    /* Set data frame. */
    memcpy(pFrame->dataFrame, frame.data_frame, sizeof(frame.data_frame));

    /* Set block check character. */
    pFrame->bcc = frame.bcc;
#ifdef SYSCMM_ENABLE_DIRECT_ACK_RESPONSE

    if ( !(_Bool)ret )
    {   /* success -> Is it ACK? */
        if ( !judg_ack(&frame) )
        {   /* no (Normal frame) -> Send ACK asynchronously. (For log output) */
            if ( SysCmmSendAck(frame.header.cc) ) {} /* error -> NOP */
        }
        else
        {   /* yes (ACK response) -> Quit ACK waiting. */
            if ( (_Bool)SysCmmAckWakeup(frame.header.cc) ) { ret = -1; } /* error */
        }
    }
#else /* SYSCMM_ENABLE_DIRECT_ACK_RESPONSE */

    /* Check the event type. */
    if ( SysCmmFrameJudgSuccessfulRecvEvent(frame.header.ft, frame.data_frame[0]) ) { ret = -1; } /* error */

    if ( !ret )
    {   /* success -> Check block check character. */
        if ( !sys_calc_bcc_chk(&frame) )
        {   /* success -> Is it ACK? */
            if ( !judg_ack(&frame) )
            {   /* no -> Send ACK asynchronously */
                if ( !(0x0001 <= frame.header.cc && frame.header.cc <= 0x7FFF) ) { ret = -1; } /* error */
                else
                if ( SysCmmSendAck(frame.header.cc) ) { ret = -1; } /* error */
            }
            else
            {   /* yes -> ACK response. */
                if ( SysCmmAckWakeup(frame.header.cc) ) { ret = -1; } /* error */
            }
        }
        else { ret = -1; } /* error */
    }
#endif /* SYSCMM_ENABLE_DIRECT_ACK_RESPONSE */
    return ret;
}

/**
 * @fn int SysCmmFrameSend( SysCmmFrame * pFrame )
 * @brief  Write the transfer frame.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @return It's 0 in case of success. (Time-out in the case of 1)
 */
int SysCmmFrameSend( SysCmmFrame * pFrame )
{
    int       ret = -1;
    stc_frame frame;

    /****start****/

    /* An argument is checked. */
    if ( pFrame == NULL ) { return -1; } /* error */

    /* Set header. */
    frame.header.cc = pFrame->header.cc;
    frame.header.ft = pFrame->header.ft;
    frame.header.si = *((unsigned char *) &pFrame->header.si);
    frame.header.dl = pFrame->header.dl;

    /* Set data frame. */
    memcpy(frame.data_frame, pFrame->dataFrame, sizeof(frame.data_frame));

    /* Set block check character. */
    frame.bcc = pFrame->bcc;

    /* Check the event type. */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
    if ( (_Bool)SysCmmFrameJudgSuccessfulSendEvent(frame.header.ft, frame.data_frame[0]) )
    {   /* error */
#ifdef CONFIG_ENABLE_DAEMON_DEBUG
        if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        SYSCMMD_LIB_DAEMON_DEBUG_DUMP(&frame, sizeof(frame));
        {
        SysCmmState  state                    = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
        SysCmmEvent  event                    = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
        const char * stringState              = "Not be parsed";
        const char * stringEvent              = "Not be parsed";
        const char * stringFrameType          = "Not be parsed";
        const char * stringAndroidCommandType = "Not be parsed";
        int          judg_ack_ret             = judg_ack(&frame);
        int          event_chk_ret            = SysCmmAnalyseSendFrame(&event, (GET_STATE(state),state), frame.header.ft, frame.data_frame[0], &stringState, &stringEvent, &stringFrameType, &stringAndroidCommandType); /* This is unsigned. */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "SEND        >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, "Nop");
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT Check >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!(_Bool)event_chk_ret ? "OK" : "NG"));
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "STATE       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringState);
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringEvent);
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "FRAME       >> cc:(0x%04x), dl:(%03d), ft:(%s:[%s]), androidCmdType:(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
            , (int) frame.header.cc, (judg_ack_ret ? 0 : (int) frame.header.dl), stringFrameType, (judg_ack_ret ? "ACK" : "NML"), stringAndroidCommandType);
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        }
        UNLOCK(); /* ## UNLOCK ## */
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
        return -1;
    } /* error */
#endif /* LINUX_TEST */

    /* Set command counter. */
    if ( frame.header.cc == 0 ) { sys_set_cc(&frame); } /* This is unsigned. */

    /* Set block check character. */
    sys_set_bcc(&frame);

    /* ACK response waiting. */
    if ( (_Bool)SysCmmAckWaitTopHalf(frame.header.cc) )
    {   /* error */
#ifdef CONFIG_ENABLE_DAEMON_DEBUG
        if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        SYSCMMD_LIB_DAEMON_DEBUG_DUMP(&frame, sizeof(frame));
        {
        SysCmmState  state                    = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
        SysCmmEvent  event                    = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
        const char * stringState              = "Not be parsed";
        const char * stringEvent              = "Not be parsed";
        const char * stringFrameType          = "Not be parsed";
        const char * stringAndroidCommandType = "Not be parsed";
        int          judg_ack_ret             = judg_ack(&frame);
        int          event_chk_ret            = SysCmmAnalyseSendFrame(&event, (GET_STATE(state),state), frame.header.ft, frame.data_frame[0], &stringState, &stringEvent, &stringFrameType, &stringAndroidCommandType); /* This is unsigned. */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "SEND        >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, "Nop");
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT Check >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!(_Bool)event_chk_ret ? "OK" : "NG"));
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "STATE       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringState);
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringEvent);
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "FRAME       >> cc:(0x%04x), dl:(%03d), ft:(%s:[%s]), androidCmdType:(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
            , (int) frame.header.cc, (judg_ack_ret ? 0 : (int) frame.header.dl), stringFrameType, (judg_ack_ret ? "ACK" : "NML"), stringAndroidCommandType);
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
        }
        UNLOCK(); /* ## UNLOCK ## */
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "cc:(0x%04x) : ACK response waiting failure!! (TopHalf)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) frame.header.cc);
        return -1;
    }

    /* Wait for the specified time. (Before sending.) */
    send_interval_wait(&frame);

    /* Add a marker for bootkpi. */
    if ( (frame.header.ft == SYSCMM_FT_SLAVE_ANDROID) && (frame.data_frame[0] == SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP) ) { _syscmm_bootkpi_marker_entry("StartCompInd"); }

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
    if ( !(_Bool)judg_log_output_suppression(&frame) )
    {
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
//    SYSCMMD_LIB_DAEMON_DEBUG_DUMP(&frame, sizeof(frame));
    SYSCMMD_LIB_DAEMON_DEBUG_DUMP_SYS_FRAME(&frame, sizeof(frame));
    }

    /* Notification to Sensorbufd. */
    notifySensorBufferCtrl_InSend(&frame);

#ifdef SYSCMM_ENABLE_DIRECT_ACK_RESPONSE
    if ( frame.header.ft == SYSCMM_FT_SLAVE_ACK ) { ret = 0; } /* Already ACK Sent! (For log output) */
    else
#endif /* SYSCMM_ENABLE_DIRECT_ACK_RESPONSE */
    {
    /* Write the transfer frame. */
    ret = sys_ctrl_send_frame(&frame);
    }

#ifdef CONFIG_ENABLE_DAEMON_DEBUG
    if ( !(_Bool)judg_log_output_suppression(&frame) )
    {
    {
    SysCmmState  state                    = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
    SysCmmEvent  event                    = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
    const char * stringState              = "Not be parsed";
    const char * stringEvent              = "Not be parsed";
    const char * stringFrameType          = "Not be parsed";
    const char * stringAndroidCommandType = "Not be parsed";
    int          judg_ack_ret             = judg_ack(&frame);
    int          event_chk_ret            = SysCmmAnalyseSendFrame(&event, (GET_STATE(state),state), frame.header.ft, frame.data_frame[0], &stringState, &stringEvent, &stringFrameType, &stringAndroidCommandType); /* This is unsigned. */
#ifdef LINUX_TEST
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "SEND        >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (ret < 0 ? "Error":"Success"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT Check >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!event_chk_ret ? "OK" : "NG"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "STATE       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringState);
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringEvent);
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "FRAME       >> cc:(0x%04x), dl:(%03d), ft:(%s:[%s]), androidCmdType:(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
        , (int) frame.header.cc, (judg_ack_ret ? 0 : (int) frame.header.dl), stringFrameType, (judg_ack_ret ? "ACK" : "NML"), stringAndroidCommandType);
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
#else /* LINUX_TEST */
/* # Note : Reduces debug logs. Contents are the same. */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT
        "%s"
        " : "
        "%s%s"
        " / "
        "state=(%s)"
        " / "
        "frame=(cc=0x%04x, dl=%d, ft=%s:[%s], androidCmdType=%s)"
        "\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , (ret < 0 ? "NG" : "OK")
        , stringEvent
        , (!(_Bool)event_chk_ret ? "" : "-NG")
        , stringState
        , (int) frame.header.cc, (judg_ack_ret ? 0 : (int) frame.header.dl), stringFrameType, (judg_ack_ret ? "ACK" : "NML"), stringAndroidCommandType
    );
#endif /* LINUX_TEST */
    }
    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
    UNLOCK(); /* ## UNLOCK ## */

    /* ACK response waiting. */
    switch ( SysCmmAckWaitBtmHalf(!(!(_Bool)ret && !judg_ack(&frame)), ACK_WAIT_TIME_US) )
    {
    case 1: /* timeout */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "cc:(0x%04x) : No ACK response!!\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) frame.header.cc);
        pFrame->header.cc = frame.header.cc; /* Updated CC for retry. */
        ret = 1;
        break;
    case -1: /* error */
        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "cc:(0x%04x) : ACK response waiting failure!!\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) frame.header.cc);
        ret = -1;
        break;
    default: /* success */
        /* NOP */
        break;
    }
    return ret;
}

/**
 * @fn int SysCmmFrameState( SysCmmFrame * pFrame, int isPermitStateChg )
 * @brief  The state machine for communication between the CPU.
 * @date   2015.04.29
 * @author Kenji Masuda
 * @param  pFrame[in] : Transfer frame.
 * @param  isPermitStateChg[in] : State change permission. (It will allow a change in the case of true.)
 * @return It's 0 in case of success.
 */
int SysCmmFrameState( SysCmmFrame * pFrame, int isPermitStateChg )
{
    int         ret      = -1;
    SysCmmState oldState = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
    SysCmmState state    = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
    SysCmmEvent event    = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
    stc_frame   frame;

    /****strart****/

    /* An argument is checked. */
    if ( pFrame == NULL ) { return -1; } /* error */

    /* Set header. */
    frame.header.cc = pFrame->header.cc;
    frame.header.ft = pFrame->header.ft;
    frame.header.si = *((unsigned char *) &pFrame->header.si);
    frame.header.dl = pFrame->header.dl;

    /* Set data frame. */
    memcpy(frame.data_frame, pFrame->dataFrame, sizeof(frame.data_frame));

    /* Set block check character. */
    frame.bcc = pFrame->bcc;

//    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
//    SYSCMMD_LIB_DAEMON_DEBUG_DUMP(&frame, sizeof(frame));

    /* State is get. */
    if ( !GET_STATE(state) ) /* This is unsigned. */
    {   /* success -> Keep save the old state. */
        oldState = state;

        /* I will convert the transfer frame in the event. */
        if ( !(_Bool)SysCmmFrameToRecvEvent(&event, pFrame->header.ft, pFrame->dataFrame[0]) )
        {   /* success -> The state machine for communication between the CPU. */
            if ( !(_Bool)SysCmmStateMachine(&state, event, pFrame) )
            {   /* success -> State is set. */
                if ( (oldState == state) || !isPermitStateChg ) { ret = 0; } /* success -> NOP */
                else
                if ( !SET_STATE(state) ) { ret = 0; } /* success */ /* This is unsigned. */
                else { /* Do nothing. */ }
            }
        }
    }

#ifdef CONFIG_ENABLE_DAEMON_DEBUG
    if ( !judg_log_output_suppression(&frame) )
    {
    if ( frame.header.cc == 0 ) /* This is unsigned. */
    {
    SysCmmEvent   valueEvent               = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
    const char *  stringState              = "Not be parsed";
    const char *  stringEvent              = "Not be parsed";
    const char *  stringFrameType          = "Not be parsed";
    const char *  stringAndroidCommandType = "Not be parsed";
    int           event_chk_ret            = SysCmmAnalyseRecvFrame(&valueEvent, 0, frame.header.ft, frame.data_frame[0], &stringState, &stringEvent, &stringFrameType, &stringAndroidCommandType);
    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "Dummy frame. (from Upper)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "SM          >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (ret < 0 ? "Error":"Success"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT Check >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!(_Bool)event_chk_ret ? "OK" : "NG"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "STATE       >> %s => %s(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, SysCmmStateToString(oldState), SysCmmStateToString(state), (isPermitStateChg ? "Allow change":"Disallow change"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringEvent);
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "FRAME       >> cc:(0xXXXX), dl:(%03d), ft:(%s:[%s]), androidCmdType:(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, frame.header.dl, stringFrameType, "DMY", stringAndroidCommandType);
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    UNLOCK(); /* ## UNLOCK ## */
    }
    else
    {
    SysCmmEvent   valueEvent               = SYSCMM_EVENT_TYPE_NUM; /* Initialized with the unlikely value. */
    const char *  stringState              = "Not be parsed";
    const char *  stringEvent              = "Not be parsed";
    const char *  stringFrameType          = "Not be parsed";
    const char *  stringAndroidCommandType = "Not be parsed";
    int           bcc_chk_ret              = sys_calc_bcc_chk(&frame);
    unsigned char bcc                      = sys_calc_bcc(&frame);
    int           judg_ack_ret             = judg_ack(&frame);
    int           event_chk_ret            = SysCmmAnalyseRecvFrame(&valueEvent, 0, frame.header.ft, frame.data_frame[0], &stringState, &stringEvent, &stringFrameType, &stringAndroidCommandType);
    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
//    SYSCMMD_LIB_DAEMON_DEBUG_DUMP(&frame, sizeof(frame));
    SYSCMMD_LIB_DAEMON_DEBUG_DUMP_SYS_FRAME(&frame, sizeof(frame));
#ifdef LINUX_TEST
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "SM          >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (ret < 0 ? "Error":"Success"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "BCC   Check >> %s Calc:(0x%02x) Raw:(0x%02x)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!bcc_chk_ret ? "OK" : "NG"), bcc, (judg_ack_ret ? ((stc_ack *)&frame)->bcc : frame.bcc));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT Check >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (!event_chk_ret ? "OK" : "NG"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "STATE       >> %s => %s(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, SysCmmStateToString(oldState), SysCmmStateToString(state), (isPermitStateChg ? "Allow change":"Disallow change"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringEvent);
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "FRAME       >> cc:(0x%04x), dl:(%03d), ft:(%s:[%s]), androidCmdType:(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__
        , (int) frame.header.cc, (judg_ack_ret ? 0 : (int) frame.header.dl), stringFrameType, (judg_ack_ret ? "ACK" : "NML"), stringAndroidCommandType);
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
#else /* LINUX_TEST */
/* # Note : Reduces debug logs. Contents are the same. */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT
        "%s"
        " : "
        "%s%s"
        " / "
        "state=(%s -> %s : %s)"
        " / "
        "frame=(cc=0x%04x, dl=%d, ft=%s:[%s], androidCmdType=%s, bcc=0x%02x/0x%02x:%s)"
        "\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , (ret < 0 ? "NG" : "OK")
        , stringEvent
        , (!(_Bool)event_chk_ret ? "" : "-NG")
        , SysCmmStateToString(oldState), SysCmmStateToString(state), (isPermitStateChg ? "Allow" : "Disallow")
        , (int) frame.header.cc, (judg_ack_ret ? 0 : (int) frame.header.dl), stringFrameType, (judg_ack_ret ? "ACK" : "NML"), stringAndroidCommandType
        , bcc, (judg_ack_ret ? ((stc_ack *)(void *)&frame)->bcc : frame.bcc), (!(_Bool)bcc_chk_ret ? "OK" : "NG")
    );
#endif /* LINUX_TEST */
    UNLOCK(); /* ## UNLOCK ## */
    }
    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
//    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmFrameStateEventSpecific( SysCmmEvent event, int isPermitStateChg )
 * @brief  The state machine for communication between the CPU.
 * @date   2015.05.20
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @param  isPermitStateChg[in] : State change permission. (It will allow a change in the case of true.)
 * @return It's 0 in case of success.
 */
int SysCmmFrameStateEventSpecific( SysCmmEvent event, int isPermitStateChg )
{
    int         ret      = -1;
    SysCmmState oldState = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
    SysCmmState state    = SYSCMM_STATE_TYPE_NUM; /* Initialized with the unlikely value. */
    SysCmmFrame frame;

    /****strart****/

    /* First, it's filled with 0. */
    memset(&frame, 0x00, sizeof(frame));

//    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmFrameState(Not Recv)");

    /* State is get. */
    if ( !GET_STATE(state) )
    {   /* success -> Keep save the old state. */
        oldState = state;

        /* success -> The state machine for communication between the CPU. */
        if ( !(_Bool)SysCmmStateMachine(&state, event, &frame) )
        {   /* success -> State is set. */
            if ( (oldState == state) || !(_Bool)isPermitStateChg ) { ret = 0; } /* success -> NOP */
            else
            if ( !SET_STATE(state) ) { ret = 0; } /* success */
            else { /* Do nothing. */ }
        }
    }

#ifdef CONFIG_ENABLE_DAEMON_DEBUG
    {
    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmFrameState(Not Recv)");
#ifdef LINUX_TEST
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "SM          >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmFrameState(Not Recv)", (ret < 0 ? "Error":"Success"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "STATE       >> %s => %s(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmFrameState(Not Recv)", SysCmmStateToString(oldState), SysCmmStateToString(state), (isPermitStateChg ? "Allow change":"Disallow change"));
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "EVENT       >> %s\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmFrameState(Not Recv)", SysCmmEventToString(event));
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<=============================================================================\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmFrameState(Not Recv)");
#else /* LINUX_TEST */
/* # Note : Reduces debug logs. Contents are the same. */
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT
        "%s"
        " : "
        "%s"
        " / "
        "state=(%s -> %s : %s)"
        "\n"
        , (int) syscall(SYS_gettid), (int) getpid(), "SysCmmFrameState(Not Recv)"
        , (ret < 0 ? "NG" : "OK")
        , SysCmmEventToString(event)
        , SysCmmStateToString(oldState), SysCmmStateToString(state), ((_Bool)isPermitStateChg ? "Allow" : "Disallow")
    );
#endif /* LINUX_TEST */
    UNLOCK(); /* ## UNLOCK ## */
    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
//    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_SYS_COMMUNICATION */
/**
 * END OF FILE
 */
