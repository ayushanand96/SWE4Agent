/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_RetryManager_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_RetryManager_H_

#include "ExtendedMessageHandler.h"
#include <unordered_map>
#include "OemVehicleHalIpcCommon.h"
#include "IpcWrapper.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

constexpr int DEFAULT_MAX_RETRY_TIMES      = 5;
constexpr int SYS_RETRY_INTERVAL           = 30;
constexpr int PVM_RETRY_INTERVAL           = 2;

enum {
    INVALID_PARAM = -1,
    RETRY_DISABLE = 0,
    RETRY_ENABLE = 1,
    RETRY_REACH_MAX_TIMES = 2
};

class RetryManager : public ExtendedMessageHandler
{
public:
    RetryManager(sp<ExtendedMessageHandler> const messageHandler);
    void startResponseMonitoring(const ExtendedMessage& retry_message, const ExtendedMessage& timeout_message);
    void retryOrStopResponseMonitoring(const int32_t messageId, const int result);
    void setRetryEnable(const bool isEnable, const int32_t messageId=MSG_ID_MAX);
    int getRetryStatus(const int32_t messageId, const int maxRetryTimes);
    void updateRetryTimes(const int32_t messageId);

private:
    void handleMessage(const ExtendedMessage& message) override;
    string getMessageString(const int32_t messageId) const override;
    void deleteMessages(const int32_t messageId);
    void setRetryEnableImpl(const bool isEnable, const int32_t messageId);
    void initRetryStatus(const int32_t messageId);

    sp<ExtendedMessageHandler> mMessageHandler;

    enum {
        MSG_SET_RETRY_ENABLE = 0,
    };

    struct RetryEvent {
        int currentRetryTimes = -1;
        bool isEnable = false;  /* Disabled by default */
        int retryInterval;
        int timeout_messageId;
        ExtendedMessage retry_message = ExtendedMessage{};
    };

    std::unordered_map<int,RetryEvent> mRetryEvents {
        {MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ,
            RetryEvent{
                .retryInterval = PVM_RETRY_INTERVAL,
                .timeout_messageId = MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT}},
        {MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ,
            RetryEvent{
                .retryInterval = PVM_RETRY_INTERVAL,
                .timeout_messageId = MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT}},
        {MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ,
            RetryEvent{
                .retryInterval = PVM_RETRY_INTERVAL,
                .timeout_messageId = MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT}},
        {MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ,
            RetryEvent{
                .retryInterval = SYS_RETRY_INTERVAL,
                .timeout_messageId = MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT}},
        {MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ,
            RetryEvent{
                .retryInterval = SYS_RETRY_INTERVAL,
                .timeout_messageId = MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT}},
        {MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ,
            RetryEvent{
                .retryInterval = SYS_RETRY_INTERVAL,
                .timeout_messageId = MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT}}
    };
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_utils_RetryManager_H_
