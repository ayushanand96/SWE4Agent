/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_common_OemVehicleHalCommon_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_common_OemVehicleHalCommon_H_

#include <string>
#include <map>
#include <vector>
#include <memory>
#include <utils/SystemClock.h>
#include <thread>
#include <queue>
#include <condition_variable>
#include <linux/can.h>
#include <sys/types.h>
#include <errno.h>
#include <poll.h>
#include <cutils/sockets.h>
#include <sys/un.h>

#include <functional>
#include <IVehicleHardware.h>
#include <VehiclePropertyStore.h>
#include <VehicleObjectPool.h>
#include <OemVehicleHalTypes.h>
#include "OemDefaultConfig.h"

#include "../OemVehicleDataParser.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {

using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace std;
using namespace std::placeholders;

using VehiclePropValuePtr = recyclable_ptr<VehiclePropValue>;
using GetPropertyManagingFunctionNameCallbackType = std::function<std::string(int32_t propId)>;

typedef void (*FUNC)(void* const arg, const int type, const struct canfd_frame candata);

class OemVehicleHalCommon {
public:
    OemVehicleHalCommon(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);

    virtual ~OemVehicleHalCommon();
    virtual VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                                    StatusCode* const outStatus);
    virtual StatusCode set(const VehiclePropValue& propValue);
    virtual void onCreate();
    // virtual void initStaticConfig();
    void initStaticConfig(const ConfigDeclaration vehiclePropertyConfigs[], const size_t size) const;
    void storePropInitialValue(const ConfigDeclaration& config) const;
    virtual bool setPropertyFromVehicle(const VehiclePropValue& propValue);

    /* Hand this component a way to deliver a decoded value to whichever
     * component OWNS the property, instead of writing it itself.
     *
     * A component that decodes the bus is not always the one that
     * registered what it decodes: the HVAC Platform reads Honda's vendor
     * HVAC signals off CAN, while HondaHvacModule registers those
     * properties. Writing straight to PropStore lands the value but
     * skips HondaModuleBase::handleInbound(), and handleInbound() is the
     * ONLY place that calls setStatus(AVAILABLE). A property that never
     * goes through it stays NOT_INITIALIZED, so handleGet() answers
     * NOT_AVAILABLE for ever even though the value is sitting in the
     * store.
     *
     * Default is a no-op, so a component that does not route is
     * unchanged. */
    virtual void setVehicleRouter(
            const std::function<bool(const VehiclePropValue&)>& /*route*/) {}
    virtual bool isOwnedProperty(const int32_t propId);
    virtual bool isManagedProperty(const int32_t propId);

    virtual std::string getName() const {return "none";};


    StatusCode setValues(const std::vector<VehiclePropValue> propValue);
    std::vector<VehiclePropValue> getValues(const std::vector<VehiclePropValue> requestedPropValue,
                                                  StatusCode* const outStatus);// override;

    StatusCode write_CanData(const canfd_frame candata);
    void registerCallback(FUNC callback, void* const arg);
    static void setWriteFd(const int fd);
    void canCallback(const int type, const struct canfd_frame candata);

/* DataParser -s */
    StatusCode ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue, struct canfd_frame &candata);
    bool isCanFrameID(int32_t prop);
    StatusCode getCanFrameID(int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc);
    // The property and element signalconf.xml names for a signal (prop= /
    // index=); INVALID_ARG when it names none.
    StatusCode getSignalTarget(int32_t signal_id, int32_t &prop, int32_t &index);
    StatusCode ConvertCanFrameToVehiclePropValue(struct OemVehicleCanSignalData CanSignalData, struct canfd_frame candata, struct OemVehicleDataParser::VehiclePropData &PropData);
    StatusCode setVehiclePropValue(const VehiclePropertyType data_type, const struct OemVehicleDataParser::VehiclePropData PropData, VehiclePropValue* const outValue);
    StatusCode setCanframeData(uint32_t frame_id, struct canfd_frame candata);
    int  getCanframeData(uint32_t frame_id, uint8_t data_dlc, struct canfd_frame &candata);
    StatusCode get_signal_data_config(const uint32_t frame_id, const int32_t prop, OemVehicleCanSignalData* data_config);
    std::vector< OemVehicleCanSignalData> get_signal_data_map(uint32_t frame_id, uint8_t len);
    bool isKeyCodeSignal(const int32_t prop);
    StatusCode getKeyMapInfo(const int32_t prop, const int value, struct OemVehicleKeyMapData &KeyMap);
    unordered_multimap<uint32_t, OemVehicleCanFrameData> getCanFrameConfig();
    bool CheckAnalizeEnd(OemVehicleCanSignalData SignalData, uint8_t frame_dlc);

/* DataParser -e */
protected:
    void doHalEvent(const VehiclePropValue& propValue) const;
    // onPropertySetError for a property, through the set-error callback
    // CarService registered.
    void doSetErrorEvent(int32_t propId, int32_t areaId, StatusCode code) const;
    VehiclePropValuePool* getValuePool() const;

    /* Holds the value-change events this thread raises while it lives
     * and delivers them when it ends, one per property and area with
     * the last value (OemVehicleHal::beginFrameEvents()). Put one around
     * the decoding of each received frame. */
    class FrameEventScope {
    public:
        explicit FrameEventScope(const OemVehicleHalCommon& hal);
        ~FrameEventScope();
        FrameEventScope(const FrameEventScope&) = delete;
        FrameEventScope& operator=(const FrameEventScope&) = delete;
    private:
        const OemVehicleHalCommon& mHal;
    };
private:
    VehiclePropertyStore* mPropStore;

    IVehicleHardware* mOemVehicleHal;

    std::vector<FUNC> mOemVehicleHalCallBacks;
    std::vector<void*> mOemVehicleHalCanUser;

    void func(FUNC p_func, void* const arg, const int type, const struct canfd_frame candata);

    using MuxGuard = std::lock_guard<std::mutex>;
    mutable std::mutex mWriteLock;

public:
    void registerGetPropertyManagingFunctionNameCallback(const GetPropertyManagingFunctionNameCallbackType callback);
protected:
    std::string getPropertyManagingFunctionName(const int32_t propId);
private:
    GetPropertyManagingFunctionNameCallbackType mGetPropertyManagingFunctionNameCallback;

    bool debug = true;

};

}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_common_OemVehicleHalCommon_H_