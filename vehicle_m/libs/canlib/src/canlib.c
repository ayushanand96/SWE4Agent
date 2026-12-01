/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#include <byteswap.h>
#include <stdio.h>
#include <string.h>
#include <utils/Log.h>

#include "canlib.h"
#include "usrcmmlib.h"


#ifdef LOG_TAG
#undef LOG_TAG
#define LOG_TAG "CanLib"
#endif

#define UNUSED(x) (void)(x)

#define CANLIB_CMD_CATEGORY (0x10U)
#define CANLIB_CMD_RCV_OPT  (0xE9U)
#define CANLIB_CMD_SND_OPT  (0xFA)
#define CANLIB_CMD_OPT_EXT  (0x00U)

#define CANLIB_CANFD_DATASIZE (64U)
#define CANLIB_CMD_HEADER_SIZE  (2U) //sendtype 1byte + frame num 1byte
#define CANLIB_FIXED_DATASIZE (5U) //id 4byte + size 1byte

#define CANLIB_MAX_DATANUM    (84U)
#define CANLIB_MAX_DATASIZE   (508U)

#define CANLIB_DATA_MASK_A (0x000FFFFFU)
#define CANLIB_DATA_MASK_B (0x0003FFFFU)
#define CANLIB_DATA_MASK_C (0xFFF00000U)

#define CANLIB_MASKFLAG_BIT_SHIFT (31)
#define CANLIB_SFF_BIT_SHIFT      (20U)
#define CANLIB_EFF_BIT_SHIFT      (11)
#define CANLIB_SRR_IDE_BIT_SHIFT  (2U)

#define CANLIB_TYPE_NORMAL      (0x00)
#define CANLIB_TYPE_MULTIPLEXOR (0x40)

typedef struct {
    uint8_t frame_num;
    uint8_t *pCmdData;
} canlib_cmd_data;

typedef struct {
    uint32_t can_id;
    uint8_t size;
    uint8_t candata[CANLIB_CANFD_DATASIZE];
} __packed canlib_cmd_candata;

typedef struct {
    void *userdata;
    void (*callback)(struct canfd_frame *data, uint8_t num);
} canlib_client_info;

static canlib_client_info mClient;


static bool canlib_receive_cmd_check(void * p, uint32_t category, uint32_t opc, uint32_t opcExt)
{
    bool ret = false;

    if ((mClient.userdata == p) &&
        (CANLIB_CMD_CATEGORY == category) &&
        (CANLIB_CMD_RCV_OPT == opc) &&
        ((uint32_t)CANLIB_CMD_OPT_EXT == opcExt)) {
        ret = true;
    }

    return ret;
}


static int canlib_get_candata(struct canfd_frame *output, canlib_cmd_candata *input)
{
    int ret = CANLIB_SUCCESS;
    uint32_t extFlag = 0;
    uint32_t temp1   = 0;
    uint32_t temp2   = 0;
    uint32_t localId = 0;

    temp1 = bswap_32(input->can_id);
    extFlag = temp1 & CAN_EFF_FLAG;
    if (extFlag != 0U) {
        //extract ID28-18.
        temp2 = (temp1 & CANLIB_DATA_MASK_C) >> CANLIB_SRR_IDE_BIT_SHIFT;
        //merge ID28-18 & ID17-00
        localId = (temp2 | (temp1 & CANLIB_DATA_MASK_B));
    } else {
        //extract standard id.
        localId = (temp1 & ((~(CAN_EFF_FLAG | CANLIB_DATA_MASK_A)) | CANLIB_DATA_MASK_B)) >>CANLIB_SFF_BIT_SHIFT;
    }
    //fail-safe. mask with CAN_EFF_MASK.
    output->can_id = localId & CAN_EFF_MASK;

    if ((uint8_t)CANLIB_CANFD_DATASIZE >= input->size) {
        output->len = input->size;
    } else {
        ALOGE("%s : data length error. len : %d", __func__, input->size);
        ret = CANLIB_FAILURE;
    }

    //set the extended flag.
    output->flags = (uint8_t)(extFlag >> CANLIB_MASKFLAG_BIT_SHIFT);

    //set the candata.
    if ((0U < input->size) && (CANLIB_FAILURE != ret)) {
        for (uint8_t i = 0U; i < input->size; i++) {
            output->data[i] = input->candata[i];
        }
    }


    return ret;
}


static void canlib_set_candata(canlib_cmd_candata *output, struct canfd_frame input)
{
    uint32_t tempId1  = 0;
    uint32_t tempId2  = 0;
    uint32_t tempId3  = 0;

    //set the can_id.
    if ((input.can_id & (~CAN_SFF_MASK)) != 0U) {
        //extended frame
        tempId1 = (input.can_id & (~CANLIB_DATA_MASK_B)) << CANLIB_SRR_IDE_BIT_SHIFT;
        tempId2 = (input.can_id & CANLIB_DATA_MASK_B);
        tempId3 = tempId2 | tempId1 | CAN_EFF_FLAG;
        output->can_id = bswap_32(tempId3);
    } else {
        //standard frame
        tempId1 = (input.can_id << CANLIB_SFF_BIT_SHIFT) & (~CANLIB_DATA_MASK_A);
        output->can_id = bswap_32(tempId1);
    }

    //set the size.
    output->size = input.len;

    //set the candata.
    if (0U < input.len && input.len <= (uint8_t)CANFD_MAX_DLEN) {
        for (uint8_t i = 0U; i < input.len; i++) {
            output->candata[i] = input.data[i];
        }
    }
}

static void canlib_callback(void * p, uint32_t category, uint32_t opc, uint32_t opcExt, uint8_t * pData, uint32_t length)
{
    struct canfd_frame *pCanfdData   = NULL;
    int ret = CANLIB_SUCCESS;
    int canfdDataSize  = 0;
    uint32_t offset    = 0;
    uint32_t totalSize = 0;
    uint32_t remainingSize = 0;
    uint8_t *pCmd_candata = NULL;
    uint8_t num   = 0;
    uint8_t count = 0;
    uint8_t payloadSize = 0;

    ALOGD("SYSCMM::USRCMM -> CanLib RECV CB called");
    ALOGD("SYSCMM::USRCMM -> CanLib params validation = %s", (canlib_receive_cmd_check(p, category, opc, opcExt) ? "OK" : "FAIL"));

    //param check.
    if (false == canlib_receive_cmd_check(p, category, opc, opcExt)) {
        ALOGE("SYSCMM::USRCMM -> CanLib validation failed");
        return;
    }
    if (NULL == pData) {
        ALOGE("SYSCMM::USRCMM -> CanLib pData is null");
        ALOGE("%s : failed. pData is null.", __func__);
        return;
    }
    //size(1-508byte) check
    if ((length < (uint32_t)sizeof(uint8_t)) ||
        ((uint32_t)CANLIB_MAX_DATASIZE < length)) {
        ALOGE("SYSCMM::USRCMM -> CanLib invalid receive data size. %d", length);
        ALOGE("%s : failed. invalid receive data size. %d", __func__, length);
        return;
    }

    num = pData[0];
    //num(84) check
    if (CANLIB_MAX_DATANUM < num) {
        ALOGE("SYSCMM::USRCMM -> CanLib over the send data num. %d", num);
        ALOGE("%s : failed. over the send data num. %d", __func__, num);
        return;
    }

    canfdDataSize = ((int)(sizeof(struct canfd_frame)) * (int)num);

     ALOGD("SYSCMM::USRCMM -> CanLib Received num frames = %d", (int)num);
     ALOGD("SYSCMM::USRCMM -> CanLib Calculated final canfdDataSize = %d", (int)canfdDataSize);

    //allocate on the received canfd data.
    pCanfdData = (struct canfd_frame *)malloc((uint32_t)canfdDataSize);
    if (NULL == pCanfdData) {
        ALOGE("SYSCMM::USRCMM -> CanLib failed memory allocation");
        ALOGE("%s : failed memory allocation.", __func__);
        return;
    }
    (void)memset(pCanfdData, 0, (uint32_t)(canfdDataSize));

    totalSize += sizeof(uint8_t);

    pCmd_candata = &pData[1];
    for (count = 0; num > count; count++) {
        /* Check the fixed record header before reading its payload size. */
        if ((totalSize > length) ||
            ((length - totalSize) < (uint32_t)CANLIB_FIXED_DATASIZE)) {
            ALOGE("%s : failed. truncated CAN record header. length : %d, offset : %d",
                  __func__, length, totalSize);
            ret = CANLIB_FAILURE;
            break;
        }

        remainingSize = length - totalSize;
        payloadSize = ((canlib_cmd_candata *)pCmd_candata)->size;

        if ((payloadSize > CANLIB_CANFD_DATASIZE) ||
            ((uint32_t)payloadSize >
             (remainingSize - (uint32_t)CANLIB_FIXED_DATASIZE)) ||
            (canfdDataSize < ((int)(sizeof(struct canfd_frame)) * ((int)count + 1)))) {
            ALOGE("%s : failed. data size error. estimation size : %d", __func__, length);
            ALOGE("%s : failed. data size error. actual totalSize %d", __func__,
                  (totalSize + (uint32_t)CANLIB_FIXED_DATASIZE +
                   (uint32_t)payloadSize));
            ALOGE("%s : failed. data size error. actual candata size %u", __func__, (unsigned char)(sizeof(struct canfd_frame) * ((uint32_t)count + 1U)));
            ALOGE("SYSCMM::USRCMM -> CanLib failed. data size error!");
            ret = CANLIB_FAILURE;
            break;
        }

        ret = canlib_get_candata(&pCanfdData[count], (canlib_cmd_candata *)pCmd_candata);
        if (CANLIB_SUCCESS != ret) {
            ALOGE("SYSCMM::USRCMM -> CanLib canlib_get_candata FAILED!");
            break;
        }

        offset = ((uint32_t)CANLIB_FIXED_DATASIZE + (uint32_t)payloadSize);
        totalSize += offset;

        //next data.
        pCmd_candata += offset;
    }

    ALOGD("SYSCMM::USRCMM -> CanLib BEFORE Client CB");

    ALOGD("SYSCMM::USRCMM -> CanLib (mClient.callback != NULL) : %s", (mClient.callback != NULL ? "true - OK" : "false - ERROR!"));
    ALOGD("SYSCMM::USRCMM -> CanLib (ret == CANLIB_SUCCESS) : %s", (ret == CANLIB_SUCCESS ? "true - OK" : "false - ERROR!"));
    ALOGD("SYSCMM::USRCMM -> CanLib (0U < count) : %s", (0U < count ? "true - OK" : "false - ERROR!"));


    if ((NULL != mClient.callback) &&
        (0U < count) &&
        (CANLIB_SUCCESS == ret)) {
        ALOGD("SYSCMM::USRCMM -> CanLib Client CB called");
        mClient.callback(pCanfdData, count);
    }
    ALOGD("SYSCMM::USRCMM -> CanLib AFTER Client CB");

    free(pCanfdData);

    return;
}


void* canlib_createInterface(void (*callback)(struct canfd_frame *data, uint8_t num))
{
    void *func     = NULL;

    if (NULL != callback) {
        mClient.callback = callback;
        func = canlib_callback;
    }

    mClient.userdata = UsrCmmStartCan((cbFuncType*)func);
    if (NULL == mClient.userdata) {
        ALOGE("%s : failed UsrCmmStartCan().", __func__);
    }

    return mClient.userdata;
}


int canlib_destroyInterface(void *userdata)
{
    int ret = CANLIB_SUCCESS;

    if (mClient.userdata == userdata) {
        ret = UsrCmmStop(userdata);
        if (0 != ret) {
            ALOGE("%s : failed. UsrCmmStop() %d", __func__, ret);
            ret = CANLIB_FAILURE;
            return ret;
        }
        mClient.userdata = NULL;
        mClient.callback = NULL;
    } else {
        ALOGE("%s : failed. mismatched userdata.", __func__);
        ret = CANLIB_FAILURE;
    }

    return ret;
}


int canlib_write(void *userdata, int type, struct canfd_frame *candata, uint8_t num)
{
    int ret = CANLIB_SUCCESS;
    int count = 0;
    uint32_t category = CANLIB_CMD_CATEGORY;
    uint32_t opc      = CANLIB_CMD_SND_OPT;
    uint32_t opcExt   = CANLIB_CMD_OPT_EXT;
    uint32_t length   = 0;
    uint32_t size     = 0;
    uint32_t dataSize = 0;
    uint32_t offset   = 0;
    uint32_t total_offset = 0;
    uint8_t *pCmd_candata = NULL;
    uint8_t *pData = NULL;

    //param check.
    if (mClient.userdata != userdata) {
        ALOGE("%s : failed. mismatched userdata.", __func__);
        ret = CANLIB_FAILURE;
        return ret;
    }
    //num(84) check
    if ((uint8_t)CANLIB_MAX_DATANUM < num) {
        ALOGE("%s : failed. over the send data num. %d", __func__, num);
        ret = CANLIB_FAILURE;
        return ret;
    }

    //calculate the the total CAN data size.
    for (count = 0; count < (int)num; count++) {
        size += candata[count].len;
    }
	dataSize = ((uint32_t)CANLIB_FIXED_DATASIZE * (uint32_t)num) + size;

    length = dataSize + CANLIB_CMD_HEADER_SIZE;
    //size(508byte) check
    if ((uint32_t)CANLIB_MAX_DATASIZE < length) {
        ALOGE("%s : failed. over the send data size. %d", __func__, length);
        ret = CANLIB_FAILURE;
        return ret;
    }

    //allocate on the total CAN data size.
    pCmd_candata = (uint8_t *)malloc(length);
    if (NULL == pCmd_candata) {
        ALOGE("%s : failed memory allocation.", __func__);
        ret = CANLIB_FAILURE;
        return ret;
    }
    (void)memset(pCmd_candata, 0, length);

    /*
     * make the sending data.
     */
    //set the sending type.
    switch (type) {
    case CANLIB_NORMAL_SEND:
        pCmd_candata[0] = CANLIB_TYPE_NORMAL;
        break;
    case CANLIB_MULTIPLEXOR_SEND:
        pCmd_candata[0] = CANLIB_TYPE_MULTIPLEXOR;
        break;
    default:
        ALOGE("%s : failed. invalid the send type. %d", __func__, type);
        ret = CANLIB_FAILURE;
        free(pCmd_candata);
        break;
    }
    if (CANLIB_FAILURE == ret) {
        return ret;
    }

    //set the frame num.
    pCmd_candata[1] = num;

    //set the can data.
    pData = &pCmd_candata[2];
    for (count = 0; count < (int)num; count++) {
        if (dataSize < (total_offset + CANLIB_FIXED_DATASIZE + candata[count].len)) {
            ALOGE("%s : failed. data size error. estimation size : %d, actual size %d", __func__, dataSize, (offset + CANLIB_FIXED_DATASIZE + candata[count].len));
            ret = CANLIB_FAILURE;
            break;
        }

        canlib_set_candata((canlib_cmd_candata *)pData, candata[count]);
        offset = ((uint32_t)CANLIB_FIXED_DATASIZE + (uint32_t)(candata[count].len));
        total_offset += offset;

        //next data.
        pData += offset;
    }
    //size check.
    if ((CANLIB_SUCCESS != ret) || (total_offset != dataSize)) {
            free(pCmd_candata);
            ret = CANLIB_FAILURE;
            return ret;
    }

    ret = UsrCmmSend(userdata, category, opc, opcExt, pCmd_candata, length);
    if (0 != ret) {
        ALOGE("%s : failed. UsrCmmSend() %d", __func__, ret);
        ret = CANLIB_FAILURE;
    }

    free(pCmd_candata);

    return ret;
}
