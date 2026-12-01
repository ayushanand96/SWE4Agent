/**************************************************************************************************
 * Panasonic Automotive Systems Confidentiality Notice:
 * This source code and information contained herewith may be legally privileged and confidential
 * Any dissemination, distribution or copy of this source code is strictly prohibited.
 *
 * Copyright (c) 2026 Panasonic Automotive Systems Co., Ltd. All Rights Reserved.
 **************************************************************************************************/
#include <arpa/inet.h>
#include <byteswap.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <linux/can.h>
#include <netdb.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

static constexpr size_t MAX_PACKET = 4096;

// CANLIB definitions to construct valid CAN IPC message
#define CANLIB_CMD_CATEGORY (0x10U)
#define CANLIB_CMD_RCV_OPT  (0xE9U)

#define CANLIB_DATA_MASK_A (0x000FFFFFU)
#define CANLIB_DATA_MASK_B (0x0003FFFFU)
#define CANLIB_DATA_MASK_C (0xFFF00000U)

#define CANLIB_MASKFLAG_BIT_SHIFT (31)
#define CANLIB_SFF_BIT_SHIFT      (20U)
#define CANLIB_EFF_BIT_SHIFT      (11)
#define CANLIB_SRR_IDE_BIT_SHIFT  (2U)

static void usage(const char* prog)
{
    std::cerr << "Usage: " << prog
              << " [--host <addr>] [--port <port>] [--category <hex>] [--opcode <hex>] [--can-frame <hex>] [--data <b1,b2,...>] [--listen]\n"
              << "  --host       Destination IP or hostname (default: 127.0.0.1)\n"
              << "  --port       UDP port — destination when sending, bind port when listen-only (default: 5353)\n"
              << "  --category   Single byte, hex or decimal (e.g. 0x00)\n"
              << "  --opcode     Single byte, hex or decimal (e.g. 0xe9)\n"
              << "  --can-frame  Provide CAN frame ID hex (e.g. 0x00). With this option [--category] and [--opcode] will be skipped and set to proper values."
              << "  --data       Comma-separated byte values  (e.g. 1,0,0,3,2,0,0,0,4)\n"
              << "  --listen     Receive and print incoming messages (can be combined with send args)\n\n\n"
              << "REQUIRED ARGS:\n"
              << "1. Destination args: (--category AND --opcode) OR --can-frame\n"
              << "2. Message payload: --data\n\n";
}

static uint8_t parse_byte(const std::string& s)
{
    unsigned long val = std::stoul(s, nullptr, 0);
    if (val > 0xFF)
        throw std::range_error("byte value out of range: " + s);
    return static_cast<uint8_t>(val);
}

static uint32_t can_frame_id_set_mask(uint32_t id_in) {
    uint32_t id_out = 0;
    uint32_t tempId1  = 0;
    uint32_t tempId2  = 0;
    uint32_t tempId3  = 0;

    //set the can_id.
    if ((id_in & (~CAN_SFF_MASK)) != 0U) {
        //extended frame
        tempId1 = (id_in & (~CANLIB_DATA_MASK_B)) << CANLIB_SRR_IDE_BIT_SHIFT;
        tempId2 = (id_in & CANLIB_DATA_MASK_B);
        tempId3 = tempId2 | tempId1 | CAN_EFF_FLAG;
        id_out = bswap_32(tempId3);
    } else {
        //standard frame
        tempId1 = (id_in << CANLIB_SFF_BIT_SHIFT) & (~CANLIB_DATA_MASK_A);
        id_out = bswap_32(tempId1);
    }

    return id_out;
}

static std::vector<uint8_t> parse_data(const std::string& s)
{
    std::vector<uint8_t> result;
    std::stringstream ss(s);
    std::string token;
    while (std::getline(ss, token, ',')) {
        if (!token.empty())
            result.push_back(parse_byte(token));
    }
    return result;
}

static void print_packet(const uint8_t* buf, ssize_t n, const char* peer_ip, int peer_port)
{
    std::printf("\n[%s:%d] received %zd bytes\n", peer_ip, peer_port, n);
    if (n < 2) {
        std::printf("  (packet too short to decode)\n");
        return;
    }
    std::printf("  category : 0x%02x\n", buf[0]);
    std::printf("  opcode   : 0x%02x\n", buf[1]);
    if (n > 2) {
        std::printf("  data (%zd bytes):", n - 2);
        for (ssize_t i = 2; i < n; ++i)
            std::printf(" 0x%02x", buf[i]);
        std::putchar('\n');
    }
    std::fflush(stdout);
}

int main(int argc, char* argv[])
{
    std::string host = "127.0.0.1";
    int port     = 8989;
    int category = -1;
    int opcode   = -1;
    int can_frame_id = -1;
    std::string data_str;
    bool listen_mode = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--listen") {
            listen_mode = true;
        } else {
            if (i + 1 >= argc) {
                std::cerr << "Error: Missing value for " << arg << "\n\n";
                usage(argv[0]);
                return 1;
            }
            std::string val = argv[++i];
            if      (arg == "--host")      host     = val;
            else if (arg == "--port")      port     = std::stoi(val);
            else if (arg == "--category")  category = static_cast<int>(std::stoul(val, nullptr, 0));
            else if (arg == "--opcode")    opcode   = static_cast<int>(std::stoul(val, nullptr, 0));
            else if (arg == "--can-frame") can_frame_id = static_cast<int>(std::stoul(val, nullptr, 0));
            else if (arg == "--data")      data_str = val;
            else {
                std::cerr << "Error: Unknown argument: " << arg << "\n\n";
                usage(argv[0]);
                return 1;
            }
        }
    }

    if (can_frame_id >= 0) {
        category = CANLIB_CMD_CATEGORY;
        opcode = CANLIB_CMD_RCV_OPT;
    }

    bool send_mode = (category >= 0 && opcode >= 0 && !data_str.empty());

    if (listen_mode && !send_mode) {
        std::cerr << "Error: '--listen' should be combined with send args!\n\n";
        usage(argv[0]);
        return 1;
    }

    if (!send_mode && !listen_mode) {
        std::cerr << "Error: provide send args (--category, --opcode, --data) and --listen if you want to see incoming GVM IPC messages.\n\n";
        usage(argv[0]);
        return 1;
    }

    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) { std::perror("socket"); return 1; }

    if (send_mode) {
        // Build payload: [category] [opcode] [data...]
        std::vector<uint8_t> payload;
        payload.push_back(static_cast<uint8_t>(category));
        payload.push_back(static_cast<uint8_t>(opcode));

        std::vector<uint8_t> data = parse_data(data_str);
        if (can_frame_id >= 0) {
            // CAN IPC MESSAGE DATA STRUCTURE
            // data[0] - number of frames to send
            // data[1-4] - CAN frame ID
            // data[5] - CAN frame data length
            // data[6-n] - CAN data

            uint32_t can_frame_id_masked = can_frame_id_set_mask(static_cast<uint32_t>(can_frame_id));
            uint8_t number_of_frames_to_send = 1;

            // frames num
            payload.push_back(number_of_frames_to_send);
            // Insert ID as bytes
            const uint8_t* p = reinterpret_cast<const uint8_t*>(&can_frame_id_masked);
            payload.insert(payload.end(), p, p + sizeof(uint32_t));
            // datasize
            payload.push_back((uint8_t)data.size());
        }
        payload.insert(payload.end(), data.begin(), data.end());

        std::printf("Payload (%zu bytes): ", payload.size());
        for (size_t i = 0; i < payload.size(); ++i)
            std::printf("%s0x%02x", i ? " " : "", payload[i]);
        std::putchar('\n');

        struct addrinfo hints{};
        hints.ai_family   = AF_INET;
        hints.ai_socktype = SOCK_DGRAM;
        struct addrinfo* res = nullptr;
        int rc = getaddrinfo(host.c_str(), nullptr, &hints, &res);
        if (rc != 0) {
            std::cerr << "getaddrinfo: " << gai_strerror(rc) << "\n";
            close(fd);
            return 1;
        }

        struct sockaddr_in addr{};
        std::memcpy(&addr, res->ai_addr, res->ai_addrlen);
        addr.sin_port = htons(static_cast<uint16_t>(port));
        freeaddrinfo(res);

        ssize_t sent = sendto(fd, payload.data(), payload.size(), 0,
                              reinterpret_cast<struct sockaddr*>(&addr),
                              sizeof(addr));
        if (sent < 0) {
            std::perror("sendto");
            close(fd);
            return 1;
        }
        std::printf("Sent %zd bytes to %s:%d\n", sent, host.c_str(), port);

        if (!listen_mode) {
            close(fd);
            return 0;
        }
        std::printf("Waiting for incoming messages (Ctrl+C to stop) ...\n");
        std::fflush(stdout);
    }

    // Receive loop
    uint8_t buf[MAX_PACKET];
    while (true) {
        struct sockaddr_in peer{};
        socklen_t peer_len = sizeof(peer);
        ssize_t n = recvfrom(fd, buf, sizeof(buf), 0,
                             reinterpret_cast<struct sockaddr*>(&peer), &peer_len);
        if (n < 0) { std::perror("recvfrom"); continue; }

        char peer_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &peer.sin_addr, peer_ip, sizeof(peer_ip));
        print_packet(buf, n, peer_ip, ntohs(peer.sin_port));
    }

    close(fd);
    return 0;
}
