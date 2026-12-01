/*
 * queue_api.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_QUEUE_API
#define H_QUEUE_API
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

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
void queue_init( void );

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
int connect_app_queue_set( int fd, int * p_id, int * p_cc );

/**
 * @fn int connect_app_queue_set_fd( int fd )
 * @brief  I will update the connection app list.
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return  0 : Success
 * @return -1 : Error
 */
int connect_app_queue_set_fd( int fd );

/**
 * @fn int connect_app_queue_set_fd_already_chk( int fd )
 * @brief  It is registered?
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return  0 : Not is a registered.
 * @return  1 : It is a registered.
 */
int connect_app_queue_set_fd_already_chk( int fd );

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
int connect_app_queue_set_id( int fd, int id );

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
int connect_app_queue_set_cc( int fd, int cc );

/**
 * @fn int connect_app_queue_set_cc_already_chk( int cc )
 * @brief  It is registered?
 * @date   2015.05.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return  0 : Not is a registered.
 * @return  1 : It is a registered.
 */
int connect_app_queue_set_cc_already_chk( int cc );

/**
 * @fn int connect_app_queue_get_fd( int cc, void (*func)(int fd, int cc, void * user_data), void * user_data )
 * @brief  I get a file descriptor corresponding to command counter.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @param  func[in] : Function to be executed.
 * @param  user_data[in] : Data for execution function.
 * @return File descriptor.
 */
/*-------------------------------------*/
int _connect_app_queue_get_fd( int cc, void (*func)(int fd, int cc, void * user_data), void * user_data );
/*-------------------------------------*/
#define connect_app_queue_get_fd( _cc ) _connect_app_queue_get_fd((_cc), NULL, NULL)
/*-------------------------------------*/

/**
 * @fn int connect_app_queue_get_all_fd( int * fds, unsigned long * p_fds_num, void (*func)(int fd, int cc, void * user_data), void * user_data )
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
/*-------------------------------------*/
int _connect_app_queue_get_all_fd( int * fds, unsigned long * p_fds_num, void (*func)(int fd, int cc, void * user_data), void * user_data );
/*-------------------------------------*/
#define connect_app_queue_get_all_fd( _fds, _p_fds_num ) _connect_app_queue_get_all_fd((_fds), (_p_fds_num), NULL, NULL)
/*-------------------------------------*/

/**
 * @brief  I will pass a valid file descriptor to the specified function.
 * @date   2015.04.20
 * @author Kenji Masuda
 * @param  _cc[in] : Command counter.
 * @param  _func[in] : Function to be executed.
 * @param  _user_data[in] : Data for execution function.
 * @return  0 : Success
 * @return -1 : Error
 */
#define connect_app_queue_proc(_cc, _func, _user_data)                                                         \
({                                                                                                             \
    int           fds[CONFIG_CONNECT_APP_NUM];                                                                 \
    unsigned long fds_num = (sizeof(fds)/sizeof(int));                                                         \
    int           ret = -1;                                                                                    \
    if ( (_cc) == -1 ) { ret = _connect_app_queue_get_all_fd(fds, &fds_num, (_func), (void *) (_user_data)); } \
    else               { ret = _connect_app_queue_get_fd((_cc), (_func), (void *) (_user_data)); }             \
    ret;                                                                                                       \
})

/**
 * @fn int connect_app_queue_remove( int fd )
 * @brief  I will remove the connection app list.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return  0 : Success
 * @return -1 : Error
 */
int connect_app_queue_remove( int fd );

/**
 * @fn e_secure_type connect_app_queue_attribute_get_secure_type( int fd )
 * @brief  Get secure type.
 * @date   2016.12.01
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return Secure type.
 */
/*-------------------------------------*/
typedef enum _e_secure_type
{
    SECURE_TYPE_NORMAL = 0, /* Normal */
    SECURE_TYPE_OTA, /* OTA */
    SECURE_TYPE_SENSOR, /* Sensor */
/* ## Please change here when editing secure type. */
    SECURE_TYPE_NUM,
} e_secure_type;
/*-------------------------------------*/
#define secure_type_to_string(_type)                  \
({                                                    \
    const char * string = "???";                      \
    switch ( (_type) )                                \
    {                                                 \
    case SECURE_TYPE_NORMAL: string = "NML"; break;   \
    case SECURE_TYPE_OTA:    string = "OTA"; break;   \
    case SECURE_TYPE_SENSOR: string = "SeN"; break;   \
/* ## Please change here when editing secure type. */ \
    default :                string = "???"; break;   \
    }                                                 \
    (string);                                         \
})
/*-------------------------------------*/
e_secure_type connect_app_queue_attribute_get_secure_type( int fd );
/*-------------------------------------*/

/**
 * @fn int connect_app_queue_attribute_set_secure_type( int fd, e_secure_type secure_type )
 * @brief  Set secure type.
 * @date   2016.12.01
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  secure_type[in] : Secure type.
 * @return It's 0 in case of success.
 */
int connect_app_queue_attribute_set_secure_type( int fd, e_secure_type secure_type );

/**
 * @fn void connect_app_queue_dump( void (*func)( char * msg, void * user_data ), void * user_data )
 * @brief  Dump the connection application information.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  func[in] : Function to be executed.
 * @param  user_data[in] : Data for execution function.
 * @return -
 */
void connect_app_queue_dump( void (*func)( char * msg, void * user_data ), void * user_data );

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
int recv_request_enqueue( char * buf, unsigned long size, unsigned long priority );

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
int recv_request_dequeue( char * buf, unsigned long size );

/**
 * @fn int recv_request_empty( void )
 * @brief  Are there no requests? (recv)
 * @date   2015.04.27
 * @author Kenji Masuda
 * @param  -
 * @return When there are no lists, it's true.
 */
int recv_request_empty( void );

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
int send_request_enqueue( char * buf, unsigned long size, unsigned long priority );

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
int send_request_dequeue( char * buf, unsigned long size );

/**
 * @fn int send_request_empty( void )
 * @brief  Are there no requests? (send)
 * @date   2015.04.27
 * @author Kenji Masuda
 * @param  -
 * @return When there are no lists, it's true.
 */
int send_request_empty( void );

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* H_QUEUE_API */
/**
 * END OF FILE
 */
