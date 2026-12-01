/*
 * syscmm_analyze.h
 *
 * Copyright (C) 2015 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_ANALYZE
#define H_SYSCMM_ANALYZE

/**
 * include
 */
#include "syscmm_common.h"

/**
 * function
 */
/**
 * @fn int SysCmmAnalyseFrame( SysCmmEvent * pEvent, SysCmmState state, unsigned char ft, unsigned char androidCommandType, const char ** pStringState, const char ** pStringEvent, const char ** pStringFrameType, const char ** pStringAndroidCommandType, int isRecv )
 * @brief  I will convert the transfer frame in the event.
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  pEvent[out] : Event type.
 * @param  state[in] : System state.
 * @param  ft[in] : Frame type.
 * @param  androidCommandType[in] : Android command type.
 * @param  pStringState[out] : System state. (String)
 * @param  pStringEvent[out] : Event type. (String)
 * @param  pStringFrameType[out] : Frame type. (String)
 * @param  pStringAndroidCommandType[out] : Android command type. (String)
 * @param  isRecv[in] : This is true in the case of the received frame.
 * @return It is a true case of supposed events.
 */
/*----------------------------------------------------------*/
int SysCmmAnalyseFrame( SysCmmEvent * pEvent, SysCmmState state, unsigned char ft, unsigned char androidCommandType, const char ** pStringState, const char ** pStringEvent, const char ** pStringFrameType, const char ** pStringAndroidCommandType, int isRecv );
/*----------------------------------------------------------*/
#define SysCmmAnalyseRecvFrame( _pEvent, _state, _ft, _androidCommandType, _pStringState, _pStringEvent, _pStringFrameType, _pStringAndroidCommandType ) \
SysCmmAnalyseFrame((SysCmmEvent *) (_pEvent), (_state), (_ft), (_androidCommandType), (_pStringState), (_pStringEvent), (_pStringFrameType), (_pStringAndroidCommandType), 1)
/*----------------------------------------------------------*/
#define SysCmmAnalyseSendFrame( _pEvent, _state, _ft, _androidCommandType, _pStringState, _pStringEvent, _pStringFrameType, _pStringAndroidCommandType ) \
SysCmmAnalyseFrame((SysCmmEvent *) (_pEvent), (_state), (_ft), (_androidCommandType), (_pStringState), (_pStringEvent), (_pStringFrameType), (_pStringAndroidCommandType), 0)
/*----------------------------------------------------------*/
#define SysCmmFrameToRecvEvent( _pEvent, _ft, _androidCommandType ) \
SysCmmAnalyseRecvFrame((SysCmmEvent *) (_pEvent), (SysCmmState) 0/* SysCmmState neglect */, (_ft), (_androidCommandType), NULL, NULL, NULL, NULL)
/*----------------------------------------------------------*/
#define SysCmmFrameToSendEvent( _pEvent, _ft, _androidCommandType ) \
SysCmmAnalyseSendFrame((SysCmmEvent *) (_pEvent), (SysCmmState) 0/* SysCmmState neglect */, (_ft), (_androidCommandType), NULL, NULL, NULL, NULL)
/*----------------------------------------------------------*/
#define SysCmmFrameJudgSuccessfulRecvEvent( _ft, _androidCommandType ) \
SysCmmAnalyseRecvFrame(NULL, (SysCmmState) 0/* SysCmmState neglect */, (_ft), (_androidCommandType), NULL, NULL, NULL, NULL)
/*----------------------------------------------------------*/
#define SysCmmFrameJudgSuccessfulSendEvent( _ft, _androidCommandType ) \
SysCmmAnalyseSendFrame(NULL, (SysCmmState) 0/* SysCmmState neglect */, (_ft), (_androidCommandType), NULL, NULL, NULL, NULL)
/*----------------------------------------------------------*/
#define SysCmmStateToString( _state )                                                                                                             \
({                                                                                                                                                \
    const char * stringState = "Not be parsed";                                                                                                   \
    SysCmmAnalyseSendFrame(NULL, (SysCmmState) (_state), 0/* SysCmmFrame neglect */, 0/* SysCmmFrame neglect */, &stringState, NULL, NULL, NULL); \
    stringState;                                                                                                                                  \
})
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmJudgACK( unsigned char ft )
 * @brief  Is it ACK?
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  ft[in] : Frame type.
 * @return It is a true case of "ACK".
 */
int SysCmmJudgACK( unsigned char ft );

/**
 * @fn int SysCmmSendAck( unsigned short cc )
 * @brief  Send the "ACK".
 * @date   2015.05.11
 * @author Kenji Masuda
 * @param  cc[in] : Command counter.
 * @return It's 0 in case of success.
 */
int SysCmmSendAck( unsigned short cc );

/**
 * @fn const char * SysCmmEventToString( SysCmmEvent event )
 * @brief  Convert event to a string.
 * @date   2015.05.20
 * @author Kenji Masuda
 * @param  event[in] : Event type.
 * @return Event type. (String)
 */
const char * SysCmmEventToString( SysCmmEvent event );

/**
 * @fn void SysCmmSendIntervalWait( unsigned char ft, unsigned char androidCommandType )
 * @brief  Wait for the specified time. (Before sending.)
 * @date   2015.10.26
 * @author Kenji Masuda
 * @param  ft[in] : Frame type.
 * @param  androidCommandType[in] : Android command type.
 * @return -
 */
void SysCmmSendIntervalWait( unsigned char ft, unsigned char androidCommandType );

/**
 * @fn int SysCmmJudgSendRetryFailureToAbort( unsigned char ft, unsigned char androidCommandType )
 * @brief  To stop the KeepAlive when retry failed?
 * @date   2015.10.29
 * @author Kenji Masuda
 * @param  ft[in] : Frame type.
 * @param  androidCommandType[in] : Android command type.
 * @return -
 */
int SysCmmJudgSendRetryFailureToAbort( unsigned char ft, unsigned char androidCommandType );

#endif /* H_SYSCMM_ANALYZE */
/**
 * END OF FILE
 */
