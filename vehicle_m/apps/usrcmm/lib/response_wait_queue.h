/*
 * response_wait_queue.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_RESPONSE_WAIT_QUEUE
#define H_RESPONSE_WAIT_QUEUE

/**
 * function
 */
/**
 * @fn void response_wait_queue_init( void )
 * @brief  "response_wait_list"is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void response_wait_queue_init( void );

/**
 * @fn void response_wait_queue_enqueue( void * head, int fd, int cc )
 * @brief  "response_wait_list" is registered.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : It's registered here.
 * @param  fd[in] : File descriptor.
 * @param  cc[in] : Command counter.
 * @return -
 */
void response_wait_queue_enqueue( void * head, int fd, int cc );

/**
 * @fn void * response_wait_queue_dequeue( int cc )
 * @brief  Registered "response_wait_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return "response_wait_list"
 */
void * response_wait_queue_dequeue( int cc );

/**
 * @fn void response_wait_queue_release( void * target )
 * @brief  Registration of "response_wait_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : This registration is released.
 * @return -
 */
void response_wait_queue_release( void * target );

/**
 * @fn void response_wait_queue_refer_param( void * target, int * p_fd, int * p_cc )
 * @brief  Parameters are obtained.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : I refer to here.
 * @param  p_fd[out] : File descriptor.
 * @param  p_cc[out] : Command counter.
 * @return -
 */
void response_wait_queue_refer_param( void * target, int * p_fd, int * p_cc );

#endif /* H_RESPONSE_WAIT_QUEUE */
/**
 * END OF FILE
 */
