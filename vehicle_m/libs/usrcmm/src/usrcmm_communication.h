/*
 * usrcmm_communication.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_USRCMM_COMMUNICATION
#define H_USRCMM_COMMUNICATION

/**
 * function
 */
#if 0 /* 0 : unused */
/**
 * @fn void * _UsrCmmStart( void * cbFunc )
 * @brief  User communication start. (Normal)
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * _UsrCmmStart( void * cbFunc );

/**
 * @fn void * _UsrCmmStartSecure( void * cbFunc )
 * @brief  User communication start. (OTA)
 * @date   2018.02.06
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * _UsrCmmStartSecure( void * cbFunc );

/**
 * @fn void * _UsrCmmStartSeN( void * cbFunc )
 * @brief  User communication start. (Sensor)
 * @date   2019.07.11
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @return User communication control information.
 */
void * _UsrCmmStartSeN( void * cbFunc );

#endif /* 0 : unused */
/**
 * @fn void * _UsrCmmStart2( void * cbFunc, void * pExt, int socketPathKind )
 * @brief  User communication start.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @param  pExt[in] : Extra data.
 * @param  socketPathKind[in] : Socket path kind.
 * @return User communication control information.
 */
void * _UsrCmmStart2( void * cbFunc, void * pExt, int socketPathKind );

/**
 * @fn int _UsrCmmStop( void * _pUsrCmmCtrl )
 * @brief  User communication stop.
 * @date   2017.11.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @return It's 0 in case of success.
 */
int _UsrCmmStop( void * _pUsrCmmCtrl );

/**
 * @fn int _UsrCmmSend( void * _pUsrCmmCtrl, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt, unsigned char priority )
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
int _UsrCmmSend( void * _pUsrCmmCtrl, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt, unsigned char priority );

#if 0 /* 0 : unused */
/**
 * @fn void * _UsrCmmRest( void * _pUsrCmmCtrl, unsigned short size )
 * @brief  Get rest.
 * @date   2018.02.02
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @param  size[in] : Size to use.
 * @return Rest.
 */
void * _UsrCmmRest( void * _pUsrCmmCtrl, unsigned short size );

#endif /* 0 : unused */
/**
 * @fn void * _UsrCmmExt( void * _pUsrCmmCtrl )
 * @brief  Get extra data.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  _pUsrCmmCtrl[in] : User communication control information.
 * @return Extra data.
 */
void * _UsrCmmExt( void * _pUsrCmmCtrl );

#endif /* C_USRCMM_COMMUNICATION */
/**
 * END OF FILE
 */
