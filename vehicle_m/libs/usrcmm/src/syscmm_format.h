/*
 * syscmm_format.h
 *
 * Copyright (C) 2017 Panasonic System Networks Co., Ltd.
 * Written by K.M.
 *
 * Kenji Masuda <masuda.kenji@kk.jp.panasonic.com>
 *
 */
#ifndef SYSCMM_FORMAT
#define SYSCMM_FORMAT

/**
 * include
 */
#include <unistd.h>

/**
 * macro
 */
/**
* @brief UART device name.
 */
#define UARTDEV_NAME "/dev/ttyS4"

/**
 * @brief Socket name.
 */
#define SYSC_APP_LISTEN_SOCKET     "/dev/socket/sys_app_listen"
#define SYSC_APP_LISTEN_OTA_SOCKET "/dev/socket/sys_app_listen_ota"
#define SYSC_APP_LISTEN_SENSOR_SOCKET "/dev/socket/sys_app_listen_sensor"

/**
* @brief Frame type.
 */
#define SYSCMM_FT_MASTER_ANDROID ((UINT_08) 0x60) /* Android command (Master) */
#define SYSCMM_FT_SLAVE_ANDROID  ((UINT_08) 0xE0) /* Android command (Slave) */
#define SYSCMM_FT_MASTER_NORMAL  ((UINT_08) 0x00) /* Normal command (Master) */
#define SYSCMM_FT_SLAVE_NORMAL   ((UINT_08) 0x80) /* Normal command (Slave) */
#define SYSCMM_FT_STATUS         ((UINT_08) 0x21) /* Status command */
#define SYSCMM_FT_MASTER_STATUS  ((UINT_08) 0x24) /* Status response command (Master) */
#define SYSCMM_FT_SLAVE_STATUS   ((UINT_08) 0xA4) /* Status request command (Slave) */
#define SYSCMM_FT_MASTER_CAN     ((UINT_08) 0x40) /* CAN command (Master) */
#define SYSCMM_FT_SLAVE_CAN      ((UINT_08) 0xC0) /* CAN command (Slave) */
#define SYSCMM_FT_MASTER_GANET   ((UINT_08) 0x30) /* GA-NET command (Master) */
#define SYSCMM_FT_SLAVE_GANET    ((UINT_08) 0xB0) /* GA-NET command (Slave) */
#define SYSCMM_FT_MASTER_ACK     ((UINT_08) 0x70) /* ACK (Master) */
#define SYSCMM_FT_SLAVE_ACK      ((UINT_08) 0xF0) /* ACK (Slave) */

/**
 * @brief Android command type (from SYSuCOM)
 */
#define SYSCMM_CMDTYP_ANDROID_STOP_REQ         ((UINT_08) 0x00) /* Stop request. */
#define SYSCMM_CMDTYP_ANDROID_ACTIVATION_REQ   ((UINT_08) 0x01) /* Activation request. */
#define SYSCMM_CMDTYP_ANDROID_DEACTIVATION_REQ ((UINT_08) 0x02) /* Deactivation request. */
#define SYSCMM_CMDTYP_ANDROID_STATUS_REQ       ((UINT_08) 0x03) /* Status request. */
#define SYSCMM_CMDTYP_ANDROID_CAN_REPORT       ((UINT_08) 0x04) /* CAN report. */
#define SYSCMM_CMDTYP_ANDROID_TIME_NOTICE      ((UINT_08) 0x0A) /* Time notice. */
#define SYSCMM_CMDTYP_ANDROID_KEY_VALUE        ((UINT_08) 0x10) /* Key input. */
#define SYSCMM_CMDTYP_ANDROID_ACC_SWITCH       ((UINT_08) 0x0B) /* ACC switch. */
#define SYSCMM_CMDTYP_ANDROID_BOOT_INFOMATION  ((UINT_08) 0x0C) /* Boot information notice. */
#define SYSCMM_CMDTYP_ANDROID_VUP_RES          ((UINT_08) 0x76) /* Version up mode change response. */
#define SYSCMM_CMDTYP_ANDROID_CLEAR_RES        ((UINT_08) 0x1E) /* System clear response. */
#define SYSCMM_CMDTYP_ANDROID_VERIFY_REQ       ((UINT_08) 0x1D) /* Verification mode change request. */
#define SYSCMM_CMDTYP_ANDROID_LOG_OUTPUT_REQ   ((UINT_08) 0x1F) /* SYSuCOM log output request. */
#define SYSCMM_CMDTYP_ANDROID_DIAG_CODES       ((UINT_08) 0x40) /* SYSuCOM diag codes notice. */
#define SYSCMM_CMDTYP_ANDROID_SCENE_CHG        ((UINT_08) 0x06) /* Scene change notice. */
#define SYSCMM_CMDTYP_ANDROID_KEYOFF_TIMER     ((UINT_08) 0x08) /* Key-off timer notice. */
#define SYSCMM_CMDTYP_ANDROID_REFRESH_REQ      ((UINT_08) 0x07) /* Refresh request. */
#define SYSCMM_CMDTYP_ANDROID_LOG_DUMP_RES     ((UINT_08) 0x41) /* SYSuCOM log dump response. */
#define SYSCMM_CMDTYP_ANDROID_INPUT_REQ        ((UINT_08) 0x30) /* Input request. */

/**
 * @brief Android command type (from SoC)
 */
#define SYSCMM_CMDTYP_SYSUCOM_BOOT_START       ((UINT_08) 0x00) /* Boot start. */
#define SYSCMM_CMDTYP_SYSUCOM_BOOT_COMP        ((UINT_08) 0x01) /* Boot complete. */
#define SYSCMM_CMDTYP_SYSUCOM_ACTIVATION_RES   ((UINT_08) 0x02) /* Activation complete. */
#define SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_RES ((UINT_08) 0x03) /* Deactivation complete. */
#define SYSCMM_CMDTYP_SYSUCOM_STATUS_NOTIFY    ((UINT_08) 0x04) /* Status notify. */
#define SYSCMM_CMDTYP_SYSUCOM_STOP_COMP        ((UINT_08) 0x05) /* Stop comploete. */
#define SYSCMM_CMDTYP_SYSUCOM_CAN_START_REQ    ((UINT_08) 0xF0) /* CAN start request. *//* unused */
#define SYSCMM_CMDTYP_SYSUCOM_CAN_STOP_REQ     ((UINT_08) 0xF1) /* CAN stop request. *//* unused */
#define SYSCMM_CMDTYP_SYSUCOM_KEEPALIVE        ((UINT_08) 0x80) /* Keep alive. */
#define SYSCMM_CMDTYP_SYSUCOM_DEACTIVATION_OK  ((UINT_08) 0x08) /* You can deactivation. */
#define SYSCMM_CMDTYP_SYSUCOM_SYSTEM_RESET     ((UINT_08) 0x77) /* System reset request. */
#define SYSCMM_CMDTYP_SYSUCOM_VUP_REQ          ((UINT_08) 0x76) /* Version up mode change request. */
#define SYSCMM_CMDTYP_SYSUCOM_CLEAR_REQ        ((UINT_08) 0x1E) /* System clear request. */
#define SYSCMM_CMDTYP_SYSUCOM_VERIFY_RES       ((UINT_08) 0x1D) /* Verification mode change response. */
#define SYSCMM_CMDTYP_SYSUCOM_ABORT_DELAY_REQ  ((UINT_08) 0x1F) /* Abort delay request. */
#define SYSCMM_CMDTYP_SYSUCOM_SCENE_CHG_REQ    ((UINT_08) 0x06) /* Scene change request. */
#define SYSCMM_CMDTYP_SYSUCOM_SYSTEM_SLEEP     ((UINT_08) 0x09) /* System sleep request. */
#define SYSCMM_CMDTYP_SYSUCOM_REFRESH_RES      ((UINT_08) 0x07) /* Refresh response. */
#define SYSCMM_CMDTYP_SYSUCOM_LOG_DUMP_REQ     ((UINT_08) 0x41) /* SYSuCOM log dump request. */

/**
 * @brief Key code.
 */
#define SYSCMM_KEYCODE_HOME  ((UINT_08) 0x00) /* HOME */
#define SYSCMM_KEYCODE_MENU  ((UINT_08) 0x01) /* MENU */
#define SYSCMM_KEYCODE_BACK  ((UINT_08) 0x02) /* BACK */
#define SYSCMM_KEYCODE_UP    ((UINT_08) 0x03) /* UP */
#define SYSCMM_KEYCODE_DOWN  ((UINT_08) 0x04) /* DOWN */
#define SYSCMM_KEYCODE_POWER ((UINT_08) 0x10) /* POWER */

/**
 * @brief Key value.
 */
#define SYSCMM_KEYVAL_RELEASE ((UINT_08) 0x00) /* Release */
#define SYSCMM_KEYVAL_PRESS   ((UINT_08) 0x01) /* Press */

/**
 * @brief Data frame maximum length.
 */
#define DATA_FRAME_LEN ((size_t) (250))

/**
 * typedef
 */
/**
 * @brief Base type.
 */
typedef unsigned char          UINT_08;
typedef signed char            SINT_08;
typedef unsigned short         UINT_16;
typedef signed short           SINT_16;
typedef unsigned int           UINT_32;
typedef signed int             SINT_32;
typedef unsigned long long int UINT_64;
typedef signed long long int   SINT_64;

/**
 * struct
 */
/**
 * @brief Information structure to communicate with syscmmd.
 */
typedef struct _SysCmmMsg
{
  UINT_16 toId;     /* Entity point Id send to. */
  UINT_16 fromId;   /* Entity point Id send from. */
  UINT_08 priority; /* Priority. */
  UINT_32 seqId;    /* Communication sequence id. */
} __attribute__ ((packed)) SysCmmMsg;

/**
 * @brief Transfer frame split information.
 */
typedef struct _SysCmmFrame_SplitInfo
{
    UINT_08 num   : 4; /* Split number. */
    UINT_08 times : 4; /* Split times. */
} __attribute__ ((packed)) SysCmmFrame_SplitInfo;

/**
 * @brief Transfer frame header.
 */
typedef struct _SysCmmFrame_Header
{
    UINT_16               cc; /* Command counter. */
    UINT_08               ft; /* Frame type. */
    SysCmmFrame_SplitInfo si; /* Transfer frame split information. */
    UINT_08               dl; /* Data frame length. */
} __attribute__ ((packed)) SysCmmFrame_Header;

/**
 * @brief Transfer frame.
 */
typedef struct _SysCmmFrame
{
    SysCmmFrame_Header header;                    /* Transfer frame header. */
    UINT_08            dataFrame[DATA_FRAME_LEN]; /* Data frame. */
    UINT_08            bcc;                       /* BCC. */
} __attribute__ ((packed)) SysCmmFrame;

/**
 * @brief Data frame for android command.
 */
typedef struct _SysCmmDataFrame_AndroidIndicatation
{
    UINT_08 type;
    UINT_08 data[DATA_FRAME_LEN - sizeof(UINT_08)];
} __attribute__ ((packed)) SysCmmDataFrame_AndroidIndicatation;

#endif /* SYSCMM_FORMAT */
/**
 * END OF FILE
 */
