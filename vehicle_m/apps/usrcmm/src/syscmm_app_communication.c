/*
 * syscmm_app_communication.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_APP_COMMUNICATION
#define C_SYSCMM_APP_COMMUNICATION

/**
 * include
 */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
#include <cutils/sockets.h>
#endif /* LINUX_TEST */
#include "syscmm_thread_send.h"
#include "syscmm_app_communication.h"

/**
 * macro
 */
/**
 * @brief The maximum number of connections app.
 */
#define CONNECT_APP_MAX_NUM (CONFIG_CONNECT_APP_NUM)

/**
 * function (Local)
 */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
/**
 * @fn void secure_app_server_open( void )
 * @brief  Secure connection application server is started. (Be sure to lock when you call!)
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#define SECURE_APP_SERVER_TBL_NUM ((unsigned long) (sizeof(secure_app_server_tbl) / sizeof(secure_app_server_tbl[0])))
/*----------------------------------------------------------*/
typedef struct _stc_secure_app_server
{
    const char *        path; /* Socket file path. */
    const int           listen; /* Number of allowed connections. */
    const e_secure_type secure_type; /* Secure type. */
    int                 fd; /* File descriptor. */
} stc_secure_app_server;
/*----------------------------------------------------------*/
static stc_secure_app_server secure_app_server_tbl[] =
{
    { SYSC_APP_LISTEN_OTA_SOCKET, CONFIG_CONNECT_APP_NUM, SECURE_TYPE_OTA, -1 },
    { SYSC_APP_LISTEN_SENSOR_SOCKET, CONFIG_CONNECT_APP_NUM, SECURE_TYPE_SENSOR, -1 },
/* ## Please change here when editing secure connection application server. */
};
/*----------------------------------------------------------*/
static void secure_app_server_open( void )
{
    unsigned long index = 0UL;

    /****start****/

    /* Search. */
    for ( index = 0UL; index < SECURE_APP_SERVER_TBL_NUM; index++ )
    {   /* Get secure connection application server parameters. */
        const char * path   = secure_app_server_tbl[index].path; /* Socket file path. */
        const int    listen = secure_app_server_tbl[index].listen; /* Number of allowed connections. */
        int          fd     = secure_app_server_tbl[index].fd; /* File descriptor. */

        /* Secure connection application server preparation necessary? */
        if ( (fd < 0) && (path != NULL) )
        {   /* yes -> Get socket file name. */
            unsigned long i = 0UL;
            for ( i = (unsigned long) strlen(path); i > 0; i-- ) { if ( path[(i-1)] == '/' ) { break; } } /* This is unsigned. */

            /* Secure connection application server is started. */
            if ( ((fd = android_get_control_socket(&path[i])) >= 0) && !file_listen(fd, (int) listen) ) { secure_app_server_tbl[index].fd = fd; } /* success */
            else { SYSCMMD_ABORT("Secure connection application server start failure."); } /* no -> System abort!! */
        }
        else { SYSCMMD_ABORT("Invalid secure connection application server settings."); } /* no -> System abort!! */
    }
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn int secure_app_server_connect( int fd_app_server )
 * @brief  Secure connection application client is connected. (Be sure to lock when you call!)
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  fd_app_server[in] : File descriptor.
 * @return It's 0 in case of success.
 */
static int secure_app_server_connect( int fd_app_server )
{
    int           ret           = -1;
    int           fd_app_client = -1;
    unsigned long index         = 0UL;
    e_secure_type secure_type   = SECURE_TYPE_NORMAL;

    /****start****/

    /* An argument is checked. */
    if ( fd_app_server < 0 ) { return -1; } /* error */

    /* Search. */
    for ( index = 0UL; index < SECURE_APP_SERVER_TBL_NUM; index++ )
    {   /* found? */
        if ( secure_app_server_tbl[index].fd == fd_app_server )
        {   /* found. -> Get secure type. */
            secure_type = secure_app_server_tbl[index].secure_type;
            break;
        }
    }

    /* Get secure type? */
    if ( index < SECURE_APP_SERVER_TBL_NUM )
    {   /* yes -> Secure connection application client is connected. */
        do
        {
            fd_app_client = file_accept(fd_app_server, NULL, NULL);
        } while ( fd_app_client < 0 && errno == EINTR );
        if ( fd_app_client >= 0 && (connect_app_queue_set_fd_already_chk(fd_app_client) == 0) && !(_Bool)connect_app_queue_set_fd(fd_app_client) )
        {   /* success -> Set secure type. */
            if ( !(_Bool)connect_app_queue_attribute_set_secure_type(fd_app_client, secure_type) ) { ret = 0; } /* success */
            else { SYSCMMD_ABORT("Secure type set failure."); } /* error -> System abort!! */
        }
    }
    else { SYSCMMD_ABORT("Secure type get failure."); } /* no -> System abort!! */
    return (( !(_Bool)ret ) ? fd_app_client : ret);
}

/**
 * @fn int secure_app_server_fds( int * fds, unsigned long * p_fds_num )
 * @brief  Get secure connection application server socket descriptors. (Be sure to lock when you call!)
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  fds[in] : Secure connection application server socket descriptors.
 * @param  p_fds_num[in/out] : Number of Secure connection application server socket descriptors.
 * @return It's 0 in case of success.
 */
static int secure_app_server_fds( int * fds, unsigned long * p_fds_num )
{
    unsigned long num   = 0UL;
    unsigned long index = 0UL;

    /****start****/

    /* An argument is checked. */
    if ( (fds == NULL) || (p_fds_num == NULL) || (*p_fds_num) < SECURE_APP_SERVER_TBL_NUM ) { return -1; } /* error */

    /* Search. */
    for ( index = 0UL; index < SECURE_APP_SERVER_TBL_NUM; index++ )
    {   /* Secure connection application server is started? */
        if ( secure_app_server_tbl[index].fd >= 0 )
        {   /* yes -> Get secure connection application server socket descriptor. */
            fds[num++] = secure_app_server_tbl[index].fd;
        }
    }

    /* Returns number of secure connection application server socket descriptors. */
    (*p_fds_num) = num;
    return 0;
}

/**
 * @fn int secure_check_secure_type_normal( SysCmmMsg * p_msg, SysCmmFrame * p_frame )
 * @brief  Check secure type. (Always call from "secure_check()".)
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  p_msg[in] : Message.
 * @param  p_frame[in] : Transfer frame.
 * @return It is 1 in case of permission.
 */
static int secure_check_secure_type_normal( SysCmmMsg * p_msg, SysCmmFrame * p_frame )
{
    int ret = 1; /* Allowed. */

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p_msg;
    (void) p_frame;

    return ret;
}

/**
 * @fn int secure_check_secure_type_ota( SysCmmMsg * p_msg, SysCmmFrame * p_frame )
 * @brief  Check secure type. (Always call from "secure_check()".)
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  p_msg[in] : Message.
 * @param  p_frame[in] : Transfer frame.
 * @return It is 1 in case of permission.
 */
static int secure_check_secure_type_ota( SysCmmMsg * p_msg, SysCmmFrame * p_frame )
{
    int ret = 1; /* Allowed. */

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p_msg;
    (void) p_frame;

    return ret;
}

/**
 * @fn int secure_check( int fd, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
 * @brief  Check secure type. (Be sure to lock when you call!)
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_msg[in] : Message.
 * @param  p_frame[in] : Transfer frame.
 * @return It is 1 in case of permission.
 */
static int secure_check( int fd, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
{
    static int (* const (secure_type_func_tbl[SECURE_TYPE_NUM]))( SysCmmMsg * p_msg, SysCmmFrame * p_frame ) =
    {
        secure_check_secure_type_normal,
        secure_check_secure_type_ota,
        secure_check_secure_type_normal,
/* ## Please change here when editing secure type. */
    };
    int           ret         = -1;
    e_secure_type secure_type = connect_app_queue_attribute_get_secure_type(fd); /* Get secure type. */

    /****start****/

    /* Check secure type. (First phase) */
    if ( (SECURE_TYPE_NORMAL <= secure_type) && (secure_type < SECURE_TYPE_NUM) && (secure_type_func_tbl[secure_type] != NULL) )
    {   /* Check secure type. (Second phase) */
        ret = secure_type_func_tbl[secure_type](p_msg, p_frame);
    }
    return ret;
}

/**
 * @fn int secure_check_for_broadcast_secure_type_normal( SysCmmFrame * p_frame )
 * @brief  Check secure type. (Always call from "secure_check_for_broadcast()".)
 * @date   2019.07.11
 * @author Kenji Masuda
 * @param  p_frame[in] : Transfer frame.
 * @return It is 1 in case of permission.
 */
static int secure_check_for_broadcast_secure_type_normal( SysCmmFrame * p_frame )
{
    int ret = 1; /* Allowed. */

    /****start****/

    if ( (p_frame->header.ft == SYSCMM_FT_STATUS)
        && (p_frame->dataFrame[ 0] == 0x01) && (p_frame->dataFrame[ 1] == 0x00) && (p_frame->dataFrame[ 2] == 0x00) && (p_frame->dataFrame[ 3] == 0x00) /* Pseudo data frame type. (CommVIP) */ /* This is unsigned. */
        && (p_frame->dataFrame[ 4] == 0x10) && (p_frame->dataFrame[ 5] == 0x00) && (p_frame->dataFrame[ 6] == 0x00) && (p_frame->dataFrame[ 7] == 0x00) /* Category. */ /* This is unsigned. */
        && (p_frame->dataFrame[ 8] == 0xE9) && (p_frame->dataFrame[ 9] == 0x00) && (p_frame->dataFrame[10] == 0x00) && (p_frame->dataFrame[11] == 0x00) /* Ope code. */ /* This is unsigned. */
        && (p_frame->dataFrame[12] == 0x00) && (p_frame->dataFrame[13] == 0x00) && (p_frame->dataFrame[14] == 0x00) && (p_frame->dataFrame[15] == 0x00) /* Extend ope code. */ /* This is unsigned. */
    )
    {   /* Not allowed. */
        ret = 0;
    }
    else if ( (p_frame->header.ft == SYSCMM_FT_STATUS)
        && (p_frame->dataFrame[ 0] == 0x02) && (p_frame->dataFrame[ 1] == 0x00) && (p_frame->dataFrame[ 2] == 0x00) && (p_frame->dataFrame[ 3] == 0x00) /* Pseudo data frame type. (CommVIP-Long-Part) */
        && (p_frame->dataFrame[20] == 0x10) && (p_frame->dataFrame[21] == 0x00) && (p_frame->dataFrame[22] == 0x00) && (p_frame->dataFrame[23] == 0x00) /* Category. */
        && (p_frame->dataFrame[24] == 0xE9) && (p_frame->dataFrame[25] == 0x00) && (p_frame->dataFrame[26] == 0x00) && (p_frame->dataFrame[27] == 0x00) /* Ope code. */
        && (p_frame->dataFrame[28] == 0x00) && (p_frame->dataFrame[29] == 0x00) && (p_frame->dataFrame[30] == 0x00) && (p_frame->dataFrame[31] == 0x00) /* Extend ope code. */ /* This is unsigned. */
    )
    {   /* Not allowed. */
        ret = 0;
    }
    else { /* Do nothing. */ }

    return ret;
}

/**
 * @fn int secure_check_for_broadcast_secure_type_sensor( SysCmmFrame * p_frame )
 * @brief  Check secure type. (Always call from "secure_check_for_broadcast()".)
 * @date   2019.07.11
 * @author Kenji Masuda
 * @param  p_frame[in] : Transfer frame.
 * @return It is 1 in case of permission.
 */
static int secure_check_for_broadcast_secure_type_sensor( SysCmmFrame * p_frame )
{
    int ret = 1; /* Allowed. */

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p_frame;

    return ret;
}

/**
 * @fn int secure_check_for_broadcast( int fd, SysCmmFrame * p_frame )
 * @brief  Check secure type. (Be sure to lock when you call!)
 * @date   2019.07.11
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_frame[in] : Transfer frame.
 * @return It is 1 in case of permission.
 */
static int secure_check_for_broadcast( int fd, SysCmmFrame * p_frame )
{
    static int (* const (secure_type_func_tbl[SECURE_TYPE_NUM]))( SysCmmFrame * p_frame ) =
    {
        secure_check_for_broadcast_secure_type_normal,
        secure_check_for_broadcast_secure_type_normal,
        secure_check_for_broadcast_secure_type_sensor,
/* ## Please change here when editing secure type. */
    };
    int           ret         = -1;
    e_secure_type secure_type = connect_app_queue_attribute_get_secure_type(fd); /* Get secure type. */

    /****start****/

    /* Check secure type. (First phase) */
    if ( (SECURE_TYPE_NORMAL <= secure_type) && (secure_type < SECURE_TYPE_NUM) && (secure_type_func_tbl[secure_type] != NULL) )
    {   /* Check secure type. (Second phase) */
        ret = secure_type_func_tbl[secure_type](p_frame);
    }
    return ret;
}

#endif /* LINUX_TEST */
/**
 * @fn void app_ctrl_init( void )
 * @brief  Initialize the connection application management information. (Please be sure to call before you can use these features!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
#define TRY_COMMUNICATION_MAX_NUM (SYSCMM_TRY_APP_COMMUNICATION_MAX_NUM)
#define RETRY_COMMUNICATION_WAIT_TIME_US (SYSCMM_RETRY_APP_COMMUNICATION_WAIT_TIME_US)
/*----------------------------------------------------------*/
typedef struct _stc_app_ctrl
{
    int             fd;
    pthread_mutex_t lock;
    int             is_suspend;
    int             initialized;
} stc_app_ctrl;
/*----------------------------------------------------------*/
static stc_app_ctrl app_ctrl;
/*----------------------------------------------------------*/
#define get_app_ctrl() (&app_ctrl) /* Get the connection application management information. */
/*----------------------------------------------------------*/
#define LOCK() _LOCK_CTRL(1) /* A critical section begins it. */
#define UNLOCK() _LOCK_CTRL(0) /* A critical section ends. */
#define _LOCK_CTRL( _is_lock )                                                                                                    \
({                                                                                                                                \
    int ret = 0;                                                                                                                  \
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();                                                                                   \
    if ( !(_Bool)p_app_ctrl->initialized ) { ret = -1; }                                                                                 \
    else if ( ((_Bool)(_is_lock) ? _syscmm_mutex_lock(&p_app_ctrl->lock) : _syscmm_mutex_unlock(&p_app_ctrl->lock)) != 0 ) { ret = -1; } \
    else { /* Do nothing. */ }                                                                                                    \
    ret;                                                                                                                          \
})
/*----------------------------------------------------------*/
static void app_ctrl_init( void )
{
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( (_Bool)p_app_ctrl->initialized ) { return; } /* yes */

    /* First, it's filled with 0. */
    memset(p_app_ctrl, 0x00, sizeof(*p_app_ctrl));

    /* lock is initialized. */
    if ( !_syscmm_mutex_init(&p_app_ctrl->lock, NULL) )
    {   /* success -> A file descriptor is initialized. */
        p_app_ctrl->fd = -1;

        /* To initialization finish. */
        p_app_ctrl->initialized = 1;
    }
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn int app_ctrl_open( const char * socket_name, int listen )
 * @brief  Connection application socket is started. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  socket_name[in] : The name of the socket file.
 * @param  listen[in] : The number of concurrent connections.
 * @return File descriptor.
 */
static int app_ctrl_open( const char * socket_name, int listen )
{
    int            fd         = -1;
    int            ret        = -1;
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* Is it already opened? */
    if ( p_app_ctrl->fd >= 0 ) { return -1; } /* yes */

    /* An argument is checked. */
    if ( socket_name == NULL ) { return -1; } /* error */

#ifdef LINUX_TEST
    /* Connection application server socket is started. */
    if ( (fd = file_socket_server(socket_name, listen)) >= 0 )
    {   /* success */
        ret = (p_app_ctrl->fd = fd);

        /* Change the permissions. */
        chmod(socket_name, 0666);
        chown(socket_name, 1000, 1000);
    }
#else /* LINUX_TEST */
    {   /* Get the name from the path. */
        unsigned long i = 0;
        for ( i = (unsigned long) strlen(socket_name); i > 0; i-- ) /* This is unsigned. */
        {   /* Delimiter discovery? */
            if ( socket_name[(i-1)] == '/' ) /* This is unsigned. */
            {   /* Discover delimiter. */
                break;
            }
        }

        /* Connection application server socket is started. */
        if ( ((fd = android_get_control_socket(&socket_name[i])) >= 0) && !file_listen(fd, listen) )
        {   /* success */
            ret = (p_app_ctrl->fd = fd);
        }
    }
#endif /* LINUX_TEST */
    return ret;
}

/**
 * @fn int app_ctrl_close( void )
 * @brief  Connection application socket is terminated. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
static int app_ctrl_close( void )
{
    int            fds[CONNECT_APP_MAX_NUM];
    unsigned long  fds_num    = (sizeof(fds)/sizeof(int));
    unsigned long  i          = 0;
    int            ret        = 0;
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_app_ctrl->fd >= 0 )
    {   /* yes -> Get connected app client socket. */
        if ( !(_Bool)connect_app_queue_get_all_fd(fds, &fds_num) )
        {   /* success -> Connection application client socket is terminated. (ALL) */
            for ( i = 0; i < fds_num; i++ )
            {   /* Connection application client socket is terminated. */
                if ( !(_Bool)connect_app_queue_remove(fds[i]) ) { file_close(fds[i]); }
                else { ret = -1; break; } /* error */
            }

            if ( !(_Bool)ret )
            {   /* Connection application server socket is terminated. */
                file_close(p_app_ctrl->fd);
                p_app_ctrl->fd = -1;
            }
        }
        else { ret = -1; } /* error */
    }
    else { ret = -1; } /* error */
    return ret;
}

/**
 * @fn int app_ctrl_connect( void )
 * @brief  Connection application client socket is connected. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return File descriptor.
 */
static int app_ctrl_connect( void )
{
    int            ret        = -1;
    int            fd         = -1;
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_app_ctrl->fd >= 0 )
    {   /* yes -> Connection application client socket is connected. */
        do
        {
            fd = file_accept(p_app_ctrl->fd, NULL, NULL);
        } while ( fd < 0 && errno == EINTR );
        if ( fd >= 0 && (connect_app_queue_set_fd_already_chk(fd) == 0) && !(_Bool)connect_app_queue_set_fd(fd) ) { ret = 0; }
    }
    return (( !(_Bool)ret ) ? fd : ret);
}

/**
 * @fn int app_ctrl_disconnect( int fd )
 * @brief  Connection application client socket is terminated. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
static int app_ctrl_disconnect( int fd )
{
    int            ret        = -1;
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_app_ctrl->fd >= 0 && (connect_app_queue_set_fd_already_chk(fd) == 1) )
    {   /* yes -> Connection application client socket is terminated. */
        if ( !(_Bool)connect_app_queue_remove(fd) ) { file_close(fd); ret = 0; }
    }
    return ret;
}

/**
 * @fn int app_ctrl_registration( int fd, int id )
 * @brief  Connection application client socket is registered. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  id[in] : ID. (The deregistration in the case of -1.)
 * @return It's 0 in case of success.
 */
static int app_ctrl_registration( int fd, int id )
{
    int            ret        = -1;
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_app_ctrl->fd >= 0 && (connect_app_queue_set_fd_already_chk(fd) == 1) )
    {   /* yes -> Connection application client socket is registered. */
        if ( !(_Bool)connect_app_queue_set_id(fd, id) ) { ret = 0; }
    }
    return ret;
}

/**
 * @fn ssize_t app_ctrl_communication( int fd, void * buf, size_t count, int is_read )
 * @brief  Connection application client socket is read and written. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  buf[in/out] : Data.
 * @param  count[in] : The size of the data.
 * @param  is_read[in] : When reading, it's true.
 * @return The read / write the size.
 */
/*----------------------------------------------------------*/
#define app_ctrl_read_or_write(_fd, _buf, _size, _is_read) ((_is_read) ? file_read_safe((_fd), (char *) (_buf), (_size), TRY_COMMUNICATION_MAX_NUM, RETRY_COMMUNICATION_WAIT_TIME_US) : file_write_safe((_fd), (char *) (_buf), (_size), TRY_COMMUNICATION_MAX_NUM, RETRY_COMMUNICATION_WAIT_TIME_US))
/*----------------------------------------------------------*/
static ssize_t app_ctrl_communication( int fd, void * buf, size_t count, int is_read )
{
    ssize_t        ret        = -1;
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* Is a file opened? */
    if ( p_app_ctrl->fd >= 0 && (connect_app_queue_set_fd_already_chk(fd) == 1) )
    {   /* yes -> Connection application client socket is read and written. */
        ret = app_ctrl_read_or_write(fd, buf, count, is_read);
    }
    return ret;
}
/*----------------------------------------------------------*/
#define app_ctrl_read(a,b,c) app_ctrl_communication((a), (void *)(b), (size_t)(c), 1)
#define app_ctrl_write(a,b,c) app_ctrl_communication((a), (void *)(b), (size_t)(c), 0)
/*----------------------------------------------------------*/

/**
 * @fn int app_ctrl_recv_msg( int fd, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
 * @brief  Read from a connected application client socket. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_msg[out] : Message.
 * @param  p_frame[out] : Transfer frame.
 * @return  0 : Success (Disconnected.)
 * @return  1 : Success (Message only.)
 * @return  2 : Success (Message with a transfer frame.)
 * @return -1 : Error
 */
static int app_ctrl_recv_msg( int fd, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
{
    int     ret      = -1;
    ssize_t read_len = -1;

    /****start****/

    /* Read the message. */
    if ( (read_len = app_ctrl_read(fd, p_msg, sizeof(*p_msg))) == (ssize_t) sizeof(*p_msg) )
    {   /* success -> Read the transfer frame? */
        if ( p_msg->toId != 0xFFFE ) /* This is unsigned. */
        {   /* yes -> Read the transfer frame. */
            if ( (read_len = app_ctrl_read(fd, p_frame, sizeof(*p_frame))) == (ssize_t) sizeof(*p_frame) )
            {   /* Message with a transfer frame */
                ret = 2;
            }
            else if ( !(_Bool)read_len ) { ret = 0; } /* Disconnected */
            else { /* Do nothing. */ }
        }
        else { ret = 1; } /* Message only */
    }
    else if ( !(_Bool)read_len ) { ret = 0; } /* Disconnected */
    else { /* Do nothing. */ }
    return ret;
}

/**
 * @fn int app_ctrl_send_msg( int cc, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
 * @brief  Write to the connection application client socket. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @param  p_msg[in] : Message.
 * @param  p_frame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
static int app_ctrl_send_msg( int cc, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
{
    int ret = -1;
    int fd  = -1;

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p_msg;

    /* Get connected app client socket. */
    if ( (fd = connect_app_queue_get_fd(cc)) >= 0 )
    {   /* success -> Write to the connection application client socket. */
        if ( app_ctrl_write(fd, p_frame, sizeof(*p_frame)) == (ssize_t) sizeof(*p_frame) ) { ret = 0; } /* success */
    }
#ifdef CONFIG_ENABLE_DAEMON_DEBUG
//    if ( !ret )
//    {
//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "{ event=Unicast, cc=0x%04x, frame=[%02x,%02x,%02x,%02x,%02x,...] } >> { fd=%d }:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmAppNotificationToClient"
//            , (int) cc
//            , (int) ((unsigned char *) p_frame)[0], (int) ((unsigned char *) p_frame)[1], (int) ((unsigned char *) p_frame)[2], (int) ((unsigned char *) p_frame)[3], (int) ((unsigned char *) p_frame)[4]
//            , (int) fd
//            , ret, (ret < 0 ? "Error":"Success")
//        );
//    }
//    else
//    {
//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "{ event=Unicast, cc=0x%04x, frame=[%02x,%02x,%02x,%02x,%02x,...] } >> { fd= }:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmAppNotificationToClient"
//            , (int) cc
//            , (int) ((unsigned char *) p_frame)[0], (int) ((unsigned char *) p_frame)[1], (int) ((unsigned char *) p_frame)[2], (int) ((unsigned char *) p_frame)[3], (int) ((unsigned char *) p_frame)[4]
//            , ret, (ret < 0 ? (fd >= 0 ? "Error":"Unnecessary"):"Success")
//        );
//    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
    return ret;
}

/**
 * @fn int app_ctrl_send_msg_broadcast( SysCmmMsg * p_msg, SysCmmFrame * p_frame )
 * @brief  Write to the connection application client socket. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  p_msg[in] : Message.
 * @param  p_frame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
static int app_ctrl_send_msg_broadcast( SysCmmMsg * p_msg, SysCmmFrame * p_frame )
{
    int            fds[CONNECT_APP_MAX_NUM];
    unsigned long  fds_num = (sizeof(fds)/sizeof(int));
    unsigned long  i       = 0;
    int            ret     = 0;
    int            send_ret[CONNECT_APP_MAX_NUM];

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) p_msg;

    /* Get connected app client socket. */
    if ( !(_Bool)connect_app_queue_get_all_fd(fds, &fds_num) )
    {   /* success -> Connection application client socket is terminated. (ALL) */
        for ( i = 0; i < fds_num; i++ )
        {   /* Connection application client socket is terminated. */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
            /* Check secure type. */
            if ( secure_check_for_broadcast(fds[i], p_frame) != 1 ) { send_ret[i] = -2; } /* Security error. */
            else
#endif /* LINUX_TEST */
            if ( app_ctrl_write(fds[i], p_frame, sizeof(*p_frame)) != (ssize_t) sizeof(*p_frame) ) { send_ret[i] = -1; } /* error -> NOP */
            else { send_ret[i] = 0; } /* success -> NOP */
        }
    }
    else { ret = -1; } /* error */
#ifdef CONFIG_ENABLE_DAEMON_DEBUG
//    if ( !ret )
//    {
//        unsigned long i = 0;
//        char stringResult[256] = "";
//        char stringResultTmp[256] = "";
//        for ( i = 0; i < fds_num; i++ )
//        {   /* Connection application client socket is terminated. */
//            snprintf(stringResult, sizeof(stringResult), "%s%s%d(%s)", stringResultTmp, ((i == 0) ? "":","), fds[i], (!send_ret[i] ? "OK":((send_ret[i] == -1) ? "NG":"NA")));
//            snprintf(stringResultTmp, sizeof(stringResultTmp), "%s", stringResult);
//        }
//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "{ event=Broadcast, frame=[%02x,%02x,%02x,%02x,%02x,...] } >> { fds=%s }:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmAppNotificationToClient"
//            , (int) ((unsigned char *) p_frame)[0], (int) ((unsigned char *) p_frame)[1], (int) ((unsigned char *) p_frame)[2], (int) ((unsigned char *) p_frame)[3], (int) ((unsigned char *) p_frame)[4]
//            , stringResult
//            , ret, (ret < 0 ? "Error":"Success")
//        );
//    }
//    else
//    {
//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "{ event=Broadcast, frame=[%02x,%02x,%02x,%02x,%02x,...] } >> { fds= }:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), "SysCmmAppNotificationToClient"
//            , (int) ((unsigned char *) p_frame)[0], (int) ((unsigned char *) p_frame)[1], (int) ((unsigned char *) p_frame)[2], (int) ((unsigned char *) p_frame)[3], (int) ((unsigned char *) p_frame)[4]
//            , ret, (ret < 0 ? "Error":"Success")
//        );
//    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
    return ret;
}

/**
 * @fn int app_ctrl_send_msg_dummy_ack( int cc )
 * @brief  Write (Dummy ACK) to the connection application client socket. (Be sure to lock when you call!)
 * @date   2015.08.17
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return It's 0 in case of success.
 */
static int app_ctrl_send_msg_dummy_ack( int cc )
{
    stc_app_ctrl * p_app_ctrl           = get_app_ctrl();
    SysCmmFrame    dummy_ack_frame;
    char *         dummy_ack_frame_arry = (char *) &dummy_ack_frame;

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* Suspended? */
    if ( (_Bool)p_app_ctrl->is_suspend )
    {   /* yes -> Write (Dummy ACK) to the connection application client socket. */
        memset(&dummy_ack_frame, 0x00, sizeof(dummy_ack_frame));
        dummy_ack_frame_arry[0] = (((unsigned short) cc & (unsigned short) 0x00FF) >> 0);
        dummy_ack_frame_arry[1] = (((unsigned short) cc & (unsigned short) 0xFF00) >> 8);
        dummy_ack_frame_arry[2] = SYSCMM_FT_MASTER_ACK;
        dummy_ack_frame_arry[3] = 0x01;
        calc_bcc((const unsigned char *) dummy_ack_frame_arry, (unsigned long) (4), (unsigned char *) &dummy_ack_frame_arry[4]);
        return app_ctrl_send_msg(cc, NULL, &dummy_ack_frame);
    }
    return 1; /* ignore */
}

/**
 * @fn int app_ctrl_suspend( int is_suspend )
 * @brief  It will be suspend (or resume). (Be sure to lock when you call!)
 * @date   2015.08.17
 * @author Kenji Masuda
 * @param  is_suspend[in] : It is a suspend in the case of true.
 * @return It's 0 in case of success.
 */
static int app_ctrl_suspend( int is_suspend )
{
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* It will be suspend (or resume). */
    p_app_ctrl->is_suspend = !!is_suspend;
    return 0;
}

/**
 * @fn int app_ctrl_send_frame_to_sys( int fd, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
 * @brief  Sent to the Sys. (Be sure to lock when you call!)
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_msg[out] : Message.
 * @param  p_frame[out] : Transfer frame.
 * @return It's 0 in case of success.
 */
static int app_ctrl_send_frame_to_sys( int fd, SysCmmMsg * p_msg, SysCmmFrame * p_frame )
{
    int            ret        = -1;
    stc_app_ctrl * p_app_ctrl = get_app_ctrl();

    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)p_app_ctrl->initialized ) { return -1; } /* no */

    /* An argument is checked. */
    if ( p_msg == NULL || p_frame == NULL ) { return -1; } /* error */

    /* Is a file opened? */
    if ( p_app_ctrl->fd >= 0 && (connect_app_queue_set_fd_already_chk(fd) == 1) )
    {   /* yes -> Preset the command counter. */
        do
        {
            p_frame->header.cc = calc_cc();
        } while ( (connect_app_queue_set_cc_already_chk(p_frame->header.cc) == 1) );
        if ( !(_Bool)connect_app_queue_set_cc(fd, p_frame->header.cc) )
        {   /* success -> Queuing! */
            int ret_send_msg_dummy_ack = -1;
            if ( (ret_send_msg_dummy_ack = app_ctrl_send_msg_dummy_ack(p_frame->header.cc)) != 1 ) { ret = ret_send_msg_dummy_ack; } /* Write (Dummy ACK) to the connection application client socket. */
            else
            if ( !(_Bool)SysCmmSendRequest(p_frame, (unsigned long) p_msg->priority, SYSCMM_SEND_RETRY_CNT_FROM_APP) ) { ret = 0; } /* success */
            else { connect_app_queue_get_fd(p_frame->header.cc); } /* error -> Command counter deregistration. */
        }
    }
    return ret;
}

/**
 * function
 */
/**
 * @fn void SysCmmAppInit( void )
 * @brief  Initialize the communication control of the connection application.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void SysCmmAppInit( void )
{
    /****start****/
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Initialize the connection application management information. */
    app_ctrl_init();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    return ;
}

/**
 * @fn int SysCmmAppStart( const char * name )
 * @brief  Start the communication control of the connection application.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  name[in] : The name of the socket file.
 * @return File descriptor.
 */
int SysCmmAppStart( const char * name )
{
    int ret = -1;

    /****start****/

    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "name=%s\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, name);

    /* Connection application socket is started. */
    ret = app_ctrl_open(name, CONNECT_APP_MAX_NUM);
#ifdef LINUX_TEST
#else /* LINUX_TEST */

    /* Secure connection application server is started. */
    if ( ret >= 0 ) { secure_app_server_open(); }
#endif /* LINUX_TEST */

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmAppStop( void )
 * @brief  Stop the communication control of the connection application.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmAppStop( void )
{
    int ret = -1;

    /****start****/

#if 1 /* 1 : Disable stop control. */
    SYSCMMD_ABORT("Connection application socket is not terminated."); /* System abort!! */
#else /* 1 : Disable stop control. */
    if ( LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Connection application socket is terminated. */
    ret = app_ctrl_close();

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
    UNLOCK(); /* ## UNLOCK ## */
#endif /* 1 : Disable stop control. */
    return ret;
}

/**
 * @fn int SysCmmAppRequestFromClient( int fd )
 * @brief  Request from the connected application client socket.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
/*----------------------------------------------------------*/
#define msg_to_string(_stringMsg, _stringAction, _fd, _pMsg)                                                                                                    \
({                                                                                                                                                              \
    SysCmmMsg * pMsg = (SysCmmMsg *) (_pMsg);                                                                                                                   \
    if ( pMsg != NULL ) { snprintf((_stringMsg), sizeof((_stringMsg)), "{ event=%s } << { fd=%d, msg=[toID:(0x%04x), fromID:(0x%04x), priority:(%d), seqId:(0x%08x)] }" \
        , (_stringAction), (int) (_fd), (int) pMsg->toId, (int) pMsg->fromId, (int) pMsg->priority, (int) pMsg->seqId); }                                       \
    else { snprintf((_stringMsg), sizeof((_stringMsg)), "{ event=%s } << { fd=%d, msg=[None] }", (_stringAction), (int) (_fd)); }                               \
    0;                                                                                                                                                          \
})
/*----------------------------------------------------------*/
int SysCmmAppRequestFromClient( int fd )
{
    int         ret            = -1;
    char        stringMsg[128] = "";
    SysCmmMsg   msg;
    SysCmmFrame frame;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "fd=%d\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, fd);

    /* Read from a connected application client socket. */
    switch ( app_ctrl_recv_msg(fd, &msg, &frame) )
    {
    case 0 : /* success -> Disconnected. */
        ret = app_ctrl_disconnect(fd); /* Connection application client socket is terminated. */
        msg_to_string(stringMsg, "Disconnect", fd, NULL);
        break;
    case 1 : /* success -> Message only. */
        if ( msg.fromId == 0x0000 ) /* This is unsigned. */
        {   /* Connection application client socket is unregistered. */
            ret = app_ctrl_registration(fd, -1);
            msg_to_string(stringMsg, "Unregist", fd, &msg);
        }
        else
        {   /* Connection application client socket is registered. */
            ret = app_ctrl_registration(fd, msg.fromId);
            msg_to_string(stringMsg, "Regist", fd, &msg);
        }
        break;
    case 2 : /* success -> Message with a transfer frame. */
#ifdef LINUX_TEST
#else /* LINUX_TEST */
        /* Check secure type. */
        if ( secure_check(fd, &msg, &frame) != 1 )
        {   /* Security error. */
            SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "{ fd=%d, frame=[ft:(0x%02x), dl:(0x%02x), dataFrame:(%02x,%02x,%02x,%02x,%02x,%02x,%02x,%02x...) }\n" /* This is unsigned. */
                , (int) syscall(SYS_gettid), (int) getpid()
                , "Security error"
                , (int) fd, (int) frame.header.ft, (int) frame.header.dl
                , ((frame.header.dl >= 1) ? ((int) frame.dataFrame[0]) : 0), ((frame.header.dl >= 2) ? ((int) frame.dataFrame[1]) : 0), ((frame.header.dl >= 3) ? ((int) frame.dataFrame[2]) : 0), ((frame.header.dl >= 4) ? ((int) frame.dataFrame[3]) : 0)
                , ((frame.header.dl >= 5) ? ((int) frame.dataFrame[4]) : 0), ((frame.header.dl >= 6) ? ((int) frame.dataFrame[5]) : 0), ((frame.header.dl >= 7) ? ((int) frame.dataFrame[6]) : 0), ((frame.header.dl >= 8) ? ((int) frame.dataFrame[7]) : 0)
            );
            SYSCMMD_ABORT("Security error."); /* System abort!! */
        }
#endif /* LINUX_TEST */
        ret = app_ctrl_send_frame_to_sys(fd, &msg, &frame); /* Sent to the Sys. */
        msg_to_string(stringMsg, "Send", fd, &msg);
        break;
    default : /* error */
        ret = -1;
        msg_to_string(stringMsg, "Unknown", fd, NULL);
        break;
    }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringMsg, ret, (ret < 0 ? "Error":"Success"));
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmAppRequestFromServer( void )
 * @brief  Request from the connection application server socket.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success.
 */
int SysCmmAppRequestFromServer( void )
{
    int  ret            = -1;
    char stringMsg[128] = "";

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* Connection application client socket is connected. */
    ret = app_ctrl_connect();
    if ( ret >= 0 ) { msg_to_string(stringMsg, "Connect", ret, NULL); }
    else            { msg_to_string(stringMsg, "Unknown", ret, NULL); }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringMsg, ret, (ret < 0 ? "Error":"Success"));
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ((ret >= 0) ? 0 : -1);
}

/**
 * @fn int SysCmmAppNotificationToClient( int cc, SysCmmMsg * pMsg, SysCmmFrame * pFrame )
 * @brief  Send to the connected application client socket.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter. (-1 In the case of the broadcast transmission.)
 * @param  pMsg[in] : Message.
 * @param  pFrame[in] : Transfer frame.
 * @return It's 0 in case of success.
 */
int SysCmmAppNotificationToClient( int cc, SysCmmMsg * pMsg, SysCmmFrame * pFrame )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
//    if ( cc != -1 ) { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "cc=0x%04x\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, cc); }
//    else            { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "Broadcast\n", (int) syscall(SYS_gettid), (int) getpid(), __func__); }

    /* Write to the connection application client socket. */
    if ( cc != -1 ) { ret = app_ctrl_send_msg(cc, pMsg, pFrame); }
    else            { ret = app_ctrl_send_msg_broadcast(pMsg, pFrame); }

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmAppClientFds( int * fds, unsigned long * pFdsNum )
 * @brief  I get all of the file descriptor.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fds[in] : Here are retrieved.
 * @param  pFdsNum[in/out] : Number that can be obtained.
 * @return It's 0 in case of success.
 */
int SysCmmAppClientFds( int * fds, unsigned long * pFdsNum )
{
    int ret = -1;

    /****start****/

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);

    /* I get all of the file descriptor. */
    ret = connect_app_queue_get_all_fd( fds, pFdsNum );

#ifdef CONFIG_ENABLE_DAEMON_DEBUG
//    if ( !ret )
//    {
//        unsigned long i = 0;
//        char stringResult[256] = "";
//        char stringResultTmp[256] = "";
//        for ( i = 0; i < (*pFdsNum); i++ )
//        {   /* Connection application client socket is terminated. */
//            snprintf(stringResult, sizeof(stringResult), "%s%s%d", stringResultTmp, ((i == 0) ? "":","), fds[i]);
//            snprintf(stringResultTmp, sizeof(stringResultTmp), "%s", stringResult);
//        }
//        SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "fds=[%s]\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringResult);
//    }
#endif /* CONFIG_ENABLE_DAEMON_DEBUG */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmAppSuspend( int isSuspend )
 * @brief  It will be suspend (or resume).
 * @date   2015.08.17
 * @author Kenji Masuda
 * @param  isSuspend[in] : It is a suspend in the case of true.
 * @return It's 0 in case of success.
 */
int SysCmmAppSuspend( int isSuspend )
{
    int ret = -1;

    /****start****/

    if ( (_Bool)LOCK() ) { return -1; } /* ## LOCK ## */
//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT "on=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, isSuspend, (isSuspend ? "Suspend":"Resume"));

    /* It will be suspend (or resume). */
    ret = app_ctrl_suspend(!!(_Bool)isSuspend);

//    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

/**
 * @fn int SysCmmAppRequestFromSecureServer( int fd )
 * @brief  Request from secure connection application server.
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return It's 0 in case of success.
 */
int SysCmmAppRequestFromSecureServer( int fd )
{
    int  ret            = -1;
    char stringMsg[128] = "";

    /****start****/

#ifdef LINUX_TEST
    msg_to_string(stringMsg, "Unknown", ret, NULL);
    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringMsg, ret, (ret < 0 ? "Error":"Success"));
#else /* LINUX_TEST */
    LOCK(); /* ## LOCK ## */

    /* Secure connection application client is connected. */
    ret = secure_app_server_connect(fd);
    if ( ret >= 0 ) { msg_to_string(stringMsg, "Connect", ret, NULL); }
    else            { msg_to_string(stringMsg, "Unknown", ret, NULL); }

    SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "%s:ret=%d(%s)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, stringMsg, ret, (ret < 0 ? "Error":"Success"));
    UNLOCK(); /* ## UNLOCK ## */
#endif /* LINUX_TEST */
    return ((ret >= 0) ? 0 : -1);
}

/**
 * @fn int SysCmmAppSecureServerFds( int * fds, unsigned long * pFdsNum )
 * @brief  Get secure connection application server socket descriptors.
 * @date   2017.01.19
 * @author Kenji Masuda
 * @param  fds[in] : Secure connection application server socket descriptors.
 * @param  pFdsNum[in/out] : Number of Secure connection application server socket descriptors.
 * @return It's 0 in case of success.
 */
int SysCmmAppSecureServerFds( int * fds, unsigned long * pFdsNum )
{
    int ret = -1;

    /****start****/

#ifdef LINUX_TEST
#else /* LINUX_TEST */
    LOCK(); /* ## LOCK ## */

    /* Get secure connection application server socket descriptors. */
    ret = secure_app_server_fds(fds, pFdsNum);

    UNLOCK(); /* ## UNLOCK ## */
#endif /* LINUX_TEST */
    return ret;
}

#endif /* C_SYSCMM_APP_COMMUNICATION */
/**
 * END OF FILE
 */
