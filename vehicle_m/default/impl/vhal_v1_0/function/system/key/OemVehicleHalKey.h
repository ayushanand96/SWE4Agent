/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023-2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_Key_OemVehicleHalKey_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_Key_OemVehicleHalKey_H_

#include <functional>
#include <map>
#include <vector>
#include <memory>
#include <unordered_set>
#include <utils/SystemClock.h>
#include <VehiclePropertyStore.h>
#include "DefaultConfigKey.h"
#include "OemVehicleHalCommon.h"
#include <VehicleObjectPool.h>

#define INVALID_FD          (-1)
#define LISTEN_BACKLOG_NUM  (5)
#define POLL_NO_EVENT       (0)
#define INFINITE_TIMEOUT    (-1)
#define WAIT_CONNECT        (0.2*1000000)     // Wait 200ms to Try next connect.
#define BROKEN_PIPE         (32)

#define SET_POLL_FDS_KEY(index,key_event) \
do {                                       \
    gKeyFds[index].fd = gKeyHandler[index].fd;   \
    gKeyFds[index].events=key_event;             \
} while(false);

enum {
    EVENT_HANDLER_INDEX_VHAL = 0,
    EVENT_HANDLER_INDEX_VHAL_EVENT,
    EVENT_HANDLER_INDEX_MAX
};

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Key {

using namespace android::hardware::automotive::vehicle;

constexpr char KEYEVENT_READ_SOCK_PATH[] = "keyhandle_hal_write";

#define HAL_FUNC_ID_KEY "Key"

struct event_handler {
    int fd;               /* file descriptor */
    void *pArg;           /* argument for event handler */
    int type;
};

struct keyEventData{
    int timestamp;
    int action;
    int keycode;
};

class OemVehicleHalKey : public OemVehicleHalCommon {
public:
    using VehiclePropValuePtr = android::hardware::automotive::vehicle::recyclable_ptr<VehiclePropValue>;
    OemVehicleHalKey(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);

    virtual ~OemVehicleHalKey();
    void onCreate();
    void initStaticConfig();
    void setKeyEvent(const VehiclePropValue& propValue) const;
    std::string getName() const {return HAL_FUNC_ID_KEY;};
    StatusCode set(const VehiclePropValue& propValue);

    // A key event goes to the component that owns HW_KEY_INPUT, through
    // this, and is published here only when no component takes it.
    void setVehicleRouter(
            const std::function<bool(const VehiclePropValue&)>& route) override
    {
        mRouteToOwner = route;
    }
private:
    std::function<bool(const VehiclePropValue&)> mRouteToOwner;
    VehiclePropertyStore* mPropStore;

    std::thread mReadSocketThread;
    void makeThread();
    std::atomic<bool> mExit { false };
    void rx_KeyEventThread();

    using MuxGuard = std::lock_guard<std::mutex>;
    mutable std::mutex mLock;
    std::condition_variable mCv;
    mutex mMutex;

    StatusCode init_socket();
    StatusCode init_read(const int index);
    void keyhandlehal_event_handler(const void* const pArg) const;
    StatusCode set_handler(const int index, const int fd, void* const arg);
    void set_poll_fds(const int handler_index);
    static int get_control_socket(const char* const name);
    void keyhandlehal_read_conn(const void* const pArg);
    static int accept_client_req(const int server_fd);
    struct event_handler gKeyHandler[EVENT_HANDLER_INDEX_MAX];
    struct pollfd gKeyFds[EVENT_HANDLER_INDEX_MAX];
    int mvHALDReadFd = INVALID_FD;
    int mvHALDReadServiceFd = INVALID_FD;
//    int mvHALDWriteFd = INVALID_FD;
    mutable std::mutex mReadLock;
    void eventDispatcher(const int type, const void* const pArg);

};

}  // namespace Key
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_Key_OemVehicleHalKey_H_