/**************************************************************************************************
 * PASA Confidentiality Notice:
 * This source code and information contained herewith may be legally privileged and confidential
 * Any dissemination, distribution or copy of this source code is strictly prohibited.
 *
 * Copyright (C) 2026, Panasonic Automotive Systems Company of America. All Rights Reserved.
 **************************************************************************************************/
#include "commvip_if.h"

#include <cstdint>
#include <cstdio>
#include <string>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include <atomic>
#include <limits>
#include <memory>
#include <cstring>
#include <thread>
#include <cutils/properties.h>

#include <log/log.h>

#define LOG_TAG "TEST::IPC::SIMULATOR"

constexpr auto SYSTEM_PROPERTY_IPC_READY = "vendor.ipc.ready";
constexpr auto SYSTEM_PROPERTY_ON = "1";

constexpr auto IPC_OK = 0;
constexpr auto IPC_ERROR = 1;

constexpr auto PORT = 8989;
constexpr auto IPC_MESSAGE_DATASIZE = 512;

static PRX_CB_FNCT_PTR messageHandler = nullptr;
static int gFd = -1;


static struct sockaddr_in lastSender{};

static void startListening() {
    uint8_t buf[IPC_MESSAGE_DATASIZE];
    const int catOpcSize = 2;

    while (true) {
        socklen_t peer_len = sizeof(struct sockaddr_in);

        ssize_t n = recvfrom(gFd, buf, sizeof(buf), 0, reinterpret_cast<struct sockaddr*>(&lastSender), &peer_len);

        if (n <= 0) {
            ALOGE("ERROR: recvfrom. Listener EXIT");
            return;
        }
        if (n < catOpcSize) {
            ALOGI("  (packet too short to decode)\n");
            continue;
        }
        if (n > IPC_MESSAGE_DATASIZE) {
            ALOGE("ERROR: Messaget too large");
            continue;
        }

        uint8_t* data = buf + catOpcSize;

        ALOGI("Received IPC message category : 0x%02x, opcode : 0x%02x", buf[0], buf[1]);

        if (n > 2) {
            ALOGI("  data (%zd bytes):", n - 2);
            for (ssize_t i = 0; i < n; ++i) {
                ALOGI(" 0x%02x", data[i]);
            }
        }

        if (messageHandler == nullptr) {
            ALOGE("Message handler is NULL. Listener EXIT");
            return;
        }

        int dataSize = n - catOpcSize;

        COMMVIP_IF_CMD_DATA outerMsg{};
        outerMsg.category = buf[0];
        outerMsg.opc = buf[1];
        outerMsg.extend_opc = 0;
        outerMsg.d_length = dataSize;
        if (dataSize > 0) {
            std::memcpy(outerMsg.data, data, dataSize);
        }

        // Call SYSCMM callback
        messageHandler(&outerMsg);
    }
}

int CommVipOpen(PRX_CB_FNCT_PTR prx_cb_fnct) {
    ALOGD("CommVipOpen: START");
    messageHandler = prx_cb_fnct;

    gFd = socket(AF_INET, SOCK_DGRAM, 0);
    if (gFd < 0) {
        ALOGE("ERROR: socket failed, errno=%d (%s)", errno, strerror(errno));
        return 1;
    }

    struct sockaddr_in bind_addr{};
    bind_addr.sin_family      = AF_INET;
    bind_addr.sin_addr.s_addr = INADDR_ANY;
    bind_addr.sin_port        = htons(static_cast<uint16_t>(PORT));

    if (bind(gFd, reinterpret_cast<struct sockaddr*>(&bind_addr), sizeof(bind_addr)) < 0) {
        ALOGE("ERROR: bind failed, errno=%d (%s)", errno, strerror(errno));
        close(gFd);
        return 1;
    }

    ALOGI("Listening on UDP port %d ...\n", PORT);

    std::thread([](){ startListening(); }).detach();

    // Set system property for IPC availability
    property_set(SYSTEM_PROPERTY_IPC_READY, SYSTEM_PROPERTY_ON);

    ALOGD("CommVipOpen: END");
    return IPC_OK;
}

int CommVipSend(COMMVIP_IF_CMD_DATA * pbuf) {
    if (pbuf == nullptr) {
        ALOGE("CommVipSend: Data is NULL");
        return IPC_ERROR;
    }

    ALOGI("CommVipSend: Data to send { category: 0x%X, opc: 0x%X, ext_opc: 0x%X, datasize: %d}!",
        (int)pbuf->category, (int)pbuf->opc, (int)pbuf->extend_opc, (int)pbuf->d_length);

    ALOGD("CommVipSend: Trying to send message to last sender");
    std::vector<uint8_t> message;
    message.push_back(static_cast<uint8_t>(pbuf->category));
    message.push_back(static_cast<uint8_t>(pbuf->opc));

    for (int i = 0; i < pbuf->d_length; i++) {
        message.push_back(pbuf->data[i]);
    }

    socklen_t peer_len = sizeof(struct sockaddr_in);
    sendto(gFd, message.data(), message.size(), 0, reinterpret_cast<struct sockaddr*>(&lastSender), peer_len);

    return IPC_OK;
}
