/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "RetryManager"
#include "RetryManager.h"
#include "Logger.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

RetryManager::RetryManager(sp<ExtendedMessageHandler> const messageHandler)
:mMessageHandler(messageHandler)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
}

string RetryManager::getMessageString(const int32_t messageId) const
{
    string ret = "";

    switch (messageId) {
        case MSG_SET_RETRY_ENABLE:                             ret = "MSG_SET_RETRY_ENABLE"; break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ:    ret = "MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ"; break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ:      ret = "MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ";break;
        case MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ:   ret = "MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ";break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ:    ret = "MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ";break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ:      ret = "MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ";break;
        case MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ:   ret = "MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ";break;
        case MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT:       ret = "MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT"; break;
        case MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT:         ret = "MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT";break;
        case MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT:      ret = "MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT";break;
        case MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT:       ret = "MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT";break;
        case MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT:         ret = "MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT";break;
        case MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT:      ret = "MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT";break;
        default:                                               ret = "Unknown"; break;
    }
    return ret;
}

void RetryManager::handleMessage(const ExtendedMessage& message)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    APLOGI("[%s](%d) message.getWhat(): %s(%d)", __func__, __LINE__, getMessageString(message.getWhat()).c_str(), message.getWhat());
    switch (message.getWhat()) {
        case MSG_SET_RETRY_ENABLE:
            setRetryEnableImpl(((message.getArg1() > 0) ? true : false), message.getArg2());
            break;
        case MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT:
        case MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT:
        case MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT:
        case MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT:
        case MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT:
        case MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT:
            mMessageHandler->sendMessage(message);
            break;
        default:
            APLOGW("Unknown message: %d", message.getWhat());
            break;
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

int RetryManager::getRetryStatus(const int32_t messageId, const int maxRetryTimes)
{
    if (mRetryEvents.find(messageId) == mRetryEvents.end()) {
        APLOGE("Error: Message ID %d is not defined.", messageId);
        return INVALID_PARAM;
    }

    const RetryEvent temp = mRetryEvents[messageId];
    if (temp.isEnable != true) {
        return RETRY_DISABLE;
    }
    return static_cast<int>((temp.currentRetryTimes <= maxRetryTimes) ? RETRY_ENABLE : RETRY_REACH_MAX_TIMES);
}

void RetryManager::updateRetryTimes(const int32_t messageId)
{
    if (mRetryEvents.find(messageId) == mRetryEvents.end()) {
        APLOGE("Error: Message ID %d is not defined.", messageId);
        return;
    }

    mRetryEvents[messageId].currentRetryTimes++;
    if (mRetryEvents[messageId].currentRetryTimes > 0) {
        APLOGI("[%s](%d) retry %s, times:%d", __func__, __LINE__, getMessageString(messageId).c_str(), mRetryEvents[messageId].currentRetryTimes);
    }
}

/* For OemVehicleHalIpc */
void RetryManager::startResponseMonitoring(const ExtendedMessage& retry_message, const ExtendedMessage& timeout_message)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mRetryEvents.find(retry_message.getWhat()) == mRetryEvents.end()) {
        APLOGE("Error: Message ID %d is not defined.", retry_message.getWhat());
        return;
    }

    mRetryEvents[retry_message.getWhat()].retry_message = retry_message;
    sendMessageDelayed(timeout_message, seconds_to_nanoseconds(static_cast<nsecs_t>(mRetryEvents[retry_message.getWhat()].retryInterval)));
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

void RetryManager::retryOrStopResponseMonitoring(const int32_t messageId, const int result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mRetryEvents.find(messageId) == mRetryEvents.end()) {
        APLOGE("Error: Message ID %d is not defined.", messageId);
        return;
    }

    if (IPC_RET_OK != result) {
        /* In the case of response NG, retry after delay. */
        mMessageHandler->sendMessageDelayed(mRetryEvents[messageId].retry_message, seconds_to_nanoseconds(static_cast<nsecs_t>(mRetryEvents[messageId].retryInterval)));
    } else {
        initRetryStatus(messageId);
    }
    /* Response OK: need to delete, Response NG: retry after delay, so also need to delete */
    deleteMessages(mRetryEvents[messageId].timeout_messageId);
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

void RetryManager::deleteMessages(const int32_t messageId)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    if (hasMessages(messageId)) {
        APLOGD("[%s](%d) remove success.", __func__, __LINE__);
        removeMessages(messageId);
    } else {
        APLOGD("[%s](%d) The message is not in queue.", __func__, __LINE__);
    }
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

void RetryManager::initRetryStatus(const int32_t messageId)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mRetryEvents.find(messageId) == mRetryEvents.end()) {
        APLOGE("Error: Message ID %d is not defined.", messageId);
        return;
    }

    mRetryEvents[messageId].currentRetryTimes = -1;
    mRetryEvents[messageId].retry_message = ExtendedMessage{};
    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

void RetryManager::setRetryEnable(const bool isEnable, const int32_t messageId)
{
    if (mRetryEvents.find(messageId) == mRetryEvents.end()) {
        APLOGE("Error: Message ID %d is not defined.", messageId);
        return;
    }

    sendMessage(obtainMessage(MSG_SET_RETRY_ENABLE, static_cast<int>(isEnable), messageId));
}

void RetryManager::setRetryEnableImpl(const bool isEnable, const int32_t messageId)
{
    if (mRetryEvents.find(messageId) == mRetryEvents.end()) {
        APLOGE("Error: Message ID %d is not defined.", messageId);
        return;
    }

    if (messageId != MSG_ID_MAX ) {
        mRetryEvents[messageId].isEnable = isEnable;
        if (!isEnable) {
            /* Delete existing messages in the queue when set to disabled */
            deleteMessages(mRetryEvents[messageId].timeout_messageId);
        }
    } else {
        for (auto& event : mRetryEvents) {
            event.second.isEnable = isEnable;
            if (!isEnable) {
                deleteMessages(mRetryEvents[event.first].timeout_messageId);
            }
        }
    }
}
/* For OemVehicleHalIpc End */

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
