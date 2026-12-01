/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "ExtendedMessageHandler"
#include <utils/Looper.h>
#include <thread>
#include "ExtendedMessageHandler.h"
#include "Logger.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn ExtendedMessageHandler::ExtendedMessageHandler(const sp<Looper> looper)
 * @brief  Constructs an ExtendedMessageHandler with a given Looper.
 * @param  looper[in] : Looper object.
 */
ExtendedMessageHandler::ExtendedMessageHandler(const sp<Looper> looper) :
    mLooper(looper)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
}

/**
 * @fn ExtendedMessageHandler::ExtendedMessageHandler()
 * @brief  Constructs an ExtendedMessageHandler with a default Looper.
 */

ExtendedMessageHandler::ExtendedMessageHandler()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mLooper = getLooper();
}

/**
 * @fn sp<Looper> ExtendedMessageHandler::getLooper()
 * @brief  Retrieves a Looper object.
 * @return Shared pointer to a Looper object.
 */
sp<Looper> ExtendedMessageHandler::getLooper() const {
    const static sp<Looper> looper = []() {
        sp<Looper> looper = new Looper(false); // allowNonCallbacks

        std::thread{[&](){
            while (true) {
                looper->pollAll(-1); // timeout
            }
        }}.detach();

        return looper;
    }();

    return looper;
}

/**
 * @fn ExtendedMessage ExtendedMessageHandler::obtainMessage()
 * @brief  Creates a new ExtendedMessage.
 * @return New ExtendedMessage.
 */
ExtendedMessage ExtendedMessageHandler::obtainMessage() const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    return ExtendedMessage();
}

/**
 * @fn ExtendedMessage ExtendedMessageHandler::obtainMessage(const int what)
 * @brief  Creates a new ExtendedMessage with a specific type.
 * @param  what[in] : Message type.
 * @return New ExtendedMessage.
 */
ExtendedMessage ExtendedMessageHandler::obtainMessage(const int what) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    return ExtendedMessage(what);
}

/**
 * @fn ExtendedMessage ExtendedMessageHandler::obtainMessage(const int what, const int arg1, const int arg2)
 * @brief  Creates a new ExtendedMessage with specific type and arguments.
 * @param  what[in] : Message type.
 * @param  arg1[in] : First argument.
 * @param  arg2[in] : Second argument.
 * @return New ExtendedMessage.
 */
ExtendedMessage ExtendedMessageHandler::obtainMessage(const int what, const int arg1, const int arg2) const
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    return ExtendedMessage(what, arg1, arg2);
}

/**
 * @fn void ExtendedMessageHandler::sendMessage(const ExtendedMessage& message)
 * @brief  Sends an ExtendedMessage.
 * @param  message[in] : Message to be sent.
 */
void ExtendedMessageHandler::sendMessage(const ExtendedMessage& message)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendMessageDelayed(message, -1 /*uptimeDelay*/);
}

/**
 * @fn void ExtendedMessageHandler::sendEmptyMessage(const int what)
 * @brief  Sends an empty ExtendedMessage with a specific type.
 * @param  what[in] : Message type.
 */
void ExtendedMessageHandler::sendEmptyMessage(const int what)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    sendMessage(ExtendedMessage(what));
}

/**
 * @fn void ExtendedMessageHandler::sendMessageDelayed(const ExtendedMessage& message, const nsecs_t uptimeDelay)
 * @brief  Sends an ExtendedMessage after a specific delay.
 * @param  message[in] : Message to be sent.
 * @param  uptimeDelay[in] : Delay in nanoseconds.
 */
void ExtendedMessageHandler::sendMessageDelayed(const ExtendedMessage& message, const nsecs_t uptimeDelay)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    {
        const std::unique_lock<std::mutex> lock(mMessageStoreLock);
        const uint32_t messageId_bottom = static_cast<uint32_t>(message.getWhat()) & 0x0000FFFFU;
        const uint16_t messageStoreId = static_cast<uint16_t>(messageId_bottom);
        const uint32_t messageId_top = static_cast<uint32_t>(mLatestMessageNo) << 16U;
        const int32_t messageId = static_cast<int32_t>(messageId_top) + static_cast<int32_t>(messageId_bottom);
        const ExtendedMessageEnvelope messageEnvelope = ExtendedMessageEnvelope(
                                                        message,
                                                        static_cast<int32_t>(messageId));

        mMessageStoreMap[static_cast<int16_t>(messageStoreId)][messageId] = messageEnvelope;
        mLatestMessageNo++;
        if (mLatestMessageNo > 0x7FFFU) {
            mLatestMessageNo = 0U;
        }

        APLOGD("Sending message...");
        APLOGD(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
        APLOGD("message id: %d(0x%x)", messageEnvelope.getId(), messageEnvelope.getId());
        APLOGD("message.getWhat(): %s(%d)", getMessageString(message.getWhat()).c_str(), message.getWhat());
        APLOGD("message.getArg1(): %d", message.getArg1());
        APLOGD("message.getArg2(): %d", message.getArg2());
        APLOGD("message.getStringArg1(): %s", message.getStringArg1().c_str());
        APLOGD("delay: %ld", static_cast<unsigned long>(uptimeDelay));
        APLOGD("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<");

        const Message _message = Message(static_cast<int32_t>(messageId));
        if (uptimeDelay > 0) {
            mLooper->sendMessageDelayed(uptimeDelay, this, _message);
        } else {
            mLooper->sendMessage(this, _message);
        }
    }

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void ExtendedMessageHandler::removeMessages(const int what)
 * @brief  Removes all messages of a specific type.
 * @param  what[in] : Message type to be removed.
 */
void ExtendedMessageHandler::removeMessages(const int what)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    {
        const std::unique_lock<std::mutex> lock(mMessageStoreLock);

        const unsigned int messageStoreId_unsigned = static_cast<unsigned int>(what) & 0x0000FFFFU;
        const short messageStoreId = static_cast<short>(messageStoreId_unsigned);

        APLOGD("[%s](%d) target message store has %lu contents. ", __func__, __LINE__, static_cast<unsigned long>(mMessageStoreMap[messageStoreId].size()));

        mMessageStoreMap[messageStoreId].clear();

        // チェック
        if (mMessageStoreMap[messageStoreId].empty()) {
            APLOGD("[%s](%d) target message store is empty. (OK)", __func__, __LINE__);
        } else {
            APLOGE("[%s](%d) target message store still has %lu contents. (NG)", __func__, __LINE__, static_cast<unsigned long>(mMessageStoreMap[messageStoreId].size()));
        }

        mLooper->removeMessages(this, what);
    }
}

/**
 * @fn bool ExtendedMessageHandler::hasMessages(const int what)
 * @brief  Checks if there are any messages of a specific type.
 * @param  what[in] : Message type to check.
 * @return True if there are any messages of the specified type, false otherwise.
 */
bool ExtendedMessageHandler::hasMessages(const int what)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    {
        const std::unique_lock<std::mutex> lock(mMessageStoreLock);

        return hasMessagesLocked(what);
    }
}

/**
 * @fn bool ExtendedMessageHandler::hasMessagesLocked(const int what)
 * @brief  Checks if there are any messages of a specific type (thread-safe).
 * @param  what[in] : Message type to check.
 * @return True if there are any messages of the specified type, false otherwise.
 */
bool ExtendedMessageHandler::hasMessagesLocked(const int what)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    const short messageStoreId = static_cast<short>(what);
    if (mMessageStoreMap[messageStoreId].empty()) {
        APLOGD("target message store is empty.");
        return false;
    } else {
        APLOGD("target message store has %lu contents.", static_cast<unsigned long>(mMessageStoreMap[messageStoreId].size()));
        return true;
    }
}

/**
 * @fn void ExtendedMessageHandler::handleMessage(const Message& _message)
 * @brief  Handles a received message.
 * @param  _message[in] : Message to be handled.
 */
void ExtendedMessageHandler::handleMessage(const Message& _message) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    APLOGD("message.what: %d(%x)", _message.what, _message.what);

    ExtendedMessage message;
    ExtendedMessageEnvelope messageEnvelope;
    {
        const std::unique_lock<std::mutex> lock(mMessageStoreLock);

        const unsigned int messageStoreId_unsigned = static_cast<unsigned int>(_message.what) & 0x0000FFFFU;
        const short messageStoreId = static_cast<short>(messageStoreId_unsigned);
        if (!hasMessagesLocked(static_cast<int32_t>(messageStoreId))) {
            APLOGE("[%s](%d) message store is empty!", __func__, __LINE__);
            return;
        }
        APLOGD("message store id: %d", messageStoreId);

        APLOGD("message store size(before): %lu", static_cast<unsigned long>(mMessageStoreMap[messageStoreId].size()));
        if (mMessageStoreMap[messageStoreId].find(_message.what) == mMessageStoreMap[messageStoreId].end()) {
            // Mapに該当するキー無し
            //   removeMessage()後に起こることがある。Looper側のMessageの削除が間に合っていない？)
            APLOGE("[%s](%d) no message in message store!", __func__, __LINE__);
            return;
        } else {
            messageEnvelope = mMessageStoreMap[messageStoreId][_message.what];
            mMessageStoreMap[messageStoreId].erase(_message.what);
            if (messageEnvelope.getId() != _message.what) {
                // Mapに該当するキーは見つかったが、メッセージIDが異なるケース
                //   異常系。通常は起こりえない
                APLOGE("[%s](%d) message id invalid!", __func__, __LINE__);
                return;
            }
        }
        APLOGD("message store size(after) : %lu", static_cast<unsigned long>(mMessageStoreMap[messageStoreId].size()));

        message = messageEnvelope.getMessage();
    }

    APLOGD("Received message...");
    APLOGD(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
    APLOGD("message id:   %d(0x%x)", messageEnvelope.getId(), messageEnvelope.getId());
    APLOGD("message.getWhat(): %s(%d)", getMessageString(message.getWhat()).c_str(), message.getWhat());
    APLOGD("message.getArg1(): %d", message.getArg1());
    APLOGD("message.getArg2(): %d", message.getArg2());
    APLOGD("message.getStringArg1(): %s", message.getStringArg1().c_str());
    APLOGD("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<");

    handleMessage(message);

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn void ExtendedMessageHandler::handleMessage(const ExtendedMessage& message)
 * @brief  Handles a received extended message.
 * @param  message[in] : Extended message to be handled.
 */
void ExtendedMessageHandler::handleMessage(const ExtendedMessage& message) {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    // Should implemented by sub class
    (void)message.getWhat();

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
}

/**
 * @fn string ExtendedMessageHandler::getMessageString(const int messageId)
 * @brief  Retrieves the string representation of a message.
 * @param  messageId[in] : ID of the message.
 * @return String representation of the message.
 */
string ExtendedMessageHandler::getMessageString(const int messageId) const {
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    // Should implemented on sub class
    (void)messageId;
    const string ret = "Unknown";

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);

    return ret;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor