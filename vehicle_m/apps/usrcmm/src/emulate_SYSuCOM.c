/*
 * emulate_SYSuCOM.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_EMULATE_SYSUCOM
#define C_EMULATE_SYSUCOM

/**
 * include
 */
#include "handle_pseudo_data_frame.h" /* For handling pseudo data frame. */

#include "emulate_common.h"
#include "emulate_SYSuCOM.h"

/**
 * macro
 */
/**
 * @brief SYSuCOM transfer frame length.
 */
#define SYSUCOM_FRAME_HDR_LEN    ((size_t) 5)
#define SYSUCOM_FRAME_DF_MAX_LEN ((size_t) 250)
#define SYSUCOM_FRAME_BCC_LEN    ((size_t) 1)
#define SYSUCOM_FRAME_MAX_LEN    (SYSUCOM_FRAME_HDR_LEN + SYSUCOM_FRAME_DF_MAX_LEN + SYSUCOM_FRAME_BCC_LEN)

/**
 * @brief SYSuCOM transfer frame command counter index.
 */
#define SYSUCOM_FRAME_CC_LO_INDEX ((size_t) 0)
#define SYSUCOM_FRAME_CC_HI_INDEX ((size_t) 1)

/**
 * @brief SYSuCOM transfer frame type index.
 */
#define SYSUCOM_FRAME_FT_INDEX ((size_t) 2)

/**
 * @brief SYSuCOM transfer frame split index index.
 */
#define SYSUCOM_FRAME_SI_INDEX ((size_t) 3)

/**
 * @brief SYSuCOM transfer frame data frame length index.
 */
#define SYSUCOM_FRAME_DL_INDEX ((size_t) 4)

/**
 * @brief SYSuCOM transfer frame data frame start index.
 */
#define SYSUCOM_FRAME_DF_START_INDEX (SYSUCOM_FRAME_HDR_LEN)

/**
 * @brief SYSuCOM transfer frame bcc index.
 */
#define SYSUCOM_FRAME_BCC_INDEX(a) (SYSUCOM_FRAME_DF_START_INDEX + ((size_t) (a)))
#define SYSUCOM_FRAME_BCC_CALC_TARGET_LEN(a) (SYSUCOM_FRAME_BCC_INDEX(a)) /* BCC calculation target length. */

/**
 * @brief SYSuCOM transfer frame (ACK) length.
 */
#define SYSUCOM_ACK_LEN (SYSUCOM_FRAME_HDR_LEN)

/**
 * @brief SYSuCOM transfer frame (ACK) command counter index.
 */
#define SYSUCOM_ACK_CC_LO_INDEX ((size_t) 0)
#define SYSUCOM_ACK_CC_HI_INDEX ((size_t) 1)

/**
 * @brief SYSuCOM transfer frame (ACK) type index.
 */
#define SYSUCOM_ACK_FT_INDEX ((size_t) 2)

/**
 * @brief SYSuCOM transfer frame (ACK) ACK / NACK index.
 */
#define SYSUCOM_ACK_AN_INDEX ((size_t) 3)

/**
 * @brief SYSuCOM transfer frame (ACK) bcc index.
 */
#define SYSUCOM_ACK_BCC_INDEX ((size_t) 4)
#define SYSUCOM_ACK_BCC_CALC_TARGET_LEN (SYSUCOM_ACK_BCC_INDEX) /* BCC calculation target length. */

/**
 * global variable
 */
/**
 * @brief Emulate SYSuCOM lock.
 */
static
pthread_mutex_t emulate_SYSuCOM_lock = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() (_syscmm_mutex_lock(&emulate_SYSuCOM_lock))
#define UNLOCK() (_syscmm_mutex_unlock(&emulate_SYSuCOM_lock))

/**
 * @brief Emulate SYSuCOM status.
 */
static
int emulate_SYSuCOM_status = 0;

/**
 * @brief File descriptor for emulate SYSuCOM read.
 */
static
int emulate_SYSuCOM_read_fds[2] = { -1, -1, };

/**
 * function
 */
/**
 * @fn unsigned short calc_cc_SYSuCOM( void )
 * @brief  Calculate command counter.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  -
 * @return Command counter.
 */
static
unsigned short calc_cc_SYSuCOM( void )
{
#define LOCAL_LOCK() (_syscmm_mutex_lock(&lock))
#define LOCAL_UNLOCK() (_syscmm_mutex_unlock(&lock))
    const unsigned long cc_min = 0x00000001UL;
    const unsigned long cc_max =
#ifdef LINUX_TEST
        0x00000006UL;
#else /* LINUX_TEST */
        0x00007FFFUL;
#endif /* LINUX_TEST */
    static
    pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    static
    unsigned long now_cc = 0x00000001UL;

    unsigned long cc = 0;

    /****start****/

    LOCAL_LOCK(); /* ## LOCK ## */

    cc = now_cc;
    if ( now_cc == cc_max ) { now_cc = cc_min; }
    else                    { now_cc++; }

    LOCAL_UNLOCK(); /* ## UNLOCK ## */
    return cc;
#undef LOCAL_LOCK
#undef LOCAL_UNLOCK
}

/**
 * @fn size_t make_SYSuCOM_frame( unsigned char * p_SYSuCOM_frame, unsigned char ft, size_t dl, const unsigned char * df )
 * @brief  Make SYSuCOM transfer frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p_SYSuCOM_frame[out] : SYSuCOM transfer frame.
 * @param  ft[in] : SYSuCOM transfer frame type.
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return SYSuCOM transfer frame length.
 */
static
size_t make_SYSuCOM_frame( unsigned char * p_SYSuCOM_frame, unsigned char ft, size_t dl, const unsigned char * df )
{
    size_t SYSuCOM_frame_length = 0;

    /****start****/

    /* Output data is checked. */
    if ( (p_SYSuCOM_frame != NULL)
    )
    {   /* OK. -> Input data is checked. */
        if ( (df != NULL)
            && (dl <= SYSUCOM_FRAME_DF_MAX_LEN)
        )
        {   /* OK. -> Calculate command counter that should come from SYSuCOM. */
            unsigned short cc = calc_cc_SYSuCOM();

            /* Make SYSuCOM transfer frame. */
            (void) memset(p_SYSuCOM_frame, 0x00, SYSUCOM_FRAME_MAX_LEN);
            p_SYSuCOM_frame[SYSUCOM_FRAME_CC_LO_INDEX] = (((unsigned short) cc & (unsigned short) 0x00FF) >> 0);
            p_SYSuCOM_frame[SYSUCOM_FRAME_CC_HI_INDEX] = (((unsigned short) cc & (unsigned short) 0xFF00) >> 8);
            p_SYSuCOM_frame[SYSUCOM_FRAME_FT_INDEX]    = ft;
            p_SYSuCOM_frame[SYSUCOM_FRAME_SI_INDEX]    = 0x11;
            p_SYSuCOM_frame[SYSUCOM_FRAME_DL_INDEX]    = dl;
            (void) memcpy(&p_SYSuCOM_frame[SYSUCOM_FRAME_DF_START_INDEX], df, dl);
            calc_bcc(p_SYSuCOM_frame, SYSUCOM_FRAME_BCC_CALC_TARGET_LEN(dl), &p_SYSuCOM_frame[SYSUCOM_FRAME_BCC_INDEX(dl)]);

            /* Calculate SYSuCOM transfer frame length. */
            SYSuCOM_frame_length = SYSUCOM_FRAME_BCC_CALC_TARGET_LEN(dl) + SYSUCOM_FRAME_BCC_LEN;
        }
        else
        {   /* NG. */
            EMULATE_DEVICE_ERROR("Make SYSuCOM transfer frame failure. (Invalid input data)");
        }
    }
    else
    {   /* NG. */
        EMULATE_DEVICE_ERROR("Make SYSuCOM transfer frame failure. (Invalid output data)");
    }
    return SYSuCOM_frame_length;
}

/**
 * @fn void make_SYSuCOM_ack( unsigned char * p_SYSuCOM_ack, unsigned short cc )
 * @brief  Make SYSuCOM transfer frame (ACK).
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p_SYSuCOM_ack[out] : SYSuCOM transfer frame (ACK).
 * @param  cc[in] : Command counter.
 * @return -
 */
static
void make_SYSuCOM_ack( unsigned char * p_SYSuCOM_ack, unsigned short cc )
{
    /****start****/

    /* Output data is checked. */
    if ( (p_SYSuCOM_ack != NULL)
    )
    {   /* OK. -> Make SYSuCOM transfer frame (ACK). */
        p_SYSuCOM_ack[SYSUCOM_ACK_CC_LO_INDEX] = (((unsigned short) cc & (unsigned short) 0x00FF) >> 0);
        p_SYSuCOM_ack[SYSUCOM_ACK_CC_HI_INDEX] = (((unsigned short) cc & (unsigned short) 0xFF00) >> 8);
        p_SYSuCOM_ack[SYSUCOM_ACK_FT_INDEX]    = SYSCMM_FT_MASTER_ACK;
        p_SYSuCOM_ack[SYSUCOM_ACK_AN_INDEX]    = 0x00;
        calc_bcc(p_SYSuCOM_ack, SYSUCOM_ACK_BCC_CALC_TARGET_LEN, &p_SYSuCOM_ack[SYSUCOM_ACK_BCC_INDEX]);
    }
    else
    {   /* NG. */
        EMULATE_DEVICE_ERROR("Make SYSuCOM transfer frame (ACK) failure. (Invalid output data)");
    }
    return;
}

/**
 * @fn void send_back_locked( char * buf, size_t size )
 * @brief  Send back.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  buf[in] : Send back data.
 * @param  size[in] : Send back data size.
 * @return -
 */
static
void send_back_locked( char * buf, size_t size )
{
    int           fd    = emulate_SYSuCOM_read_fds[1];
    unsigned long retry = 1;
    useconds_t    usec  = 1;

    /****start****/

    /* Is emulate SYSuCOM already started? */
    if ( emulate_SYSuCOM_status )
    {   /* Yes. -> Write. */
        if ( file_write_safe(fd, buf, size, retry, usec) != ((ssize_t) size) )
        {   /* Error. */
            EMULATE_DEVICE_ERROR("Send to syscmmd failure. (write returns error)");
        }
    }
    else
    {   /* No. */
        EMULATE_DEVICE_ERROR("Send to syscmmd failure. (Not started)");
    }
    return;
}

/**
 * @fn int send_back_SYSuCOM_frame_locked( unsigned char ft, size_t dl, const unsigned char * df )
 * @brief  Send back SYSuCOM transfer frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  ft[in] : SYSuCOM transfer frame type.
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
static
int send_back_SYSuCOM_frame_locked( unsigned char ft, size_t dl, const unsigned char * df )
{
    size_t        SYSuCOM_frame_length                 = 0; /* SYSuCOM transfer frame length. */
    unsigned char SYSuCOM_frame[SYSUCOM_FRAME_MAX_LEN] = { 0, }; /* SYSuCOM transfer frame. */

    /****start****/

    /* Make SYSuCOM transfer frame. */
    SYSuCOM_frame_length = make_SYSuCOM_frame(SYSuCOM_frame, ft, dl, df);

    /* Send back. */
    send_back_locked((char *) SYSuCOM_frame, SYSuCOM_frame_length);

    return (_Bool)SYSuCOM_frame_length ? 0 : -1;
}

/**
 * @fn void send_back_SYSuCOM_ack_locked( unsigned short cc )
 * @brief  Send back SYSuCOM transfer frame (ACK).
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return -
 */
static
void send_back_SYSuCOM_ack_locked( unsigned short cc )
{
    unsigned char SYSuCOM_ack[SYSUCOM_ACK_LEN] = { 0, }; /* SYSuCOM transfer frame (ACK). */

    /****start****/

    /* Make SYSuCOM transfer frame (ACK). */
    make_SYSuCOM_ack(SYSuCOM_ack, cc);

    /* Send back. */
    send_back_locked((char *) SYSuCOM_ack, sizeof(SYSuCOM_ack));

    return;
}

/**
 * @fn int start_emulate_SYSuCOM_locked( void )
 * @brief  Start emulate SYSuCOM.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  -
 * @return File descriptor.
 */
static
int start_emulate_SYSuCOM_locked( void )
{
    int fd = -1;

    /****start****/

    /* Is emulate SYSuCOM already started? */
    if ( !emulate_SYSuCOM_status )
    {   /* No. -> Create pipe. (For emulate SYSuCOM read)*/
        if ( !pipe(emulate_SYSuCOM_read_fds) )
        {   /* Success. -> Start. */
            if ( (1)
                && !(_Bool)start_handle_pseudo_data_frame() /* Start handling pseudo data frame. */
            )
            {   /* Success. */
                emulate_SYSuCOM_status = 1;
            }
            else
            {   /* Error. */
                EMULATE_DEVICE_ERROR("Start emulate SYSuCOM failure. (Can not start)");
            }
        }
        else
        {   /* Error. */
            EMULATE_DEVICE_ERROR("Start emulate SYSuCOM failure. (pipe returns error)");
        }
    }
    else
    {   /* Yes. */
        /* Do nothing. */
    }

    /* Is emulate SYSuCOM already started? */
    if ( emulate_SYSuCOM_status )
    {   /* Yes. */
        fd = emulate_SYSuCOM_read_fds[0];
    }
    return fd;
}

/**
 * @fn int emulate_SYSuCOM_open( const char * pathname, int flags )
 * @brief  open operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  pathname[in] : Path.
 * @param  flags[in] : Flags.
 * @return File descriptor.
 */
int emulate_SYSuCOM_open( const char * pathname, int flags )
{
    int fd = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) pathname;
    (void) flags;

    LOCK(); /* ## LOCK ## */
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "pathname=%s, flags=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , pathname, flags
    );

    /* Start emulate SYSuCOM. */
    fd = start_emulate_SYSuCOM_locked();

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd
    );
    UNLOCK(); /* ## UNLOCK ## */
    return fd;
}

/**
 * @fn int emulate_SYSuCOM_close( int fd )
 * @brief  close operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_close( int fd )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) fd;

    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd
    );

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , 0
    );
    return 0;
}

/**
 * @fn ssize_t emulate_SYSuCOM_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
 * @brief  read (safe) operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[out] : Read data.
 * @param  size[in] : Read size.
 * @param  retry[in] : The number of retries.
 * @param  usec[in] : Retry interval. (Microsecond)
 * @return Read size.
 */
ssize_t emulate_SYSuCOM_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
{
    /****start****/

    LOCK(); /* ## LOCK ## */
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, buf=%p, size=%zu, retry=%lu, usec=%lu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd, buf, size, retry, (unsigned long) usec
    );

    /* Is emulate SYSuCOM already started? */
    if ( emulate_SYSuCOM_status )
    {   /* Yes. -> Read. */
        if ( file_read_safe(fd, buf, size, retry, usec) != ((ssize_t) size) )
        {   /* Error. */
            EMULATE_DEVICE_ERROR("SYSuCOM read failure. (read returns error)");
        }
    }
    else
    {   /* No. */
        EMULATE_DEVICE_ERROR("SYSuCOM read failure. (Not started)");
    }

    EMULATE_DEVICE_MEMDUMP2_LO(buf, size);

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%zu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , size
    );
    UNLOCK(); /* ## UNLOCK ## */
    return (ssize_t) size;
}

/**
 * @fn ssize_t emulate_SYSuCOM_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
 * @brief  write (safe) operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in] : Write data.
 * @param  size[in] : Write size.
 * @param  retry[in] : The number of retries.
 * @param  usec[in] : Retry interval. (Microsecond)
 * @return Written size.
 */
ssize_t emulate_SYSuCOM_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
{
    unsigned char * buf2 = (unsigned char *) buf;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) fd;
    (void) retry;
    (void) usec;

    LOCK(); /* ## LOCK ## */
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, buf=%p, size=%zu, retry=%lu, usec=%lu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd, buf, size, retry, (unsigned long) usec
    );

    EMULATE_DEVICE_MEMDUMP2_LO(buf, size);

    /* Check SYSuCOM transfer frame type. */
    if ( 0 ) {}
    else if ( (buf2 != NULL)
        && (size == SYSUCOM_ACK_LEN)
        && (buf2[SYSUCOM_ACK_FT_INDEX] == SYSCMM_FT_SLAVE_ACK)
    )
    {   /* SYSuCOM transfer frame (ACK). */
        /* Do nothing. */
    }
    else if ( (buf2 != NULL)
        && (size > SYSUCOM_FRAME_HDR_LEN)
    )
    {   /* SYSuCOM transfer frame. */
        if ( 0 ) {}
        else if ( (buf2[SYSUCOM_FRAME_FT_INDEX] == SYSCMM_FT_SLAVE_STATUS)
        )
        {   /* Pseudo frame. */
            /* # Note : SYSuCOM transfer frame of SYSCMM_FT_SLAVE_STATUS is treated as pseudo frame. */
            /* Handling pseudo data frame. */
            if ( (_Bool)handle_pseudo_data_frame(buf2[SYSUCOM_FRAME_DL_INDEX], &buf2[SYSUCOM_FRAME_DF_START_INDEX]) )
            {   /* Bad pseudo frame. */
                /* Do nothing. */
            }
        }
        else if ( (buf2[SYSUCOM_FRAME_FT_INDEX] == SYSCMM_FT_SLAVE_ANDROID)
        )
        {   /* SYSCMM_FT_SLAVE_ANDROID frame. */
            if ( 0 ) {}
            else if ( (buf2[SYSUCOM_FRAME_DF_START_INDEX] == SYSCMM_CMDTYP_SYSUCOM_BOOT_START)
            )
            {   /* Handling SYSCMM_CMDTYP_SYSUCOM_BOOT_START data frame. */
                if ( (_Bool)handle_SYSCMM_CMDTYP_SYSUCOM_BOOT_START_data_frame(buf2[SYSUCOM_FRAME_DL_INDEX], &buf2[SYSUCOM_FRAME_DF_START_INDEX]) )
                {   /* Bad SYSCMM_CMDTYP_SYSUCOM_BOOT_START frame. */
                    /* Do nothing. */
                }
            }
            else if ( (buf2[SYSUCOM_FRAME_DF_START_INDEX] == SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE)
            )
            {   /* Handling SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE data frame. */
                if ( (_Bool)handle_SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE_data_frame(buf2[SYSUCOM_FRAME_DL_INDEX], &buf2[SYSUCOM_FRAME_DF_START_INDEX]) )
                {   /* Bad SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE frame. */
                    /* Do nothing. */
                }
            }
            else
            {   /* Do nothing. */
            }
        }
        else
        {   /* Do nothing. */
        }

        /* Send back SYSuCOM transfer frame (ACK). */
        send_back_SYSuCOM_ack_locked(((((unsigned short) buf2[0]) << 0) & ((unsigned short) 0x00FF)) | ((((unsigned short) buf2[1]) << 8) & ((unsigned short) 0xFF00)));
    }
    else
    {   /* Bad frame. */
        EMULATE_DEVICE_ERROR("Bad frame.");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%zu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , size
    );
    UNLOCK(); /* ## UNLOCK ## */
    return (ssize_t) size;
}

/**
 * @fn int emulate_SYSuCOM_ioctl( int fd, unsigned long request, void * request_data )
 * @brief  ioctl operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  request[in] : Request.
 * @param  request_data[in] : Request data.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_ioctl( int fd, unsigned long request, void * request_data )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) fd;
    (void) request;
    (void) request_data;

    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, request=0x%lx, request_data=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd, request, request_data
    );

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , 0
    );
    return 0;
}

/**
 * @fn int emulate_SYSuCOM_tcflush( int fd, unsigned long request )
 * @brief  tcflush operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  queue_selector[in] : Queue selector.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_tcflush( int fd, int queue_selector )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) fd;
    (void) queue_selector;

    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, queue_selector=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd, queue_selector
    );

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , 0
    );
    return 0;
}

/**
 * @fn int emulate_SYSuCOM_send_back( unsigned char ft, size_t dl, const unsigned char * df )
 * @brief  Send back SYSuCOM transfer frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  ft[in] : SYSuCOM transfer frame type.
 * @param  dl[in] : SYSuCOM transfer frame data frame length.
 * @param  df[in] : SYSuCOM transfer frame data frame.
 * @return It's 0 in case of success.
 */
int emulate_SYSuCOM_send_back( unsigned char ft, size_t dl, const unsigned char * df )
{
    int ret = -1;

    /****start****/

    LOCK(); /* ## LOCK ## */
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "ft=%02x, dl=%zu, df=%p\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ft, dl, df
    );

    /* Send back SYSuCOM transfer frame. */
    if ( !(_Bool)send_back_SYSuCOM_frame_locked(ft, dl, df) )
    {   /* Success. */
        ret = 0;
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , ret
    );
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_EMULATE_SYSUCOM */
/**
 * END OF FILE
 */
