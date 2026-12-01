/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaMeterUniCommLink.cpp — the link to the METER unit for the
 * Transport::IPC_METER properties, over a UniComm Connection resolved by
 * name.
 *
 * The connection is "Honda.VHAL.to.Meter.unicomm" in
 * /vendor/etc/honda/honda_meter_connections.json. Its transport, peer
 * address and policy (reconnect, CRC, write-queue depth) come from that
 * file, so moving it between VSOCK, a Unix socket or TCP changes no code.
 * Without the file, or without that name in it, nothing is attached and
 * the IPC_METER properties stay store-only.
 *
 * Each UniComm frame carries one HondaMeterMessage, already encoded by
 * the bridge; the serializer below passes the bytes through untouched.
 * The link runs its own Asio thread: the VHAL service has no dispatcher
 * loop to share.
 */
#define LOG_TAG "HondaMeterUniCommLink"

#include <honda/oem/modules/HondaMeterLink.h>

#include <log/log.h>
#include <unicomm/connection_config.hpp>

#include <unistd.h>

#include <memory>
#include <string>

namespace {

namespace unicomm = io::async::unicomm;
namespace cfg = io::async::unicomm::config;

constexpr const char* kConfigPath = "/vendor/etc/honda/honda_meter_connections.json";
constexpr const char* kConnectionName = "Honda.VHAL.to.Meter.unicomm";

struct HondaMeterFrame {
    std::vector<uint8_t> bytes;
};

struct HondaMeterFrameSerializer {
    static std::vector<uint8_t> serialize(const HondaMeterFrame& frame) {
        return frame.bytes;
    }

    static HondaMeterFrame deserialize(const std::vector<uint8_t>& data) {
        return HondaMeterFrame{data};
    }
};

using Connection =
        unicomm::Connection<HondaMeterFrame, HondaMeterFrameSerializer>;

class HondaMeterUniCommLink final : public honda::oem::modules::IHondaMeterLink {
public:
    // False = no configuration for the connection; the link stays unused.
    bool open() {
        // fromFile() is only reached for a file that exists, so a missing
        // file is a log line rather than a parse error.
        if (access(kConfigPath, R_OK) != 0) {
            ALOGW("%s not readable; IPC_METER properties stay store-only",
                  kConfigPath);
            return false;
        }
        mRuntime = std::make_shared<unicomm::AsioReactorRuntime>(
                unicomm::AsioReactorRuntime::ThreadingModel::DedicatedThread);
        mRuntime->start();

        auto provider = cfg::JsonConnectionConfigProvider::fromFile(kConfigPath);

        mConnection = cfg::makeConfiguredConnection<HondaMeterFrame,
                                                    HondaMeterFrameSerializer>(
                mRuntime, provider, kConnectionName, "HONDA_VHAL_METER");
        if (!mConnection) {
            ALOGW("%s has no connection %s", kConfigPath, kConnectionName);
            mRuntime->stop();
            mRuntime.reset();
            return false;
        }
        mConnection->registerReceiveCallback([this](const HondaMeterFrame& frame) {
            if (mReceiver) {
                mReceiver(frame.bytes);
            }
        });
        mConnection->registerFrameRejectedCallback([](const std::string& reason) {
            ALOGW("%s frame rejected: %s", kConnectionName, reason.c_str());
        });
        mConnection->registerMessageDroppedCallback([](const std::string& reason) {
            ALOGW("%s message dropped: %s", kConnectionName, reason.c_str());
        });
        return true;
    }

    void connect() { mConnection->connect(); }

    bool send(const std::vector<uint8_t>& bytes) override {
        if (!mConnection || !mConnection->isConnected()) {
            return false;
        }
        mConnection->sendMessage(HondaMeterFrame{bytes});
        return true;
    }

    // attachMeterLink() calls this before connect(), so the callback is
    // in place before the runtime thread can deliver a frame.
    void setReceiver(Receiver receiver) override { mReceiver = std::move(receiver); }

private:
    std::shared_ptr<unicomm::AsioReactorRuntime> mRuntime;
    std::shared_ptr<Connection> mConnection;
    Receiver mReceiver;
};

}  // namespace

extern "C" void honda_meter_link_start() {
    // Lives for the process: the bridge holds a reference to it.
    static HondaMeterUniCommLink* sLink = nullptr;

    if (sLink != nullptr) {
        return;
    }
    auto* link = new HondaMeterUniCommLink();

    if (!link->open()) {
        delete link;
        return;
    }
    sLink = link;
    if (honda::oem::modules::attachMeterLink(*sLink)) {
        sLink->connect();
    }
}
