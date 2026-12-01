/*
 * list.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_LIST
#define H_LIST

/**
 * macro
 */
/**
 * @brief Macro for list references.
 */
#define for_list(_head, _now, _tmp)                                                                \
for(                                                                                               \
    (_now) = ((stc_list_head *)_head)->next;                                                       \
    (_tmp) = ((stc_list_head *)_now)->next, (((stc_list_head* )_now) != ((stc_list_head *)_head)); \
    (_now) = ((stc_list_head *)_tmp)                                                               \
)

/**
 * @brief Macro for list references.
 */
#define container_of(_type, _member, _now) (_type *)((unsigned long)(_now)-(unsigned long)(&(((_type *)(0))->_member)))

/**
 * struct
 */
/**
 * @brief Structure for list management.
 */
typedef struct _stc_list_head stc_list_head;
struct _stc_list_head
{
    stc_list_head * next;
    stc_list_head * prev;
    int             debug_id;
};

/**
 * @brief Structure for list management. (Priority giving)
 */
typedef struct _stc_list_head_priority
{
    stc_list_head list;
    unsigned long priority;
} stc_list_head_priority;

/**
 * function
 */
/**
 * @fn void list_init( stc_list_head * head )
 * @brief  A list is initialized.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return -
 */
/*-------------------------------------*/
void _list_init( stc_list_head * head );
/*-------------------------------------*/
#define list_init(_head, _debug_id) ((((stc_list_head *)(_head))->debug_id=(_debug_id)),_list_init((stc_list_head *)(_head)))
/*-------------------------------------*/

/**
 * @fn void list_add_tail( stc_list_head * head, stc_list_head * new )
 * @brief  A list is connected.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @param  new[in] : This list is connected.
 * @return -
 */
/*-------------------------------------*/
void _list_add_tail( stc_list_head * head, stc_list_head * new );
/*-------------------------------------*/
#define list_add_tail(_head, _new) _list_add_tail((stc_list_head* )(_head), (stc_list_head *)(_new))
/*-------------------------------------*/

/**
 * @fn void list_add_head( stc_list_head * head, stc_list_head * new )
 * @brief  A list is connected.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @param  new[in] : This list is connected.
 * @return -
 */
/*-------------------------------------*/
void _list_add_head( stc_list_head * head, stc_list_head * new );
/*-------------------------------------*/
#define list_add_head(_head, _new) _list_add_head((stc_list_head* )(_head), (stc_list_head *)(_new))
/*-------------------------------------*/

/**
 * @fn void list_add_priority( stc_list_head * head, stc_list_head * new, unsigned long priority )
 * @brief  A list is connected.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @param  new[in] : This list is connected.
 * @param  priority[in] : The order of priority.
 * @return -
 */
/*-------------------------------------*/
void _list_add_priority( stc_list_head * head, stc_list_head * new, unsigned long priority );
/*-------------------------------------*/
#define list_add_priority(_head, _new, _priority) _list_add_priority((stc_list_head* )(_head), (stc_list_head *)(_new), (_priority))
/*-------------------------------------*/

/**
 * @fn void list_del( stc_list_head * del )
 * @brief  A list is removed.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  del[in] : This list is removed.
 * @return -
 */
/*-------------------------------------*/
void _list_del( stc_list_head * del );
/*-------------------------------------*/
#define list_del(_del) (_list_del((stc_list_head *)(_del)),_list_init((stc_list_head *)(_del)))
/*-------------------------------------*/

/**
 * @fn stc_list_head * list_get_tail( stc_list_head * head )
 * @brief  The head of the list is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return The head of the list.
 */
/*-------------------------------------*/
stc_list_head * _list_get_tail( stc_list_head * head );
/*-------------------------------------*/
#define list_get_tail(_head) ((void *)_list_get_tail((stc_list_head *)(_head)))
/*-------------------------------------*/

/**
 * @fn stc_list_head * list_get_head( stc_list_head * head )
 * @brief  Tag end on a list is acquired.
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return Tag end on a list.
 */
/*-------------------------------------*/
stc_list_head * _list_get_head( stc_list_head * head );
/*-------------------------------------*/
#define list_get_head(_head) ((void *)_list_get_head((stc_list_head *)(_head)))
/*-------------------------------------*/
static void * list_get_head_and_del( stc_list_head * head )
{
    stc_list_head * target = list_get_head(head);

    /****start****/

    if ( target != NULL ) { list_del(target); }
    return target;
}
/*-------------------------------------*/

/**
 * @fn int list_empty( stc_list_head * head )
 * @brief  Are there no lists?
 * @date   2015.04.13
 * @author Kenji Masuda
 * @param  head[in] : The head of the list.
 * @return When there are no lists, it's true.
 */
/*-------------------------------------*/
int _list_empty( stc_list_head * head );
/*-------------------------------------*/
#define list_empty(head) _list_empty((stc_list_head *)(head))
/*-------------------------------------*/

#endif /* H_LIST */
/**
 * END OF FILE
 */
