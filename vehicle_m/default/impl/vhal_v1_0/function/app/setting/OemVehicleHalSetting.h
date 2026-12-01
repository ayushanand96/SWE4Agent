/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_setting_OemVehicleHalSetting_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_setting_OemVehicleHalSetting_H_

#include <map>
#include <vector>
#include <memory>
#include <unordered_set>
#include <utils/SystemClock.h>
#include <VehiclePropertyStore.h>
#include "OemVehicleHalCommon.h"
#include "DefaultConfigSetting.h"
#include <VehicleObjectPool.h>
//#include "../../system/can/OemVehicleDataParser.h"
//#include "../../system/can/OemVehicleCanInfoDefine.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace setting {

using namespace android;
using namespace android::hardware::automotive::vehicle;
//using namespace can;

using VehiclePropData = OemVehicleDataParser::VehiclePropData;

class OemVehicleHalSetting : public OemVehicleHalCommon {
public:
    using VehiclePropValuePtr = recyclable_ptr<VehiclePropValue>;
    OemVehicleHalSetting(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal);

    virtual ~OemVehicleHalSetting();
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
        StatusCode* const outStatus) override;
    StatusCode set(const VehiclePropValue& propValue);
    bool isOwnedProperty(const int32_t propId) override;
    std::string getName() const override {return "setting";};
    void onCreate();
    bool setPropertyFromVehicle(const VehiclePropValue& propValue);

private:
    bool mIsRevIlumiMode = false;
    bool mIsRevDimmerCancel = false;
    int32_t mPcsIllumi = 0;
    //CID 5681246: (#2 of 2): MISRA C++-2008 Expressions (MISRA C++-2008 Rule 5-0-4)
    //CID 5681212: (#2 of 2): MISRA C++-2008 Lexical Conventions (MISRA C++-2008 Rule 2-13-3)
    // ILUMIMDE_D_ACTL_CBCM_ILLUMSTATUS, DIMMERCANCEL_CBCM_ILLUMSTATUS
    static const uint32_t CBCM_ILLUM_STATUS_CAN_ID = 0x09FU;
    // SET_DISTNCUNIT, SET_FUELUNIT
    static const uint32_t BCM_CUSTOMIZE_STATUS_02_CAN_ID = 0x485U;
    StatusCode setSettingPropertyFromVehicle(const VehiclePropData &PropData);
    StatusCode updateSpeedDistanceUnit(const VehiclePropData &PropData);
    StatusCode updateFuelUnit(const VehiclePropData &PropData);
    StatusCode updateNightModeStatus(const VehiclePropData &PropData);
    StatusCode updateTPMSUnit(const VehiclePropData &PropData);
    VehiclePropValuePtr createIntPropertyValue(const int32_t propId, const int32_t value);
    StatusCode SendKeyCode(const VehiclePropData PropData);
//    int32_t convertVehiclePropValueToCANDefine(const int propValue);
    int checkCanData(canfd_frame candata);
    void SetVehicleSignal(int type, struct canfd_frame candata);
    static void callbackFunc(void* const arg, const int type, const struct canfd_frame candata);
    bool checkKeySend(VehiclePropData PropData);
    VehiclePropertyStore* mPropStore;
//    can::OemVehicleDataParser *mDataParser;
    std::vector<int> mIllumStatusValue;
    bool checkChangeValueProperty(const Aosp_VehicleProperty propId, const int valueChange);
    VehiclePropValuePtr createStringPropertyValue(const VehicleProperty1 propId,const std::string& value);
    StatusCode setNightModeVehicleProperty(const int value);
};

}  // namespace setting
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_setting_OemVehicleHalSetting_H_
