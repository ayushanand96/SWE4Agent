/*
 * usrcmm_common.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_USRCMM_COMMON
#define H_USRCMM_COMMON

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/syscall.h>

/**
 * macro
 */
/**
 * @brief Version information.
 */
#define USRCMM_LIB_NAME             ("libusrcmm.so")
#define USRCMM_LIB_VERSION_MAJER    ( 2)
#define USRCMM_LIB_VERSION_MINOR    ( 0)
#define USRCMM_LIB_VERSION_REVISION ( 0)

/**
 * @brief Common macro for character string output.
 */
#ifdef LINUX_TEST
#define printk(...) printf(__VA_ARGS__)
#else /* LINUX_TEST */
#ifdef LOG_TAG
#undef LOG_TAG
#endif /* LOG_TAG */
#define LOG_TAG "UsrCmm"
#include <log/log.h>
#define printk(...)      \
({                       \
    printf(__VA_ARGS__); \
    ALOGD(__VA_ARGS__);  \
    (0);                 \
})
#endif /* LINUX_TEST */

/**
 * @brief Intended death.
 */
#define dead_exit(a) (((*((volatile char *) 0x00000000)) = (a)), sleep(10), _exit(a))

/**
 * @brief Message output.
 */
#define message_output(...)                              \
({                                                       \
    char __message[128] = "";                            \
    snprintf(__message, sizeof(__message), __VA_ARGS__); \
    printk("%s Ver.%d.%02d.%02d (PID=%04d): %s\n"        \
        , USRCMM_LIB_NAME                                \
        , USRCMM_LIB_VERSION_MAJER                       \
        , USRCMM_LIB_VERSION_MINOR                       \
        , USRCMM_LIB_VERSION_REVISION                    \
        , (int) getpid()                                 \
        , __message);                                    \
    (0);                                                 \
})

/**
 * @brief Message output. Then, system abort.
 */
#define message_output_to_abort(...) (message_output(__VA_ARGS__), dead_exit(123))

/**
 * @brief System abort.
 */
#define USRCMM_ABORT(...) message_output_to_abort(__VA_ARGS__)

/**
 * @brief System massage.
 */
#define USRCMM_MSG(...) message_output(__VA_ARGS__)

/**
 * @brief Debug log output.
 */
#define CONFIG_USRCMM_PRINT_LEVEL (0)
#if ( CONFIG_USRCMM_PRINT_LEVEL >= 3 )
#define USRCMM_PRINT_LO(...) printk("[USRCMM_LO] "__VA_ARGS__)
#else /* CONFIG_USRCMM_PRINT_LEVEL */
#define USRCMM_PRINT_LO(...)
#endif /* CONFIG_USRCMM_PRINT_LEVEL */
#if ( CONFIG_USRCMM_PRINT_LEVEL >= 2 )
#define USRCMM_PRINT_MI(...) printk("[USRCMM_MI] "__VA_ARGS__)
#else /* CONFIG_USRCMM_PRINT_LEVEL */
#define USRCMM_PRINT_MI(...)
#endif /* CONFIG_USRCMM_PRINT_LEVEL */
#if ( CONFIG_USRCMM_PRINT_LEVEL >= 1 )
#define USRCMM_PRINT_HI(...) printk("[USRCMM_HI] "__VA_ARGS__)
#else /* CONFIG_USRCMM_PRINT_LEVEL */
#define USRCMM_PRINT_HI(...)
#endif /* CONFIG_USRCMM_PRINT_LEVEL */

/**
 * @brief Format for log output.
 */
#define USRCMM_TITLE_FORMAT " (%04d/%04d) %-32s : "

/**
 * @brief Lock for exclusive control.
 */
#define safe_mutex_init(a) ((pthread_mutex_init((a), NULL)) ? (USRCMM_ABORT("lock_init (usrcmm) error!"), (-1)) : (0)) /* ## Lock initialization ## */
#define safe_mutex_destroy(a) ((pthread_mutex_destroy((a))) ? (USRCMM_ABORT("lock_destroy (usrcmm) error!"), (-1)) : (0)) /* ## Lock destroy ## */
#define safe_mutex_lock(a) ((pthread_mutex_lock((a))) ? (USRCMM_ABORT("lock (usrcmm) error!"), (-1)) : (0)) /* ## LOCK ## */
#define safe_mutex_unlock(a) ((pthread_mutex_unlock((a))) ? (USRCMM_ABORT("unlock (usrcmm) error!"), (-1)) : (0)) /* ## UNLOCK ## */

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
void safe_close( int fd );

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
int safe_read( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec );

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
int safe_write( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec );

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
int safe_send( int fd, char * buf, size_t size, unsigned long retry, unsigned long usec );

/**
 * @fn void safe_pipe_create( int * p_fds, int flag )
 * @brief  Pipe create.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_fds[out] : File descriptors.
 * @param  flag[in] : Setting flag.
 * @return -
 */
void safe_pipe_create( int * p_fds, int flag );

/**
 * @fn void safe_pipe_delete( int * p_fds )
 * @brief  Pipe delete.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_fds[in/out] : File descriptors.
 * @return -
 */
void safe_pipe_delete( int * p_fds );

/**
 * @fn int safe_socket_connect( const char * domain_name )
 * @brief  Socket connection.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  domain_name[in] : Socket file name.
 * @return File descriptor.
 */
int safe_socket_connect( const char * domain_name );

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
int safe_thread_start( pthread_t * p_thread, void * func, void * p_user_data, int * p_fds );

/**
 * @fn void safe_thread_stop( pthread_t * p_thread, int * p_fds )
 * @brief  Thread stop.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_thread[in] : Thread information.
 * @param  p_fds[in] : File descriptors.
 * @return -
 */
void safe_thread_stop( pthread_t * p_thread, int * p_fds );

/**
 * @fn void safe_thread_join( pthread_t * p_thread, int * p_fds )
 * @brief  Thread join.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  p_thread[in] : Thread information.
 * @param  p_fds[in] : File descriptors.
 * @return -
 */
void safe_thread_join( pthread_t * p_thread, int * p_fds );

/**
 * @fn void * safe_memory_alloc( size_t size )
 * @brief  Memory allocate.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  size[in] : Size to allocate.
 * @return Allocated address.
 */
void * safe_memory_alloc( size_t size );

/**
 * @fn void safe_memory_free( void * _p )
 * @brief  Memory release.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _p[in] : Address to release.
 * @return -
 */
void safe_memory_free( void * _p );

/**
 * @fn void safe_memory_lock( void * _p )
 * @brief  Memory lock.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _p[in] : Address to lock.
 * @return -
 */
void safe_memory_lock( void * _p );

/**
 * @fn void safe_memory_unlock( void * _p )
 * @brief  Memory unlock.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _p[in] : Address to unlock.
 * @return -
 */
void safe_memory_unlock( void * _p );

/**
 * @fn size_t safe_memory_real_size( void )
 * @brief  Get real size.
 * @date   2018.02.02
 * @author Kenji Masuda
 * @param  -
 * @return Real size.
 */
size_t safe_memory_real_size( void );

/**
 * @fn int readable_wait( int fd_0, int fd_1 )
 * @brief  Wait until readable.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  fd_0[in] : File descriptor.
 * @param  fd_1[in] : File descriptor.
 * @return Number of readable file descriptor.
 */
int readable_wait( int fd_0, int fd_1 );

/**
 * @fn int readable_wait_timeout( int fd, unsigned long usec )
 * @brief  Wait until readable. (Specify timeout time)
 * @date   2017.12.18
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  usec[in] : Timeout time.
 * @return It's 0 in case of success. (If 1, timeout)
 */
int readable_wait_timeout( int fd, unsigned long usec );

#endif /* H_USRCMM_COMMON */
/**
 * END OF FILE
 */
