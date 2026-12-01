/*
 * settings_api.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SETTINGS_API
#define H_SETTINGS_API
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * function
 */
/**
 * @fn void settings_init( void )
 * @brief  Set settings from initialize settings table.
 * @date   2023.06.05
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void settings_init( void );

/**
 * @fn void settings_set_from_file( const char * file_name )
 * @brief  Set settings.
 * @date   2015.10.16
 * @author Kenji Masuda
 * @param  file_name[in] : Setting file name.
 * @return -
 */
void settings_set_from_file( const char * file_name );

/**
 * @fn unsigned long settings_get_from_key( const char * key, unsigned long default_value )
 * @brief  Get settings.
 * @date   2015.10.16
 * @author Kenji Masuda
 * @param  key[in] : Setting key.
 * @param  default_value[in] : Setting value. (Default)
 * @return Setting value.
 */
unsigned long settings_get_from_key( const char * key, unsigned long default_value );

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
int settings_get_from_id( unsigned long id, char * key, unsigned long * p_value );

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* H_SETTINGS_API */
/**
 * END OF FILE
 */
