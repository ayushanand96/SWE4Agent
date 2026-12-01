/*
 * usrcmmlib.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_USRCMMLIB
#define H_USRCMMLIB

/**
 * include
 */
#include "usrcmm_format.h"

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @fn void * UsrCmmStart( cbFuncType cbFunc )
 * @brief  User communication start.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * UsrCmmStart( cbFuncType cbFunc );

/**
 * @fn void * UsrCmmStartSecure( cbFuncType cbFunc )
 * @brief  User communication start. (OTA)
 * @date   2018.02.06
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * UsrCmmStartSecure( cbFuncType cbFunc );

/**
 * @fn void * UsrCmmStartSeN( cbFuncType cbFunc )
 * @brief  User communication start. (Sensor)
 * @date   2019.07.11
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * UsrCmmStartSeN( cbFuncType cbFunc );

/**
 * @fn int UsrCmmStop( void * _pUsrCmmCtrl )
 * @brief  User communication stop.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @return It's 0 in case of success.
 */
int UsrCmmStop( void * _pUsrCmmCtrl );

/**
 * @fn int UsrCmmSend( void * _pUsrCmmCtrl, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt, unsigned char priority )
 * @brief  User communication.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @param  pDataFrame[in] : User data frame.
 * @param  length[in] : User data frame length.
 * @param  usrFt[in] :  User data frame type.
 * @param  priority[in] : Priority.
 * @return It's 0 in case of success.
 */
int UsrCmmSend( void * _pUsrCmmCtrl, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt, unsigned char priority );

/**
 * @fn void * UsrCmmRest( void * _pUsrCmmCtrl, unsigned short size )
 * @brief  Get rest.
 * @date   2018.02.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @param  size[in] : Size to use.
 * @return Rest.
 */
void * UsrCmmRest( void * _pUsrCmmCtrl, unsigned short size );
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_USRCMMLIB */
/**
 * END OF FILE
 */
