/*
 * queue_api.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_QUEUE_API
#define C_QUEUE_API

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "config.h"
#include "debug.h"
#include "connect_app_queue.h"
#include "response_wait_queue.h"
#include "request_queue.h"
#include "queue_api.h"

/**
 * @brief Exclusive control is performed between threads.
 */
#ifdef CONFIG_ENABLE_QUEUE_LOCK
static pthread_mutex_t pthread_lock_0 = PTHREAD_MUTEX_INITIALIZER;
#define LOCK0() ((pthread_mutex_lock(&pthread_lock_0) != 0) ? (print_error_information("lock (connect_app) error!", -1),-1) : 0)
#define UNLOCK0() ((pthread_mutex_unlock(&pthread_lock_0) != 0) ? (print_error_information("unlock (connect_app) error!", -1),-1) : 0)
static pthread_mutex_t pthread_lock_1 = PTHREAD_MUTEX_INITIALIZER;
#define LOCK1() ((pthread_mutex_lock(&pthread_lock_1) != 0) ? (print_error_information("lock (request) error!", -1),-1) : 0)
#define UNLOCK1() ((pthread_mutex_unlock(&pthread_lock_1) != 0) ? (print_error_information("unlock (request) error!", -1),-1) : 0)
#else /* CONFIG_ENABLE_QUEUE_LOCK */
#define LOCK0() 0
#define UNLOCK0() 0
#define LOCK1() 0
#define UNLOCK1() 0
#endif /* CONFIG_ENABLE_QUEUE_LOCK */

/**
 * function
 */
/**
 * @fn void queue_init( void )
 * @brief  Initialize the queue.
 * @date   2015.04.16
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void queue_init( void )
{
    /****start****/
    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    if ( LOCK0() == -1 ) { return ; } /* ## LOCK ## */
    response_wait_queue_init();
    connect_app_queue_init();
    UNLOCK0(); /* ## UNLOCK ## */

    if ( LOCK1() == -1 ) { return ; } /* ## LOCK ## */
    request_queue_init();
    UNLOCK1(); /* ## UNLOCK ## */

    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return ;
}

/**
 * @fn int connect_app_queue_set( int fd, int * p_id, int * p_cc )
 * @brief  I will update the connection app list.
 * @date   2015.04.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_id[in] : ID.
 * @param  p_cc[in] : Command counter.
 * @return  0 : Success
 * @return -1 : Error
 */
int connect_app_queue_set( int fd, int * p_id, int * p_cc )
{
    int ret = 0;

    /****start****/

    if ( LOCK0() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d, id=0x%04x(%s), cc=0x%04x(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd, (p_id ? (*p_id):-1), (p_id ? "SET":"NOTSET"), (p_cc ? (*p_cc):-1), (p_cc ? "SET":"NOTSET"));

    connect_app_queue_enqueue(fd, p_id, p_cc);

    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK0(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int connect_app_queue_set_fd( int fd )
 * @brief  I will update the connection app list.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return  0 : Success
 * @return -1 : Error
 */
int connect_app_queue_set_fd( int fd )
{
    int id = -1;

    /****start****/

    /* I will update the connection app list. */
    return connect_app_queue_set(fd, &id, NULL);
}

/**
 * @fn int connect_app_queue_set_fd_already_chk( int fd )
 * @brief  It is registered?
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return  0 : Not is a registered.
 * @return  1 : It is a registered.
 */
int connect_app_queue_set_fd_already_chk( int fd )
{
    int ret = 0;

    /****start****/

    if ( LOCK0() == -1 ) { return -1; } /* ## LOCK ## */

    /* Get connected app client socket. */
    if ( connect_app_queue_dequeue(fd) != NULL ) { ret = 1; } /* It is a registered. */

    UNLOCK0(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int connect_app_queue_set_id( int fd, int id )
 * @brief  I will update the connection app list.
 * @date   2015.04.16
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  id[in] : ID.
 * @return  0 : Success
 * @return -1 : Error
 */
int connect_app_queue_set_id( int fd, int id )
{
    /****start****/

    /* I will update the connection app list. */
    return connect_app_queue_set(fd, &id, NULL);
}

/**
 * @fn int connect_app_queue_set_cc( int fd, int cc )
 * @brief  I will update the connection app list.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  cc[in] : Command counter.
 * @return  0 : Success
 * @return -1 : Error
 */
int connect_app_queue_set_cc( int fd, int cc )
{
    /****start****/

    /* I will update the connection app list. */
    return connect_app_queue_set(fd, NULL, &cc);
}

/**
 * @fn int connect_app_queue_set_cc_already_chk( int cc )
 * @brief  It is registered?
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return  0 : Not is a registered.
 * @return  1 : It is a registered.
 */
int connect_app_queue_set_cc_already_chk( int cc )
{
    int ret = 0;

    /****start****/

    if ( LOCK0() == -1 ) { return -1; } /* ## LOCK ## */

    /* Get connected app client socket. */
    if ( response_wait_queue_dequeue(cc) != NULL ) { ret = 1; } /* It is a registered. */

    UNLOCK0(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int _connect_app_queue_get_fd( int cc, void (*func)(int fd, int cc, void * user_data), void * user_data )
 * @brief  I get a file descriptor corresponding to command counter.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @param  func[in] : Function to be executed.
 * @param  user_data[in] : Data for execution function.
 * @return File descriptor.
 */
int _connect_app_queue_get_fd( int cc, void (*func)(int fd, int cc, void * user_data), void * user_data )
{
    int    fd     = -1;
    void * target = NULL;

    /****start****/

    if ( LOCK0() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "cc=0x%04x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, cc);

    if ( (target = response_wait_queue_dequeue(cc)) != NULL )
    {
        response_wait_queue_refer_param(target, &fd, NULL);
        response_wait_queue_release(target);

        /* I run the specified function. */
        if ( func != NULL ) { func(fd, cc, user_data); }
    }

    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd, (fd < 0 ? "Error":"Success"));
    UNLOCK0(); /* ## UNLOCK ## */
    return fd;
}

/**
 * @fn int _connect_app_queue_get_all_fd( int * fds, unsigned long * p_fds_num, void (*func)(int fd, int cc, void * user_data), void * user_data )
 * @brief  I get all of the file descriptor.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fds[in] : Here are retrieved.
 * @param  p_fds_num[in/out] : Number that can be obtained.
 * @param  func[in] : Function to be executed.
 * @param  user_data[in] : Data for execution function.
 * @return  0 : Success
 * @return -1 : Error
 */
int _connect_app_queue_get_all_fd( int * fds, unsigned long * p_fds_num, void (*func)(int fd, int cc, void * user_data), void * user_data )
{
    void *        targets[CONFIG_CONNECT_APP_NUM];
    unsigned long targets_num = CONFIG_CONNECT_APP_NUM;
    int           ret         = -1;
    unsigned long i           = 0;

    /****start****/

    /* An argument is checked. */
    if ( fds == NULL || p_fds_num == NULL ) { return -1; } /* error */

    if ( LOCK0() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fds_num=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (*p_fds_num));

    if ( !(_Bool)connect_app_queue_all_dequeue(targets, &targets_num) && (targets_num <= (*p_fds_num)) )
    {
        for ( i = 0; i < targets_num; i++ ) { connect_app_queue_refer_param(targets[i], &fds[i], NULL, NULL, NULL); }
        (*p_fds_num) = targets_num;
        ret = 0;
    }

    if ( !(_Bool)ret && (func != NULL) )
    {   /* I run the specified function. */
        for ( i = 0; i < (*p_fds_num); i++ ) { func(fds[i], -1, user_data); }
    }

    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "fds_num=%lu, ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (*p_fds_num), ret, (ret < 0 ? "Error":"Success"));
    UNLOCK0(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int connect_app_queue_remove( int fd )
 * @brief  I will remove the connection app list.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return  0 : Success
 * @return -1 : Error
 */
int connect_app_queue_remove( int fd )
{
    int ret = 0;

    /****start****/

    if ( LOCK0() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd);

    connect_app_queue_release_from_fd(fd);

    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK0(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn e_secure_type connect_app_queue_attribute_get_secure_type_locked( int fd )
 * @brief  Get secure type. (Be sure to lock when you call!)
 * @date   2016.12.01
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return Secure type.
 */
static e_secure_type connect_app_queue_attribute_get_secure_type_locked( int fd )
{
    int secure_type = SECURE_TYPE_NORMAL; /* Secure type. */
    int attribute[ATTRIBUTE_NUM]; /* Attribute. */

    /****start****/

    /* Initialize attribute with 0x00. */
    memset(attribute, 0x00, sizeof(attribute));

    /* Get attribute. */
    if ( !(_Bool)connect_app_queue_attribute_get(fd, attribute) )
    {   /* success -> Get secure type. */
        secure_type = ((e_secure_type) attribute[ATTRIBUTE_SECURE_TYPE]);
    }
    return secure_type;
}

/**
 * @fn e_secure_type connect_app_queue_attribute_get_secure_type( int fd )
 * @brief  Get secure type.
 * @date   2016.12.01
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return Secure type.
 */
e_secure_type connect_app_queue_attribute_get_secure_type( int fd )
{
    e_secure_type secure_type = SECURE_TYPE_NORMAL; /* Secure type. */

    /****start****/

    LOCK0(); /* ## LOCK ## */

    /* Get secure type. */
    secure_type = connect_app_queue_attribute_get_secure_type_locked(fd);

    UNLOCK0(); /* ## UNLOCK ## */
    return secure_type;
}

/**
 * @fn int connect_app_queue_attribute_set_secure_type( int fd, e_secure_type secure_type )
 * @brief  Set secure type.
 * @date   2016.12.01
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  secure_type[in] : Secure type.
 * @return It's 0 in case of success.
 */
int connect_app_queue_attribute_set_secure_type( int fd, e_secure_type secure_type )
{
    int ret = -1;
    int attribute[ATTRIBUTE_NUM]; /* Attribute. */

    /****start****/

    /* Initialize attribute with 0x00. */
    memset(attribute, 0x00, sizeof(attribute));

    LOCK0(); /* ## LOCK ## */

    /* Get attribute. */
    if ( !(_Bool)connect_app_queue_attribute_get(fd, attribute) )
    {   /* success -> Set secure type. */
        attribute[ATTRIBUTE_SECURE_TYPE] = ((int) secure_type);

        /* Set attribute. */
        if ( !(_Bool)connect_app_queue_attribute_set(fd, attribute) ) { ret = 0; } /* success */
    }

    UNLOCK0(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn void connect_app_queue_dump( void (*func)( char * msg, void * user_data ), void * user_data )
 * @brief  Dump the connection application information.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  func[in] : Function to be executed.
 * @param  user_data[in] : Data for execution function.
 * @return -
 */
void connect_app_queue_dump( void (*func)( char * msg, void * user_data ), void * user_data )
{
    void *        targets[CONFIG_CONNECT_APP_NUM];
    unsigned long target_num = CONFIG_CONNECT_APP_NUM;
    unsigned long i          = 0;
    unsigned long j          = 0;
    int           fd         = 0;
    int           id         = 0;
    int           ccs[CONFIG_RESPONSE_WAIT_NUM];
    unsigned long cc_num     = CONFIG_RESPONSE_WAIT_NUM;

    /****start****/

    if ( LOCK0() == -1 ) { return; } /* ## LOCK ## */
    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "-------------------------------------------------------------------------------\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    if ( !(_Bool)connect_app_queue_all_dequeue(targets, &target_num) )
    {
        for ( i = 0; i < target_num; i++ )
        {
            cc_num = CONFIG_RESPONSE_WAIT_NUM;
            if ( !(_Bool)connect_app_queue_refer_param(targets[i], &fd, &id, ccs, &cc_num) )
            {
                char print_buf[256] = "";
                char print_buf_tmp[256] = "";
                snprintf(print_buf, sizeof(print_buf), "(%s) fd=%2d, id=0x%04x, cc=(", secure_type_to_string(connect_app_queue_attribute_get_secure_type_locked((fd))), fd, id);
                snprintf(print_buf_tmp, sizeof(print_buf_tmp), "%s", print_buf);
                for ( j = 0; j < cc_num; j++ )
                {
                    snprintf(print_buf, sizeof(print_buf), "%s%s0x%04x", print_buf_tmp, ((j == 0) ? "":","), ccs[j]); /* This is unsigned. */
                    snprintf(print_buf_tmp, sizeof(print_buf_tmp), "%s", print_buf);
                }
                snprintf(print_buf, sizeof(print_buf), "%s)", print_buf_tmp);
                SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, print_buf);
                if ( func != NULL ) { func(print_buf, user_data); }
            }
            else
            {
                SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "Unknown!\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
                if ( func != NULL ) { func("Unknown", user_data); }
            }
        }
    }

    SYSCMMD_LIB_CONNECT_APP_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "-------------------------------------------------------------------------------\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    UNLOCK0(); /* ## UNLOCK ## */
    return;
}

/**
 * @fn int recv_request_enqueue( char * buf, unsigned long size, unsigned long priority )
 * @brief  I will request queuing. (recv)
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @param  priority[in] : The order of priority.
 * @return  0 : Success
 * @return -1 : Error
 */
int recv_request_enqueue( char * buf, unsigned long size, unsigned long priority )
{
    int ret = 0;

    /****start****/

    if ( LOCK1() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "buf=0x%08x, size=%lu, priority=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) buf, size, priority);
    SYSCMMD_LIB_REQUEST_DEBUG_DUMP(buf, size);

    request_recv_queue_enqueue(buf, size, priority);

    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK1(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int recv_request_dequeue( char * buf, unsigned long size )
 * @brief  I will request the dequeuing. (recv)
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @return  0 : Success
 * @return -1 : Error
 */
int recv_request_dequeue( char * buf, unsigned long size )
{
    int    ret    = -1;
    void * target = NULL;

    /****start****/

    if ( LOCK1() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "buf=0x%08x, size=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) buf, size);

    if ( (target = request_recv_queue_dequeue()) != NULL )
    {
        request_queue_refer_param(target, buf, size);
        request_queue_release(target);
        ret = 0;
    }

    SYSCMMD_LIB_REQUEST_DEBUG_DUMP(buf, size);
    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK1(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int recv_request_empty( void )
 * @brief  Are there no requests? (recv)
 * @date   2015.04.27
 * @author Kenji Masuda
 * @param  -
 * @return When there are no lists, it's true.
 */
int recv_request_empty( void )
{
    int ret = 0;

    /****start****/

    if ( LOCK1() == -1 ) { return 0; } /* ## LOCK ## */

    if ( request_recv_queue_dequeue() == NULL ) { ret = 1; }

    UNLOCK1(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int send_request_enqueue( char * buf, unsigned long size, unsigned long priority )
 * @brief  I will request queuing. (send)
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @param  priority[in] : The order of priority.
 * @return  0 : Success
 * @return -1 : Error
 */
int send_request_enqueue( char * buf, unsigned long size, unsigned long priority )
{
    int ret = 0;

    /****start****/

    if ( LOCK1() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "buf=0x%08x, size=%lu, priority=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) buf, size, priority);
    SYSCMMD_LIB_REQUEST_DEBUG_DUMP(buf, size);

    request_send_queue_enqueue(buf, size, priority);

    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK1(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int send_request_dequeue( char * buf, unsigned long size )
 * @brief  I will request the dequeuing. (send)
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @return  0 : Success
 * @return -1 : Error
 */
int send_request_dequeue( char * buf, unsigned long size )
{
    int    ret    = -1;
    void * target = NULL;

    /****start****/

    if ( LOCK1() == -1 ) { return -1; } /* ## LOCK ## */
    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "buf=0x%08x, size=%lu\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) buf, size);

    if ( (target = request_send_queue_dequeue()) != NULL )
    {
        request_queue_refer_param(target, buf, size);
        request_queue_release(target);
        ret = 0;
    }

    SYSCMMD_LIB_REQUEST_DEBUG_DUMP(buf, size);
    SYSCMMD_LIB_REQUEST_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK1(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int send_request_empty( void )
 * @brief  Are there no requests? (send)
 * @date   2015.04.27
 * @author Kenji Masuda
 * @param  -
 * @return When there are no lists, it's true.
 */
int send_request_empty( void )
{
    int ret = 0;

    /****start****/

    if ( LOCK1() == -1 ) { return 0; } /* ## LOCK ## */

    if ( request_send_queue_dequeue() == NULL ) { ret = 1; }

    UNLOCK1(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_QUEUE_API */
/**
 * END OF FILE
 */
