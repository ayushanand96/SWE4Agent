/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHalCAN_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleHalCAN_H_

#include <VehiclePropertyStore.h>
#include "OemVehicleHalCommon.h"
#include "DefaultConfigCAN.h"
#include "vhal_v1_0/VehicleExtCanHal.h"


namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace can {

using namespace std;
using namespace android;
using namespace android::hardware;
using namespace android::hardware::automotive::vehicle;
using namespace vendor;
using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0::can;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;
using VehiclePropValuePtr = recyclable_ptr<VehiclePropValue>;

typedef void (*FUNC)(void* const arg, const int type, const struct canfd_frame candata);

#define VARIABLE_LENGTH_DLC     (255)   // Frame data is Variable length data.
enum{
    DATA_NG = 0,
    DATA_OK,
    DATA_SAME,
    DATA_DLC_ZERO,
    DATA_DLC_VARIABLE_LENGTH,
};

enum{
    KEY_UNKNOWN = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_DOWN_UP,
};

class OemVehicleHalCAN  : public OemVehicleHalCommon , public VehicleExtCanHal{
public:
    OemVehicleHalCAN(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);

    virtual ~OemVehicleHalCAN();
    StatusCode set(const VehiclePropValue& propValue);
    StatusCode setValues(const std::vector<VehiclePropValue> propValue);
    void onCreate() override;
    void initStaticConfig();
    bool setPropertyFromVehicle(const VehiclePropValue& propValue);

    std::vector<VehiclePropConfig> listProperties() const;// override;
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                            StatusCode* const outStatus) override;
    std::vector<VehiclePropValue> getValues(const std::vector<VehiclePropValue> requestedPropValue,
                                                  StatusCode* const outStatus) override;
    std::string getName() const override {return HAL_FUNC_ID_CAN;};

    // A decoded value of any type but STRING goes to the component that
    // owns the property, through this, rather than into the store here.
    void setVehicleRouter(
            const std::function<bool(const VehiclePropValue&)>& route) override
    {
        mRouteToOwner = route;
    }

private:
    VehiclePropertyStore* mPropStore;
    std::function<bool(const VehiclePropValue&)> mRouteToOwner;
    void SetVehicleSignal(const int type, const struct canfd_frame candata);
    int checkCanData(const canfd_frame candata);
    int checkPropValue(const VehiclePropValue& PropValue);

    static void callbackFunc(void* const arg, const int type, const struct canfd_frame candata);
private:
    StatusCode SendKeyCode(const OemVehicleDataParser::VehiclePropData PropData);
    bool checkKeySend(const OemVehicleDataParser::VehiclePropData PropData);

};

}  // can
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_OemVehicleHalCAN_H_
