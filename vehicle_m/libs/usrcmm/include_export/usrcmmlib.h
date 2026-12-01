/*
 * usrcmmlib.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_USRCMMLIB
#define H_USRCMMLIB

/**
 * typedef
 */
/**
 * @brief Type of callback function.
 */
typedef void (* cbFuncType) (void *, unsigned int, unsigned int, unsigned int, unsigned char *, unsigned int);

/**
 * function
 */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @fn void * UsrCmmStartSelectSocketPathKind( cbFuncType cbFunc, int socketPathKind )
 * @brief  Start communication.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @param  socketPathKind[in] : Socket path kind.
 * @return User communication control information.
 */
void * UsrCmmStartSelectSocketPathKind( cbFuncType cbFunc, int socketPathKind );
/* -+-+-+- */
#define UsrCmmStart(a) UsrCmmStartSelectSocketPathKind((a), 0)
/* -+-+-+- */
#define UsrCmmStartCan(a) UsrCmmStartSelectSocketPathKind((a), 2) /* # Note : In case CAN, Socket path kind is for sensor. */
/* -+-+-+- */

/**
 * @fn int UsrCmmStop( void * p )
 * @brief  Stop communication.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @return It's 0 in case of success.
 */
int UsrCmmStop( void * p );

/**
 * @fn int UsrCmmSend( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
 * @brief  Send to VIP.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opcExt[in] : Extend ope code.
 * @param  pData[in] : Data.
 * @param  length[in] : Data length.
 * @return It's 0 in case of success.
 */
int UsrCmmSend( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length );
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* H_USRCMMLIB */
/**
 * END OF FILE
 */
