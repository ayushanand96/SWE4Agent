/*
 * syscmm_pseudo_data_frame_format.h
 *
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef H_SYSCMM_PSEUDO_DATA_FRAME_FORMAT
#define H_SYSCMM_PSEUDO_DATA_FRAME_FORMAT

/**
 * include
 */
#include <unistd.h>

/**
 * macro
 */
/**
 * @brief Get pseudo data frame.
 */
#define GetPseudoDataFrame(_pPseudoDataFrame, _dl, _df)                         \
({                                                                              \
    PseudoDataFrameType __pseudoDataFrameType = PSEUDO_DATA_FRAME_TYPE_UNKNOWN; \
    PseudoDataFrame *   __pPseudoDataFrame    = (_pPseudoDataFrame);            \
    const void *        __df                  = (_df);                          \
    size_t              __dl                  = (_dl);                          \
                                                                                \
    if ( (__pPseudoDataFrame != NULL)                                           \
        && (__df != NULL)                                                       \
        && (__dl == sizeof(*__pPseudoDataFrame))                                \
    )                                                                           \
    {   /* Copy pseudo data frame. */                                           \
        (void) memcpy((void *) __pPseudoDataFrame, __df, __dl);                          \
                                                                                \
        if ( (PSEUDO_DATA_FRAME_TYPE_UNKNOWN <= __pPseudoDataFrame->type)       \
            && (__pPseudoDataFrame->type < PSEUDO_DATA_FRAME_TYPE_NUM)          \
        )                                                                       \
        {   /* Get pseudo data frame type. */                                   \
            __pseudoDataFrameType = __pPseudoDataFrame->type;                   \
        }                                                                       \
    }                                                                           \
    (__pseudoDataFrameType);                                                    \
})

/**
 * @brief Choose small value.
 */
#define MIN(a, b)                 \
({                                \
    unsigned long long __a = (a); \
    unsigned long long __b = (b); \
    ((__a > __b) ? __b : __a);    \
})

/**
 * @brief Check if long data must be used.
 */
#define LONG_DATA_MUST_BE_USED(b)                            \
({                                                           \
    unsigned int __a = PSEUDO_DATA_FRAME_COMMVIP_LENGTH_MAX; \
    unsigned int __b = (b);                                  \
    (__a < __b);                                             \
})

/**
 * enum
 */
/**
 * @brief Pseudo data frame type.
 */
typedef enum _PseudoDataFrameType
{
    PSEUDO_DATA_FRAME_TYPE_UNKNOWN = 0, /* Unknown. */
    PSEUDO_DATA_FRAME_TYPE_COMMVIP, /* CommVIP. */
    PSEUDO_DATA_FRAME_TYPE_COMMVIP_LONG_PART, /* CommVIP-Long-Part. */
/* ## Please change here when editing pseudo data frame type. */
    PSEUDO_DATA_FRAME_TYPE_NUM,
} PseudoDataFrameType;
#define PseudoDataFrameTypeString(_type)                              \
({                                                                    \
    const char * __string = "???";                                    \
    switch ( (_type) )                                                \
    {                                                                 \
    case PSEUDO_DATA_FRAME_TYPE_UNKNOWN: __string = "Unknown"; break; \
    case PSEUDO_DATA_FRAME_TYPE_COMMVIP: __string = "CommVIP"; break; \
    case PSEUDO_DATA_FRAME_TYPE_COMMVIP_LONG_PART:                    \
        __string = "CommVIP-Long-Part";                               \
        break;                                                        \
/* ## Please change here when editing pseudo data frame type. */      \
    default :                                                         \
        break;                                                        \
    }                                                                 \
    (__string);                                                       \
})

/**
 * struct
 */
/**
 * @brief Structure for pseudo data frame body (CommVIP).
 */
#define PSEUDO_DATA_FRAME_COMMVIP_LENGTH_MAX ((unsigned int) sizeof(((PseudoDataFrameBody_CommVIP *)(NULL))->data)) /* Maximum pseudo data frame body (CommVIP) data length. (Must be 1 or more) */
typedef struct _PseudoDataFrameBody_CommVIP
{
    unsigned int  category; /* Category. */
    unsigned int  opc; /* Ope code. */
    unsigned int  opcExt; /* Extend ope code. */
    unsigned int  length; /* Data length. */
    unsigned char data[128]; /* Data. */
} __attribute__ ((packed)) PseudoDataFrameBody_CommVIP;
#define MakePseudoDataFrame_CommVIP(_pPseudoDataFrame, _category, _opc, _opcExt, _length, _pData) \
({                                                                                                \
    PseudoDataFrame * __pPseudoDataFrame = (_pPseudoDataFrame);                                   \
    unsigned int      __category         = (_category);                                           \
    unsigned int      __opc              = (_opc);                                                \
    unsigned int      __opcExt           = (_opcExt);                                             \
    unsigned int      __length           = (_length);                                             \
    unsigned char *   __pData            = (_pData);                                              \
    int               __ret              = -1;                                                    \
                                                                                                  \
    if ( (__pPseudoDataFrame != NULL)                                                             \
    )                                                                                             \
    {                                                                                             \
        if ( (__pData != NULL)                                                                    \
            && (__length <= sizeof(__pPseudoDataFrame->body_CommVIP.data))                        \
        )                                                                                         \
        {   /* Make pseudo data frame (CommVIP). */                                               \
            (void) memset(__pPseudoDataFrame, 0x00, sizeof(*__pPseudoDataFrame));                 \
            __pPseudoDataFrame->type                  = PSEUDO_DATA_FRAME_TYPE_COMMVIP;           \
            __pPseudoDataFrame->body_CommVIP.category = __category;                               \
            __pPseudoDataFrame->body_CommVIP.opc      = __opc;                                    \
            __pPseudoDataFrame->body_CommVIP.opcExt   = __opcExt;                                 \
            __pPseudoDataFrame->body_CommVIP.length   = __length;                                 \
            (void) memcpy(__pPseudoDataFrame->body_CommVIP.data                                   \
                , __pData, __length);                                                             \
            __ret = 0;                                                                            \
        }                                                                                         \
    }                                                                                             \
    (__ret);                                                                                      \
})
#define AnalysisPseudoDataFrame_CommVIP(_pPseudoDataFrame, _category, _opc, _opcExt, _length, _pData, _lengthMax) \
({                                                                                                                \
    const PseudoDataFrame * __pPseudoDataFrame = (_pPseudoDataFrame);                                             \
    unsigned char *         __pData            = (_pData);                                                        \
    unsigned int            __lengthMax        = (_lengthMax);                                                    \
    int                     __ret              = -1;                                                              \
                                                                                                                  \
    if ( (__pData != NULL)                                                                                        \
        && (__lengthMax >= sizeof(__pPseudoDataFrame->body_CommVIP.data))                                         \
    )                                                                                                             \
    {                                                                                                             \
        if ( (__pPseudoDataFrame != NULL)                                                                         \
            && (__pPseudoDataFrame->body_CommVIP.length <= sizeof(__pPseudoDataFrame->body_CommVIP.data))         \
            && (__pPseudoDataFrame->type == PSEUDO_DATA_FRAME_TYPE_COMMVIP)                                       \
        )                                                                                                         \
        {   /* Analysis pseudo data frame (CommVIP). */                                                           \
            (_category) = __pPseudoDataFrame->body_CommVIP.category;                                              \
            (_opc)      = __pPseudoDataFrame->body_CommVIP.opc;                                                   \
            (_opcExt)   = __pPseudoDataFrame->body_CommVIP.opcExt;                                                \
            (_length)   = __pPseudoDataFrame->body_CommVIP.length;                                                \
            (void) memcpy(__pData                                                                                 \
                , __pPseudoDataFrame->body_CommVIP.data, __pPseudoDataFrame->body_CommVIP.length);                \
            __ret = 0;                                                                                            \
        }                                                                                                         \
    }                                                                                                             \
    (__ret);                                                                                                      \
})

/**
 * @brief Structure for pseudo data frame body (CommVIP-Long-Part).
 */
#define PSEUDO_DATA_FRAME_COMMVIP_LONG_PART_LENGTH_MAX ((unsigned int) sizeof(((PseudoDataFrameBody_CommVIPLong_Part *)(NULL))->data)) /* Maximum pseudo data frame body (CommVIP-Long-Part) data length. (Must be 1 or more) */
typedef struct _PseudoDataFrameBody_CommVIPLong_Part
{
/* Metadata. */
    unsigned long long uniqueID; /* Unique ID. */
    unsigned int       index; /* Parts index. */
    unsigned int       partsNeed; /* The parts to be set are represented by bits. */
/* Data. */
    unsigned int  category; /* Category. */
    unsigned int  opc; /* Ope code. */
    unsigned int  opcExt; /* Extend ope code. */
    unsigned int  length; /* Data length. */
#ifdef LINUX_TEST
    unsigned char data[128
        - sizeof(unsigned long long)
        - sizeof(unsigned int)
        - sizeof(unsigned int)
    ]; /* Data. */
#else /* LINUX_TEST */
    unsigned char data[200]; /* Data. */
#endif /* LINUX_TEST */
/* -+-+-+- */
} __attribute__ ((packed)) PseudoDataFrameBody_CommVIPLong_Part;

/**
 * @brief Structure for pseudo data frame body (CommVIP-Long).
 */
#define PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX        ((unsigned int) sizeof(((PseudoDataFrameBody_CommVIPLong *)(NULL))->data)) /* Maximum pseudo data frame body (CommVIP-Long) data length. (Must be 1 or more) */
#define PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM_IMPL(a) ((((unsigned int) (a)) + (PSEUDO_DATA_FRAME_COMMVIP_LONG_PART_LENGTH_MAX - 1U)) / PSEUDO_DATA_FRAME_COMMVIP_LONG_PART_LENGTH_MAX)
#define PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM(a)      ((_Bool)PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM_IMPL(a) ? (PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM_IMPL(a)) : 1U) /* Split number of pseudo data frame (CommVIP-Long). */
#define PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM_MAX     (PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM(PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX)) /* Maximum split number of pseudo data frame (CommVIP-Long). */
typedef struct _PseudoDataFrameBody_CommVIPLong
{
/* Metadata. */
    unsigned long long uniqueID; /* Unique ID. */
    unsigned int       partsAlready; /* The set parts are represented by bits. */
    unsigned int       partsNeed; /* The parts to be set are represented by bits. */
/* Data. */
    unsigned int  category; /* Category. */
    unsigned int  opc; /* Ope code. */
    unsigned int  opcExt; /* Extend ope code. */
    unsigned int  length; /* Data length. */
    unsigned char data[508]; /* Data. */
/* -+-+-+- */
} __attribute__ ((packed)) PseudoDataFrameBody_CommVIPLong;
#define MakePseudoDataFrame_CommVIPLong_Part(_pPseudoDataFrameArray, _category, _opc, _opcExt, _length, _pData) \
({                                                                                                              \
    PseudoDataFrame * __pPseudoDataFrame = (_pPseudoDataFrameArray);                                            \
    unsigned int      __category         = (_category);                                                         \
    unsigned int      __opc              = (_opc);                                                              \
    unsigned int      __opcExt           = (_opcExt);                                                           \
    unsigned int      __length           = (_length);                                                           \
    unsigned char *   __pData            = (_pData);                                                            \
    unsigned int      __num              = 0U;                                                                  \
                                                                                                                \
    if ( (__pPseudoDataFrame != NULL)                                                                           \
    )                                                                                                           \
    {                                                                                                           \
        if ( (__pData != NULL)                                                                                  \
            && (__length <= PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX)                                          \
        )                                                                                                       \
        {   /* Make pseudo data frame (CommVIP-Long-Part) array. */                                             \
            unsigned int       __remain   = __length;                                                           \
            unsigned long long __uniqueID = CreateUniqueID();                                                   \
            unsigned int       __i        = 0U;                                                                 \
            __num = PSEUDO_DATA_FRAME_COMMVIP_LONG_PARTS_NUM(__remain);                                         \
            do                                                                                                  \
            {                                                                                                   \
                unsigned int __oneLength = MIN(__remain, PSEUDO_DATA_FRAME_COMMVIP_LONG_PART_LENGTH_MAX);       \
                (void) memset(__pPseudoDataFrame, 0x00, sizeof(*__pPseudoDataFrame));                           \
                __pPseudoDataFrame->type                            = PSEUDO_DATA_FRAME_TYPE_COMMVIP_LONG_PART; \
                __pPseudoDataFrame->body_CommVIPLong_Part.uniqueID  = __uniqueID;                               \
                __pPseudoDataFrame->body_CommVIPLong_Part.index     = __i;                                      \
                __pPseudoDataFrame->body_CommVIPLong_Part.partsNeed = ~(0xFFFFFFFFU << __num);                  \
                __pPseudoDataFrame->body_CommVIPLong_Part.category  = __category;                               \
                __pPseudoDataFrame->body_CommVIPLong_Part.opc       = __opc;                                    \
                __pPseudoDataFrame->body_CommVIPLong_Part.opcExt    = __opcExt;                                 \
                __pPseudoDataFrame->body_CommVIPLong_Part.length    = __length;                                 \
                (void) memcpy(__pPseudoDataFrame->body_CommVIPLong_Part.data                                    \
                    , __pData, __oneLength);                                                                    \
                                                                                                                \
                /* To next pseudo data frame (CommVIP-Long-Part). */                                            \
                __pData += __oneLength; __remain -= __oneLength;                                                \
                __pPseudoDataFrame++; __i++;                                                                    \
            } while ( (_Bool)__remain );                                                                               \
        }                                                                                                       \
    }                                                                                                           \
    (__num);                                                                                                    \
})
#define MakePseudoDataFrame_CommVIPLong(_pPseudoDataFrame, _pPseudoDataFrame_Part)                                             \
({                                                                                                                             \
    PseudoDataFrame_CommVIPLong * __pPseudoDataFrame      = (_pPseudoDataFrame);                                               \
    const PseudoDataFrame *       __pPseudoDataFrame_Part = (_pPseudoDataFrame_Part);                                          \
    int                           __ret                   = -1;                                                                \
                                                                                                                               \
    if ( (__pPseudoDataFrame != NULL)                                                                                          \
    )                                                                                                                          \
    {                                                                                                                          \
        unsigned int __offset = 0U;                                                                                            \
        if ( (__pPseudoDataFrame_Part != NULL)                                                                                 \
            && (__pPseudoDataFrame_Part->type == PSEUDO_DATA_FRAME_TYPE_COMMVIP_LONG_PART)                                     \
            && ((__offset = __pPseudoDataFrame_Part->body_CommVIPLong_Part.index                                               \
                * PSEUDO_DATA_FRAME_COMMVIP_LONG_PART_LENGTH_MAX) <= PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX)                \
        )                                                                                                                      \
        {   /* Make pseudo data frame (CommVIP-Long). */                                                                       \
            unsigned int __oneLength = MIN((PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX - __offset)                              \
                , PSEUDO_DATA_FRAME_COMMVIP_LONG_PART_LENGTH_MAX);                                                             \
            __pPseudoDataFrame->body_CommVIPLong.uniqueID      = __pPseudoDataFrame_Part->body_CommVIPLong_Part.uniqueID;      \
            __pPseudoDataFrame->body_CommVIPLong.partsAlready |= (1U << __pPseudoDataFrame_Part->body_CommVIPLong_Part.index); \
            __pPseudoDataFrame->body_CommVIPLong.partsNeed     = __pPseudoDataFrame_Part->body_CommVIPLong_Part.partsNeed;     \
            __pPseudoDataFrame->body_CommVIPLong.category      = __pPseudoDataFrame_Part->body_CommVIPLong_Part.category;      \
            __pPseudoDataFrame->body_CommVIPLong.opc           = __pPseudoDataFrame_Part->body_CommVIPLong_Part.opc;           \
            __pPseudoDataFrame->body_CommVIPLong.opcExt        = __pPseudoDataFrame_Part->body_CommVIPLong_Part.opcExt;        \
            __pPseudoDataFrame->body_CommVIPLong.length        = __pPseudoDataFrame_Part->body_CommVIPLong_Part.length;        \
            (void) memcpy(__pPseudoDataFrame->body_CommVIPLong.data + __offset                                                 \
                , __pPseudoDataFrame_Part->body_CommVIPLong_Part.data, __oneLength);                                           \
                                                                                                                               \
            /* Return value 0 means completed, 1 means still incomplete. */                                                    \
            __ret = !(__pPseudoDataFrame->body_CommVIPLong.partsAlready == __pPseudoDataFrame->body_CommVIPLong.partsNeed);    \
        }                                                                                                                      \
    }                                                                                                                          \
    (__ret);                                                                                                                   \
})
#define AnalysisPseudoDataFrame_CommVIPLong(_pPseudoDataFrame, _category, _opc, _opcExt, _length, _pData, _lengthMax) \
({                                                                                                                    \
    const PseudoDataFrame_CommVIPLong * __pPseudoDataFrame = (_pPseudoDataFrame);                                     \
    unsigned char *                     __pData            = (_pData);                                                \
    unsigned int                        __lengthMax        = (_lengthMax);                                            \
    int                                 __ret              = -1;                                                      \
                                                                                                                      \
    if ( (__pData != NULL)                                                                                            \
        && (__lengthMax >= PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX)                                                 \
    )                                                                                                                 \
    {                                                                                                                 \
        if ( (__pPseudoDataFrame != NULL)                                                                             \
            && (__pPseudoDataFrame->body_CommVIPLong.length <= PSEUDO_DATA_FRAME_COMMVIP_LONG_LENGTH_MAX)             \
        )                                                                                                             \
        {   /* Analysis pseudo data frame (CommVIP-Long). */                                                          \
            (_category) = __pPseudoDataFrame->body_CommVIPLong.category;                                              \
            (_opc)      = __pPseudoDataFrame->body_CommVIPLong.opc;                                                   \
            (_opcExt)   = __pPseudoDataFrame->body_CommVIPLong.opcExt;                                                \
            (_length)   = __pPseudoDataFrame->body_CommVIPLong.length;                                                \
            (void) memcpy(__pData                                                                                     \
                , __pPseudoDataFrame->body_CommVIPLong.data, __pPseudoDataFrame->body_CommVIPLong.length);            \
            __ret = 0;                                                                                                \
        }                                                                                                             \
    }                                                                                                                 \
    (__ret);                                                                                                          \
})

/**
 * @brief Structure for pseudo data frame.
 */
typedef struct _PseudoDataFrame
{
    PseudoDataFrameType type; /* Pseudo data frame type. */
    union
    {
        PseudoDataFrameBody_CommVIP body_CommVIP; /* Pseudo data frame body (CommVIP). */
        PseudoDataFrameBody_CommVIPLong_Part body_CommVIPLong_Part; /* Pseudo data frame body (CommVIP-Long-Part). */
/* ## Please change here when editing pseudo data frame type. */
    };
} __attribute__ ((packed)) PseudoDataFrame;

/**
 * @brief Structure for pseudo data frame (CommVIP-Long).
 */
/* # Note : Since pseudo data frame (CommVIP-Long) does not fit into SYSuCOM transfer frame, It will be handled as several split pseudo data frames (CommVIP-Long-Part).
*/
typedef struct _PseudoDataFrame_CommVIPLong
{
    PseudoDataFrameBody_CommVIPLong body_CommVIPLong; /* Pseudo data frame body (CommVIP-Long). */
} __attribute__ ((packed)) PseudoDataFrame_CommVIPLong;

/**
 * function
 */
/**
 * @fn unsigned long long CreateUniqueIDImpl( void )
 * @brief  Create unique ID.
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  -
 * @return Unique ID.
 */
#include <time.h>
static
inline
unsigned long long CreateUniqueIDImpl( void )
{
    struct timespec    ts       = { 0, };
    unsigned long long uniqueID = 0LLU;

    /****start****/

    /* Get now time. */
    if ( !clock_gettime(CLOCK_MONOTONIC, &ts) )
    {   /* Success. -> Create unique ID from now time. */
        uniqueID = ((((unsigned long long) ts.tv_sec) << 32) & 0xFFFFFFFF00000000LLU)
            | ((((unsigned long long) ts.tv_nsec) << 0) & 0x00000000FFFFFFFFLLU);
    }
    return uniqueID;
}

/**
 * @fn unsigned long long CreateUniqueID( void )
 * @brief  Create unique ID.
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  -
 * @return Unique ID.
 */
static
inline
unsigned long long CreateUniqueID( void )
{
    /****start****/

#ifdef LINUX_TEST
    return 0xAABBCCDDDDCCBBAA;
#else /* LINUX_TEST */
    return CreateUniqueIDImpl();
#endif /* LINUX_TEST */
}

/**
 * @fn PseudoDataFrame_CommVIPLong * ChoosePseudoDataFrame_CommVIPLong( PseudoDataFrame_CommVIPLong * pseudoDataFrameArray, const unsigned int pseudoDataFrameArrayNum, const PseudoDataFrame * pPseudoDataFrame_Part )
 * @brief  Choose appropriate pseudo data frame (CommVIP-Long) from pseudo data frame (CommVIP-Long) array.
 * @date   2024.07.16
 * @author Kenji Masuda
 * @param  pseudoDataFrameArray[in] : Pseudo data frame (CommVIP-Long) array.
 * @param  pseudoDataFrameArrayNum[in] : Number of pseudo data frame (CommVIP-Long) array.
 * @param  pPseudoDataFrame_Part[in] : Pseudo data frame (CommVIP-Long-Part).
 * @return Pseudo data frame (CommVIP-Long).
 */
static
inline
PseudoDataFrame_CommVIPLong * ChoosePseudoDataFrame_CommVIPLong( PseudoDataFrame_CommVIPLong * pseudoDataFrameArray, const unsigned int pseudoDataFrameArrayNum, const PseudoDataFrame * pPseudoDataFrame_Part )
{
    PseudoDataFrame_CommVIPLong * pPseudoDataFrame_CommVIPLong = NULL; /* Pseudo data frame (CommVIP-Long). */

    unsigned long long uniqueID = (pPseudoDataFrame_Part != NULL) ? pPseudoDataFrame_Part->body_CommVIPLong_Part.uniqueID : 0LLU; /* Unique ID. */

    unsigned int i = 0U;

    /****start****/

    /* Arguments is checked. */
    if ( (pseudoDataFrameArray == NULL)
        || (pseudoDataFrameArrayNum <= 0U)
        || (uniqueID == 0LLU)
    )
    {   /* Invalid arguments. */
        return NULL;
    }

    /* Search appropriate pseudo data frame (CommVIP-Long) from pseudo data frame (CommVIP-Long) array. */
    for ( ; i < pseudoDataFrameArrayNum; i++ )
    {
        if ( (_Bool)pseudoDataFrameArray[i].body_CommVIPLong.uniqueID )
        {
            if ( uniqueID == pseudoDataFrameArray[i].body_CommVIPLong.uniqueID )
            {   /* Appropriate pseudo data frame (CommVIP-Long) was found. */
                pPseudoDataFrame_CommVIPLong = &pseudoDataFrameArray[i];
                break;
            }
        }
        else if ( pPseudoDataFrame_CommVIPLong == NULL )
        {   /* Unused pseudo data frame (CommVIP-Long) was found. */
            pPseudoDataFrame_CommVIPLong = &pseudoDataFrameArray[i];
        }
        else { /* Do nothing. */ }
    }
    return pPseudoDataFrame_CommVIPLong;
}

#endif /* H_SYSCMM_PSEUDO_DATA_FRAME_FORMAT */
/**
 * END OF FILE
 */
