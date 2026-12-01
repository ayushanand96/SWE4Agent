/*
 * request_queue.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_REQUEST_QUEUE
#define H_REQUEST_QUEUE

/**
 * function
 */
/**
 * @fn void request_queue_init( void )
 * @brief  "request_list"is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void request_queue_init( void );

/**
 * @fn void request_recv_queue_enqueue( char * buf, unsigned long size, unsigned long priority )
 * @brief  "request_list" is registered.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @param  priority[in] : The order of priority.
 * @return -
 */
void request_recv_queue_enqueue( char * buf, unsigned long size, unsigned long priority );

/**
 * @fn void * request_recv_queue_dequeue( void )
 * @brief  Registered "request_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return "request_list"
 */
void * request_recv_queue_dequeue( void );

/**
 * @fn void request_send_queue_enqueue( char * buf, unsigned long size, unsigned long priority )
 * @brief  "request_list" is registered.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @param  priority[in] : The order of priority.
 * @return -
 */
void request_send_queue_enqueue( char * buf, unsigned long size, unsigned long priority );

/**
 * @fn void * request_send_queue_dequeue( void )
 * @brief  Registered "request_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return "request_list"
 */
void * request_send_queue_dequeue( void );

/**
 * @fn void request_queue_release( void * target )
 * @brief  Registration of "request_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : This registration is released.
 * @return -
 */
void request_queue_release( void * target );

/**
 * @fn void request_queue_refer_param( void * target, char * buf, unsigned long size )
 * @brief  Parameters are obtained.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : I refer to here.
 * @param  buf[out] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @return -
 */
void request_queue_refer_param( void * target, char * buf, unsigned long size );

#endif /* H_REQUEST_QUEUE */
/**
 * END OF FILE
 */
