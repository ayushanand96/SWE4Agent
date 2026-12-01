#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <string>
#include <atomic>
namespace honda {
namespace oem {
namespace modules {

class HondaAllPorpModule final : public HondaModuleBase {
public:
    HondaAllPorpModule(::honda::oem::VehiclePropertyStore* propStore,
                       ::honda::oem::IVehicleHardware* vehicleHal);
    ~HondaAllPorpModule() override = default;

    std::string getName() const override { return "honda_all_porp"; }
    bool isManagedProperty(const int32_t propId) override;
    void onCreate() override;

    VehiclePropValuePtr get(const VehiclePropValue& request,
                            StatusCode* outStatus) override;

    StatusCode set(const VehiclePropValue& value) override;

    bool setPropertyFromVehicle(const VehiclePropValue& value) override;
};

} // namespace modules
} // namespace oem
} // namespace honda