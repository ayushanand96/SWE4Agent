/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvac_OemVehicleHalHvac_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvac_OemVehicleHalHvac_H_

#include <map>
#include <vector>
#include <memory>
#include <unordered_set>
#include <utils/SystemClock.h>
#include <VehiclePropertyStore.h>
#include "DefaultConfigHvac.h"
#include "OemVehicleHalCommon.h"
#include "vhal_v1_0/VehicleExtHvacHal.h" // Add Vendor Extension

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace hvac {

using namespace android;
using namespace android::hardware;
using namespace android::hardware::automotive::vehicle;
using namespace vendor;
using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0::hvac;
using namespace std::placeholders;
constexpr int32_t VALUE_INVALID = -5;
constexpr float VALUE_INVALID_FLOAT = -5.0F;

class OemVehicleHalHvac : public OemVehicleHalCommon, public VehicleExtHvacHal {
public:
    OemVehicleHalHvac(VehiclePropertyStore* const propStore,
                      IVehicleHardware* const VehicleHal);

    virtual ~OemVehicleHalHvac();
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                            StatusCode* const outStatus) override;
    StatusCode set(const VehiclePropValue& propValue) override;
    void onCreate() override;
    void initStaticConfig();
    bool setPropertyFromVehicle(const VehiclePropValue& propValue) override;
    bool isOwnedProperty(const int32_t propId) override;
    bool isManagedProperty(const int32_t propId) override;
    std::string getName() const override {return HAL_FUNC_ID_HVAC;};

public:
    void setValues(const std::vector<VehicleExtHvacPropValue> values) override;
    void setClientState(const VehicleExtHvacClientState state) override;

private:
    VehiclePropertyStore* mPropStore;
    VehicleExtHvacClientState mClientState;
    std::map<std::pair<int32_t, int32_t>, bool> mGrayOutMap;
    bool mIsSteeringEquipped;
    bool mIsHeaterEquipped;
    bool mIsSeatVentEquipped;
    int32_t mTempSettingRange;
    // Properties another component registered first; this one leaves their
    // config and initial value alone.
    std::unordered_set<int32_t> mRegisteredElsewhere;

    int32_t setGrayOut(const int32_t propId, const int32_t areaId, const int32_t value);
    float setGrayOut(const int32_t propId, const int32_t areaId, const float value);
    StatusCode checkParam(const VehiclePropValue& propValue);
    void setMemberVarBasedOnGCC();
    void setVehiclePropConfig(const ConfigDeclaration& it);
    void initStaticConfigTypeA();
    void initStaticConfigTypeB();
    bool isUnequipped(const int32_t propId) const;
    void registerUnlessRegistered(const VehiclePropConfig& cfg);
    bool isRegisteredElsewhere(const int32_t propId) const;
};

}  // namespace hvac
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_hvac_OemVehicleHalHvac_H_