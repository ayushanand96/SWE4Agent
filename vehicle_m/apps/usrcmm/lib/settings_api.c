/*
 * settings_api.c
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SETTINGS_API
#define C_SETTINGS_API

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "config.h"
#include "debug.h"
#include "settings_api.h"

/**
 * @brief Exclusive control is performed between threads.
 */
#ifdef CONFIG_ENABLE_SETTINGS_LOCK
static pthread_mutex_t pthread_lock = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() ((pthread_mutex_lock(&pthread_lock) != 0) ? (print_error_information("lock (settings) error!", -1),-1) : 0)
#define UNLOCK() ((pthread_mutex_unlock(&pthread_lock) != 0) ? (print_error_information("unlock (settings) error!", -1),-1) : 0)
#else /* CONFIG_ENABLE_SETTINGS_LOCK */
#define LOCK() 0
#define UNLOCK() 0
#endif /* CONFIG_ENABLE_SETTINGS_LOCK */

/**
 * function
 */
/**
 * @fn void settings_set( const char * key, unsigned long value )
 * @brief  Set settings.
 * @date   2015.10.16
 * @author Kenji Masuda
 * @param  key[in] : Setting key.
 * @param  value[in] : Setting value.
 * @return -
 */
/*-------------------------------------*/
#define SETTINGS_FILE_ONE_LINE_MAX_LEN (256)
#define SETTINGS_NUM CONFIG_SETTINGS_NUM
#define SETTING_KEY_MAX_LEN CONFIG_SETTING_KEY_MAX_LEN
/*-------------------------------------*/
typedef struct _stc_settings_tbl
{
    char          key[SETTING_KEY_MAX_LEN];
    unsigned long value;
    int           is_use;
} stc_settings_tbl;
/*-------------------------------------*/
static stc_settings_tbl settings_tbl[SETTINGS_NUM];
/*-------------------------------------*/
static void settings_set( const char * key, unsigned long value )
{
    unsigned long i = 0;

    /****start****/

    /* An argument is checked. */
    if ( key == NULL ) { return; } /* error */

    if ( LOCK() == -1 ) { return; } /* ## LOCK ## */

    /* Search Settings. */
    for ( i = 0; i < SETTINGS_NUM; i++ ) /* This is unsigned. */
    {   /* I found it? */
        if ( (_Bool)settings_tbl[i].is_use && !strcmp(settings_tbl[i].key, key) )
        {   /* I found it. -> Set settings. */
            settings_tbl[i].value = value;
            break;
        }
    }

   /* I found it? */
    if ( i >= SETTINGS_NUM ) /* This is unsigned. */
    {   /* no -> Search Settings. */
        for ( i = 0; i < SETTINGS_NUM; i++ ) /* This is unsigned. */
        {   /* Already used? */
            if ( !(_Bool)settings_tbl[i].is_use )
            {   /* yes -> Add settings. */
                memset(settings_tbl[i].key, 0x00, sizeof(settings_tbl[i].key));
                strncpy(settings_tbl[i].key, key, sizeof(settings_tbl[i].key) - 1); /* This is unsigned. */
                settings_tbl[i].value  = value;
                settings_tbl[i].is_use = 1;
                break;
            }
        }
    }

    UNLOCK(); /* ## UNLOCK ## */
    return;
}
/*-------------------------------------*/

/**
 * @fn void settings_init( void )
 * @brief  Set settings from initialize settings table.
 * @date   2023.06.05
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void settings_init( void )
{
#include "init_settings_tbl.h"
#ifdef H_INIT_SETTINGS_TBL
    size_t i = ((size_t) 0);

    /****start****/

    for ( ; i < INIT_SETTINGS_TBL_NUM; i++ )
    {   /* success -> Update settings. */
        settings_set(init_settings_tbl[i].key, init_settings_tbl[i].value);
    }
#endif /* H_INIT_SETTINGS_TBL */
    return;
}

/**
 * @fn void settings_set_from_file( const char * file_name )
 * @brief  Set settings.
 * @date   2015.10.16
 * @author Kenji Masuda
 * @param  file_name[in] : Setting file name.
 * @return -
 */
/*-------------------------------------*/
#define REMOVE_CR_LF_FROM_STRING(_string)                                                                                                                     \
{                                                                                                                                                             \
    ssize_t i = 0;                                                                                                                                            \
    for ( i = (ssize_t) strlen((_string)); (i >= 0) && ((_string)[i] == '\n' || (_string)[i] == '\r' || (_string)[i] == '\0'); i-- ) { (_string)[i] = '\0'; } \
}
/*-------------------------------------*/
void settings_set_from_file( const char * file_name )
{
    FILE *        fp           = NULL;
    char *        key          = NULL;
    char *        value_string = NULL;
    unsigned long value        = 0;
    char          buf[SETTINGS_FILE_ONE_LINE_MAX_LEN];

    /****start****/

    /* An argument is checked. */
    if ( file_name == NULL ) { return; } /* error */

    /* File is opened. */
    if ( (fp = fopen(file_name, "rb")) )
    {   /* It reads one line at a time. */
        while ( fgets(buf, sizeof(buf), fp) )
        {   /* One line is analyzed. -> A newline character is disregarded. */
            REMOVE_CR_LF_FROM_STRING(buf);

            /* Get update parameters. */
            if ( ((key = strtok(buf, ",")) != NULL) && ((value_string = strtok(NULL, ",")) != NULL) )
            {   /* success -> Update settings. */
                value = (unsigned long) strtoul(value_string, NULL, 0);
                settings_set((const char *) key, value);
            }
        }

        /* File is closed. */
        fclose(fp);
    }
    return;
}
/*-------------------------------------*/

/**
 * @fn unsigned long settings_get_from_key( const char * key, unsigned long default_value )
 * @brief  Get settings.
 * @date   2015.10.16
 * @author Kenji Masuda
 * @param  key[in] : Setting key.
 * @param  default_value[in] : Setting value. (Default)
 * @return Setting value.
 */
unsigned long settings_get_from_key( const char * key, unsigned long default_value )
{
    unsigned long value = default_value;
    unsigned long i     = 0;

    /****start****/

    /* An argument is checked. */
    if ( key == NULL ) { return value; } /* error */

    if ( LOCK() == -1 ) { return value; } /* ## LOCK ## */

    /* Search Settings. */
    for ( i = 0; i < SETTINGS_NUM; i++ ) /* This is unsigned. */
    {   /* Already used? */
        if ( (_Bool)settings_tbl[i].is_use )
        {   /* yes -> I found it? */
            if ( !strcmp(settings_tbl[i].key, key) )
            {   /* I found it. -> Get settings. */
                value = settings_tbl[i].value;
                break;
            }
        }
        else { break; } /* Search completed. (not found!) */
    }

    UNLOCK(); /* ## UNLOCK ## */
    return value;
}

/**
 * @fn int settings_get_from_id( unsigned long id, char * key, unsigned long * p_value )
 * @brief  Get settings.
 * @date   2015.10.16
 * @author Kenji Masuda
 * @param  id[in] : Setting ID.
 * @param  key[out] : Setting key.
 * @param  p_value[out] : Setting value. (Default)
 * @return  0 : Success
 * @return -1 : Error
 */
int settings_get_from_id( unsigned long id, char * key, unsigned long * p_value )
{
    int ret = -1;

    /****start****/

    /* An argument is checked. */
    if ( id >= SETTINGS_NUM || (key == NULL) || (p_value == NULL) ) { return -1; } /* error */ /* This is unsigned. */

    if ( LOCK() == -1 ) { return -1; } /* ## LOCK ## */

    /* Already used? */
    if ( (_Bool)settings_tbl[id].is_use )
    {   /* yes -> success */
        strcpy(key, settings_tbl[id].key);
        (*p_value) = settings_tbl[id].value;
        ret = 0;
    }

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SETTINGS_API */
/**
 * END OF FILE
 */
