/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_ExtendedMessageHandler_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_ExtendedMessageHandler_H_

#include <utils/Looper.h>   // for Looper and MessageHandler class
#include <mutex>
#include <map>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace std;
using namespace android;

struct ExtendedMessage {
    public:
        ExtendedMessage() { }
        explicit ExtendedMessage(const int32_t w) :
            what(w) { }
        ExtendedMessage(const int32_t w, const int32_t _arg1, const int32_t _arg2) :
            what(w),
            arg1(_arg1),
            arg2(_arg2) { }
        ExtendedMessage(const ExtendedMessage &m) :
            what(m.what),
            arg1(m.arg1),
            arg2(m.arg2),
            stringArg1(m.stringArg1) { }
        ExtendedMessage(const int32_t w, const string& _stringArg) :
            what(w),
            stringArg1(_stringArg) { }

        ExtendedMessage& operator=(const ExtendedMessage& message)
        {
            this->what = message.what;
            this->arg1 = message.arg1;
            this->arg2 = message.arg2;
            this->stringArg1 = message.stringArg1;
            return *this;
        }
        void setWhat(const int32_t msg) {
            what = msg;
        }
        void setArg1(const int32_t arg) {
            arg1 = arg;
        }
        void setArg2(const int32_t arg) {
            arg2 = arg;
        }
        void setStringArg1(const string arg) {
            stringArg1 = arg;
        }
        int32_t getWhat() const {
            return what;
        }
        int32_t getArg1() const {
            return arg1;
        }
        int32_t getArg2() const {
            return arg2;
        }
        string getStringArg1() const {
            return stringArg1;
        }

    private:
        // Additional parameter
        int32_t what = 0;
        int32_t arg1 = -1;
        int32_t arg2 = -1;
        string stringArg1 = "";
};

class ExtendedMessageHandler : public MessageHandler {
    private:
        class ExtendedMessageEnvelope {
            public:
                ExtendedMessageEnvelope() :
                    message(ExtendedMessage()),
                    id(-1) {}
                ExtendedMessageEnvelope(const ExtendedMessage &_message, const int32_t _id) :
                    message(_message),
                    id(_id) {}
                ExtendedMessageEnvelope(const ExtendedMessageEnvelope &envelope) :
                    message(envelope.message),
                    id(envelope.id) {}

                ExtendedMessageEnvelope& operator=(const ExtendedMessageEnvelope& envelope)
                {
                    this->message = envelope.message;
                    this->id = envelope.id;
                    return *this;
                }
                ExtendedMessage getMessage() const {
                    return message;
                }
                int32_t getId() const {
                    return id;
                }

            private:
                ExtendedMessage message;
                int32_t id;
        };

    public:
        ExtendedMessageHandler(const sp<Looper> looper);
        ExtendedMessageHandler();

        sp<Looper> getLooper() const;

        ExtendedMessage obtainMessage() const;
        ExtendedMessage obtainMessage(const int32_t what) const;
        ExtendedMessage obtainMessage(const int32_t what, const int32_t arg1, const int32_t arg2) const;

        void handleMessage(const Message& message) override;
        virtual void handleMessage(const ExtendedMessage& message);

        void sendEmptyMessage(const int32_t what);
        void sendMessage(const ExtendedMessage& message);
        void sendMessageDelayed(const ExtendedMessage& message, const nsecs_t uptimeDelay);

        void removeMessages(const int32_t what);
        bool hasMessages(const int32_t what);

        virtual string getMessageString(const int32_t messageId) const;

    private:
        bool hasMessagesLocked(const int32_t what);

        sp<Looper> mLooper;

        // Extended Message Store
        std::mutex mMessageStoreLock;
        std::map<short, std::map<int32_t, ExtendedMessageEnvelope>> mMessageStoreMap;
        unsigned short mLatestMessageNo = 0U;
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_ExtendedMessageHandler_H_