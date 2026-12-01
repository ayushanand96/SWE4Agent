/*
 * request_queue.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_REQUEST_QUEUE
#define C_REQUEST_QUEUE

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "debug.h"
#include "list.h"

/**
 * function (local)
 */
/**
 * @fn void request_list_init( void )
 * @brief  "request_list"is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*-------------------------------------*/
#define REQUEST_BUFSIZE (CONFIG_REQUEST_BUFSIZE)
#define REQUEST_MAX_NUM ((int) (sizeof(request_list)/sizeof(stc_request_list)))
/*-------------------------------------*/
typedef struct _stc_request_list
{
    /* List management information. */
    stc_list_head_priority list;

    /* Parameter. */
    char buf[REQUEST_BUFSIZE];
} stc_request_list;
/*-------------------------------------*/
static stc_request_list request_list[CONFIG_REQUEST_NUM];
static stc_list_head    request_list_free_head;
/*-------------------------------------*/
static void request_list_init( void )
{
    int i = 0;

    /****start****/

    /* The head of the list "request_list_free" is initialized. */
    list_init(&request_list_free_head, -33333333);

    /* A list (request_list) is initialized.. */
    memset(request_list, 0x00, sizeof(request_list));

    /* All lists are connected with list "request_list_free" at the head. */
    for( i = 0; i < REQUEST_MAX_NUM; i++ )
    {   /* One list is connected with list "request_list_free" at the head. */
        list_init((void *) &request_list[i].list, (i+1000));
        list_add_tail(&request_list_free_head, (void *) &request_list[i].list);
    }
    return ;
}
/*-------------------------------------*/

/**
 * @fn void request_list_add( stc_list_head * head, char * buf, unsigned long size, unsigned long priority )
 * @brief  "request_list" is registered.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : It's registered here.
 * @param  buf[in] : Data buffer.
 * @param  size[in] : The size of the data buffer.
 * @param  priority[in] : The order of priority.
 * @return -
 */
static void request_list_add( stc_list_head * head, char * buf, unsigned long size, unsigned long priority )
{
    stc_list_head *    _target = NULL;
    stc_request_list * target  = NULL;

    /****start****/

    /* An argument is checked. */
    if ( head == NULL || buf == NULL || size > REQUEST_BUFSIZE ) { return; } /* error */ /* This is unsigned. */

    /* An empty list is acquired. */
    if ( (_target = list_get_head_and_del(&request_list_free_head)) != NULL )
    {   /* success -> "request_list" is registered. */
        target = container_of(stc_request_list, list, _target);
        memcpy(target->buf, buf, size);
        list_add_priority(head, (void *) &target->list, priority);
    }
    else { print_error_information("Request management queue has been exhausted!", -1); } /* error */

    return ;
}

/**
 * @fn void request_list_del( stc_list_head * _target )
 * @brief  Registration of "request_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  _target[in] : This registration is released.
 * @return -
 */
static void request_list_del( stc_list_head * _target )
{
    stc_request_list * target = NULL;

    /****start****/

    /* An argument is checked. */
    if ( _target == NULL ) { return; } /* error */

    /* Registration of "request_list" is released. */
    target = container_of(stc_request_list, list, _target);
    list_del((void *) &target->list);
    list_add_tail(&request_list_free_head, (void *) &target->list);
    return ;
}

/**
 * @fn stc_list_head * request_list_get( stc_list_head * head )
 * @brief  Registered "request_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : It's acquired from here..
 * @return "request_list"
 */
static stc_list_head * request_list_get( stc_list_head * head )
{
    /****start****/

    /* Registered "request_list" is acquired. */
    return list_get_head(head);
}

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
/*-------------------------------------*/
static stc_list_head request_recv_list_head;
static stc_list_head request_send_list_head;
static int           request_list_initialized = 0;
/*-------------------------------------*/
void request_queue_init( void )
{
    /****start****/

    /* Is it already initialized? */
    if ( request_list_initialized ) { return; } /* yes */

    /* The head of the list "request_recv_list_head" is initialized. */
    list_init(&request_recv_list_head, -11111111);

    /* The head of the list "request_send_list_head" is initialized. */
    list_init(&request_send_list_head, -22222222);

    /* "request_list"is initialized. */
    request_list_init();

    /* It's already initialized with this. */
    request_list_initialized = 1;
    return ;
}
/*-------------------------------------*/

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
void request_recv_queue_enqueue( char * buf, unsigned long size, unsigned long priority )
{
    /****start****/

    /* Is it already initialized? */
    if ( !(_Bool)request_list_initialized ) { return; } /* no */

    /* "request_list" is registered. */
    request_list_add(&request_recv_list_head, buf, size, priority);
    return ;
}

/**
 * @fn void * request_recv_queue_dequeue( void )
 * @brief  Registered "request_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return "request_list"
 */
void * request_recv_queue_dequeue( void )
{
    /****start****/

    /* Is it already initialized? */
    if ( !request_list_initialized ) { return NULL; } /* no */

    /* "request_list" is registered. */
    return (void *) request_list_get(&request_recv_list_head);
}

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
void request_send_queue_enqueue( char * buf, unsigned long size, unsigned long priority )
{
    /****start****/

    /* Is it already initialized? */
    if ( !request_list_initialized ) { return; } /* no */

    /* "request_list" is registered. */
    request_list_add(&request_send_list_head, buf, size, priority);
    return ;
}

/**
 * @fn void * request_send_queue_dequeue( void )
 * @brief  Registered "request_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return "request_list"
 */
void * request_send_queue_dequeue( void )
{
    /****start****/

    /* Is it already initialized? */
    if ( !request_list_initialized ) { return NULL; } /* no */

    /* "request_list" is registered. */
    return (void *) request_list_get(&request_send_list_head);
}

/**
 * @fn void request_queue_release( void * target )
 * @brief  Registration of "request_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : This registration is released.
 * @return -
 */
void request_queue_release( void * target )
{
    /****start****/

    /* Is it already initialized? */
    if ( !request_list_initialized ) { return; } /* no */

    /* Registration of "request_list" is released. */
    request_list_del((stc_list_head *) target);
    return ;
}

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
void request_queue_refer_param( void * target, char * buf, unsigned long size )
{
    /****start****/

    /* Is it already initialized? */
    if ( !request_list_initialized ) { return ; } /* no */

    /* An argument is checked. */
    if ( target == NULL ) { return ; } /* error */

    /* Parameters are obtained. */
    if ( (buf != NULL) && size <= REQUEST_BUFSIZE ) { memcpy(buf, (container_of(stc_request_list, list, target))->buf, size); } /* This is unsigned. */
    return ;
}

#endif /* C_REQUEST_QUEUE */
/**
 * END OF FILE
 */
