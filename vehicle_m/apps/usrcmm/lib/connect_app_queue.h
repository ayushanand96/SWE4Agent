/*
 * connect_app_queue.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_CONNECT_APP_QUEUE
#define H_CONNECT_APP_QUEUE

/**
 * function
 */
/**
 * @fn void connect_app_queue_init( void )
 * @brief  "connect_app_list"is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void connect_app_queue_init( void );

/**
 * @fn void connect_app_queue_enqueue( int fd, int * p_id, int * p_cc )
 * @brief  "connect_app_list" is registered.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_id[in] : ID.
 * @param  p_cc[in] : Command counter.
 * @return -
 */
void connect_app_queue_enqueue( int fd, int * p_id, int * p_cc );

/**
 * @fn void * connect_app_queue_dequeue( int fd )
 * @brief  Registered "connect_app_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return "connect_app_list"
 */
void * connect_app_queue_dequeue( int fd );

/**
 * @fn void connect_app_queue_release( void * target )
 * @brief  Registration of "connect_app_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : This registration is released.
 * @return -
 */
/*-------------------------------------*/
void connect_app_queue_release( void * target );
/*-------------------------------------*/
#define connect_app_queue_release_from_fd( _fd ) connect_app_queue_release(connect_app_queue_dequeue(_fd))
/*-------------------------------------*/

/**
 * @fn int connect_app_queue_all_dequeue( void ** targets, unsigned long * p_targets_num )
 * @brief  Registered "connect_app_list" is acquired. (ALL)
 * @date   2015.04.15
 * @author Kenji Masuda
 * @param  targets[in] : Here are retrieved.
 * @param  p_targets_num[in/out] : Number that can be obtained.
 * @return  0 : success
 * @return -1 : error
 */
int connect_app_queue_all_dequeue( void ** targets, unsigned long * p_targets_num );

/**
 * @fn int connect_app_queue_refer_param( void * target, int * p_fd, int * p_id, int * ccs, unsigned long * p_ccs_num )
 * @brief  Parameters are obtained.
 * @date   2015.04.15
 * @author Kenji Masuda
 * @param  target[in] : I refer to here.
 * @param  p_fd[out] : File descriptor.
 * @param  p_id[out] : ID.
 * @param  ccs[out] : Here are retrieved. (Command counter)
 * @param  p_ccs_num[in/out] : Number that can be obtained. (Command counter)
 * @return  0 : success
 * @return -1 : error
 */
int connect_app_queue_refer_param( void * target, int * p_fd, int * p_id, int * ccs, unsigned long * p_ccs_num );

/**
 * @fn int connect_app_queue_attribute( int fd, int * p_attribute, int is_set )
 * @brief  Set / Get attribute.
 * @date   2016.12.01
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_attribute[in/out] : Attribute. (Size of "ATTRIBUTE_NUM" or more.)
 * @param  is_set[in] : It is true to set.
 * @return It's 0 in case of success.
 */
/*-------------------------------------*/
typedef enum _e_attribute
{
    ATTRIBUTE_SECURE_TYPE = 0, /* Secure type. */
/* ## Please change here when editing attribute. */
    ATTRIBUTE_NUM,
} e_attribute;
/*-------------------------------------*/
#define connect_app_queue_attribute_get(_fd, _p_attribute) (connect_app_queue_attribute((_fd), (_p_attribute), 0)) /* Get attribute. */
#define connect_app_queue_attribute_set(_fd, _p_attribute) (connect_app_queue_attribute((_fd), (_p_attribute), 1)) /* Set attribute. */
/*-------------------------------------*/
int connect_app_queue_attribute( int fd, int * p_attribute, int is_set );
/*-------------------------------------*/

#endif /* H_CONNECT_APP_QUEUE */
/**
 * END OF FILE
 */
