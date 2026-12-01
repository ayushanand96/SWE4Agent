/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHal_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHal_H_

#include <cstdint>
#include <map>
#include <unordered_map>
#include <utility>
#include <vector>
#include <memory>
#include <ConcurrentQueue.h>
#include <RecurrentTimer.h>
#include <android-base/parseint.h>
#include <android-base/stringprintf.h>
#include "OemVehicleHalCommon.h"
#include "OemVehicleHalFunctionStore.h"
#include "OemVehicleDataParser.h"

/* CAN */
#include <sys/socket.h>
#include <linux/can.h>
#define INVALID_FD          (-1)
#define LISTEN_BACKLOG_NUM  (5)
#define POLL_NO_EVENT       (0)
#define INFINITE_TIMEOUT    (-1)
#define WAIT_CONNECT        (200000U)     // Wait 200ms to Try next connect.
#define BROKEN_PIPE         (32)
#define HAL_FUNC_ID_CAN "can"

#define SET_POLL_FDS(index,hal_event) \
do {                                       \
    gFds[index].fd = gHandler[index].fd;   \
    gFds[index].events=hal_event;          \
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

using namespace android;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace std::placeholders;

constexpr char VEHICLEHAL_READ_SOCK_PATH[] = "vehicle_hald_write";
constexpr char VEHICLEHAL_WRITE_SOCK_PATH[] = "vehicle_hald_read";

struct canQueueData{
    int type;
    struct canfd_frame candata;
};
struct event_handler {
    int fd;               /* file descriptor */
    void *pArg;           /* argument for event handler */
    int type;
};

class OemVehicleHal : public IVehicleHardware {
public:
    OemVehicleHal();

   ~OemVehicleHal();

    //  Methods from VehicleHal
    std::vector<VehiclePropConfig> getAllPropertyConfigs() const override;
    StatusCode getValues(std::shared_ptr<const GetValuesCallback> callback, const std::vector<GetValueRequest>& requests) const override;
    StatusCode setValues(std::shared_ptr<const SetValuesCallback> callback, const std::vector<SetValueRequest>& requests) override;
    DumpResult dump(const std::vector<std::string>& options) override;
    StatusCode checkHealth() override;
    void registerOnPropertyChangeEvent(std::unique_ptr<const PropertyChangeCallback> callback) override;
    void registerOnPropertySetErrorEvent(std::unique_ptr<const PropertySetErrorCallback> callback) override;
    void onCreate();
    bool setPropertyFromVehicle(const VehiclePropValue& propValue);
    void execDoHalEvent(const VehiclePropValue& propValue);
    void execSetErrorEvent(int32_t propId, int32_t areaId, StatusCode code);
    /* Value-change events raised on the calling thread between these two
     * are held and delivered at endFrameEvents(), one per property and
     * area, carrying its last value; HW_KEY_INPUT, HW_ROTARY_INPUT and
     * HW_CUSTOM_INPUT keep every value. A component that decodes a
     * received frame signal by signal brackets the frame with them, so a
     * property built from several signals reaches subscribers once per
     * frame. Calls nest; events of other threads are not held, and a held
     * event older than one already delivered for its property and area is
     * dropped. */
    void beginFrameEvents();
    void endFrameEvents();
    // An event and the number it was raised under (onValueChangeCallback).
    using NumberedEvent = std::pair<uint64_t, VehiclePropValue>;
    StatusCode updateSampleRate(int32_t propId, int32_t areaId, float sampleRate) override;

    VehiclePropValuePool* getValuePool() const {return mValuePool.get();};

private:
    using PropIdAreaId = android::hardware::automotive::vehicle::PropIdAreaId;
    using PropIdAreaIdHash = android::hardware::automotive::vehicle::PropIdAreaIdHash;

    template <class CallbackType, class RequestType>
    struct RequestWithCallback {
        RequestType request;
        std::shared_ptr<const CallbackType> callback;
    };

    template <class CallbackType, class RequestType>
    class PendingRequestHandler {
      public:
        PendingRequestHandler(OemVehicleHal* hardware);

        void addRequest(RequestType request, std::shared_ptr<const CallbackType> callback);

        void stop();

      private:
        OemVehicleHal* mHardware;
        std::thread mThread;
        ConcurrentQueue<RequestWithCallback<CallbackType, RequestType>> mRequests;

        void handleRequestsOnce();

        const std::shared_ptr<VehiclePropValuePool> mValuePool;
    };

    std::mutex mCommonLock;
    std::shared_ptr<VehiclePropValuePool> mValuePool;
    std::shared_ptr<VehiclePropertyStore> mPropStore;
    std::unique_ptr<RecurrentTimer> mRecurrentTimer;
    std::vector<OemVehicleHalCommon*> mOemVehicleHalFunctions;
    OemVehicleHalFunctionStore* mOemVehicleHalFunctionStore;

    std::unique_ptr<const PropertyChangeCallback> mOnPropertyChangeCallback;
    std::unique_ptr<const PropertySetErrorCallback> mOnPropertySetErrorCallback GUARDED_BY(mCommonLock);
    std::unordered_map<PropIdAreaId, std::shared_ptr<RecurrentTimer::Callback>, PropIdAreaIdHash> mRecurrentActions GUARDED_BY(mCommonLock);
    // PendingRequestHandler is thread-safe.
    mutable PendingRequestHandler<GetValuesCallback, GetValueRequest> mPendingGetValueRequests;
    mutable PendingRequestHandler<SetValuesCallback, SetValueRequest> mPendingSetValueRequests;

    bool debug = true;

    VhalResult<VehiclePropValuePtr> getValue(const VehiclePropValue& value) const;
    VhalResult<void> setValue(const VehiclePropValue& value);
    void onValueChangeCallback(const VehiclePropValue& value);
    void deliverNumbered(std::vector<NumberedEvent> events);
    // Taken after mCommonLock, never before it.
    std::mutex mDeliverLock;
    // The number of the last event delivered, per property and area.
    std::unordered_map<int64_t, uint64_t> mDelivered;
    GetValueResult handleGetValueRequest(const GetValueRequest& request);
    SetValueResult handleSetValueRequest(const SetValueRequest& request);
    bool isOwnedProperty(OemVehicleHalCommon* funcHal, int32_t propId) const;

    /* Whether this component answers for propId, by either declaration:
     * isOwnedProperty() for the Panasonic components, isManagedProperty()
     * for the Honda domain modules. */
    bool claimsProperty(OemVehicleHalCommon* funcHal, int32_t propId) const;

    //for dump
    std::string dumpAllProperties();
    std::string dumpOnePropertyByConfig(int rowNumber, const VehiclePropConfig& config);
    std::string dumpOnePropertyById(const int32_t propId, const int32_t areaId);
    std::string dumpHelp();
    std::string dumpListProperties();
    std::string dumpSpecificProperty(const std::vector<std::string>& options);
    std::string dumpSetProperties(const std::vector<std::string>& options);
    android::base::Result<void> checkArgumentsSize(const std::vector<std::string>& options, size_t minSize);

    template <typename T>
    android::base::Result<T> safelyParseInt(int index, const std::string& s) {
        T out;
        if (!::android::base::ParseInt(s, &out)) {
            return android::base::Error() << android::base::StringPrintf(
                           "non-integer argument at index %d: %s\n", index, s.c_str());
        }
        return out;
    }
    android::base::Result<float> safelyParseFloat(int index, const std::string& s);
    std::vector<std::string> getOptionValues(const std::vector<std::string>& options, size_t* index);
    android::base::Result<VehiclePropValue> parseSetPropOptions(const std::vector<std::string>& options);
    android::base::Result<std::vector<uint8_t>> parseHexString(const std::string& s);

private: /* CAN */
    void makeThread();
    void releaceThread();
    std::atomic<bool> mExit { false };
    std::thread mThread;
    std::thread mReadSocketThread;
    std::thread mWriteSocketThread;
    std::queue<canQueueData> mCanQueue;
    using MuxGuard = std::lock_guard<std::mutex>;
    mutable std::mutex mLock;
    std::condition_variable mCv;
    mutex mMutex;
    void rx_canThread();
    void rx_canDaemonThread();
    void tx_canDaemonThread();
    void SetCanQueue(const int type, const canfd_frame candata);
    void GetCanQueue(canQueueData &candata);
    void EraseFirstCanQueue();
    StatusCode init_vehicle_socket();
    StatusCode init_vehicled_read(const int index);
    void vehiclehal_event_handler(const void* const pArg);
    StatusCode set_handler(const int index, const int fd, void* const arg);
    void set_poll_fds(const int handler_index);
    static int get_control_socket(const char* const name);
    void vehiclehal_handle_read_conn(const void* const pArg);
    static int accept_client_req(const int server_fd);
    struct event_handler gHandler[EVENT_HANDLER_INDEX_MAX];
    struct pollfd gFds[EVENT_HANDLER_INDEX_MAX];
    int mvHALDReadFd = INVALID_FD;
    int mvHALDReadServiceFd = INVALID_FD;
    int mvHALDWriteFd = INVALID_FD;
    mutable std::mutex mReadLock;

    void eventDispatcher(const int type, const void* const pArg);
    void reconnected();
    std::vector<OemVehicleHalCommon*> mOemVehicleHalCanUser;

    OemVehicleDataParser *mDataParser;
    void initFrameData();

public:
    std::vector<OemVehicleHalCommon*> getAllFunctions();
    std::vector<OemVehicleHalCommon*> getCanUser();
    void setCanUser(OemVehicleHalCommon* const user);
    // A frame that did not come through vehiclehald (a Meter frame the
    // Meter link forwards), decoded on the CAN receive thread with the rest.
    void queueCanFrame(const int type, const canfd_frame& candata) { SetCanQueue(type, candata); }

    StatusCode ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue, struct canfd_frame &candata);
    bool isCanFrameID(const int32_t prop);
    StatusCode getCanFrameID(const int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc);
    StatusCode getSignalTarget(const int32_t signal_id, int32_t &prop, int32_t &index);
    StatusCode ConvertCanFrameToVehiclePropValue(const struct OemVehicleCanSignalData CanSignalData, const struct canfd_frame candata, struct OemVehicleDataParser::VehiclePropData &PropData);
    StatusCode setVehiclePropValue(const VehiclePropertyType data_type, const OemVehicleDataParser::VehiclePropData PropData, VehiclePropValue* const outValue);
    StatusCode setCanframeData(const uint32_t frame_id, const struct canfd_frame candata);
    int  getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata);
    StatusCode get_signal_data_config(const uint32_t frame_id, const int32_t prop, OemVehicleCanSignalData* const data_config);
    std::vector< OemVehicleCanSignalData> get_signal_data_map(const uint32_t frame_id, const uint8_t len);
    bool isKeyCodeSignal(const int32_t prop);
    StatusCode getKeyMapInfo(const int32_t prop, const int value, struct OemVehicleKeyMapData &KeyMap);
    unordered_multimap<uint32_t, OemVehicleCanFrameData> getCanFrameConfig();
    bool CheckAnalizeEnd(const OemVehicleCanSignalData SignalData, const uint8_t frame_dlc);
};

}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_OemVehicleHal_H_
