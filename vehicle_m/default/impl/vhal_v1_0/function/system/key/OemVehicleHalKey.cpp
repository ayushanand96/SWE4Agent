/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "OemVehicleHalKey"
#include <android/log.h>
#include <android-base/macros.h>
#include <log/log.h>
#include <cerrno>
#include "OemVehicleHalKey.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Key {

#define UNUSED(x) ((void)(x))

/**
 * @fn OemVehicleHalKey::OemVehicleHalKey(VehiclePropertyStore* propStore, IVehicleHardware* VehicleHal)
 * @brief  Constructs for OemVehicleHalKey.
 * @param  propStore[in] : Pointer to the VehiclePropertyStore.
 * @param  VehicleHal[in] : Pointer to the VehicleHal.
 */
OemVehicleHalKey::OemVehicleHalKey(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal), mPropStore(propStore)
{
    initStaticConfig();
    (void)memset(gKeyHandler, 0, sizeof(gKeyHandler));
    (void)memset(gKeyFds, 0, sizeof(gKeyFds));
}

/**
 * @fn OemVehicleHalKey::~OemVehicleHalKey()
 * @brief  Destructs for OemVehicleHalKey.
 */
OemVehicleHalKey::~OemVehicleHalKey()
{
    return;
}

void OemVehicleHalKey::onCreate()
{
    makeThread();
}

void OemVehicleHalKey::initStaticConfig()
{
    for(auto& cfg : kVehiclePropertiesKey){
        // ALOGI("[%s](%d) registering property: %d", __func__, __LINE__, (int)cfg->config.prop);
        const VehiclePropertyStore::TokenFunction tokenFunction = nullptr;
        mPropStore->registerProperty(cfg.config, tokenFunction);
    }
}

StatusCode OemVehicleHalKey::set(const VehiclePropValue& propValue)
{
    StatusCode ret = StatusCode::OK;
    ret = OemVehicleHalCommon::set(propValue);
    return ret;
}

void OemVehicleHalKey::setKeyEvent(const VehiclePropValue& propValue) const
{
    doHalEvent(propValue);
}

void OemVehicleHalKey::makeThread()
{
    mReadSocketThread = std::thread(&OemVehicleHalKey::rx_KeyEventThread, this);
}

// Receive thread.
void OemVehicleHalKey::rx_KeyEventThread()
{
    StatusCode ret = StatusCode::OK;
    int i = 0;
    ret = init_socket();
    if(StatusCode::OK != ret) {
        ALOGE("%s(%d):[ERR][OUT] ret = %d", __FUNCTION__,__LINE__, ret );
        return;
    }

    int poll_ret = 0;
    char errmsg[256];
    (void)memset(gKeyFds, 0, sizeof(gKeyFds));
    SET_POLL_FDS_KEY(EVENT_HANDLER_INDEX_VHAL, static_cast<short>(POLLIN));

    while (!mExit) {
        poll_ret = poll(gKeyFds, EVENT_HANDLER_INDEX_MAX, INFINITE_TIMEOUT);
        if (poll_ret < 0) {
            if (errno == EINTR) {
                /*
                 * poll() interrupted.
                 * must be keeping wait here.
                 */
            } else {
                (void)strerror_r(errno, errmsg, sizeof(errmsg));
                ALOGE("%s poll() failed (%d, %s).", __FUNCTION__, errno, errmsg);
            }
        }
        for (i = 0; i < EVENT_HANDLER_INDEX_MAX; i++) {
            if ((static_cast<uint16_t>(gKeyFds[i].revents) & static_cast<uint16_t>(POLLIN)) != 0U) {
                if (0 <= poll_ret) {
                    eventDispatcher(gKeyHandler[i].type, gKeyHandler[i].pArg);
                }
            }
            gKeyFds[i].revents = POLL_NO_EVENT;
        }
    }

    return;
}

StatusCode OemVehicleHalKey::init_socket()
{
    StatusCode ret = StatusCode::INTERNAL_ERROR;

    errno = 0;
    (void)signal(SIGPIPE, SIG_IGN);
    errno = 0;
    (void)signal(SIGUSR1, SIG_IGN);
    errno = 0;
    (void)signal(SIGUSR2, SIG_IGN);
    errno = 0;
    (void)signal(SIGQUIT, SIG_IGN);
    errno = 0;
    (void)signal(SIGCHLD, SIG_IGN);
    errno = 0;
    (void)signal(SIGALRM, SIG_IGN);
    errno = 0;
    (void)signal(SIGINT, SIG_IGN);

    ret = init_read(EVENT_HANDLER_INDEX_VHAL);
    if (ret != StatusCode::OK) {
        ALOGE("%s(%d) event initialize failed", __FUNCTION__, __LINE__);
        return ret;
    }
    return ret;
}

StatusCode OemVehicleHalKey::init_read(const int index)
{
    mvHALDReadFd = INVALID_FD;
    mvHALDReadFd = get_control_socket(KEYEVENT_READ_SOCK_PATH);
    if (mvHALDReadFd < STDIN_FILENO) {
        ALOGE("%s(%d): failed to get control socket.",__FUNCTION__,__LINE__);
        return StatusCode::INTERNAL_ERROR;
    }
    const StatusCode ret = StatusCode::OK;
    (void)set_handler(index, mvHALDReadFd, NULL);

    return ret;
}

int OemVehicleHalKey::get_control_socket(const char* const name)
{
    int sock_fd = INVALID_FD;
    char errmsg[256];
    sock_fd = android_get_control_socket(name);

    if (sock_fd < STDIN_FILENO) {
        (void)strerror_r(errno, errmsg, sizeof(errmsg));
        ALOGE("%s (%d)android_get_ctrl_socket() failed. (%d, %s)", __FUNCTION__, __LINE__, errno, errmsg);
        sock_fd = INVALID_FD;
    } else {
        int ret = 0;
        ret = listen(sock_fd, LISTEN_BACKLOG_NUM);
        if (ret < 0) {
            (void)strerror_r(errno, errmsg, sizeof(errmsg));
            ALOGE("%s listen() failed. (%d, %s)", __FUNCTION__, errno, errmsg);
            (void)close(sock_fd);
            sock_fd = INVALID_FD;
        }
    }
    return sock_fd;
}

StatusCode OemVehicleHalKey::set_handler(const int index, const int fd, void* const arg)
{
    if ((index < 0) || (index >= EVENT_HANDLER_INDEX_MAX))
    {
        return StatusCode::INTERNAL_ERROR;
    }

    gKeyHandler[index].pArg = arg;
    gKeyHandler[index].fd = fd;
    gKeyHandler[index].type = index;

    return StatusCode::OK;
}

void OemVehicleHalKey::eventDispatcher(const int type, const void* const pArg)
{
    switch(type){
        case EVENT_HANDLER_INDEX_VHAL:
        {
            keyhandlehal_read_conn(pArg);
            break;
        }
        case EVENT_HANDLER_INDEX_VHAL_EVENT:
        {
            keyhandlehal_event_handler(pArg);
            break;
        }
        default:
            break;
    }
    return;
}

void OemVehicleHalKey::keyhandlehal_read_conn(const void* const pArg)
{
    UNUSED(pArg);

    if (mvHALDReadServiceFd >= STDIN_FILENO) {
        ALOGW("Reconnect from Other function. (%d)", mvHALDReadServiceFd);
        (void)close(mvHALDReadServiceFd);
    }
    if (mvHALDReadFd < STDIN_FILENO) {
        ALOGE("%s failed to get control socket, reconnected.", __FUNCTION__);
        (void)init_read(EVENT_HANDLER_INDEX_VHAL);
        return;
    }

    mvHALDReadServiceFd = accept_client_req(mvHALDReadFd);
    if (mvHALDReadServiceFd < STDIN_FILENO) {
        ALOGE("failed to accept vhaldaemon event");
    }

    (void)set_handler(EVENT_HANDLER_INDEX_VHAL_EVENT, mvHALDReadServiceFd, (void *)&mvHALDReadServiceFd);
    set_poll_fds(EVENT_HANDLER_INDEX_VHAL_EVENT);
    return;
}

int OemVehicleHalKey::accept_client_req(const int server_fd)
{
    int fd = INVALID_FD;
    struct sockaddr_un client;
    socklen_t len = sizeof(client);
    (void)memset(&client, 0, sizeof(client));
    char errmsg[256];

    while (true) {
        fd = accept(server_fd, (struct sockaddr *)&client, &len);
        if (fd < 0) {
            if ((errno != EINTR) && (errno != EAGAIN)) {
                (void)strerror_r(errno, errmsg, sizeof(errmsg));
                ALOGE("%s(%d): accept() failed (%d, %s)",__FUNCTION__, __LINE__, errno, errmsg);
                fd = INVALID_FD;
                break;
            }
        } else {
            break;
        }
    }
    return fd;
}

void OemVehicleHalKey::set_poll_fds(const int handler_index)
{
    if( INVALID_FD < handler_index ){
        SET_POLL_FDS_KEY(handler_index, static_cast<short>(POLLIN));
    }
}

void OemVehicleHalKey::keyhandlehal_event_handler(const void* const pArg) const
{
    const int fd = *(const int *)pArg;
    struct keyEventData msg;
    (void)memset(&msg, 0, sizeof(msg));

    if (INVALID_FD == fd) {
        ALOGE("%s failed. vHALDReadFd does not open yet.", __FUNCTION__);
        return ;
    }
    ssize_t len = 0;
    char errmsg[256];
    const MuxGuard g(mReadLock);

    len = read(fd, &msg, sizeof(msg));
    if (len < (ssize_t)sizeof(msg)) {
        (void)strerror_r(errno, errmsg, sizeof(errmsg));
        ALOGE("%s failed to read (%d, %s)", __FUNCTION__, errno, errmsg);
        (void)close(fd);
        return ;
    }
    const auto propValue = createVehiclePropValueVec(VehiclePropertyType::INT32_VEC, 3U);

    propValue->timestamp = msg.timestamp;
    propValue->areaId = (int)(VehicleArea::GLOBAL);
    propValue->status = (VehiclePropertyStatus::AVAILABLE);
    propValue->prop = (int)(Aosp_VehicleProperty::HW_KEY_INPUT);
    propValue->value.int32Values[0] = msg.action;
    propValue->value.int32Values[1] = msg.keycode;
    propValue->value.int32Values[2] = (int)(VehicleDisplay::MAIN);

    if (mRouteToOwner && mRouteToOwner(*propValue)) {
        return;
    }
    setKeyEvent(*propValue);
    return;
}

}  // namespace Key
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor