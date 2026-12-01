/*
 * response_wait_queue.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_RESPONSE_WAIT_QUEUE
#define C_RESPONSE_WAIT_QUEUE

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
 * @fn void response_wait_list_init( void )
 * @brief  "response_wait_list"is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*-------------------------------------*/
#define RESPONSE_WAIT_MAX_NUM ((int) (sizeof(response_wait_list)/sizeof(stc_response_wait_list)))
/*-------------------------------------*/
typedef struct _stc_response_wait_list
{
    /* List management information. */
    stc_list_head list;
    stc_list_head list_self;

    /* Parameter. */
    int fd;
    int cc;
} stc_response_wait_list;
/*-------------------------------------*/
static stc_response_wait_list response_wait_list[CONFIG_RESPONSE_WAIT_NUM];
static stc_list_head          response_wait_list_head;
static stc_list_head          response_wait_list_free_head;
/*-------------------------------------*/
static void response_wait_list_init( void )
{
    int i = 0;

    /****start****/

    /* The head of the list "response_wait_list_head" is initialized. */
    list_init(&response_wait_list_head, -11111111);

    /* The head of the list "response_wait_list_free" is initialized. */
    list_init(&response_wait_list_free_head, -22222222);

    /* A list (response_wait_list) is initialized.. */
    memset(response_wait_list, 0x00, sizeof(response_wait_list));

    /* All lists are connected with list "response_wait_list_free" at the head. */
    for( i = 0; i < RESPONSE_WAIT_MAX_NUM; i++ )
    {   /* One list is connected with list "response_wait_list_free" at the head. */
        list_init(&response_wait_list[i].list, (i+1000));
        list_init(&response_wait_list[i].list_self, (i+2000));
        list_add_tail(&response_wait_list_free_head, &response_wait_list[i].list);
    }
    return ;
}
/*-------------------------------------*/

/**
 * @fn void response_wait_list_add( stc_list_head * head, int fd, int cc )
 * @brief  "response_wait_list" is registered.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : It's registered here.
 * @param  fd[in] : File descriptor.
 * @param  cc[in] : Command counter.
 * @return -
 */
static void response_wait_list_add( stc_list_head * head, int fd, int cc )
{
    stc_list_head *          _target = NULL;
    stc_response_wait_list * target  = NULL;

    /****start****/

    /* An argument is checked. */
    if ( head == NULL ) { return; } /* error */

    /* An empty list is acquired. */
    if ( (_target = list_get_head_and_del(&response_wait_list_free_head)) != NULL )
    {   /* success -> "response_wait_list" is registered. */
        target     = container_of(stc_response_wait_list, list, _target);
        target->cc = cc;
        target->fd = fd;
        list_add_tail(head, &target->list);
        list_add_tail(&response_wait_list_head, &target->list_self);
    }
    else { print_error_information("Response queue has been exhausted!", -1); } /* error */

    return ;
}

/**
 * @fn void response_wait_list_del( stc_list_head * _target )
 * @brief  Registration of "response_wait_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  _target[in] : This registration is released.
 * @return -
 */
static void response_wait_list_del( stc_list_head * _target )
{
    stc_response_wait_list * target = NULL;

    /****start****/

    /* An argument is checked. */
    if ( _target == NULL ) { return; } /* error */

    /* Registration of "response_wait_list" is released. */
    target = container_of(stc_response_wait_list, list, _target);
    list_del(&target->list);
    list_del(&target->list_self);
    list_add_tail(&response_wait_list_free_head, &target->list);
    return ;
}

/**
 * @fn stc_list_head * response_wait_list_get( int cc )
 * @brief  Registered "response_wait_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return "response_wait_list"
 */
static stc_list_head * response_wait_list_get( int cc )
{
    stc_list_head *          now    = NULL;
    stc_list_head *          tmp    = NULL;
    stc_response_wait_list * target = NULL;

    /****start****/

    /* It's confirmed whether it's registered. */
    for_list(&response_wait_list_head, now, tmp)
    {   /* A list of the purposes? */
        if ( (target = container_of(stc_response_wait_list, list_self, now))->cc == cc )
        {   /* yes -> Registered "response_wait_list" is acquired. */
            return &target->list;
        }
    }
    return NULL;
}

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
/*-------------------------------------*/
static int response_wait_list_initialized = 0;
/*-------------------------------------*/
void response_wait_queue_init( void )
{
    /****start****/

    /* Is it already initialized? */
    if ( response_wait_list_initialized ) { return; } /* yes */

    /* "response_wait_list"is initialized. */
    response_wait_list_init();

    /* It's already initialized with this. */
    response_wait_list_initialized = 1;
    return ;
}
/*-------------------------------------*/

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
void response_wait_queue_enqueue( void * head, int fd, int cc )
{
    /****start****/

    /* Is it already initialized? */
    if ( !response_wait_list_initialized ) { return; } /* no */

    /* "response_wait_list" is registered. */
    response_wait_list_add((stc_list_head *) head, fd, cc);
    return ;
}

/**
 * @fn void * response_wait_queue_dequeue( int cc )
 * @brief  Registered "response_wait_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return "response_wait_list"
 */
void * response_wait_queue_dequeue( int cc )
{
    /****start****/

    /* Is it already initialized? */
    if ( !response_wait_list_initialized ) { return NULL; } /* no */

    /* "response_wait_list" is registered. */
    return (void *) response_wait_list_get(cc);
}

/**
 * @fn void response_wait_queue_release( void * target )
 * @brief  Registration of "response_wait_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : This registration is released.
 * @return -
 */
void response_wait_queue_release( void * target )
{
    /****start****/

    /* Is it already initialized? */
    if ( !response_wait_list_initialized ) { return; } /* no */

    /* Registration of "response_wait_list" is released. */
    response_wait_list_del((stc_list_head *) target);
    return ;
}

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
void response_wait_queue_refer_param( void * target, int * p_fd, int * p_cc )
{
    /****start****/

    /* Is it already initialized? */
    if ( !response_wait_list_initialized ) { return; } /* no */

    /* An argument is checked. */
    if ( target == NULL ) { return ; } /* error */

    /* Parameters are obtained. */
    if ( p_fd != NULL ) { (*p_fd) = (container_of(stc_response_wait_list, list, target))->fd; }
    if ( p_cc != NULL ) { (*p_cc) = (container_of(stc_response_wait_list, list, target))->cc; }
    return ;
}

#endif /* C_RESPONSE_WAIT_QUEUE */
/**
 * END OF FILE
 */
