/*
 * syscmm_can_communication.c
 *
 * Copyright(c) 2018 Panasonic Corporation
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef C_SYSCMM_CAN_COMMUNICATION
#define C_SYSCMM_CAN_COMMUNICATION

/**
 * include
 */
#include "syscmm_can_communication.h"
#include <sys/syscall.h>
#include <canlib.h>

/**
 * macro
 */
/**
 * @brief Is CAN debug log enabled?
 */
#define SYSCMM_CAN_DEBUG_ENABLE (settings_get_from_key("SYSCMM_CAN_DEBUG_ENABLE", 0))

/**
 * @brief Maximum number of CAN data frames.
 */
#define CAN_DATA_FRAME_MAX_NUM ((size_t) 17)

/**
 * @brief Maximum length of CAN data.
 */
#define CAN_DATA_FRAME_DATA_MAX_LENGTH (CAN_MAX_DLEN)

/**
 * struct
 */
/**
 * @brief CAN data frame for structure.
 */
typedef struct _stc_can_data_frame_form_sys
{
    unsigned int  id; /* CAN ID. */
    unsigned char dl; /* Length of CAN data. */
    unsigned char data[CAN_DATA_FRAME_DATA_MAX_LENGTH]; /* CAN data. */
} __attribute__ ((packed)) stc_can_data_frame_form_sys;

/**
 * function
 */
/**
 * @fn void SysCmmCanInit( void )
 * @brief  CAN communication initialization.
 * @date   2018.04.11
 * @author Kenji Masuda
 * @param  -
 * @return -
 */
/*----------------------------------------------------------*/
static pthread_mutex_t dummyCanCommunicationLock = PTHREAD_MUTEX_INITIALIZER; /* Lock for CAN communication. */
#define LOCK() ((_syscmm_mutex_lock(&dummyCanCommunicationLock) != 0) ? -1 : 0)
#define UNLOCK() ((_syscmm_mutex_unlock(&dummyCanCommunicationLock) != 0) ? -1 : 0)
/*----------------------------------------------------------*/
static int dummyCanCommunicationPipe[2] = {-1, -1}; /* Pipe for dummy CAN communication. */
static int canCommunicationID = CANLIB_FAILURE; /* CAN communication ID. */
/*----------------------------------------------------------*/
void SysCmmCanInit( void )
{
    /****start****/

    LOCK(); /* ## LOCK ## */

    /* Check CAN data frame format. */
    if (   (1)
        && (sizeof(((stc_can_data_frame_form_sys *) 0)->id) == sizeof(((struct can_frame *) 0)->can_id))
        && (sizeof(((stc_can_data_frame_form_sys *) 0)->dl) == sizeof(((struct can_frame *) 0)->can_dlc))
        && (sizeof(((stc_can_data_frame_form_sys *) 0)->data) == sizeof(((struct can_frame *) 0)->data))
    )
    {   /* OK -> Create pipe for dummy CAN communication. */
        if ( !syscall(SYS_pipe2, dummyCanCommunicationPipe, O_CLOEXEC) )
        {   /* success -> CAN communication start. */
            if ( (canCommunicationID = canlib_createInterface(CANLIB_CANTYPE_PSEUDO, NULL, NULL)) == CANLIB_FAILURE ) { SYSCMMD_ABORT("CAN communication initialization failure. (canlib_createInterface error)"); } /* System abort!! */
        }
        else { SYSCMMD_ABORT("CAN communication initialization failure. (pipe error)"); } /* System abort!! */
    }
    else { SYSCMMD_ABORT("CAN communication initialization failure. (CAN data frame format does not match)"); } /* System abort!! */

    UNLOCK(); /* ## UNLOCK ## */
    return;
}
/*----------------------------------------------------------*/

/**
 * @fn int SysCmmCanStart( const char * name )
 * @brief  CAN communication start.
 * @date   2018.04.11
 * @author Kenji Masuda
 * @param  name[in] : CAN device name.
 * @return File descriptor.
 */
int SysCmmCanStart( const char * name )
{
    int fd = -1; /* File descriptor for dummy CAN communication. */

    /****start****/

    /* ## An warning by an unused variable's existing is removed. ## */
    (void) name;

    LOCK(); /* ## LOCK ## */

    /* Initialized? */
    if ( canCommunicationID != CANLIB_FAILURE )
    {   /* yes -> Set file descriptor for dummy CAN communication. (CAN not be read permanently) */
        fd = dummyCanCommunicationPipe[0];
    }
    else { SYSCMMD_ABORT("CAN communication start failure. (Not started)"); } /* System abort!! */

    UNLOCK(); /* ## UNLOCK ## */
    return fd;
}

/**
 * @fn int SysCmmCanStop( void )
 * @brief  CAN communication end.
 * @date   2018.04.11
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success. (Always -1)
 */
int SysCmmCanStop( void )
{
    /****start****/

    SYSCMMD_ABORT("CAN communication does not stop."); /* System abort!! */
    return -1;
}

/**
 * @fn int SysCmmCanRequestFromCan( void )
 * @brief  CAN notification from SoC to SYSuCOM.
 * @date   2018.04.11
 * @author Kenji Masuda
 * @param  -
 * @return It's 0 in case of success. (Always -1)
 */
int SysCmmCanRequestFromCan( void )
{
    /****start****/

    SYSCMMD_ABORT("Do not send CAN notification from SoC to SYSuCOM."); /* System abort!! */
    return -1;
}

/**
 * @fn int SysCmmCanRequestFromSys( unsigned char * dataFrame )
 * @brief  CAN notification from SYSuCOM to SoC.
 * @date   2018.04.11
 * @author Kenji Masuda
 * @param  dataFrame[in] : Data frame.
 * @return It's 0 in case of success.
 */
int SysCmmCanRequestFromSys( unsigned char * dataFrame )
{
    int ret = -1;

    /****start****/

    /* Arguments is checked. */
    if ( dataFrame == NULL ) { SYSCMMD_ABORT("CAN notification from SYSuCOM to SoC failure. (Invalid arguments)"); } /* System abort!! */

    LOCK(); /* ## LOCK ## */

    /* Initialized? */
    if ( canCommunicationID != CANLIB_FAILURE )
    {   /* yes -> Get number of CAN data frames. */
        unsigned char canDataFrameNum = (unsigned char) 0; /* Number of CAN data frames. */
        (void) memcpy(&canDataFrameNum, dataFrame, sizeof(canDataFrameNum));

        /* Check number of CAN data frames. */
        if ( ((size_t) canDataFrameNum) <= CAN_DATA_FRAME_MAX_NUM )
        {   /* Number of CAN data frames is correct. */
            int                           isValidCanDataFrame = 1;
            unsigned char                 i                   = ((unsigned char) 0);
            stc_can_data_frame_form_sys * canDataFrameFromSys = ((stc_can_data_frame_form_sys *) &dataFrame[1]); /* CAN data frames from SYSuCOM. */
            struct can_frame              canDataFrame[CAN_DATA_FRAME_MAX_NUM]; /* CAN data frame. */
            size_t                        canDataFrameLength  = (sizeof(*canDataFrame) * ((size_t) canDataFrameNum)); /* Length of CAN data frames. */
            (void) memset(canDataFrame, 0x00, sizeof(canDataFrame));

            /* Create CAN data frames. */
            for ( i = 0; i < canDataFrameNum; i++ )
            {   /* Create CAN data frame. */
                (void) memcpy(&canDataFrame[i].can_id,  &canDataFrameFromSys[i].id, sizeof(canDataFrame[i].can_id));
                (void) memcpy(&canDataFrame[i].can_dlc, &canDataFrameFromSys[i].dl, sizeof(canDataFrame[i].can_dlc));
                if ( (((size_t) 0) < ((size_t) canDataFrame[i].can_dlc)) && (((size_t) canDataFrame[i].can_dlc) <= sizeof(canDataFrame[i].data)) )
                {   /* Valid CAN data frame. -> Continue to create CAN data frame. */
                    (void) memcpy(&canDataFrame[i].data, &canDataFrameFromSys[i].data, (size_t) canDataFrame[i].can_dlc);
                }
                else
                {   /* Invalid CAN data frame. -> Stop create CAN data frame. */
                    (void) memset(&canDataFrame[i].data, 0xAB, sizeof(canDataFrame[i].data));
                    isValidCanDataFrame = 0;
                }
            }

            /* CAN notification from SYSuCOM to SoC. */
            if ( isValidCanDataFrame && (canlib_write(canCommunicationID, canDataFrame, canDataFrameLength) != CANLIB_FAILURE) ) { ret = 0; } /* success */

            /* Failed? (Or is CAN debug log enabled?) */
            if ( ret || SYSCMM_CAN_DEBUG_ENABLE )
            {   /* yes */
                SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[S]" DEBUG_PRINT_TITLE_FORMAT ">>*****************************************************************************\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
                SYSCMMD_LIB_DAEMON_DEBUG_DUMP(canDataFrame, canDataFrameLength);
                SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "CAN notification from SYSuCOM to SoC. (%s : frames=%d(%dbyte))\n"
                    , (int) syscall(SYS_gettid), (int) getpid(), __func__, (ret ? (isValidCanDataFrame ? "canlib_write error" : "Invalid CAN data frames") : "Success"), (int) canDataFrameNum, (int) canDataFrameLength);
                SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[E]" DEBUG_PRINT_TITLE_FORMAT "<<*****************************************************************************\n", (int) syscall(SYS_gettid), (int) getpid(), __func__);
            }
        }
        else { SYSCMMD_LIB_DAEMON_DEBUG_PRINT("[D]" DEBUG_PRINT_TITLE_FORMAT "CAN notification from SYSuCOM to SoC. (Too many CAN data frames : frames=%d)\n", (int) syscall(SYS_gettid), (int) getpid(), __func__, (int) canDataFrameNum); } /* Too many CAN data frames. */
    }
    else { SYSCMMD_ABORT("CAN notification from SYSuCOM to SoC failure. (Not started)"); } /* System abort!! */

    UNLOCK(); /* ## UNLOCK ## */
    return ret;
}

#endif /* C_SYSCMM_CAN_COMMUNICATION */
/**
 * END OF FILE
 */
