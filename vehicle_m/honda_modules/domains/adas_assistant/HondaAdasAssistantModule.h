/*
 * HondaAdasAssistantModule.h — Vehicle_Property-ADAS_Assistant r1.00: the
 * two MVC view requests a voice command makes, HONDA_MVC_VIEW_SET and
 * HONDA_MVC_VIEW_CHANGE_SET, on MVC_0B45AA71 / NAVI_0B45AA70.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <mutex>
#include <string>

namespace honda {
namespace oem {
namespace modules {

class HondaAdasAssistantModule : public HondaModuleBase {
public:
  HondaAdasAssistantModule(::honda::oem::VehiclePropertyStore *propStore,
                           ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaAdasAssistantModule() override;

  std::string getName() const override { return "honda_adas_assistant"; }

  bool isManagedProperty(int32_t propId) override;
  void onCreate() override;
  VehiclePropValuePtr get(const VehiclePropValue &request, StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;

private:
  enum Row { kRowDispStatus, kRowChangeValid, kRowSw, kRowCancel, kRowReq, kRowCount };

  PropStatus viewStatus() const;
  PropStatus changeStatus() const;
  void publish();
  void lost(uint32_t gen);
  StatusCode pulse(Row row, int32_t raw);
  void endPulse(Row row, uint32_t gen);

  // Taken by the RX thread, set() and the timer thread.
  mutable std::mutex mMutex;
  int32_t mRows[kRowCount] = {-1, -1, 0, 0, 0};
  bool mReceived = false;
  bool mLost = false;
  uint32_t mLossGen = 0U;
  uint32_t mPulseGen[kRowCount] = {};
  int mShown[2] = {-1, -1};
};

}  // namespace modules
}  // namespace oem
}  // namespace honda
