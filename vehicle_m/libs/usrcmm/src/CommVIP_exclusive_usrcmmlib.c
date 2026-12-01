/*
 * CommVIP_exclusive_usrcmmlib.c
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_COMMVIP_EXCLUSIVE_USRCMMLIB
#define C_COMMVIP_EXCLUSIVE_USRCMMLIB

/**
 * include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/usrcmm_format.h"

#include "usrcmm_communication.h"
#include "syscmm_pseudo_data_frame_format.h"

/**
 * typedef
 */
/**
 * @brief Type of callback function.
 */
typedef void (* cbFuncType_CommVIP) (void *, unsigned int, unsigned int, unsigned int, unsigned char *, unsigned int);

/**
 * struct
 */
/**
 * @brief Structure for pseudo data frame controller.
 */
typedef struct _PseudoDataFrameCtrl
{
    cbFuncType_CommVIP cbFunc_CommVIP;
/* ## Please change here when editing pseudo data frame type. */
    PseudoDataFrame_CommVIPLong pseudoDataFrame_CommVIPLong_Tmp[4]; /* Pseudo data frame (CommVIP-Long) temporary. */
} PseudoDataFrameCtrl;

/**
 * function
 */
/**
 * @fn int HandlePseudoDataFrame_CommVIP( void * p, const PseudoDataFrame * pPseudoDataFrame )
 * @brief  Handling pseudo data frame (CommVIP).
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  pPseudoDataFrame[in] : Pseudo data frame (CommVIP).
 * @return It's 0 in case of success.
 */
static
int HandlePseudoDataFrame_CommVIP( void * p, const PseudoDataFrame * pPseudoDataFrame )
{
    unsigned int  category                                          = 0; /* Category. */
    unsigned int  opc                                               = 0; /* Ope code. */
    unsigned int  opcExt                                            = 0; /* Extend ope code. */
    unsigned int  length                                            = 0; /* Data length. */
    unsigned char data[sizeof(pPseudoDataFrame->body_CommVIP.data)] = ""; /* Data. */

    PseudoDataFrameCtrl * pPseudoDataFrameCtrl = _UsrCmmExt(p); /* Pseudo data frame controller. */

    /****start****/

    /* Analysis pseudo data frame (CommVIP). */
    if ( !(_Bool)AnalysisPseudoDataFrame_CommVIP(pPseudoDataFrame
            , category, opc, opcExt, length, data, sizeof(data))
    )
    {   /* Success. -> Callback. */
        if ( (pPseudoDataFrameCtrl != NULL)
            && (pPseudoDataFrameCtrl->cbFunc_CommVIP != NULL)
        )
        {
            pPseudoDataFrameCtrl->cbFunc_CommVIP(p, category, opc, opcExt, data, length);
        }
        return 0;
    }
    return -1;
}

/**
 * @fn int HandlePseudoDataFrame_CommVIPLong( void * p, const PseudoDataFrame_CommVIPLong * pPseudoDataFrame )
 * @brief  Handling pseudo data frame (CommVIP-Long).
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  pPseudoDataFrame[in] : Pseudo data frame (CommVIP-Long).
 * @return It's 0 in case of success.
 */
static
int HandlePseudoDataFrame_CommVIPLong( void * p, const PseudoDataFrame_CommVIPLong * pPseudoDataFrame )
{
    unsigned int  category                                        = 0; /* Category. */
    unsigned int  opc                                             = 0; /* Ope code. */
    unsigned int  opcExt                                          = 0; /* Extend ope code. */
    unsigned int  length                                          = 0; /* Data length. */
    unsigned char data[PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX] = ""; /* Data. */

    PseudoDataFrameCtrl * pPseudoDataFrameCtrl = _UsrCmmExt(p); /* Pseudo data frame controller. */

    /****start****/

    /* Analysis pseudo data frame (CommVIP-Long). */
    if ( !(_Bool)AnalysisPseudoDataFrame_CommVIPLong(pPseudoDataFrame
            , category, opc, opcExt, length, data, sizeof(data))
    )
    {   /* Success. -> Callback. */
        if ( (pPseudoDataFrameCtrl != NULL)
            && (pPseudoDataFrameCtrl->cbFunc_CommVIP != NULL)
        )
        {
            pPseudoDataFrameCtrl->cbFunc_CommVIP(p, category, opc, opcExt, data, length);
        }
        return 0;
    }
    return -1;
}

/**
 * @fn int HandlePseudoDataFrame_CommVIPLong_Part( void * p, const PseudoDataFrame * pPseudoDataFrame )
 * @brief  Handling pseudo data frame (CommVIP-Long-Part).
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  pPseudoDataFrame[in] : Pseudo data frame (CommVIP-Long-Part).
 * @return It's 0 in case of success.
 */
static
int HandlePseudoDataFrame_CommVIPLong_Part( void * p, const PseudoDataFrame * pPseudoDataFrame )
{
    PseudoDataFrameCtrl * pPseudoDataFrameCtrl = _UsrCmmExt(p); /* Pseudo data frame controller. */

    PseudoDataFrame_CommVIPLong * pPseudoDataFrame_CommVIPLong = NULL; /* Pseudo data frame (CommVIP-Long). */

    int ret = -1;

    /****start****/

    /* Get pseudo data frame (CommVIP-Long). */
    if ( (pPseudoDataFrameCtrl != NULL)
        && ((pPseudoDataFrame_CommVIPLong = ChoosePseudoDataFrame_CommVIPLong(pPseudoDataFrameCtrl->pseudoDataFrame_CommVIPLong_Tmp
            , sizeof(pPseudoDataFrameCtrl->pseudoDataFrame_CommVIPLong_Tmp) / sizeof(pPseudoDataFrameCtrl->pseudoDataFrame_CommVIPLong_Tmp[0])
            , pPseudoDataFrame
            )
        ) != NULL)
    )
    {   /* Success. -> Make pseudo data frame (CommVIP-Long). */
        int incomplete = MakePseudoDataFrame_CommVIPLong(pPseudoDataFrame_CommVIPLong, pPseudoDataFrame);
        if ( incomplete < 0 )
        {   /* Error. */
        }
        else
        {   /* Success. */
            if ( (_Bool)incomplete )
            {   /* Still incomplete. */
                ret = 0;
            }
            else
            {   /* Completed. -> Handling pseudo data frame (CommVIP-Long). */
                ret = HandlePseudoDataFrame_CommVIPLong(p, pPseudoDataFrame_CommVIPLong);

                /* Clear pseudo data frame (CommVIP-Long). */
                (void) memset(pPseudoDataFrame_CommVIPLong, 0x00, sizeof(*pPseudoDataFrame_CommVIPLong));
            }
        }
    }
    else
    {   /* Error. */
    }
    return ret;
}

/**
 * @fn int HandlePseudoDataFrame( void * p, unsigned char * pUsrDataFrame, unsigned short length )
 * @brief  Handling pseudo data frame.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  pDataFrame[in] : User data frame.
 * @param  length[in] : User data frame length.
 * @return It's 0 in case of success.
 */
static
int HandlePseudoDataFrame( void * p, unsigned char * pUsrDataFrame, unsigned short length )
{
    static
    int (* const (func_tbl[PSEUDO_DATA_FRAME_TYPE_NUM]))( void * p, const PseudoDataFrame * pPseudoDataFrame ) =
    {
        NULL, /* Unknown. */
        HandlePseudoDataFrame_CommVIP, /* CommVIP. */
        HandlePseudoDataFrame_CommVIPLong_Part, /* CommVIP-Long-Part. */
/* ## Please change here when editing pseudo data frame type. */
    };

    PseudoDataFrameType pseudoDataFrameType = PSEUDO_DATA_FRAME_TYPE_UNKNOWN; /* Pseudo data frame type. */
    PseudoDataFrame     pseudoDataFrame     = { 0, }; /* Pseudo data frame. */

    int ret = -1;

    /****start****/

    /* Get pseudo data frame. */
    if ( (pseudoDataFrameType = GetPseudoDataFrame(&pseudoDataFrame, length, pUsrDataFrame)) != PSEUDO_DATA_FRAME_TYPE_UNKNOWN )
    {   /* Success. -> Handling pseudo data frame. */
        int (* const (func))( void * p, const PseudoDataFrame * pPseudoDataFrame ) = func_tbl[pseudoDataFrameType];
        if ( func != NULL ) { ret = func(p, &pseudoDataFrame); }
    }
    return ret;
}

/**
 * @fn void UsrCmmCB( void * p, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt )
 * @brief  Callback function from user communication control daemon.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  pDataFrame[in] : User data frame.
 * @param  length[in] : User data frame length.
 * @param  usrFt[in] : User data frame type.
 * @return -
 */
static
void UsrCmmCB( void * p, unsigned char * pUsrDataFrame, unsigned short length, unsigned char usrFt )
{
    /****start****/

    if ( (usrFt == USR_DATA_FRAME_TYPE_STATUS) /* This is unsigned. */
    )
    {   /* Pseudo data frame. */
        /* # Note : User data frame of USR_DATA_FRAME_TYPE_STATUS is treated as pseudo data frame. */
        /* Handling pseudo data frame. */
        if ( (_Bool)HandlePseudoDataFrame(p, pUsrDataFrame, length) )
        {   /* Bad pseudo data frame. */
            /* Do nothing. */
        }
    }
    else
    {   /* Unnecessary data frame. */
        /* Do nothing. */
    }
    return;
}

/**
 * @fn void * UsrCmmStartSafe( cbFuncType cbFunc, void * pExt, int socketPathKind )
 * @brief  Start communication.
 * @date   2024.05.29
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @param  pExt[in] : Extra data.
 * @param  socketPathKind[in] : Socket path kind.
 * @return User communication control information.
 */
static
void * UsrCmmStartSafe( cbFuncType cbFunc, void * pExt, int socketPathKind )
{
    void *           p           = NULL;
    unsigned         num         = 9;
    const useconds_t interval_us = 100 * 1000;

    /****start****/

    while ( ((p = _UsrCmmStart2(cbFunc, pExt, socketPathKind)) == NULL) && (_Bool)num-- )
    {
        (void) usleep(interval_us);
    }

    return p;
}

/**
 * @fn void * UsrCmmStartSelectSocketPathKind( cbFuncType_CommVIP cbFunc, int socketPathKind )
 * @brief  Start communication.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  cbFunc[in] : Callback function.
 * @param  socketPathKind[in] : Socket path kind.
 * @return User communication control information.
 */
void * UsrCmmStartSelectSocketPathKind( cbFuncType_CommVIP cbFunc, int socketPathKind )
{
    void *                p                    = NULL; /* User communication control information. */
    PseudoDataFrameCtrl * pPseudoDataFrameCtrl = NULL; /* Pseudo data frame controller. */

    /****start****/

    /* Allocate pseudo data frame controller. */
    if ( (pPseudoDataFrameCtrl = malloc(sizeof(*pPseudoDataFrameCtrl))) == NULL )
    {   /* Error. */
        return NULL;
    }

    /* Make pseudo frame control information. */
    (void) memset(pPseudoDataFrameCtrl, 0x00, sizeof(*pPseudoDataFrameCtrl));
    pPseudoDataFrameCtrl->cbFunc_CommVIP = cbFunc;

    /* User communication start. */
    p = UsrCmmStartSafe(UsrCmmCB, pPseudoDataFrameCtrl, socketPathKind);

    /* If start fails, Release pseudo data frame controller. */
    if ( p == NULL ) { free(pPseudoDataFrameCtrl); }

    return p;
}

/**
 * @fn int UsrCmmStop( void * p )
 * @brief  Stop communication.
 * @date   2024.02.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @return It's 0 in case of success.
 */
int UsrCmmStop( void * p )
{
    PseudoDataFrameCtrl * pPseudoDataFrameCtrl = _UsrCmmExt(p); /* Pseudo data frame controller. */

    int ret = -1;

    /****start****/

    /* User communication stop. */
    ret = _UsrCmmStop(p);

    /* Release pseudo data frame controller. */
    if ( pPseudoDataFrameCtrl != NULL ) { free(pPseudoDataFrameCtrl); }

    return ret;
}

/**
 * @fn int UsrCmmSend1( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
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
static
int UsrCmmSend1( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
{
    PseudoDataFrame pseudoDataFrame = { 0, }; /* Pseudo data frame. */

    /****start****/

    /* Make pseudo data frame (CommVIP). */
    if ( !(_Bool)MakePseudoDataFrame_CommVIP(&pseudoDataFrame
        , category, opc, opcExt, length, pData)
    )
    {   /* Success. */
        /* # Note : User data frame of USR_DATA_FRAME_TYPE_STATUS is treated as pseudo data frame. */
        /* User communication. */
        return _UsrCmmSend(p, (unsigned char *) &pseudoDataFrame, sizeof(pseudoDataFrame), USR_DATA_FRAME_TYPE_STATUS, 10);
    }
    return -1;
}

/**
 * @fn int UsrCmmSend2( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
 * @brief  Send to VIP.
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opcExt[in] : Extend ope code.
 * @param  pData[in] : Data.
 * @param  length[in] : Data length.
 * @return It's 0 in case of success.
 */
static
int UsrCmmSend2( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
{
    PseudoDataFrame pseudoDataFrameArray[PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM_MAX] = { { .type = (PseudoDataFrameType) 0, }, }; /* Pseudo data frame array. */
    unsigned int    num                                                                = 0U; /* Number of parts. */

    /****start****/

    /* Make pseudo data frame (CommVIP-Long-Part) array. */
    if ( ((num = MakePseudoDataFrame_CommVIPLong_Part(pseudoDataFrameArray
            , category, opc, opcExt, length, pData
            )
        ) > 0U)
    )
    {   /* Success. */
        unsigned int i = 0U;
        for ( ; i < num; i++ )
        {
            /* # Note : User data frame of USR_DATA_FRAME_TYPE_STATUS is treated as pseudo data frame. */
            /* User communication. */
            if ( (_Bool)_UsrCmmSend(p, (unsigned char *) &pseudoDataFrameArray[i], sizeof(pseudoDataFrameArray[i]), USR_DATA_FRAME_TYPE_STATUS, 10) )
            {   /* Error. */
                return -1;
            }
        }
        return 0; /* Success. */
    }
    return -1; /* Error. */
}

/**
 * @fn int UsrCmmSend( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
 * @brief  Send to VIP.
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  p[in] : User communication control information.
 * @param  category[in] : Category.
 * @param  opc[in] : Ope code.
 * @param  opcExt[in] : Extend ope code.
 * @param  pData[in] : Data.
 * @param  length[in] : Data length.
 * @return It's 0 in case of success.
 */
int UsrCmmSend( void * p, unsigned int category, unsigned int opc, unsigned int opcExt, unsigned char * pData, unsigned int length )
{
    /****start****/

    if ( LONG_DATA_MUST_BE_USED(length) )
    {
        return UsrCmmSend2(p, category, opc, opcExt, pData, length);
    }
    else
    {
        return UsrCmmSend1(p, category, opc, opcExt, pData, length);
    }
}

#endif /* C_COMMVIP_EXCLUSIVE_USRCMMLIB */
/**
 * END OF FILE
 */
