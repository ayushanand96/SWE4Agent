/*
 * connect_app_queue.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_CONNECT_APP_QUEUE
#define C_CONNECT_APP_QUEUE

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "debug.h"
#include "list.h"
#include "response_wait_queue.h"
#include "connect_app_queue.h"

/**
 * function (local)
 */
/**
 * @fn void connect_app_list_init( void )
 * @brief  "connect_app_list"is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*-------------------------------------*/
#define CONNECT_APP_MAX_NUM ((int) (sizeof(connect_app_list)/sizeof(stc_connect_app_list)))
/*-------------------------------------*/
typedef struct _stc_connect_app_list
{
    /* List management information. */
    stc_list_head list;
    stc_list_head response_wait_list_head;

    /* Parameter. */
    int fd;
    int id;
    int attribute[ATTRIBUTE_NUM]; /* Attribute. */
} stc_connect_app_list;
/*-------------------------------------*/
static stc_connect_app_list connect_app_list[CONFIG_CONNECT_APP_NUM];
static stc_list_head        connect_app_list_head;
static stc_list_head        connect_app_list_free_head;
/*-------------------------------------*/
static void connect_app_list_init( void )
{
    int i = 0;

    /****start****/

    /* The head of the list "connect_app_list_head" is initialized. */
    list_init(&connect_app_list_head, -11111111);

    /* The head of the list "connect_app_list_free" is initialized. */
    list_init(&connect_app_list_free_head, -22222222);

    /* A list (connect_app_list) is initialized.. */
    memset(connect_app_list, 0x00, sizeof(connect_app_list));

    /* All lists are connected with list "connect_app_list_free" at the head. */
    for( i = 0; i < CONNECT_APP_MAX_NUM; i++ )
    {   /* One list is connected with list "connect_app_list_free" at the head. */
        list_init(&connect_app_list[i].list, (i+1000));
        list_init(&connect_app_list[i].response_wait_list_head, (i+44444440));
        list_add_tail(&connect_app_list_free_head, &connect_app_list[i].list);
    }
    return ;
}
/*-------------------------------------*/

/**
 * @fn void connect_app_list_add( int fd, int * p_id, int * p_cc )
 * @brief  "connect_app_list" is registered.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @param  p_id[in] : ID.
 * @param  p_cc[in] : Command counter.
 * @return -
 */
static void connect_app_list_add( int fd, int * p_id, int * p_cc )
{
    stc_list_head *        now     = NULL;
    stc_list_head *        tmp     = NULL;
    stc_list_head *        _target = NULL;
    stc_connect_app_list * target  = NULL;

    /****start****/

    /* It's confirmed whether it's registered. */
    for_list(&connect_app_list_head, now, tmp)
    {   /* Is it registered? */
        if ( (container_of(stc_connect_app_list, list, now))->fd == fd ) { target = container_of(stc_connect_app_list, list, now); break; }
    }

    /* Was it registered? */
    if ( target == NULL && (_target = list_get_head_and_del(&connect_app_list_free_head)) != NULL )
    {   /* When being not registered, it's registered initially. */
        target     = container_of(stc_connect_app_list, list, _target);
        target->fd = fd;
        memset(target->attribute, 0x00, sizeof(target->attribute)); /* Initialize attribute with 0x00. */
        list_add_tail(&connect_app_list_head, &target->list);
    }

    /* Was it registered? */
    if ( target != NULL  )
    {   /* Registration information is renewed. */
        if ( p_id != NULL ) { target->id = (*p_id); } /* "id" is renewed. */
        if ( p_cc != NULL ) { response_wait_queue_enqueue(&target->response_wait_list_head, target->fd, (*p_cc)); } /* "cc" is renewed. */
    }
    else { print_error_information("Connection application management queue has been exhausted!", -1); } /* error */

    return ;
}

/**
 * @fn void connect_app_list_del( stc_list_head * _target )
 * @brief  Registration of "connect_app_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  _target[in] : This registration is released.
 * @return -
 */
static void connect_app_list_del( stc_list_head * _target )
{
    stc_list_head *        now    = NULL;
    stc_list_head *        tmp    = NULL;
    stc_connect_app_list * target = NULL;

    /****start****/

    /* An argument is checked. */
    if ( _target == NULL ) { return; } /* error */

    /* Registration of "connect_app_list" is released. */
    target = container_of(stc_connect_app_list, list, _target);
    list_del(&target->list);
    for_list(&target->response_wait_list_head, now, tmp) { response_wait_queue_release( (void *) now ); }
    list_add_tail(&connect_app_list_free_head, &target->list);
    return ;
}

/**
 * @fn stc_list_head * connect_app_list_get( int fd )
 * @brief  Registered "connect_app_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return "connect_app_list"
 */
static stc_list_head * connect_app_list_get( int fd )
{
    stc_list_head *        now    = NULL;
    stc_list_head *        tmp    = NULL;
    stc_connect_app_list * target = NULL;

    /****start****/

    /* It's confirmed whether it's registered. */
    for_list(&connect_app_list_head, now, tmp)
    {   /* A list of the purposes? */
        if ( (target = container_of(stc_connect_app_list, list, now))->fd == fd )
        {   /* yes -> Registered "connect_app_list" is acquired. */
            return &target->list;
        }
    }
    return NULL;
}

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
/*-------------------------------------*/
static int connect_app_list_initialized = 0;
/*-------------------------------------*/
void connect_app_queue_init( void )
{
    /****start****/

    /* Is it already initialized? */
    if ( connect_app_list_initialized ) { return; } /* yes */

    /* "connect_app_list"is initialized. */
    connect_app_list_init();

    /* It's already initialized with this. */
    connect_app_list_initialized = 1;
    return ;
}
/*-------------------------------------*/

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
void connect_app_queue_enqueue( int fd, int * p_id, int * p_cc )
{
    /****start****/

    /* Is it already initialized? */
    if ( !connect_app_list_initialized ) { return; } /* no */

    /* "connect_app_list" is registered. */
    connect_app_list_add(fd, p_id, p_cc);
    return ;
}

/**
 * @fn void * connect_app_queue_dequeue( int fd )
 * @brief  Registered "connect_app_list" is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  fd[in] : File descriptor.
 * @return "connect_app_list"
 */
void * connect_app_queue_dequeue( int fd )
{
    /****start****/

    /* Is it already initialized? */
    if ( !connect_app_list_initialized ) { return NULL; } /* no */

    /* "connect_app_list" is registered. */
    return (void *) connect_app_list_get(fd);
}

/**
 * @fn void connect_app_queue_release( void * target )
 * @brief  Registration of "connect_app_list" is released.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  target[in] : This registration is released.
 * @return -
 */
void connect_app_queue_release( void * target )
{
    /****start****/

    /* Is it already initialized? */
    if ( !connect_app_list_initialized ) { return; } /* no */

    /* Registration of "connect_app_list" is released. */
    connect_app_list_del((stc_list_head *) target);
    return ;
}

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
int connect_app_queue_all_dequeue( void ** targets, unsigned long * p_targets_num )
{
    unsigned long   targets_num = 0;
    stc_list_head * now         = NULL;
    stc_list_head * tmp         = NULL;

    /****start****/

    /* Is it already initialized? */
    if ( !connect_app_list_initialized ) { return -1; } /* no */

    /* An argument is checked. */
    if ( targets == NULL || p_targets_num == NULL ) { return -1; } /* error */

    /* It's confirmed whether it's registered. */
    targets_num = (*p_targets_num); (*p_targets_num) = 0;
    for_list(&connect_app_list_head, now, tmp)
    {   /* Registered "response_wait_list" is acquired. */
        if ( (*p_targets_num) >= targets_num ) { return -1; }
        targets[(*p_targets_num)++] = (void *) &(container_of(stc_connect_app_list, list, now))->list;
    }
    return 0;
}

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
int connect_app_queue_refer_param( void * target, int * p_fd, int * p_id, int * ccs, unsigned long * p_ccs_num )
{
    unsigned long   ccs_num = 0;
    stc_list_head * now     = NULL;
    stc_list_head * tmp     = NULL;

    /****start****/

    /* Is it already initialized? */
    if ( !connect_app_list_initialized ) { return -1; } /* no */

    /* An argument is checked. */
    if ( target == NULL ) { return -1; } /* error */

    /* Parameters are obtained. ("File descriptor", "ID") */
    if ( p_fd != NULL ) { (*p_fd) = (container_of(stc_connect_app_list, list, target))->fd; }
    if ( p_id != NULL ) { (*p_id) = (container_of(stc_connect_app_list, list, target))->id; }

    /* Parameters are obtained. (Command counter) */
    if ( (ccs != NULL) && (p_ccs_num != NULL) )
    {
        ccs_num = (*p_ccs_num); (*p_ccs_num) = 0;
        for_list(&(container_of(stc_connect_app_list, list, target))->response_wait_list_head, now, tmp)
        {
            if ( (*p_ccs_num) >= ccs_num ) { return -1; }
            response_wait_queue_refer_param(now, NULL, &ccs[(*p_ccs_num)++]);
        }
    }
    return 0;
}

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
int connect_app_queue_attribute( int fd, int * p_attribute, int is_set )
{
    int             ret = -1;
    stc_list_head * now = NULL;
    stc_list_head * tmp = NULL;

    /****start****/

    /* Is it already initialized? */
    if ( !connect_app_list_initialized ) { return -1; } /* no */

    /* An argument is checked. */
    if ( (fd < 0) || (p_attribute == NULL) ) { return -1; } /* error */

    /* It's confirmed whether it's registered. */
    for_list(&connect_app_list_head, now, tmp)
    {   /* Is it registered? */
        if ( (container_of(stc_connect_app_list, list, now))->fd == fd )
        {   /* yes -> Set / Get attribute. */
            stc_connect_app_list * target = container_of(stc_connect_app_list, list, now);
            if ( is_set ) { memcpy(target->attribute, p_attribute, sizeof(target->attribute)); } /* Set attribute. */
            else          { memcpy(p_attribute, target->attribute, sizeof(target->attribute)); } /* Get attribute. */
            ret = 0;
            break;
        }
    }
    return ret;
}

#endif /* C_CONNECT_APP_QUEUE */
/**
 * END OF FILE
 */
