/*
 * accc_interface.h
 *
 * Copyright(c) 2015 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_ACCC_INTERFACE
#define H_ACCC_INTERFACE

/**
 * enum
 */
/**
 * @brief Group ID.
 */
/*----------------------------------------------------------*/
typedef enum _e_accc_group_id
{
    ACCC_GROUP_ID_S602A_STAT = 0,
    ACCC_GROUP_ID_S602A_PWR,
    ACCC_GROUP_ID_ACC,
    ACCC_GROUP_ID_CRANKING,
    ACCC_GROUP_ID_INPUT_ACC_ON_STAT,
    ACCC_GROUP_ID_INPUT_CRANKING,
    ACCC_GROUP_ID_INPUT_S602A_WAKE_UP,
    ACCC_GROUP_ID_NUM,
} e_accc_group_id;
/*----------------------------------------------------------*/
#define accc_group_id_string(_id)                                                     \
({                                                                                    \
    const char * __string = "UNKNOWN";                                                \
    switch ( (_id) )                                                                  \
    {                                                                                 \
    case ACCC_GROUP_ID_S602A_STAT :          __string = "S602A_STAT";          break; \
    case ACCC_GROUP_ID_S602A_PWR :           __string = "S602A_PWR";           break; \
    case ACCC_GROUP_ID_ACC :                 __string = "ACC";                 break; \
    case ACCC_GROUP_ID_CRANKING :            __string = "CRANKING";            break; \
    case ACCC_GROUP_ID_INPUT_ACC_ON_STAT :   __string = "INPUT_ACC_ON_STAT";   break; \
    case ACCC_GROUP_ID_INPUT_CRANKING :      __string = "INPUT_CRANKING";      break; \
    case ACCC_GROUP_ID_INPUT_S602A_WAKE_UP : __string = "INPUT_S602A_WAKE_UP"; break; \
    default :                                                                         \
        break;                                                                        \
    }                                                                                 \
    (__string);                                                                       \
})
/*----------------------------------------------------------*/
#define cnv_group_id_string(_id) accc_group_id_string((_id))
/*----------------------------------------------------------*/

/**
 * @brief Event type.
 */
/*----------------------------------------------------------*/
typedef enum _e_accc_event_type
{
    ACCC_EVENT_TYPE_NOP = 0,
    ACCC_EVENT_TYPE_WAKE_UP,
    ACCC_EVENT_TYPE_ACC_ON_STAT,
    ACCC_EVENT_TYPE_CRANKING,
    ACCC_EVENT_TYPE_OVER_CURRENT, /* Over-current */
    ACCC_EVENT_TYPE_NUM,
} e_accc_event_type;
/*----------------------------------------------------------*/
#define accc_event_type_string(_type)                                     \
({                                                                        \
    const char * __string = "UNKNOWN";                                    \
    switch ( (_type) )                                                    \
    {                                                                     \
    case ACCC_EVENT_TYPE_NOP :          __string = "NOP";          break; \
    case ACCC_EVENT_TYPE_WAKE_UP :      __string = "WAKE_UP";      break; \
    case ACCC_EVENT_TYPE_ACC_ON_STAT :  __string = "ACC_ON_STAT";  break; \
    case ACCC_EVENT_TYPE_CRANKING :     __string = "CRANKING";     break; \
    case ACCC_EVENT_TYPE_OVER_CURRENT : __string = "OVER_CURRENT"; break; \
    default :                                                             \
        break;                                                            \
    }                                                                     \
    (__string);                                                           \
})
/*----------------------------------------------------------*/
#define cnv_event_type_string(_type) accc_event_type_string((_type))
/*----------------------------------------------------------*/

/**
 * @brief Request type.
 */
/*----------------------------------------------------------*/
typedef enum _e_accc_request_type
{
    ACCC_REQUEST_TYPE_SET_GROUP = 0,
    ACCC_REQUEST_TYPE_GET_GROUP,
    ACCC_REQUEST_TYPE_SET_GPIO,
    ACCC_REQUEST_TYPE_GET_GPIO,
    ACCC_REQUEST_TYPE_SHOW,
    ACCC_REQUEST_TYPE_SEND_KERNEL,
    ACCC_REQUEST_TYPE_SEND_USER,
    ACCC_REQUEST_TYPE_WAKE_UP_KERNEL,
    ACCC_REQUEST_TYPE_WAKE_UP_USER,
    ACCC_REQUEST_TYPE_NUM,
} e_accc_request_type;
/*----------------------------------------------------------*/
#define accc_request_type_string(_type)                                         \
({                                                                              \
    const char * __string = "UNKNOWN";                                          \
    switch ( (_type) )                                                          \
    {                                                                           \
    case ACCC_REQUEST_TYPE_SET_GROUP :      __string = "SET_GROUP";      break; \
    case ACCC_REQUEST_TYPE_GET_GROUP :      __string = "GET_GROUP";      break; \
    case ACCC_REQUEST_TYPE_SET_GPIO :       __string = "SET_GPIO";       break; \
    case ACCC_REQUEST_TYPE_GET_GPIO :       __string = "GET_GPIO";       break; \
    case ACCC_REQUEST_TYPE_SEND_KERNEL :    __string = "SEND_KERNEL";    break; \
    case ACCC_REQUEST_TYPE_SEND_USER :      __string = "SEND_USER";      break; \
    case ACCC_REQUEST_TYPE_WAKE_UP_KERNEL : __string = "WAKE_UP_KERNEL"; break; \
    case ACCC_REQUEST_TYPE_WAKE_UP_USER :   __string = "WAKE_UP_USER";   break; \
    default :                                                                   \
        break;                                                                  \
    }                                                                           \
    (__string);                                                                 \
})
/*----------------------------------------------------------*/
#define cnv_request_type_string(_type) accc_request_type_string((_type))
/*----------------------------------------------------------*/

/**
 * struct
 */
/**
 * @brief Structure for the event "ACCC_EVENT_TYPE_NOP".
 */
typedef struct _stc_accc_event_nop
{
    unsigned char padding; /* Data is unnecessary. */
} stc_accc_event_nop;

/**
 * @brief Structure for the event "ACCC_EVENT_TYPE_WAKE_UP".
 */
typedef struct _stc_accc_event_wake_up
{
    unsigned char padding; /* Data is unnecessary. */
} stc_accc_event_wake_up;

/**
 * @brief Structure for the event "ACCC_EVENT_TYPE_ACC_ON_STAT".
 */
typedef struct _stc_accc_event_acc_on_stat
{
    unsigned char padding; /* Data is unnecessary. */
} stc_accc_event_acc_on_stat;

/**
 * @brief Structure for the event "ACCC_EVENT_TYPE_CRANKING".
 */
typedef struct _stc_accc_event_cranking
{
    unsigned char padding; /* Data is unnecessary. */
} stc_accc_event_cranking;

/**
 * @brief Structure for the event.
 */
typedef struct _stc_accc_event
{
    e_accc_event_type type; /* Event type. */
    union
    {
        stc_accc_event_nop         data_nop;         /* Use it if the event type is "ACCC_EVENT_TYPE_NOP". */
        stc_accc_event_wake_up     data_wake_up;     /* Use it if the event type is "ACCC_EVENT_TYPE_WAKE_UP". */
        stc_accc_event_acc_on_stat data_acc_on_stat; /* Use it if the event type is "ACCC_EVENT_TYPE_ACC_ON_STAT". */
        stc_accc_event_cranking    data_cranking;    /* Use it if the event type is "ACCC_EVENT_TYPE_CRANKING". */
    };
} stc_accc_event;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_SET_GROUP".
 */
typedef struct _stc_accc_request_set_group
{
    e_accc_group_id id;
    unsigned char   on;
} stc_accc_request_set_group;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_GET_GROUP".
 */
typedef struct _stc_accc_request_get_group
{
    e_accc_group_id id;
    unsigned char   on; /* Results are stored here. */
} stc_accc_request_get_group;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_SET_GPIO".
 */
typedef struct _stc_accc_request_set_gpio
{
    unsigned      gpio;
    unsigned char on;
} stc_accc_request_set_gpio;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_GET_GPIO".
 */
typedef struct _stc_accc_request_get_gpio
{
    unsigned      gpio;
    unsigned char on; /* Results are stored here. */
} stc_accc_request_get_gpio;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_SHOW".
 */
typedef struct _stc_accc_request_show
{
    unsigned char padding; /* Data is unnecessary. */
} stc_accc_request_show;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_SEND_KERNEL".
 */
typedef struct _stc_accc_request_send_kernel
{
    stc_accc_event event;
} stc_accc_request_send_kernel;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_SEND_USER".
 */
typedef struct _stc_accc_request_send_user
{
    stc_accc_event event;
} stc_accc_request_send_user;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_WAKE_UP_KERNEL".
 */
typedef struct _stc_accc_request_wake_up_kernel
{
    unsigned char padding; /* Data is unnecessary. */
} stc_accc_request_wake_up_kernel;

/**
 * @brief Structure for the request "ACCC_REQUEST_TYPE_WAKE_UP_USER".
 */
typedef struct _stc_accc_request_wake_up_user
{
    unsigned char padding; /* Data is unnecessary. */
} stc_accc_request_wake_up_user;

/**
 * @brief Structure for the request.
 */
typedef struct _stc_accc_request
{
    e_accc_request_type type; /* Request type. */
    union
    {
        stc_accc_request_set_group      data_set_group;      /* Use it if the request type is "ACCC_REQUEST_TYPE_SET_GROUP". */
        stc_accc_request_get_group      data_get_group;      /* Use it if the request type is "ACCC_REQUEST_TYPE_GET_GROUP". */
        stc_accc_request_set_gpio       data_set_gpio;       /* Use it if the request type is "ACCC_REQUEST_TYPE_SET_GPIO". */
        stc_accc_request_get_gpio       data_get_gpio;       /* Use it if the request type is "ACCC_REQUEST_TYPE_GET_GPIO". */
        stc_accc_request_show           data_show;           /* Use it if the request type is "ACCC_REQUEST_TYPE_SHOW". */
        stc_accc_request_send_kernel    data_send_kernel;    /* Use it if the request type is "ACCC_REQUEST_TYPE_SEND_KERNEL". */
        stc_accc_request_send_user      data_send_user;      /* Use it if the request type is "ACCC_REQUEST_TYPE_SEND_USER". */
        stc_accc_request_wake_up_kernel data_wake_up_kernel; /* Use it if the request type is "ACCC_REQUEST_TYPE_WAKE_UP_KERNEL". */
        stc_accc_request_wake_up_user   data_wake_up_user;   /* Use it if the request type is "ACCC_REQUEST_TYPE_WAKE_UP_USER". */
    };
} stc_accc_request;

#endif /* H_ACCC_INTERFACE */
/**
 * END OF FILE
 */
