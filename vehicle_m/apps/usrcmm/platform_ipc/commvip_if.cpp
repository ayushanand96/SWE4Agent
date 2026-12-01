/**************************************************************************************************
 * PASA Confidentiality Notice:
 * This source code and information contained herewith may be legally privileged and confidential
 * Any dissemination, distribution or copy of this source code is strictly prohibited.
 *
 * Copyright (C) 2026, Panasonic Automotive Systems Company of America. All Rights Reserved.
 **************************************************************************************************/
#include "commvip_if.h"

#include <IpcClient.hpp>

#include <atomic>
#include <limits>
#include <memory>
#include <cstring>
#include <cutils/properties.h>

#include <log/log.h>

#define LOG_TAG "SYSCMM::PLATFORM::IPC"

constexpr auto VIP_MODID = 0x112;
constexpr auto GVM_MODID = 0x312;
constexpr auto SOC_GENERAL_MODID = 0x412; // This modid is used by VIP to send same massage for both GVM & PVM
constexpr auto GVM_CMDID = 0x00;

constexpr auto SYSTEM_PROPERTY_IPC_READY = "vendor.ipc.ready";
constexpr auto SYSTEM_PROPERTY_ON = "1";

constexpr auto IPC_OK = 0;
constexpr auto IPC_ERROR = 1;

constexpr auto IPC_MESSAGE_DATASIZE = 512;

struct InnerIpcMessageHeader {
    uint8_t reserved;  /* reserved byte */
    uint8_t category;  /* category byte */
    uint8_t opc_lsb;   /* opc lower byte */
    uint8_t opc_msb;   /* opc upper byte */
};

static std::unique_ptr<ipc::IpcClient> gClientLib = nullptr;
static std::atomic<ipc::ConnectionStatus> gConnectionStatus = ipc::ConnectionStatus::DOWN;
static PRX_CB_FNCT_PTR messageHandler = nullptr;

static void handlerCallback(const ipc::MessageIf& message) {
    if (messageHandler == nullptr) {
        ALOGE("Message handler is NULL");
        return;
    }

    ALOGD("Received IPC message from VIP. SRC: 0x%X, DST: 0x%X, CMDID: 0x%X, DATASIZE: %d",
        (int)message.getSourcePort(),
        (int)message.getDestinationPort(),
        (int)message.getAppID(),
        (int)message.getDataSize()
    );

    if (message.getDataSize() >= sizeof(InnerIpcMessageHeader)) {
        InnerIpcMessageHeader* header = (InnerIpcMessageHeader*)message.getData();

        uint16_t opc_value = ((uint16_t)header->opc_msb << 8) | header->opc_lsb;

        ALOGD("Message Header -> CATEGORY: 0x%X, OPC: 0x%X", (int)header->category, (int)opc_value);

        // Calculate the actual datasize = IPC datasize - Inner Message Header size
        const auto dataSize = message.getDataSize() - sizeof(InnerIpcMessageHeader);
        ALOGD("Message Header -> DATASIZE: %d", (int)dataSize);
        if (dataSize >= 0) {
            uint8_t* rawMsg = (uint8_t*)message.getData();

            COMMVIP_IF_CMD_DATA outerMsg{};
            outerMsg.category = header->category;
            outerMsg.opc = header->opc_lsb;
            outerMsg.extend_opc = header->opc_msb;
            outerMsg.d_length = dataSize;
            if (dataSize > 0) {
                std::memcpy(outerMsg.data, rawMsg + sizeof(InnerIpcMessageHeader), dataSize);
            }

            // Call SYSCMM callback
            messageHandler(&outerMsg);
        } else {
            ALOGE("DATA SIZE does not match size defined in message header!");
        }
    } else {
        ALOGE("ERROR: INVALID DATASIZE. Received message is ignored.");
    }
}

static void notificationHandler(uint16_t notification) {
    switch (notification)
    {
    case ipc::IPC_STATUS::COMM_ENABLED:
        ALOGI("COMM_ENABLED received");
        break;
    case ipc::IPC_STATUS::COMM_DISABLED:
        ALOGE("COMM_DISABLED received");
        break;
    case ipc::IPC_STATUS::SESSION_NOT_ESTABLISHED:
        ALOGE("SESSION_NOT_ESTABLISHED received");
        break;
    default:
        ALOGE("Unexpected notification received: %d", notification);
        break;
    }
}

static void connectionHandler(ipc::ConnectionStatus status) {
    gConnectionStatus.store(status);
    switch (status)
    {
        case ipc::ConnectionStatus::SUCCESS:
            ALOGI("Connection with SS_Ipc established!");

            if (gClientLib == nullptr) {
                // Should not happen
                ALOGE("connectionHandler: IpcClient is NULL");
                return;
            }

            // Set system property for IPC availability
            property_set(SYSTEM_PROPERTY_IPC_READY, SYSTEM_PROPERTY_ON);

            gClientLib->subscribeForPort(
                GVM_MODID,
                [](const ipc::MessageIf& message){ handlerCallback(message); },
                [](uint16_t notification){ notificationHandler(notification); }
            );
            ALOGI("Subscribed for port GVM_MODID=0x%X", GVM_MODID);
            gClientLib->subscribeForPort(
                SOC_GENERAL_MODID,
                [](const ipc::MessageIf& message){ handlerCallback(message); },
                [](uint16_t notification){ notificationHandler(notification); }
            );
            ALOGI("Subscribed for port SOC_GENERAL_MODID=0x%X", SOC_GENERAL_MODID);
            break;
        case ipc::ConnectionStatus::DOWN:
            ALOGE("SS_Ipc disconnected!");
            break;
        case ipc::ConnectionStatus::FATAL_FAILURE:
            ALOGE("SS_Ipc connection failed!");
            break;
        default:
            ALOGE("Unknown connection status: %d", static_cast<int>(status));
            break;
    }
}

int CommVipOpen(PRX_CB_FNCT_PTR prx_cb_fnct) {
    ALOGD("CommVipOpen: START");
    messageHandler = prx_cb_fnct;

    gClientLib = std::make_unique<ipc::IpcClient>();
    gClientLib->initialize([](ipc::ConnectionStatus status){ connectionHandler(status); });

    ALOGD("CommVipOpen: END");
    return IPC_OK;
}

int CommVipSend(COMMVIP_IF_CMD_DATA * pbuf) {
    if (gClientLib == nullptr) {
        ALOGE("CommVipSend: IpcClient is NULL");
        return IPC_ERROR;
    }

    if (pbuf == nullptr) {
        ALOGE("CommVipSend: Data is NULL");
        return IPC_ERROR;
    }

    ALOGI("CommVipSend: Data to send { category: 0x%X, opc: 0x%X, ext_opc: 0x%X, datasize: %d}!",
        (int)pbuf->category, (int)pbuf->opc, (int)pbuf->extend_opc, (int)pbuf->d_length);

    InnerIpcMessageHeader header{};
    header.category = static_cast<uint16_t>(pbuf->category);
    header.opc_lsb = static_cast<uint16_t>(pbuf->opc);
    header.opc_msb = static_cast<uint16_t>(pbuf->extend_opc);

    uint8_t message[IPC_MESSAGE_DATASIZE];
    std::memset(message, 0, IPC_MESSAGE_DATASIZE);

    // copy header
    std::memcpy(message, (uint8_t*)&header, sizeof(InnerIpcMessageHeader));

    // copy data
    if (pbuf->d_length > 0) {
        std::memcpy(message + sizeof(InnerIpcMessageHeader), pbuf->data, pbuf->d_length);
    }

    const auto dataSize = sizeof(InnerIpcMessageHeader) + pbuf->d_length;

    ALOGI("Sending message to VIP DST MODID=0x%X", VIP_MODID);
    bool success = gClientLib->sendMessage(VIP_MODID, GVM_MODID, GVM_CMDID, message, dataSize);
    if (!success) {
        ALOGE("CommVipSend: Failed to send IPC message");
        return IPC_ERROR;
    }

    return IPC_OK;
}
