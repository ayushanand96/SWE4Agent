/*
 * emulate_accc.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_EMULATE_ACCC
#define C_EMULATE_ACCC

/**
 * include
 */
#include "emulate_common.h"
#include "emulate_accc.h"

/**
 * macro
 */
/**
 * @brief Dummy write target path.
 */
#ifdef LINUX_TEST
#define DUMMY_WRITE_TARGET_PATH "./accc"
#else /* LINUX_TEST */
#define DUMMY_WRITE_TARGET_PATH "/dev/null"
#endif /* LINUX_TEST */

/**
 * global variable
 */
/**
 * @brief Emulate ACCC lock.
 */
static
pthread_mutex_t emulate_accc_lock = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() (_syscmm_mutex_lock(&emulate_accc_lock))
#define UNLOCK() (_syscmm_mutex_unlock(&emulate_accc_lock))

/**
 * @brief Emulate ACCC status.
 */
static
int emulate_accc_status = 0;

/**
 * @brief File descriptor for emulate ACCC read.
 */
static
int emulate_accc_read_fds[2] = { -1, -1, };

/**
 * @brief File descriptor for emulate ACCC write.
 */
static
int emulate_accc_write_fd = -1;

/**
 * function
 */
/**
 * @fn int start_emulate_accc_locked( void )
 * @brief  Start emulate ACCC.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  -
 * @return File descriptor.
 */
static
int start_emulate_accc_locked( void )
{
    int fd = -1;

    /****start****/

    /* Is emulate ACCC already started? */
    if ( !emulate_accc_status )
    {   /* No. -> Create pipe. (For emulate ACCC read)*/
        if ( !pipe(emulate_accc_read_fds) )
        {   /* Success. -> Open dummy write destination. */
            if ( (emulate_accc_write_fd = file_open(DUMMY_WRITE_TARGET_PATH, O_WRONLY | O_CREAT | O_TRUNC, 0777)) >= 0 )
            {   /* Success. */
                emulate_accc_status = 1;
            }
            else
            {   /* Error. */
                EMULATE_DEVICE_ERROR("Start emulate ACCC failure. (open returns error)");
            }
        }
        else
        {   /* Error. */
            EMULATE_DEVICE_ERROR("Start emulate ACCC failure. (pipe returns error)");
        }
    }
    else
    {   /* Yes. */
        EMULATE_DEVICE_ERROR("Start emulate ACCC failure. (Already started)");
    }

    /* Is emulate ACCC already started? */
    if ( emulate_accc_status )
    {   /* Yes. */
        fd = emulate_accc_read_fds[0];
    }
    return fd;
}

/**
 * @fn int emulate_accc_open( const char * pathname, int flags )
 * @brief  open operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  pathname[in] : Path.
 * @param  flags[in] : Flags.
 * @return File descriptor.
 */
int emulate_accc_open( const char * pathname, int flags )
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

    /* Start emulate ACCC. */
    fd = start_emulate_accc_locked();

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd
    );
    UNLOCK(); /* ## UNLOCK ## */
    return fd;
}

/**
 * @fn int emulate_accc_close( int fd )
 * @brief  close operation.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
int emulate_accc_close( int fd )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) fd;

    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd
    );

    EMULATE_DEVICE_ERROR("ACCC close failure. (Do not call)");

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , 0
    );
    return 0;
}

/**
 * @fn ssize_t emulate_accc_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
ssize_t emulate_accc_read_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
{
    /****start****/

    LOCK(); /* ## LOCK ## */
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, buf=%p, size=%zu, retry=%lu, usec=%lu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd, buf, size, retry, (unsigned long) usec
    );

    /* Is emulate ACCC already started? */
    if ( emulate_accc_status )
    {   /* Yes. -> Read. */
        if ( file_read_safe(fd, buf, size, retry, usec) != ((ssize_t) size) )
        {   /* Error. */
            EMULATE_DEVICE_ERROR("ACCC read failure. (read returns error)");
        }
    }
    else
    {   /* No. */
        EMULATE_DEVICE_ERROR("ACCC read failure. (Not started)");
    }

    EMULATE_DEVICE_MEMDUMP2_LO(buf, size);

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%zu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , size
    );
    UNLOCK(); /* ## UNLOCK ## */
    return size;
}

/**
 * @fn ssize_t emulate_accc_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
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
ssize_t emulate_accc_write_safe( int fd, char * buf, size_t size, unsigned long retry, useconds_t usec )
{
    /****start****/

    LOCK(); /* ## LOCK ## */
    EMULATE_DEVICE_PRINT_MI("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, buf=%p, size=%zu, retry=%lu, usec=%lu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , fd, buf, size, retry, (unsigned long) usec
    );

    EMULATE_DEVICE_MEMDUMP2_LO(buf, size);

    /* Is emulate ACCC already started? */
    if ( emulate_accc_status )
    {   /* Yes. -> Write. */
        fd = emulate_accc_write_fd; /* Replace file descriptor. */
        if ( file_write_safe(fd, buf, size, retry, usec) != ((ssize_t) size) )
        {   /* Error. */
            EMULATE_DEVICE_ERROR("ACCC write failure. (write returns error)");
        }
    }
    else
    {   /* No. */
        EMULATE_DEVICE_ERROR("ACCC write failure. (Not started)");
    }

    EMULATE_DEVICE_PRINT_MI("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%zu\n"
        , (int) syscall(SYS_gettid), (int) getpid(), __func__
        , size
    );
    UNLOCK(); /* ## UNLOCK ## */
    return size;
}

#endif /* C_EMULATE_ACCC */
/**
 * END OF FILE
 */
