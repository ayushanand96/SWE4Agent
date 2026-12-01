/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaAospIcbModule — the AOSP properties of
 * HAPPIDesignSpecification(VehicleProperty-ICB) r2.12 with a fixed value or
 * a value from the FCP. See HondaAospIcbModule.cpp.
 */
#pragma once

#include <honda/oem/modules/HondaFcpSource.h>
#include <honda/oem/modules/HondaModuleBase.h>

#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaAospIcbModule : public HondaModuleBase {
public:
  HondaAospIcbModule(::honda::oem::VehiclePropertyStore *propStore,
                     ::honda::oem::IVehicleHardware *vehicleHal,
                     std::shared_ptr<IHondaFcpSource> fcp = makeHondaFcpSource());

  std::string getName() const override { return "honda_aosp_icb"; }
  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;
  // Back at full power (resume): the FCP is read again.
  void onPowerStateChanged(bool fullPower) override;

private:
  struct Shown {
    VehiclePropValue value;
    PropStatus status = PropStatus::ERROR_DEVICE;
  };
  // Requests the FCP items; the answer publishes the INFO_* properties.
  void readFcp();
  // Publishes every INFO_* property from `items` (result 0) or, for any
  // item missing, its fallback with ERROR. Caller holds mMutex.
  void publishInfo(int32_t result, const std::map<std::string, std::string> &items);
  void show(const VehiclePropValue &value, PropStatus status);

  std::shared_ptr<IHondaFcpSource> mFcp;
  std::mutex mMutex;
  std::map<int32_t, Shown> mShown;  // by property id
  uint32_t mReadGen = 0U;           // an answer to an earlier read is dropped
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
