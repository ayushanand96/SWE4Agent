/*
 * list.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_LIST
#define C_LIST

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

/**
 * function (local)
 */
/**
 * @fn void __list_add( stc_list_head * new, stc_list_head * prev, stc_list_head * next )
 * @brief  A list is connected.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  new[in] : This list is connected.
 * @param  prev[in] : The place where a list is connected.
 * @param  next[in] : The place where a list is connected.
 * @return -
 */
static void __list_add( stc_list_head * new, stc_list_head * prev, stc_list_head * next )
{
    /****start****/

    new->next  = next;
    new->prev  = prev;
    next->prev = new;
    prev->next = new;

    return ;
}

/**
 * function
 */
/**
 * @fn void _list_init( stc_list_head * head )
 * @brief  A list is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return -
 */
void _list_init( stc_list_head * head )
{
    /****start****/

    head->next = head;
    head->prev = head;

    return ;
}

/**
 * @fn void _list_add_tail( stc_list_head * head, stc_list_head * new )
 * @brief  A list is connected.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @param  new[in] : This list is connected.
 * @return -
 */
void _list_add_tail( stc_list_head * head, stc_list_head * new )
{
    /****start****/

    __list_add(new, head->prev, head);

    return ;
}

/**
 * @fn void _list_add_head( stc_list_head * head, stc_list_head * new )
 * @brief  A list is connected.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @param  new[in] : This list is connected.
 * @return -
 */
void _list_add_head( stc_list_head * head, stc_list_head * new )
{
    /****start****/

    __list_add(new, head, head->next);

    return ;
}

/**
 * @fn void _list_add_priority( stc_list_head * head, stc_list_head * new, unsigned long priority )
 * @brief  A list is connected.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @param  new[in] : This list is connected.
 * @param  priority[in] : The order of priority.
 * @return -
 */
void _list_add_priority( stc_list_head * head, stc_list_head * new, unsigned long priority )
{
    stc_list_head * now = NULL;
    stc_list_head * tmp = NULL;

    /****start****/

    (container_of(stc_list_head_priority, list, new))->priority = priority;

    for_list(head, now, tmp)
    {
        if ( (container_of(stc_list_head_priority, list, now))->priority < (container_of(stc_list_head_priority, list, new))->priority )
        {
            _list_add_tail(now, new);
            return ;
        }
    }

    _list_add_tail(head, new);
    return ;
}

/**
 * @fn void _list_del( stc_list_head * del )
 * @brief  A list is removed.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  del[in] : This list is removed.
 * @return -
 */
void _list_del( stc_list_head * del )
{
    /****start****/

    del->next->prev = del->prev;
    del->prev->next = del->next;
    del->next       = NULL;
    del->prev       = NULL;

    return ;
}

/**
 * @fn stc_list_head * _list_get_tail( stc_list_head * head )
 * @brief  The head of the list is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return The head of the list.
 */
stc_list_head * _list_get_tail( stc_list_head * head )
{
    /****start****/

    return (head->prev == head) ? NULL : head->prev;
}

/**
 * @fn stc_list_head * _list_get_head( stc_list_head * head )
 * @brief  Tag end on a list is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return Tag end on a list.
 */
stc_list_head * _list_get_head( stc_list_head * head )
{
    /****start****/

    return (head->next == head) ? NULL : head->next;
}

/**
 * @fn int _list_empty( stc_list_head * head )
 * @brief  Are there no lists?
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return When there are no lists, it's true.
 */
int _list_empty( stc_list_head * head )
{
    /****start****/

    return (head->next == head) ? 1 : 0;
}

#endif /* C_LIST */
/**
 * END OF FILE
 */
