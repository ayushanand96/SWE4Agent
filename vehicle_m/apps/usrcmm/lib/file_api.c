/*
 * file_api.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_FILE_API
#define C_FILE_API

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "config.h"
#include "debug.h"
#include "file_api.h"

/**
 * @brief Exclusive control is performed between threads.
 */
#ifdef CONFIG_ENABLE_FILE_LOCK
static pthread_mutex_t pthread_lock = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() ((pthread_mutex_lock(&pthread_lock) != 0) ? (print_error_information("lock (file) error!", -1),-1) : 0)
#define UNLOCK() ((pthread_mutex_unlock(&pthread_lock) != 0) ? (print_error_information("unlock (file) error!", -1),-1) : 0)
#else /* CONFIG_ENABLE_FILE_LOCK */
#define LOCK() 0
#define UNLOCK() 0
#endif /* CONFIG_ENABLE_FILE_LOCK */

/**
 * function
 */
#if 0 /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @fn char * fd_to_file_name( int fd, char * file_name )
 * @brief  File descriptor is converted to file name.
 * @date   2015.11.09
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  file_name[out] : File name. (Size of more than PATH_MAX)
 * @return File name.
 */
/*-------------------------------------*/
#define file_path_to_file_name(_file_path, _file_path_len, _file_name)                                            \
({                                                                                                                \
    ssize_t file_path_len = (ssize_t) (_file_path_len);                                                           \
    ssize_t index = 0;                                                                                            \
    ssize_t start = 0;                                                                                            \
    for ( index = (((file_path_len >= PATH_MAX) || file_path_len < 0) ? -1 : file_path_len); index > 0; index-- ) \
    {                                                                                                             \
        if ( (_file_path)[(index - 1)] == '/' ) { start = index; break; }                                         \
    }                                                                                                             \
    memset((_file_name), 0x00, PATH_MAX);                                                                         \
    strncpy((_file_name), &((_file_path)[start]), (PATH_MAX - 1));                                                \
    0;                                                                                                            \
})
/*-------------------------------------*/
static char * fd_to_file_name( int fd, char * file_name )
{
    ssize_t len = -1;
    char    symlink_name[PATH_MAX];
    char    read_buf[PATH_MAX];

    /****start****/

    /* An error is checked. */
    if ( file_name == NULL ) { return file_name; } /* error */

    /* A buffer is made empty. */
    memset(symlink_name, 0x00, PATH_MAX);
    memset(read_buf, 0x00, PATH_MAX);
    strncpy(file_name, "???", PATH_MAX);

    /* The name of the symbolic link to read is made. */
    snprintf(symlink_name, PATH_MAX, "/proc/%d/fd/%d", getpid(), fd);

    /* A symbolic link is read. */
    if ( ((len = readlink(symlink_name, read_buf, PATH_MAX - 1)) < (PATH_MAX - 1)) && (len >= 0) )
    {   /* success -> File path is converted to file name. */
        read_buf[len] = 0x00;
        file_path_to_file_name(read_buf, strlen(read_buf), file_name);
    }
    return file_name;
}
/*-------------------------------------*/

/**
 * @fn void register_file_access_debug_target( const char * file_path )
 * @brief  Register the file access debugged.
 * @date   2015.11.17
 * @author Kenji Masuda
 * @param  file_path[in] : File path.
 * @return -
 */
/*-------------------------------------*/
static pthread_mutex_t pthread_lock_file_access_debug = PTHREAD_MUTEX_INITIALIZER;
#define FILE_ACCESS_DEBUG_LOCK() ((pthread_mutex_lock(&pthread_lock_file_access_debug) != 0) ? (print_error_information("lock (file access debug) error!", -1),-1) : 0)
#define FILE_ACCESS_DEBUG_UNLOCK() ((pthread_mutex_unlock(&pthread_lock_file_access_debug) != 0) ? (print_error_information("unlock (file access debug) error!", -1),-1) : 0)
/*-------------------------------------*/
#define FILE_ACCESS_DEBUG_TARGET_TBL_NUM (16)
/*-------------------------------------*/
static char file_access_debug_target_tbl[FILE_ACCESS_DEBUG_TARGET_TBL_NUM][PATH_MAX];
/*-------------------------------------*/
void register_file_access_debug_target( const char * file_path )
{
    unsigned long i = 0;

    /****start****/

    /* An argument is checked. */
    if ( !file_path ) { return; } /* error */

//    if ( FILE_ACCESS_DEBUG_LOCK() == -1 ) { return; } /* ## FILE ACCESS DEBUG LOCK ## */

    /* Search File name. */
    for ( i = 0; i < FILE_ACCESS_DEBUG_TARGET_TBL_NUM; i++ )
    {   /* Already used? */
        if ( !file_access_debug_target_tbl[i][0] )
        {   /* no -> Add file access debugged. */
            file_path_to_file_name(file_path, strlen(file_path), file_access_debug_target_tbl[i]);
            break;
        }
    }

//    FILE_ACCESS_DEBUG_UNLOCK(); /* ## FILE ACCESS DEBUG UNLOCK ## */
    return;
}
/*-------------------------------------*/

/**
 * @fn int is_file_access_debug_target( const char * file_name )
 * @brief  Is file access debugged?
 * @date   2015.11.17
 * @author Kenji Masuda
 * @param  file_name[in] : File name.
 * @return Is a true case of file access debugged.
 */
/*-------------------------------------*/
#define is_file_access_debug_target_from_fd(_fd, _file_name) (is_file_access_debug_target(fd_to_file_name((_fd), (_file_name))))
/*-------------------------------------*/
static int is_file_access_debug_target( const char * file_name )
{
    int           ret = 0;
    unsigned long i   = 0;

    /****start****/

    /* An argument is checked. */
    if ( !file_name ) { return 0; } /* error */

//    if ( FILE_ACCESS_DEBUG_LOCK() == -1 ) { return 0; } /* ## FILE ACCESS DEBUG LOCK ## */

    /* Search File name. */
    for ( i = 0; i < FILE_ACCESS_DEBUG_TARGET_TBL_NUM; i++ )
    {   /* Already used? */
        if ( file_access_debug_target_tbl[i][0] )
        {   /* yes -> I found it? */
            if (   (!strcmp(file_access_debug_target_tbl[i], "*"))
                || (!strncmp(file_access_debug_target_tbl[i], file_name, strlen(file_access_debug_target_tbl[i])))
            ) { ret = 1; break; } /* I found it. */
        }
        else { break; } /* Search completed. (It is not found.) */
    }

//    FILE_ACCESS_DEBUG_UNLOCK(); /* ## FILE ACCESS DEBUG UNLOCK ## */
    return ret;
}
/*-------------------------------------*/

/**
 * @fn void output_file_access_debug( int fd, void * buf, size_t count, int ret, const char * func_name )
 * @brief  The output debugging information.
 * @date   2015.11.17
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in] : Buffer of a writing place. / Buffer of a reading place.
 * @param  count[in] : Size to write. / Size to read.
 * @return ret[in] : Size to write. / Size to read.
 * @return func_name[in] : File access debug function name.
 * @return -
 */
/*-------------------------------------*/
#ifdef LINUX_TEST
#define _output(...) printf(__VA_ARGS__)
#else /* LINUX_TEST */
//#define LOG_TAG "SYSCMM"
#include <log/log.h>
#define _output(...) RLOGD(__VA_ARGS__)
#endif /* LINUX_TEST */
/*-------------------------------------*/
#define _output_file_access_debug(_fd, _file_name, _buf, _count, _ret, _string_head)                                                                          \
({                                                                                                                                                            \
    const unsigned char * buffer = (const unsigned char *) (_buf);                                                                                            \
    int length = (int) (_count);                                                                                                                              \
    int i = 0;                                                                                                                                                \
    char print_buf[512] = "";                                                                                                                                 \
    char print_buf_tmp[512] = "";                                                                                                                             \
    if ( FILE_ACCESS_DEBUG_LOCK() != -1 ) /* ## FILE ACCESS DEBUG LOCK ## */                                                                                  \
    {                                                                                                                                                         \
        _output("#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#\n");                                                                           \
        _output("[%s] fd=%d(%s), buf=0x%08x, count=%lu\n", (_string_head), (_fd), (_file_name), (int) (_buf), (unsigned long) (_count));                      \
        if ( buffer && length > 0 ) {                                                                                                                         \
            for ( i = 0; i < length; i++ ) {                                                                                                                  \
                snprintf(print_buf, sizeof(print_buf), "%s%02x%s", print_buf_tmp, (int) buffer[i], ( (((i + 1) % 16) == 0) || ((i + 1) == length) )?"":" " ); \
                snprintf(print_buf_tmp, sizeof(print_buf_tmp), "%s", print_buf);                                                                              \
                if ( (((i + 1) % 16) == 0) || ((i + 1) == length) ) {                                                                                         \
                    _output("[%s] %s\n", (_string_head), print_buf);                                                                                          \
                    memset(print_buf, 0x00, sizeof(print_buf));                                                                                               \
                    memset(print_buf_tmp, 0x00, sizeof(print_buf));                                                                                           \
                }                                                                                                                                             \
            }                                                                                                                                                 \
        }                                                                                                                                                     \
        _output("[%s] ret=%d(%s)\n", (_string_head), (_ret), (((_ret) < 0) ? strerror(errno) : "Success"));                                                   \
        _output("#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#*#\n");                                                                           \
        FILE_ACCESS_DEBUG_UNLOCK(); /* ## FILE ACCESS DEBUG UNLOCK ## */                                                                                      \
    }                                                                                                                                                         \
    0;                                                                                                                                                        \
})
/*-------------------------------------*/
static void output_file_access_debug( int fd, void * buf, size_t count, int ret, const char * func_name )
{
    char file_name[PATH_MAX];
    enum
    {
        DEBUG_FUNC_TYPE_READ = 0
       ,DEBUG_FUNC_TYPE_WRITE
       ,DEBUG_FUNC_TYPE_NUM
    };
    static struct
    {
        const char * func_name;
        const char * string_head;
    } tbl[DEBUG_FUNC_TYPE_NUM] =
    {
        [DEBUG_FUNC_TYPE_READ]  = { "file_read",  "<<<<" }
       ,[DEBUG_FUNC_TYPE_WRITE] = { "file_write", ">>>>" }
    };

    /****start****/

    /* A buffer is made empty. */
    memset(file_name, 0x00, PATH_MAX);

    /* Is file access debugged? */
    if ( is_file_access_debug_target_from_fd(fd, file_name) )
    {   /* yes -> Select string_head. */
        int          i           = 0;
        const char * string_head = "???";
        for ( i = 0; i < DEBUG_FUNC_TYPE_NUM ; i++ )
        {
            if ( !strcmp(tbl[i].func_name, func_name) ) { string_head = tbl[i].string_head; }
        }

        /* The output debugging information. */
        _output_file_access_debug(fd, file_name, buf, (unsigned long) count, ret, string_head);
    }
    return ;
}
/*-------------------------------------*/
#else /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */
/**
 * @brief Dummy functions.
 */
/* -+-+-+- */
void register_file_access_debug_target( const char * file_path )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) file_path;

    return;
}
/* -+-+-+- */
static
void output_file_access_debug( int fd, void * buf, size_t count, int ret, const char * func_name )
{
    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) fd; (void) buf; (void) count; (void) ret; (void) func_name;

    return;
}
/* -+-+-+- */
#endif /* 0 : Do not build this code. */ /* # Note : In the case of Trinity, Do not build unused code to avoid it being analyzed by Coverity. */

/**
 * @fn int file_socket_server( const char * domain_name, int backlog )
 * @brief  Please refer to the specification of POSIX of "socket,listen,bind".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "socket,listen,bind".
 * @return Please refer to the specification of POSIX of "socket,listen,bind".
 */
int file_socket_server( const char * domain_name, int backlog )
{
    int                ret = -1;
    int                fd  = -1;
    struct sockaddr_un addr;

    /****start****/
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "domain_name=%s, backlog=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, domain_name, backlog);

    /* A buffer is made empty. */
    memset(&addr, 0x00, sizeof(addr));

    /* I want to remove the socket file. */
    unlink(domain_name);

    /* Socket is created. */
    if ( (fd = file_socket(AF_UNIX, ((backlog < 0) ? SOCK_DGRAM : SOCK_STREAM), 0)) >= 0 )
    {   /* success -> Socket is bind. */
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path, domain_name, sizeof(addr.sun_path) - 1); /* This is unsigned. */
        if ( !file_bind(fd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) )
        {   /* success -> I set the number of simultaneous connections socket. */
            if ( (backlog < 0) || !file_listen(fd, backlog) )
            {   /* success */
                ret = fd;
            }
            else { file_close(fd); } /* error */
        }
        else { file_close(fd); } /* error */
    }
    else {} /* error */

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    return ret;
}

/**
 * @fn int file_socket_client( const char * domain_name )
 * @brief  Please refer to the specification of POSIX of "socket,connect".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "socket,connect".
 * @return Please refer to the specification of POSIX of "socket,connect".
 */
int file_socket_client( const char * domain_name )
{
    int                ret = -1;
    int                fd  = -1;
    struct sockaddr_un addr;

    /****start****/
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "domain_name=%s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, domain_name);

    /* A buffer is made empty. */
    memset(&addr, 0x00, sizeof(addr));

    /* Socket is created. */
    if ( (fd = file_socket(AF_UNIX, SOCK_STREAM, 0)) >= 0 )
    {   /* success -> Socket is bind. */
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path, domain_name, sizeof(addr.sun_path) - 1); /* This is unsigned. */
        if ( !file_connect(fd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) )
        {   /* success */
            ret = fd;
        }
        else { file_close(fd); } /* error */
    }
    else {} /* error */

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    return ret;
}

/**
 * @fn int file_socket( int domain, int type, int protocol )
 * @brief  Please refer to the specification of POSIX of "socket".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "socket".
 * @return Please refer to the specification of POSIX of "socket".
 */
int file_socket( int domain, int type, int protocol )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "domain=%d, type=%d, protocol=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, domain, type, protocol);

    ret = socket(domain, type, protocol);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_listen( int sockfd, int backlog )
 * @brief  Please refer to the specification of POSIX of "listen".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "listen".
 * @return Please refer to the specification of POSIX of "listen".
 */
int file_listen( int sockfd, int backlog )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "sockfd=%d, backlog=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, sockfd, backlog);

    ret = listen(sockfd, backlog);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_bind( int sockfd, const struct sockaddr * addr, socklen_t addrlen )
 * @brief  Please refer to the specification of POSIX of "bind".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "bind".
 * @return Please refer to the specification of POSIX of "bind".
 */
int file_bind( int sockfd, const struct sockaddr * addr, socklen_t addrlen )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "sockfd=%d, addr=0x%08x, addrlen=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, sockfd, (int) addr, addrlen);

    ret = bind(sockfd, addr, addrlen);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_accept( int sockfd, struct sockaddr * addr, socklen_t * addrlen )
 * @brief  Please refer to the specification of POSIX of "accept".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "accept".
 * @return Please refer to the specification of POSIX of "accept".
 */
int file_accept( int sockfd, struct sockaddr * addr, socklen_t * addrlen )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "sockfd=%d, addr=0x%08x, addrlen=0x%08x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, sockfd, (int) addr, (int) addrlen);

    ret = accept(sockfd, addr, addrlen);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_connect( int sockfd, const struct sockaddr * addr, socklen_t addrlen )
 * @brief  Please refer to the specification of POSIX of "connect".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "connect".
 * @return Please refer to the specification of POSIX of "connect".
 */
int file_connect( int sockfd, const struct sockaddr * addr, socklen_t addrlen )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "sockfd=%d, addr=0x%08x, addrlen=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, sockfd, (int) addr, addrlen);

    ret = connect(sockfd, addr, addrlen);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_select( int nfds, fd_set * readfds, fd_set * writefds, fd_set * exceptfds, struct timeval * timeout )
 * @brief  Please refer to the specification of POSIX of "select".
 * @date   2015.04.22
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "select".
 * @return Please refer to the specification of POSIX of "select".
 */
int file_select( int nfds, fd_set * readfds, fd_set * writefds, fd_set * exceptfds, struct timeval * timeout )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "nfds=%d, readfds=0x%08x, writefds=0x%08x, exceptfds=0x%08x, timeout=0x%08x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__ , nfds, (int) readfds, (int) writefds, (int) exceptfds, (int) timeout);

    ret = select(nfds, readfds, writefds, exceptfds, timeout);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn ssize_t file_recvfrom( int sockfd, void * buf, size_t len, int flags, struct sockaddr * src_addr, socklen_t * addrlen )
 * @brief  Please refer to the specification of POSIX of "recvfrom".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "recvfrom".
 * @return Please refer to the specification of POSIX of "recvfrom".
 */
ssize_t file_recvfrom( int sockfd, void * buf, size_t len, int flags, struct sockaddr * src_addr, socklen_t * addrlen )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "sockfd=%d, buf=0x%08x, len=%lu, flags=%d, src_addr=0x%08x, addrlen=0x%08x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, sockfd, (int) buf, (unsigned long) len, flags, (int) src_addr, (int) addrlen);

    ret = (int) recvfrom(sockfd, buf, len, flags, src_addr, addrlen);

    SYSCMMD_LIB_FILE_DEBUG_DUMP(buf, ret);
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn ssize_t file_sendto( int sockfd, const void * buf, size_t len, int flags, const struct sockaddr * dest_addr, socklen_t addrlen )
 * @brief  Please refer to the specification of POSIX of "sendto".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "sendto".
 * @return Please refer to the specification of POSIX of "sendto".
 */
ssize_t file_sendto( int sockfd, const void * buf, size_t len, int flags, const struct sockaddr * dest_addr, socklen_t addrlen )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "sockfd=%d, buf=0x%08x, len=%lu, flags=%d, dest_addr=0x%08x, addrlen=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__ , sockfd, (int) buf, (unsigned long) len, flags, (int) dest_addr, addrlen);
    SYSCMMD_LIB_FILE_DEBUG_DUMP(buf, len);

    ret = (int) sendto(sockfd, buf, len, flags, dest_addr, addrlen);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_open( const char * pathname, int flags, mode_t mode )
 * @brief  Please refer to the specification of POSIX of "open".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "open".
 * @return Please refer to the specification of POSIX of "open".
 */
int file_open( const char * pathname, int flags, mode_t mode )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "pathname=%s, flags=%d, mode=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, pathname, flags, mode);

    ret = open(pathname, flags, mode);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_close( int fd )
 * @brief  Please refer to the specification of POSIX of "close".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "close".
 * @return Please refer to the specification of POSIX of "close".
 */
int file_close( int fd )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd);

    ret = close(fd);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn ssize_t file_read( int fd, void * buf, size_t count )
 * @brief  Please refer to the specification of POSIX of "read".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "read".
 * @return Please refer to the specification of POSIX of "read".
 */
ssize_t file_read( int fd, void * buf, size_t count )
{
    ssize_t ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, buf=0x%08x, count=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd, (int) buf, (unsigned long) count);

    ret = read(fd, buf, count);

    SYSCMMD_LIB_FILE_DEBUG_DUMP(buf, ret);
    output_file_access_debug(fd, buf, count, (int) ret, __func__); /* The output debugging information. (Warning:Until the end of this function, that "fd" is not closed.) */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn ssize_t file_write( int fd, void * buf, size_t count )
 * @brief  Please refer to the specification of POSIX of "write".
 * @date   2015.04.14
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "write".
 * @return Please refer to the specification of POSIX of "write".
 */
ssize_t file_write( int fd, void * buf, size_t count )
{
    ssize_t ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, buf=0x%08x, count=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd, (int) buf, (unsigned long) count);
    SYSCMMD_LIB_FILE_DEBUG_DUMP(buf, count);

    ret = write(fd, buf, count);

    output_file_access_debug(fd, buf, count, (int) ret, __func__); /* The output debugging information. (Warning:Until the end of this function, that "fd" is not closed.) */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn ssize_t file_read_or_write_safe( int fd, char * buf, size_t size, int is_read, unsigned long retry, useconds_t usec )
 * @brief  Please refer to the specification of POSIX of "read,write".
 * @date   2012.01.22
 * @author Kenji Masuda
 * @param  fd[in] : Please refer to the specification of POSIX of "read,write".
 * @param  buf[out] : Please refer to the specification of POSIX of "read,write".
 * @param  size[in] : Please refer to the specification of POSIX of "read,write".
 * @param  is_read[in] : When reading, it's true.
 * @param  retry[in] : The number of retries.
 * @param  usec[in] : Retry interval. (us)
 * @return Please refer to the specification of POSIX of "read,write".
 */
/*-------------------------------------*/
#define read_or_write(_fd, _buf, _size, _is_read) ((_is_read) ? file_read((_fd), (void *) (_buf), (_size)) : file_write((_fd), (void *) (_buf), (_size)))
/*-------------------------------------*/
ssize_t file_read_or_write_safe( int fd, char * buf, size_t size, int is_read, unsigned long retry, useconds_t usec )
{
    size_t  one_access_size    = 0;
    ssize_t read_or_write_size = 0;

    /****start****/

    /* An argument is checked. */
    if ( (size > 0 && buf == NULL) || (size >= (size_t) 0x80000000U) ) { return -1; } /* This is unsigned. */

    /* Loop for performing reading from a file. */
    while ( ((retry == 0xFFFFFFFFU) ? (_Bool)1 : (_Bool)(retry--)) && size > 0 ) /* This is unsigned. */
    {   /* It reads from a file. */
        if ( ((ssize_t) ( one_access_size = (size_t) read_or_write(fd, buf, size, is_read) )) > 0 )
        {   /* success -> retry */
            buf                += one_access_size;
            read_or_write_size += one_access_size; /* This is unsigned. */
            size               -= one_access_size;
        }
        else if ( one_access_size == 0 ) /* This is unsigned. */
        {   /* end of file -> retry */
            buf                += one_access_size;
            read_or_write_size += one_access_size; /* This is unsigned. */
            size               -= one_access_size;
        }
        else
        {   /* error -> retry? */
            if ( errno != EAGAIN )
            {   /* error */
                size               = 0;
                read_or_write_size = (ssize_t) one_access_size;
            }
        }

        if ( (_Bool)size ) { usleep(usec); } /* I wait a moment. */
    }

    return read_or_write_size ;
}
/*-------------------------------------*/

/**
 * @fn int file_pipe( int pipefd[2] )
 * @brief  Please refer to the specification of POSIX of "pipe".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "pipe".
 * @return Please refer to the specification of POSIX of "pipe".
 */
int file_pipe( int pipefd[2] )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "pipefd=0x%08x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) pipefd);

    ret = pipe(pipefd);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "pipefd[0]=%d, pipefd[0]=%d, ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (pipefd ? pipefd[0] : -1), (pipefd ? pipefd[1] : -1), ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_tcgetattr( int fd, struct termios * termios_p )
 * @brief  Please refer to the specification of POSIX of "tcgetattr".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "tcgetattr".
 * @return Please refer to the specification of POSIX of "tcgetattr".
 */
int file_tcgetattr( int fd, struct termios * termios_p )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, termios_p=0x%08x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd, (int) termios_p);

    ret = tcgetattr(fd, termios_p);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_tcsetattr( int fd, int optional_actions, const struct termios * termios_p )
 * @brief  Please refer to the specification of POSIX of "tcsetattr".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "tcsetattr".
 * @return Please refer to the specification of POSIX of "tcsetattr".
 */
int file_tcsetattr( int fd, int optional_actions, const struct termios * termios_p )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, optional_actions=%d, termios_p=0x%08x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd, optional_actions, (int) termios_p);

    ret = tcsetattr(fd, optional_actions, termios_p);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_tcflush( int fd, int queue_selector )
 * @brief  Please refer to the specification of POSIX of "tcflush".
 * @date   2015.05.07
 * @author Kenji Masuda
 * @param  Please refer to the specification of POSIX of "tcflush".
 * @return Please refer to the specification of POSIX of "tcflush".
 */
int file_tcflush( int fd, int queue_selector )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_FILE_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, queue_selector=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd, queue_selector);

    ret = tcflush(fd, queue_selector);

    SYSCMMD_LIB_FILE_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, ((ret < 0) ? strerror(errno) : "Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int file_send_input_event( char * device_name, int code, int value )
 * @brief  Key events I will raise.
 * @date   2015/05/18
 * @author Kenji Masuda
 * @param  device_name[in] : Key events device name.
 * @param  code[in] : Key code.
 * @param  value[in] : Key value.
 * @return  0 : success
 * @return -1 : error
 */
/*-------------------------------------*/
#define send_input_event(_fd, _type, _code, _value, _event)                      \
(                                                                                \
    memset(&(_event), 0, sizeof((_event)))                                       \
   ,gettimeofday(&(_event).time, NULL)                                           \
   ,(_event).type  = (_type)                                                     \
   ,(_event).code  = (_code)                                                     \
   ,(_event).value = (_value)                                                    \
   ,!(file_write((_fd), (void*)&(_event), sizeof((_event))) == sizeof((_event))) \
)
/*-------------------------------------*/
int file_send_input_event( char * device_name, int code, int value )
{
    int                ret = -1;
    int                fd  = -1;
    struct input_event event;

    /****start****/

    /* Key events device is opened. */
    if ( (fd = file_open_lite(device_name, O_RDWR)) >= 0 )
    {   /* success -> Send Key. */
        if ( !send_input_event(fd, EV_KEY, code, value, event) ) /* This is unsigned. */
        {   /* success -> Send Sync. */
            if ( !send_input_event(fd, EV_SYN, 0, 0, event) ) { ret = 0; } /* success */ /* This is unsigned. */
        }

        /* Key events device is closed. */
        file_close(fd);
    }
    return ret;
}
/*-------------------------------------*/

/**
 * @fn void bootkpi_marker_entry( const char * marker_entry_name )
 * @brief  Add a marker for bootkpi.
 * @date   2015.11.05
 * @author Kenji Masuda
 * @param  marker_entry_name[in] : Marker entry name.
 * @return -
 */
#ifdef LINUX_TEST
void bootkpi_marker_entry( const char * marker_entry_name ) { printk("********** (%s)\n", marker_entry_name ? marker_entry_name : "???"); }
#else /* LINUX_TEST */
void bootkpi_marker_entry( const char * marker_entry_name )
{
    int fd = -1;

    /****start****/

    /* An argument is checked. */
    if ( marker_entry_name == NULL ) { return; } /* error */

    /* "/proc/bootkpi/marker_entry" is opened. */
    if ( (fd = open("/sys/kernel/debug/bootkpi/kpi_values", O_WRONLY, 0)) >= 0 )
    {   /* success -> Add a marker for bootkpi. */
        (void) write(fd, marker_entry_name, strlen(marker_entry_name));

        /* "/proc/bootkpi/marker_entry" is closed. */
        close(fd);
    }
    return;
}
#endif /* LINUX_TEST */

#endif /* C_FILE_API */
/**
 * END OF FILE
 */
