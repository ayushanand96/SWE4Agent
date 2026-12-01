/*
 * usrcmm_common.c
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_USRCMM_COMMON
#define C_USRCMM_COMMON

/**
 * include
 */
#include <errno.h>
#include <fcntl.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <sys/un.h>
#include "usrcmm_common.h"

/**
 * macro
 */
/**
 * @brief Data references.
 */
#define container_of(_type, _member, _now) (_type *)((unsigned long)(_now) - (unsigned long)(&(((_type *)(0))->_member)))

/**
 * struct
 */
/**
 * @brief Structure for memory control.
 */
/*----------------------------------------------------------*/
#define MEMORY_MAX_SIZE (sizeof(((stc_memory_ctrl *) 0)->data))
/*----------------------------------------------------------*/
typedef struct _stc_memory_ctrl
{
    pthread_mutex_t lock; /* Lock for memory access. */
    char            data[512]; /* Data. */
} stc_memory_ctrl;
/*----------------------------------------------------------*/

/**
 * function (Local)
 */
/**
 * @fn void _safe_close( int fd )
 * @brief  Close.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return -
 */
static void _safe_close( int fd )
{
    /****start****/

    /* Arguments is checked. */
    if ( fd < 0 ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. -> Close. */
        if ( close(fd) ) { USRCMM_ABORT("fn %s : close failed. (%d)", __func__, errno); } /* Fatal error. -> System abort!! */
    }
    return;
}

/**
 * @fn int _safe_read_or_write( int fd, char * buf, size_t size, int is_read, unsigned long retry, unsigned long usec )
 * @brief  Reading (or writing).
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Read (or write) data.
 * @param  size[in] : Read (or write) size.
 * @param  is_read[in] : When reading, it's true.
 * @param  retry[in] : Number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return It's 0 in case of success.
 */
static int _safe_read_or_write( int fd, char * buf, size_t size, int is_read, unsigned long retry, unsigned long usec )
{
/*----------------------------------------------------------*/
#define read_or_write(_fd, _buf, _size, _is_read) /* Reading (or writing). */                \
({                                                                                           \
    ssize_t __access_size = -1;                                                              \
    if ( (_is_read) == 2 )                                                                   \
    {   /* Sending. */                                                                       \
        __access_size = send((int)(_fd), (char *)(_buf), (size_t)(_size), MSG_NOSIGNAL);     \
    }                                                                                        \
    else                                                                                     \
    if ( (_is_read) ) { __access_size = read((int)(_fd), (char *)(_buf), (size_t)(_size)); } \
    else { __access_size = write((int)(_fd), (char *)(_buf), (size_t)(_size)); }             \
    (__access_size);                                                                         \
})
#define get_func_name(_func_type)                 \
({                                                \
    const char * __func_name = "_safe_read";      \
    switch ( (_func_type) )                       \
    {                                             \
    case 2:   __func_name = "_safe_send";  break; \
    case 0:   __func_name = "_safe_write"; break; \
    default : __func_name = "_safe_read";  break; \
    }                                             \
    (__func_name);                                \
})
/*----------------------------------------------------------*/
    /****start****/

    /* Arguments is checked. */
    if ( ((size > 0) && (buf == NULL)) || (size >= (size_t) 0x80000000U) ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */ /* This is unsigned. */

    /* Reading (or writing). (Retry if failed) */
    while ( ((_Bool)retry--) && (size > 0) ) /* This is unsigned. */
    {   /* Reading (or writing). */
        size_t one_access_size = ((size_t) 0);
        if ( ((ssize_t) ( one_access_size = ((size_t) read_or_write(fd, buf, size, is_read)) )) >= 0 )
        {   /* success -> Retry. */
            buf  += one_access_size;
            size -= one_access_size;
        }
        else if ( errno != EAGAIN ) { USRCMM_MSG("fn %s : Could not. (%d)", get_func_name(is_read), errno); break; } /* error -> To finish. */
        else { /* Do nothing. */ }
        if ( ((_Bool)retry) && (size > 0) ) { usleep(((useconds_t) usec)); } /* A little wait. (If retrying) */ /* This is unsigned. */
    }
    return ((!(_Bool)size) ? 0 : -1);
/*----------------------------------------------------------*/
#undef read_or_write /* Used only with "_safe_read_or_write()". */
#undef get_func_name /* Used only with "_safe_read_or_write()". */
/*----------------------------------------------------------*/
}

/**
 * @fn int _safe_read( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
 * @brief  Reading.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Read data.
 * @param  size[in] : Read size.
 * @param  retry[in] : Number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return It's 0 in case of success.
 */
static int _safe_read( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
{
    int ret = -1;

    /****start****/

    /* Reading. */
    ret = _safe_read_or_write(fd, buf, size, 1, retry, usec);

    return ret;
}

/**
 * @fn int _safe_write( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
 * @brief  Writing.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Write data.
 * @param  size[in] : Write size.
 * @param  retry[in] : Number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return It's 0 in case of success.
 */
static int _safe_write( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
{
    int ret = -1;

    /****start****/

    /* Writing. */
    ret = _safe_read_or_write(fd, buf, size, 0, retry, usec);

    return ret;
}

/**
 * @fn int _safe_send( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
 * @brief  Sending.
 * @date   2017.12.05
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Write data.
 * @param  size[in] : Write size.
 * @param  retry[in] : Number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return It's 0 in case of success.
 */
static int _safe_send( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
{
    int ret = -1;

    /****start****/

    /* Sending. */
    ret = _safe_read_or_write(fd, buf, size, 2, retry, usec);

    return ret;
}

/**
 * @fn void _safe_pipe_create( int * p_fds, int flag )
 * @brief  Pipe create.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_fds[out] : File descriptors.
 * @param  flag[in] : Setting flag.
 * @return -
 */
static void _safe_pipe_create( int * p_fds, int flag )
{
    /****start****/

    /* Arguments is checked. */
    if ( p_fds == NULL ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. -> Pipe create. */
//        if ( pipe2(p_fds, O_CLOEXEC | flag) ) { USRCMM_ABORT("fn %s : pipe2 failed. (%d)", __func__, errno); } /* Fatal error. -> System abort!! */
        if ( syscall(SYS_pipe2, p_fds, O_CLOEXEC | flag) ) { USRCMM_ABORT("fn %s : pipe2 failed. (%d)", __func__, errno); } /* Fatal error. -> System abort!! */
    }
    return;
}

/**
 * @fn void _safe_pipe_delete( int * p_fds )
 * @brief  Pipe delete.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_fds[in/out] : File descriptors.
 * @return -
 */
static void _safe_pipe_delete( int * p_fds )
{
    /****start****/

    /* Arguments is checked. */
    if ( p_fds == NULL ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. -> Close. */
        _safe_close(p_fds[0]); p_fds[0] = -1;
        _safe_close(p_fds[1]); p_fds[1] = -1;
    }
    return;
}

/**
 * function
 */
/**
 * @fn void safe_close( int fd )
 * @brief  Close.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return -
 */
void safe_close( int fd )
{
    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "fd=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) fd);

    /* Close. */
    _safe_close(fd);

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return;
}

/**
 * @fn int safe_read( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
 * @brief  Reading.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Read data.
 * @param  size[in] : Read size.
 * @param  retry[in] : Number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return It's 0 in case of success.
 */
int safe_read( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
{
    int ret = -1;

    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "fd=%d, buf=%p, size=%d, retry=%d, usec=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) fd, buf, (int) size, (int) retry, (int) usec);

    /* Reading. */
    ret = _safe_read(fd, buf, size, retry, usec);

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error" : "Success"));
    return ret;
}

/**
 * @fn int safe_write( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
 * @brief  Writing.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Write data.
 * @param  size[in] : Write size.
 * @param  retry[in] : Number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return It's 0 in case of success.
 */
int safe_write( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
{
    int ret = -1;

    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "fd=%d, buf=%p, size=%d, retry=%d, usec=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) fd, buf, (int) size, (int) retry, (int) usec);

    /* Writing. */
    ret = _safe_write(fd, buf, size, retry, usec);

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error" : "Success"));
    return ret;
}

/**
 * @fn int safe_send( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
 * @brief  Sending.
 * @date   2017.12.05
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Write data.
 * @param  size[in] : Write size.
 * @param  retry[in] : Number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return It's 0 in case of success.
 */
int safe_send( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec )
{
    int ret = -1;

    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "fd=%d, buf=%p, size=%d, retry=%d, usec=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) fd, buf, (int) size, (int) retry, (int) usec);

    /* Sending. */
    ret = _safe_send(fd, buf, size, retry, usec);

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error" : "Success"));
    return ret;
}

/**
 * @fn void safe_pipe_create( int * p_fds, int flag )
 * @brief  Pipe create.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_fds[out] : File descriptors.
 * @param  flag[in] : Setting flag.
 * @return -
 */
void safe_pipe_create( int * p_fds, int flag )
{
    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "fds=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) (p_fds ? p_fds[0] : -1), (int) (p_fds ? p_fds[1] : -1));

    /* Pipe create. */
    _safe_pipe_create(p_fds, flag);

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "fds=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) (p_fds ? p_fds[0] : -1), (int) (p_fds ? p_fds[1] : -1));
    return;
}

/**
 * @fn void safe_pipe_delete( int * p_fds )
 * @brief  Pipe delete.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_fds[in/out] : File descriptors.
 * @return -
 */
void safe_pipe_delete( int * p_fds )
{
    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "fds=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) (p_fds ? p_fds[0] : -1), (int) (p_fds ? p_fds[1] : -1));

    /* Pipe delete. */
    _safe_pipe_delete(p_fds);

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "fds=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) (p_fds ? p_fds[0] : -1), (int) (p_fds ? p_fds[1] : -1));
    return;
}

/**
 * @fn int safe_socket_connect( const char * domain_name )
 * @brief  Socket connection.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  domain_name[in] : Socket file name.
 * @return File descriptor.
 */
int safe_socket_connect( const char * domain_name )
{
    int           ret   = -1;
    int           fd    = -1;
    unsigned long retry = 10UL;
    useconds_t    usec  = ((useconds_t) 10000);

    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "domain_name=%s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (domain_name ? domain_name : "NULL"));

    /* Create socket. */
    if ( (domain_name != NULL) && ((fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0)) >= 0) )
    {   /* success -> Socket connection preparation. */
        struct sockaddr_un addr;
        (void) memset(&addr, 0x00, sizeof(addr));
        (void) strncpy(addr.sun_path, domain_name, sizeof(addr.sun_path) - 1); /* This is unsigned. */
        addr.sun_family = AF_UNIX;

        /* Socket connection. (Retry if failed) */
        while ( ((_Bool)retry--) && (ret < 0) )
        {   /* Socket connection. */
            if ( !connect(fd, ((struct sockaddr *) &addr), sizeof(struct sockaddr_un)) ) { ret = fd; } /* success */
            if ( (_Bool)retry && (ret < 0) ) { usleep(usec); } /* A little wait. (If retrying) */
        }

        /* Socket connection success? */
        if ( ret < 0 )
        {   /* no -> Close. */
            _safe_close(fd);
            USRCMM_MSG("fn %s : Connection failed. (%d)", __func__, errno);
        }
    }
    else { USRCMM_ABORT("fn %s : Socket (%s) creation failed. (%d)", __func__, ((domain_name != NULL) ? domain_name : "NULL"), errno); } /* error */

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "fd=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error" : "Success"));
    return ret;
}

/**
 * @fn int safe_thread_start( pthread_t * p_thread, void * func, void * p_user_data, int * p_fds )
 * @brief  Thread start.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_thread[out] : Thread information.
 * @param  func[in] : Thread function.
 * @param  p_user_data[in] : User data.
 * @param  p_fds[out] : File descriptors.
 * @return It's 0 in case of success.
 */
int safe_thread_start( pthread_t * p_thread, void * func, void * p_user_data, int * p_fds )
{
    int ret = -1;

    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "p_thread=%p, func=%p, p_user_data=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, p_thread, func, p_user_data);

    /* Arguments is checked. */
    if ( (p_thread == NULL) || (func == NULL) || (p_fds == NULL) ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. -> Pipe create. */
        _safe_pipe_create(p_fds, 0);

        /* success -> Thread start. */
        if ( !pthread_create(p_thread, NULL, (void * (*) (void *)) func, (void *) p_user_data) ) { ret = 0; } /* success */
        else { USRCMM_ABORT("fn %s : pthread_create failed. (%d)", __func__, errno); } /* Fatal error. -> System abort!! */
    }

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "ret=%d(%s), fds=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error" : "Success"), (int) (p_fds ? p_fds[0] : -1), (int) (p_fds ? p_fds[1] : -1));
    return ret;
}

/**
 * @fn void safe_thread_stop( pthread_t * p_thread, int * p_fds )
 * @brief  Thread stop.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_thread[in] : Thread information.
 * @param  p_fds[in] : File descriptors.
 * @return -
 */
void safe_thread_stop( pthread_t * p_thread, int * p_fds )
{
    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "p_thread=%p, fds=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, p_thread, (int) (p_fds ? p_fds[0] : -1), (int) (p_fds ? p_fds[1] : -1));

    /* Arguments is checked. */
    if ( (p_thread == NULL) || (p_fds == NULL) ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. -> Thread stop. */
        if ( !(_Bool)_safe_write(p_fds[1], "@", 1, 1, 0) ) {} /* success */
        else { USRCMM_ABORT("fn %s : Thread stop failed.", __func__); } /* Fatal error. -> System abort!! */
    }

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return;
}

/**
 * @fn void safe_thread_join( pthread_t * p_thread, int * p_fds )
 * @brief  Thread join.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_thread[in] : Thread information.
 * @param  p_fds[in] : File descriptors.
 * @return -
 */
void safe_thread_join( pthread_t * p_thread, int * p_fds )
{
    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "p_thread=%p, fds=%d/%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, p_thread, (int) (p_fds ? p_fds[0] : -1), (int) (p_fds ? p_fds[1] : -1));

    /* Arguments is checked. */
    if ( (p_thread == NULL) || (p_fds == NULL) ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. -> Thread join. */
        if ( !pthread_join((*p_thread), NULL) ) { _safe_pipe_delete(p_fds); } /* success -> Pipe delete. */
        else { USRCMM_ABORT("fn %s : pthread_join failed. (%d)", __func__, errno); } /* Fatal error. -> System abort!! */
    }

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return;
}

/**
 * @fn void * safe_memory_alloc( size_t size )
 * @brief  Memory allocate.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  size[in] : Size to allocate.
 * @return Allocated address.
 */
void * safe_memory_alloc( size_t size )
{
    stc_memory_ctrl * p = NULL; /* Memory control. */

    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "size=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) size);

    /* Arguments is checked. */
    if ( (size <= 0) || (MEMORY_MAX_SIZE < size) ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */ /* This is unsigned. */
    else
    {   /* Valid arguments. -> Memory allocate. */
        if ( (p = (void *) malloc(sizeof(stc_memory_ctrl))) != NULL )
        {   /* success ->  0 clears. */
            (void) memset(p, 0x00, sizeof(stc_memory_ctrl));
            (void) safe_mutex_init(&p->lock); /* ## Lock initialization ## */
        }
        else { USRCMM_ABORT("fn %s : malloc failed. (%d)", __func__, errno); } /* Fatal error. -> System abort!! */
    }

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "data=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (void *) (p->data));
    return (void *) (p->data);
}

/**
 * @fn void safe_memory_free( void * _p )
 * @brief  Memory release.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _p[in] : Address to release.
 * @return -
 */
void safe_memory_free( void * _p )
{
    stc_memory_ctrl * p = container_of(stc_memory_ctrl, data, _p); /* Memory control. */

    /****start****/
    USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "data=%p\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, _p);

    /* Arguments is checked. */
    if ( _p == NULL ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. */
        (void) safe_mutex_destroy(&p->lock); /* ## Lock destroy ## */

        /* Memory release. */
        free(p);
    }

    USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return;
}

/**
 * @fn void safe_memory_lock( void * _p )
 * @brief  Memory lock.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _p[in] : Address to lock.
 * @return -
 */
void safe_memory_lock( void * _p )
{
    stc_memory_ctrl * p = container_of(stc_memory_ctrl, data, _p); /* Memory control. */

    /****start****/

    /* Arguments is checked. */
    if ( _p == NULL ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. */
        (void) safe_mutex_lock(&p->lock); /* ## LOCK ## */
        USRCMM_PRINT_LO("<S>" USRCMM_TITLE_FORMAT "data=%p\n", (int) syscall(SYS_gettid), (int) getpid(), "safe_memory_protect", _p);
    }
    return;
}

/**
 * @fn void safe_memory_unlock( void * _p )
 * @brief  Memory unlock.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _p[in] : Address to unlock.
 * @return -
 */
void safe_memory_unlock( void * _p )
{
    stc_memory_ctrl * p = container_of(stc_memory_ctrl, data, _p); /* Memory control. */

    /****start****/

    /* Arguments is checked. */
    if ( _p == NULL ) { USRCMM_ABORT("fn %s : Invalid arguments.", __func__); } /* Invalid arguments. -> System abort!! */
    else
    {   /* Valid arguments. */
        USRCMM_PRINT_LO("<E>" USRCMM_TITLE_FORMAT "data=%p\n", (int) syscall(SYS_gettid), (int) getpid(), "safe_memory_protect", _p);
        (void) safe_mutex_unlock(&p->lock); /* ## UNLOCK ## */
    }
    return;
}

/**
 * @fn size_t safe_memory_real_size( void )
 * @brief  Get real size.
 * @date   2018.02.02
 * @author Kenji Masuda
 * @param  -
 * @return Real size.
 */
size_t safe_memory_real_size( void )
{
    size_t size = ((size_t) 0);

    /****start****/

    /* Get real size. */
    size = sizeof(((stc_memory_ctrl *) 0)->data);

    USRCMM_PRINT_LO("<D>" USRCMM_TITLE_FORMAT "size=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) size);
    return size;
}

/**
 * @fn int readable_wait( int fd_0, int fd_1 )
 * @brief  Wait until readable.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd_0[in] : File descriptor.
 * @param  fd_1[in] : File descriptor.
 * @return Number of readable file descriptor.
 */
int readable_wait( int fd_0, int fd_1 )
{
    fd_set read_fds;
    int    max = -1;
    int    ret = -1;

    /****start****/

    /* Prepare polling information. */
    FD_ZERO(&read_fds);
    if ( fd_0 >= 0 )
    {   /* Prepare polling information. (fd_0) */
        FD_SET(fd_0, &read_fds);
        if ( fd_0 > max ) { max = fd_0; }
    }
    if ( fd_1 >= 0 )
    {   /* Prepare polling information. (fd_1) */
        FD_SET(fd_1, &read_fds);
        if ( fd_1 > max ) { max = fd_1; }
    }

    /* Wait until readable. */
    if ( (max != -1) && select(max + 1, &read_fds, NULL, NULL, NULL) > 0 )
    {   /* success */
             if ( 0 ) {}
        else if ( (fd_0 >= 0) && FD_ISSET(fd_0, &read_fds) ) { ret = 0; } /* fd_0 readable. */
        else if ( (fd_1 >= 0) && FD_ISSET(fd_1, &read_fds) ) { ret = 1; } /* fd_1 readable. */
        else { /* Do nothing. */ }
    }
    return ret;
}

/**
 * @fn int readable_wait_timeout( int fd, unsigned long usec )
 * @brief  Wait until readable. (Specify timeout time)
 * @date   2017.12.18
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  usec[in] : Timeout time.
 * @return It's 0 in case of success. (If 1, timeout)
 */
int readable_wait_timeout( int fd, unsigned long usec )
{
    fd_set         read_fds;
    int            max      = -1;
    int            ret      = -1;
    int            selected = -1;
    struct timeval timeout  = { (long) (usec / ((unsigned long) (1000 * 1000))), (long) (usec % ((unsigned long) (1000 * 1000))) };

    /****start****/

    /* Prepare polling information. */
    FD_ZERO(&read_fds);
    if ( fd >= 0 )
    {
        FD_SET(fd, &read_fds);
        if ( fd > max ) { max = fd; }
    }

    if ( max != -1 )
    {
        do
        {   /* Wait until readable. */
            if ( (selected = select(max + 1, &read_fds, NULL, NULL, ((usec == 0xFFFFFFFFUL) ? NULL : &timeout))) > 0 )
            {   /* Readable. */
                if ( FD_ISSET(fd, &read_fds) ) { ret = 0; } /* success */
                break;
            }
            else if ( selected == 0 )
            {   /* Timeout. */
                ret = 1;
                break;
            }
            else if ( errno != EINTR )
            {   /* Error. */
                break;
            }
            else { /* Do nothing. */ }
        } while (1);
    }
    return ret;
}

#endif /* C_USRCMM_COMMON */
/**
 * END OF FILE
 */
