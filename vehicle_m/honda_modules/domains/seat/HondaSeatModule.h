/*
 * HondaSeatModule — Honda FunctionStore module for the Panasonic vehicle_m
 * VHAL, seat domain (HAPPI VendorVehicleProperty-SEAT r3.05).
 *
 * Registered by makeAllHondaModules() ahead of honda_all_porp, which
 * declares the eight of its properties that have golden AIDL ids.
 *
 * The four CAN writes drive signals HONDA_CUSTOMIZE_DPMS_* (QuickControl)
 * also drives, under the ids signalconf.xml gives them there, so the last
 * write of either property is what goes out. The read signals the two
 * share are defined again over the same bits under ids of this module.
 */
#pragma once

#include <honda/oem/modules/HondaModuleBase.h>

#include <mutex>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

class HondaSeatModule : public HondaModuleBase {
public:
  HondaSeatModule(::honda::oem::VehiclePropertyStore *propStore,
                  ::honda::oem::IVehicleHardware *vehicleHal);
  ~HondaSeatModule() override;

  std::string getName() const override { return "honda_seat"; }

  bool isManagedProperty(int32_t propId) override;

  // Registers the configs, seeds the bindings and publishes the kept
  // user ids.
  void onCreate() override;

  VehiclePropValuePtr get(const VehiclePropValue &request,
                          StatusCode *outStatus) override;
  StatusCode set(const VehiclePropValue &value) override;
  bool setPropertyFromVehicle(const VehiclePropValue &value) override;
  void onPowerStateChanged(bool fullPower) override;
  // The answer signals of MSC_05FB2B95 / MSCAS_05FB2CA3 as elements of
  // HONDA_DR/AS_SEAT_STATUS and HONDA_DR/AS_SEAT_ENABLE (HondaSeatMove.cpp).
  bool signalTarget(int32_t signalId, SignalTarget *out) override;

  // HONDA_SEAT_MEMORY[0..1] as the four signals the sheet's formula gives:
  // NAVI_C_POS1_DA, NAVI_C_POS2_DA, NAVI_C_POS_DA_STME, NAVI_C_POS_DA_STRE.
  static std::vector<int32_t> memorySignals(const std::vector<int32_t> &op);

  // How long an operation stays on NAVI_05FA6F55 before 0 goes out again:
  // one period of the frame.
  static constexpr int32_t kMemoryEventMs = 300;

protected:
  // The CAN writes go out as one frame each through transmitMulti();
  // the other properties take the base path.
  StatusCode sendValue(const HondaBinding &b,
                       const VehiclePropValue &value) override;
  // How long a seat request stays in the frame without an answer that
  // ends it: 95 s (SeatTimeoutControl).
  virtual int32_t holdMs() const { return 95000; }

private:
  // The relative moves and HONDA_DR/AS_SEAT_POS_SET on NAVI_05FB2D55 /
  // NAVI_05FB2E55 (HondaSeatMove.cpp). Seat 0 is the driver's, 1 the other.
  struct MoveRequest {
    bool active = false;
    // SEAT_STATUS as last seen while the request runs; a change ends it.
    int32_t status = -1;
    bool started = false;  // SEAT_STATUS has been 1 at or since the request
    int32_t fields[10] = {};
    uint32_t gen = 0U;
  };
  static constexpr int64_t kMoveKeyCycle = 1;
  static constexpr int64_t kMoveKeyLoss = 2;    // + seat
  static constexpr int64_t kMoveKeyAnswer = 4;  // + seat
  static constexpr int64_t kIndsetLossKey = 6;
  static bool isSeatMove(int32_t propId);
  static bool isSeatRequest(int32_t propId);
  static bool isSeatMoveInput(int32_t propId);
  void seatMoveCreated();
  void seatMoveCycle();
  StatusCode sendMoveFrame(int seat);
  int seatOf(int32_t areaId) const;
  void endMove(int seat);
  bool seatMoveWrite(const VehiclePropValue &value, StatusCode *result);
  void seatMoveTimeout(int seat, uint32_t gen);
  // Watches the answer for the request; the value still goes to the base.
  void takeSeatAnswer(const VehiclePropValue &value);
  void seatAnswerLost(int seat, uint32_t gen);
  void seatMovePower(bool fullPower);
  // MSC_11F8A895 lost: HONDA_SEAT_MANUAL_STATUS[1] (HondaSeatModule.cpp).
  void indsetLost(uint32_t gen);
  // HONDA_SEAT_MANUAL_STATUS with element 1 at its initial value, in
  // communication error.
  void showIndsetLost();

  // AOSP SEAT_MEMORY_SELECT / SEAT_MEMORY_SET on NAVI_C_POS1_DA / POS2_DA
  // (HondaSeatMemory.cpp).
  struct MemoryRequest {
    bool active = false;
    int32_t propId = 0;
    int32_t areaId = 0;
    int pos = 0;      // 0 position 1, 1 position 2
    int32_t raw = 0;  // 1 store, 2 play
    int sent = 0;
    uint32_t gen = 0U;  // mPulseGen of HONDA_SEAT_MEMORY when it was sent
  };
  static constexpr int64_t kMemoryStepKey = 7;
  static constexpr int64_t kMemoryLossKey = 8;  // + frame (0 MSC_11F8A895, 1 MSC_11FA7195)
  static bool isAospSeatMemory(int32_t propId);
  static bool isSeatMemoryInput(int32_t propId);
  void seatMemoryCreated();
  StatusCode seatMemoryWrite(const VehiclePropValue &value);
  void seatMemoryStep(uint32_t gen);
  // Watches the MSC values a write is refused or ended on; the value still
  // goes to the base.
  void takeSeatMemoryInput(const VehiclePropValue &value);
  void seatMemoryLost(int frame, uint32_t gen);
  // Caller holds mMoveMutex.
  bool memoryFailure(int32_t propId, int pos) const;
  // Caller holds mTxMutex.
  void sendMemoryFields(int32_t pos1, int32_t pos2);

  // Taken by set(), the RX thread and the timer thread, before mTxMutex.
  std::mutex mMoveMutex;
  MoveRequest mMove[2];
  int32_t mAnswer[2][2] = {{-1, -1}, {-1, -1}};  // [seat][ACCEPT, STATUS]
  bool mAnswerReceived[2] = {false, false};
  bool mAnswerLost[2] = {false, false};
  uint32_t mAnswerGen[2] = {0U, 0U};
  // The request in the frame, or the last one, was a POS_SET: its rows log.
  bool mLastPosSet[2] = {false, false};
  uint32_t mIndsetGen = 0U;  // under mMoveMutex
  // MSC_11F8A895 lost and not received since; under mMoveMutex.
  bool mIndsetLost = false;
  // Under mMoveMutex: MSC_C_POS1_DA_ST, _POS2_DA_ST, _DPMS_MANUAL_STATE,
  // _DRLGTE_AREA_CID as last received (-1 none), and per frame whether it
  // has been received and whether it is lost.
  int32_t mMemoryIn[4] = {-1, -1, -1, -1};
  bool mMemoryFrameSeen[2] = {false, false};
  bool mMemoryFrameLost[2] = {false, false};
  uint32_t mMemoryFrameGen[2] = {0U, 0U};
  MemoryRequest mMemory;
};

} // namespace modules
} // namespace oem
} // namespace honda

