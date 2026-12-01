/*
 * adb_port_ctrl.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_ADB_PORT_CTRL
#define H_ADB_PORT_CTRL

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @fn void adb_port_ctrl_recovery( void )
 * @brief  ADB port control recovery. (Be sure to lock when you call!)
 * @date   2017.02.20
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void adb_port_ctrl_recovery( void );

/**
 * @fn void adb_port_ctrl_disconnect( void )
 * @brief  ADB port control disconnect. (Be sure to lock when you call!)
 * @date   2017.02.20
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
void adb_port_ctrl_disconnect( void );
#ifdef __cplusplus
}
#endif

#endif /* H_ADB_PORT_CTRL */
/**
 * END OF FILE
 */
