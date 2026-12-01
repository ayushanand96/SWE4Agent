/*
 * HondaSeatModule — seat domain module for the Panasonic vehicle_m VHAL.
 *
 * Source: HAPPIDesignSpecification(VendorVehicleProperty-SEAT)_r3.05.xlsx
 *
 *   HONDA_SEAT_MEMORY       NAVI_05FA6F55, the sheet's formula; an operation
 *                           is on the frame for kMemoryEventMs, then 0
 *   HONDA_FOB_USERID        NAVI_11FA6E55
 *   HONDA_USER_ID           NAVI_05FA7055
 *   HONDA_DIGIKEY_USERID    NAVI_11FAB555
 *                           the last value written is kept across +B off
 *                           and sent at start and resume; a data reset
 *                           clears it
 *   HONDA_SEAT_MEMORY_RESULT, _FOB_RECALL_STATUS, _MANUAL_STATUS,
 *   _LAST_POSITION          read from MSC_11F8A895 / MSC_11FA7195; 2000 ms
 *                           without the frame shows the initial value
 *   HONDA_SEAT_BACKREST_ANGLE_1_POS_SET, _FORE_AFT_POS_SET, _HEIGHT_POS_SET,
 *   HONDA_DR_SEAT_POS_SET, HONDA_AS_SEAT_POS_SET
 *                           NAVI_05FB2D55 / NAVI_05FB2E55 (HondaSeatMove.cpp)
 *   HONDA_DR_SEAT_STATUS, HONDA_AS_SEAT_STATUS, HONDA_DR_SEAT_ENABLE,
 *   HONDA_AS_SEAT_ENABLE    read from MSC_05FB2B95 / MSCAS_05FB2CA3; 2000 ms
 *                           without the frame shows the initial value
 */
#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "HondaSeatModule"

#include "HondaSeatModule.h"
#include "DefaultConfigHondaSeat.h"

#include <algorithm>

namespace honda {
namespace oem {
namespace modules {

namespace {

constexpr int32_t kSeatMemory = static_cast<int32_t>(0x2541B080);
constexpr int32_t kCommLossMs = 2000;
constexpr int32_t kManualStatus = static_cast<int32_t>(0x2541B085);
// HONDA_SEAT_MANUAL_STATUS[1], MSC_C_INDSET_CMD on MSC_11F8A895; [0] comes
// from MSC_11FA7195, whose loss the base judges.
constexpr int32_t kIndsetCmdSignal = static_cast<int32_t>(0x2541E015);

// HAPPI "Expected Log Output" rows, RAW values, on a change. The
// SEAT_MEMORY rows are the four signals the formula gives.
constexpr LogOutput kLog_HONDA_SEAT_LAST_POSITION[] = {
    {"MSC_C_LAST_POSITION = %d", 0, false},
};
constexpr LogOutput kLog_HONDA_SEAT_MEMORY[] = {
    {"C_POS1_DA = %d", 0, false},
    {"C_POS2_DA = %d", 1, false},
    {"C_POS_DA_STME = %d", 2, false},
    {"C_POS_DA_STRE = %d", 3, false},
};
constexpr LogOutput kLog_HONDA_FOB_USERID[] = {
    {"C_FOB1_SEAT_ID = %d", 0, false},
    {"C_FOB2_SEAT_ID = %d", 1, false},
};
constexpr LogOutput kLog_HONDA_USER_ID[] = {
    {"C_SEAT_ID = %d", 0, false},
    {"C_USER_GUEST = %d", 1, false},
    {"C_USER_AUTH = %d", 2, false},
};
constexpr LogOutput kLog_HONDA_SEAT_MEMORY_RESULT[] = {
    {"C_POS1_DA_ST = %d", 0, false},
    {"C_POS2_DA_ST = %d", 1, false},
    {"C_POS1_DA_RE = %d", 2, false},
    {"C_POS2_DA_RE = %d", 3, false},
};
constexpr LogOutput kLog_HONDA_SEAT_FOB_RECALL_STATUS[] = {
    {"C_DPMSENTRY1 = %d", 0, false},
    {"C_DPMSENTRY2 = %d", 1, false},
};
constexpr LogOutput kLog_HONDA_SEAT_MANUAL_STATUS[] = {
    {"C_DPMS_MANUAL_STATE = %d", 0, false},
    {"C_INDSET_CMD = %d", 1, false},
};
constexpr LogOutput kLog_HONDA_DIGIKEY_USERID[] = {
    {"NAVI_C_DIGIKEY1_SEAT_ID = %d", 0, false},
    {"NAVI_C_DIGIKEY2_SEAT_ID = %d", 1, false},
    {"NAVI_C_DIGIKEY3_SEAT_ID = %d", 2, false},
    {"NAVI_C_DIGIKEY4_SEAT_ID = %d", 3, false},
    {"NAVI_C_DIGIKEY5_SEAT_ID = %d", 4, false},
    {"NAVI_C_DIGIKEY6_SEAT_ID = %d", 5, false},
    {"NAVI_C_DIGIKEY7_SEAT_ID = %d", 6, false},
    {"NAVI_C_DIGIKEY8_SEAT_ID = %d", 7, false},
    {"NAVI_C_DIGIKEY9_SEAT_ID = %d", 8, false},
    {"NAVI_C_DIGIKEY10_SEAT_ID = %d", 9, false},
    {"NAVI_C_DIGIKEY11_SEAT_ID = %d", 10, false},
    {"NAVI_C_DIGIKEY12_SEAT_ID = %d", 11, false},
    {"NAVI_C_DIGIKEY13_SEAT_ID = %d", 12, false},
    {"NAVI_C_DIGIKEY14_SEAT_ID = %d", 13, false},
    {"NAVI_C_DIGIKEY15_SEAT_ID = %d", 14, false},
    {"NAVI_C_DIGIKEY16_SEAT_ID = %d", 15, false},
};

// Write ranges: the sheets' value tables, else the signal's width.
constexpr HondaWriteCheck kCheck_HONDA_SEAT_MEMORY[] = {
    {0, 4, "HONDA_SEAT_MEMORY[0] Out Of Range"},
    {0, 4, "HONDA_SEAT_MEMORY[1] Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_FOB_USERID[] = {
    {0, 10, "HONDA_FOB_USERID[0] Out Of Range"},
    {0, 10, "HONDA_FOB_USERID[1] Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_USER_ID[] = {
    {0, 10, "HONDA_USER_ID[0] Out Of Range"},
    {0, 1, "HONDA_USER_ID[1] Out Of Range"},
    {0, 3, "HONDA_USER_ID[2] Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_DIGIKEY_USERID[] = {
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
    {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"}, {0, 15, "HONDA_DIGIKEY_USERID Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_SEAT_BACKREST_ANGLE_1_POS_SET[] = {
    {-127, 127, "HONDA_SEAT_BACKREST_ANGLE_1_POS_SET Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_SEAT_FORE_AFT_POS_SET[] = {
    {-383, 383, "HONDA_SEAT_FORE_AFT_POS_SET Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_SEAT_HEIGHT_POS_SET[] = {
    {-127, 127, "HONDA_SEAT_HEIGHT_POS_SET Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_DR_SEAT_POS_SET[] = {
    {0, 1, "HONDA_DR_SEAT_POS_SET[0] Out Of Range"},   {0, 2, "HONDA_DR_SEAT_POS_SET[1] Out Of Range"},
    {0, 1, "HONDA_DR_SEAT_POS_SET[2] Out Of Range"},   {0, 127, "HONDA_DR_SEAT_POS_SET[3] Out Of Range"},
    {0, 1, "HONDA_DR_SEAT_POS_SET[4] Out Of Range"},   {0, 127, "HONDA_DR_SEAT_POS_SET[5] Out Of Range"},
    {0, 1, "HONDA_DR_SEAT_POS_SET[6] Out Of Range"},   {0, 127, "HONDA_DR_SEAT_POS_SET[7] Out Of Range"},
    {0, 1, "HONDA_DR_SEAT_POS_SET[8] Out Of Range"},   {0, 127, "HONDA_DR_SEAT_POS_SET[9] Out Of Range"},
};
constexpr HondaWriteCheck kCheck_HONDA_AS_SEAT_POS_SET[] = {
    {0, 1, "HONDA_AS_SEAT_POS_SET[0] Out Of Range"},   {0, 2, "HONDA_AS_SEAT_POS_SET[1] Out Of Range"},
    {0, 1, "HONDA_AS_SEAT_POS_SET[2] Out Of Range"},   {0, 127, "HONDA_AS_SEAT_POS_SET[3] Out Of Range"},
    {0, 1, "HONDA_AS_SEAT_POS_SET[4] Out Of Range"},   {0, 127, "HONDA_AS_SEAT_POS_SET[5] Out Of Range"},
    {0, 1, "HONDA_AS_SEAT_POS_SET[6] Out Of Range"},   {0, 127, "HONDA_AS_SEAT_POS_SET[7] Out Of Range"},
    {0, 1, "HONDA_AS_SEAT_POS_SET[8] Out Of Range"},   {0, 127, "HONDA_AS_SEAT_POS_SET[9] Out Of Range"},
};

// The sheets' rows as they are written, "NAME= %d".
constexpr LogOutput kLog_HONDA_DR_SEAT_STATUS[] = {
    {"MSC_C_SR_DRRES_SEAT_ACCEPT= %d", 0},   {"MSC_C_SR_DRRES_SEAT_STATUS= %d", 1},
    {"MSC_C_SR_DRRES_SLIDE_INCRE= %d", 2},   {"MSC_C_SR_DRRES_SLIDE_DIREC= %d", 3},
    {"MSC_C_SR_DRRES_SLIDE_TRAVEL= %d", 4},  {"MSC_C_SR_DRRES_REC_DIREC= %d", 5},
    {"MSC_C_SR_DRRES_REC_TRAVEL= %d", 6},    {"MSC_C_SR_DRRES_TILT_DIREC= %d", 7},
    {"MSC_C_SR_DRRES_TILT_TRAVEL= %d", 8},   {"MSC_C_SR_DRRES_HEIGHT_DIREC= %d", 9},
    {"MSC_C_SR_DRRES_HEIGHT_TRAVEL= %d", 10},
};
constexpr LogOutput kLog_HONDA_AS_SEAT_STATUS[] = {
    {"MSCAS_C_SR_ASRES_SEAT_ACCEPT= %d", 0},   {"MSCAS_C_SR_ASRES_SEAT_STATUS= %d", 1},
    {"MSCAS_C_SR_ASRES_SLIDE_INCRE= %d", 2},   {"MSCAS_C_SR_ASRES_SLIDE_DIREC= %d", 3},
    {"MSCAS_C_SR_ASRES_SLIDE_TRAVEL= %d", 4},  {"MSCAS_C_SR_ASRES_REC_DIREC= %d", 5},
    {"MSCAS_C_SR_ASRES_REC_TRAVEL= %d", 6},    {"MSCAS_C_SR_ASRES_TILT_DIREC= %d", 7},
    {"MSCAS_C_SR_ASRES_TILT_TRAVEL= %d", 8},   {"MSCAS_C_SR_ASRES_HEIGHT_DIREC= %d", 9},
    {"MSCAS_C_SR_ASRES_HEIGHT_TRAVEL= %d", 10},
};
constexpr LogOutput kLog_HONDA_DR_SEAT_POS_SET[] = {
    {"NAVI_C_SR_DRREQ_SEAT_OPE= %d", 0},     {"NAVI_C_SR_DRREQ_SLIDE_INCRE= %d", 1},
    {"NAVI_C_SR_DRREQ_SLIDE_DIREC= %d", 2},  {"NAVI_C_SR_DRREQ_SLIDE_TRAVEL= %d", 3},
    {"NAVI_C_SR_DRREQ_REC_DIREC= %d", 4},    {"NAVI_C_SR_DRREQ_REC_TRAVEL= %d", 5},
    {"NAVI_C_SR_DRREQ_TILT_DIREC= %d", 6},   {"NAVI_C_SR_DRREQ_TILT_TRAVEL= %d", 7},
    {"NAVI_C_SR_DRREQ_HEIGHT_DIREC= %d", 8}, {"NAVI_C_SR_DRREQ_HEIGHT_TRAVEL= %d", 9},
};
constexpr LogOutput kLog_HONDA_AS_SEAT_POS_SET[] = {
    {"NAVI_C_SR_ASREQ_SEAT_OPE= %d", 0},     {"NAVI_C_SR_ASREQ_SLIDE_INCRE= %d", 1},
    {"NAVI_C_SR_ASREQ_SLIDE_DIREC= %d", 2},  {"NAVI_C_SR_ASREQ_SLIDE_TRAVEL= %d", 3},
    {"NAVI_C_SR_ASREQ_REC_DIREC= %d", 4},    {"NAVI_C_SR_ASREQ_REC_TRAVEL= %d", 5},
    {"NAVI_C_SR_ASREQ_TILT_DIREC= %d", 6},   {"NAVI_C_SR_ASREQ_TILT_TRAVEL= %d", 7},
    {"NAVI_C_SR_ASREQ_HEIGHT_DIREC= %d", 8}, {"NAVI_C_SR_ASREQ_HEIGHT_TRAVEL= %d", 9},
};
constexpr LogOutput kLog_HONDA_DR_SEAT_ENABLE[] = {
    {"MSC_C_SR_DRRES_VALIDITY= %d", 0},
};
constexpr LogOutput kLog_HONDA_AS_SEAT_ENABLE[] = {
    {"MSCAS_C_SR_ASRES_VALIDITY= %d", 0},
};

// The signals each CAN write drives, element by element, all in one frame.
// The first two rows' signals belong to the HONDA_CUSTOMIZE_DPMS_* writes
// of QuickControl, as does NAVI_C_SEAT_ID.
struct SeatWrite {
  int32_t propId;
  int32_t frameId;
  int32_t signals[16];
  std::size_t count;
};
constexpr SeatWrite kSeatWrites[] = {
    // HONDA_SEAT_MEMORY: NAVI_C_POS1_DA, _POS2_DA, _POS_DA_STME, _POS_DA_STRE
    {kSeatMemory,
     static_cast<int32_t>(0x05FA6F55),
     {static_cast<int32_t>(0x2141570F), static_cast<int32_t>(0x2141E00C),
      static_cast<int32_t>(0x2141E00D), static_cast<int32_t>(0x21415710)},
     4U},
    // HONDA_FOB_USERID: NAVI_C_FOB1_SEAT_ID, _FOB2_SEAT_ID
    {static_cast<int32_t>(0x2541B081),
     static_cast<int32_t>(0x11FA6E55),
     {static_cast<int32_t>(0x21405736), static_cast<int32_t>(0x21405737)},
     2U},
    // HONDA_USER_ID: NAVI_C_SEAT_ID, _USER_GUEST, _USER_AUTH
    {static_cast<int32_t>(0x2541B082),
     static_cast<int32_t>(0x05FA7055),
     {static_cast<int32_t>(0x2140570E), static_cast<int32_t>(0x2541E00F),
      static_cast<int32_t>(0x2541E010)},
     3U},
    // HONDA_DIGIKEY_USERID: NAVI_C_DIGIKEY1_SEAT_ID … _DIGIKEY16_SEAT_ID
    {static_cast<int32_t>(0x2541B086),
     static_cast<int32_t>(0x11FAB555),
     {static_cast<int32_t>(0x2541B086), static_cast<int32_t>(0x2541E000),
      static_cast<int32_t>(0x2541E001), static_cast<int32_t>(0x2541E002),
      static_cast<int32_t>(0x2541E003), static_cast<int32_t>(0x2541E004),
      static_cast<int32_t>(0x2541E005), static_cast<int32_t>(0x2541E006),
      static_cast<int32_t>(0x2541E007), static_cast<int32_t>(0x2541E008),
      static_cast<int32_t>(0x2541E009), static_cast<int32_t>(0x2541E00A),
      static_cast<int32_t>(0x2541E00B), static_cast<int32_t>(0x2541E00C),
      static_cast<int32_t>(0x2541E00D), static_cast<int32_t>(0x2541E00E)},
     16U},
};

const SeatWrite *seatWrite(int32_t propId) {
  for (const SeatWrite &w : kSeatWrites) {
    if (w.propId == propId) {
      return &w;
    }
  }
  return nullptr;  // GCOVR_EXCL_LINE: every write that reaches sendValue() is listed
}

// Sorted ascending — isManagedProperty() binary-searches this.
constexpr int32_t kManagedIds[] = {
    static_cast<int32_t>(0x2140F244), // HONDA_DR_SEAT_ENABLE
    static_cast<int32_t>(0x2140F245), // HONDA_AS_SEAT_ENABLE
    static_cast<int32_t>(0x2141F240), // HONDA_DR_SEAT_STATUS
    static_cast<int32_t>(0x2141F241), // HONDA_AS_SEAT_STATUS
    static_cast<int32_t>(0x2141F242), // HONDA_DR_SEAT_POS_SET
    static_cast<int32_t>(0x2141F243), // HONDA_AS_SEAT_POS_SET
    static_cast<int32_t>(0x254010E1), // HONDA_SEAT_HEIGHT_POS_SET
    static_cast<int32_t>(0x2540A838), // HONDA_SEAT_BACKREST_ANGLE_1_POS_SET
    static_cast<int32_t>(0x2540B087), // HONDA_SEAT_LAST_POSITION
    static_cast<int32_t>(0x2540D34D), // HONDA_SEAT_FORE_AFT_POS_SET
    static_cast<int32_t>(0x2541B080), // HONDA_SEAT_MEMORY
    static_cast<int32_t>(0x2541B081), // HONDA_FOB_USERID
    static_cast<int32_t>(0x2541B082), // HONDA_USER_ID
    static_cast<int32_t>(0x2541B083), // HONDA_SEAT_MEMORY_RESULT
    static_cast<int32_t>(0x2541B084), // HONDA_SEAT_FOB_RECALL_STATUS
    static_cast<int32_t>(0x2541B085), // HONDA_SEAT_MANUAL_STATUS
    static_cast<int32_t>(0x2541B086), // HONDA_DIGIKEY_USERID
};
constexpr std::size_t kManagedIdCount =
    sizeof(kManagedIds) / sizeof(kManagedIds[0]);

template <std::size_t N>
constexpr std::size_t countOf(const LogOutput (&)[N]) {
  return N;
}
template <std::size_t N>
constexpr std::size_t countOf(const HondaWriteCheck (&)[N]) {
  return N;
}

// A seat request: the binding carries its range checks, and for a
// POS_SET its log rows, for seatMoveWrite() (HondaSeatMove.cpp), which
// sends it.
HondaBinding moveBinding(int32_t propId, const char *name,
                         const HondaWriteCheck *check, std::size_t checkCount = 1U,
                         const LogOutput *log = nullptr, std::size_t logCount = 0U) {
  HondaBinding b;
  b.propId = propId;
  b.name = name;
  b.transport = Transport::IPC_OTHER;
  b.writeChecks = check;
  b.writeCheckCount = checkCount;
  b.logOutputs = log;
  b.logOutputCount = logCount;
  b.writeSizeLog = "Wrong Data Size";
  b.onInputOutOfRange = ErrorAction::DISCARD;
  b.onCommunicationError = ErrorAction::DISCARD;
  b.onDeviceError = ErrorAction::DISCARD;
  return b;
}

// A CAN write of the user ids, kept across +B off.
template <std::size_t L, std::size_t C>
HondaBinding keptWrite(int32_t propId, const char *name,
                       const LogOutput (&log)[L], const HondaWriteCheck (&check)[C],
                       std::vector<int32_t> initial) {
  HondaBinding b;
  b.propId = propId;
  b.name = name;
  b.logOutputs = log;
  b.logOutputCount = L;
  b.writeChecks = check;
  b.writeCheckCount = C;
  b.writeSizeLog = "Wrong Data Size";
  b.initialValue = initial.front();
  b.initialInt32Values = std::move(initial);
  b.persisted = true;
  b.sendInitialAtStart = true;
  b.onInputOutOfRange = ErrorAction::DISCARD;
  b.onCommunicationError = ErrorAction::DISCARD;
  b.onDeviceError = ErrorAction::DISCARD;
  return b;
}

template <std::size_t L>
HondaBinding seatRead(int32_t propId, const char *name, const LogOutput (&log)[L],
                      std::vector<int32_t> initial, PowerBehavior power) {
  HondaBinding b;
  b.propId = propId;
  b.name = name;
  b.logOutputs = log;
  b.logOutputCount = L;
  b.initialValue = 0;
  b.initialInt32Values = std::move(initial);
  b.powerBehavior = power;
  b.commLossMs = kCommLossMs;
  b.onInputOutOfRange = ErrorAction::USE_INITIAL_VALUE;
  b.onCommunicationError = ErrorAction::USE_INITIAL_VALUE;
  b.onDeviceError = ErrorAction::USE_INITIAL_VALUE;
  return b;
}

// Built once at static initialisation; the vector initialisers give gcov
// landing pads no test can reach.
// GCOVR_EXCL_START
const HondaBinding kBindings[] = {
    seatRead(static_cast<int32_t>(0x2140F244), "HONDA_DR_SEAT_ENABLE",
             kLog_HONDA_DR_SEAT_ENABLE, {}, PowerBehavior::USE_INITIAL_VALUE),
    seatRead(static_cast<int32_t>(0x2140F245), "HONDA_AS_SEAT_ENABLE",
             kLog_HONDA_AS_SEAT_ENABLE, {}, PowerBehavior::USE_INITIAL_VALUE),
    seatRead(static_cast<int32_t>(0x2141F240), "HONDA_DR_SEAT_STATUS",
             kLog_HONDA_DR_SEAT_STATUS, std::vector<int32_t>(11U, 0),
             PowerBehavior::USE_INITIAL_VALUE),
    seatRead(static_cast<int32_t>(0x2141F241), "HONDA_AS_SEAT_STATUS",
             kLog_HONDA_AS_SEAT_STATUS, std::vector<int32_t>(11U, 0),
             PowerBehavior::USE_INITIAL_VALUE),
    moveBinding(static_cast<int32_t>(0x2141F242), "HONDA_DR_SEAT_POS_SET",
                kCheck_HONDA_DR_SEAT_POS_SET, countOf(kCheck_HONDA_DR_SEAT_POS_SET),
                kLog_HONDA_DR_SEAT_POS_SET, countOf(kLog_HONDA_DR_SEAT_POS_SET)),
    moveBinding(static_cast<int32_t>(0x2141F243), "HONDA_AS_SEAT_POS_SET",
                kCheck_HONDA_AS_SEAT_POS_SET, countOf(kCheck_HONDA_AS_SEAT_POS_SET),
                kLog_HONDA_AS_SEAT_POS_SET, countOf(kLog_HONDA_AS_SEAT_POS_SET)),
    moveBinding(static_cast<int32_t>(0x254010E1), "HONDA_SEAT_HEIGHT_POS_SET",
                kCheck_HONDA_SEAT_HEIGHT_POS_SET),
    moveBinding(static_cast<int32_t>(0x2540A838), "HONDA_SEAT_BACKREST_ANGLE_1_POS_SET",
                kCheck_HONDA_SEAT_BACKREST_ANGLE_1_POS_SET),
    // Scalar, carried on its own signal id.
    seatRead(static_cast<int32_t>(0x2540B087), "HONDA_SEAT_LAST_POSITION",
             kLog_HONDA_SEAT_LAST_POSITION, {}, PowerBehavior::NO_ACTION),
    moveBinding(static_cast<int32_t>(0x2540D34D), "HONDA_SEAT_FORE_AFT_POS_SET",
                kCheck_HONDA_SEAT_FORE_AFT_POS_SET),
    [] {
      HondaBinding b;
      b.propId = kSeatMemory;
      b.name = "HONDA_SEAT_MEMORY";
      b.logOutputs = kLog_HONDA_SEAT_MEMORY;
      b.logOutputCount = countOf(kLog_HONDA_SEAT_MEMORY);
      b.writeChecks = kCheck_HONDA_SEAT_MEMORY;
      b.writeCheckCount = countOf(kCheck_HONDA_SEAT_MEMORY);
      b.writeSizeLog = "Wrong Data Size";
      b.initialInt32Values = {0, 0};
      b.powerBehavior = PowerBehavior::USE_INITIAL_VALUE;
      b.sendInitialAtStart = true;
      b.onInputOutOfRange = ErrorAction::DISCARD;
      b.onCommunicationError = ErrorAction::DISCARD;
      b.onDeviceError = ErrorAction::DISCARD;
      return b;
    }(),
    keptWrite(static_cast<int32_t>(0x2541B081), "HONDA_FOB_USERID", kLog_HONDA_FOB_USERID,
              kCheck_HONDA_FOB_USERID, {1, 2}),
    // [1,0,1] is the value with the HPA function; nothing in the tree
    // says whether the car has it.
    keptWrite(static_cast<int32_t>(0x2541B082), "HONDA_USER_ID", kLog_HONDA_USER_ID,
              kCheck_HONDA_USER_ID, {1, 0, 1}),
    seatRead(static_cast<int32_t>(0x2541B083), "HONDA_SEAT_MEMORY_RESULT",
             kLog_HONDA_SEAT_MEMORY_RESULT, {0, 0, 0, 0}, PowerBehavior::USE_INITIAL_VALUE),
    // An event received before Android started stands; resume keeps it.
    seatRead(static_cast<int32_t>(0x2541B084), "HONDA_SEAT_FOB_RECALL_STATUS",
             kLog_HONDA_SEAT_FOB_RECALL_STATUS, {0, 0}, PowerBehavior::NO_ACTION),
    seatRead(static_cast<int32_t>(0x2541B085), "HONDA_SEAT_MANUAL_STATUS",
             kLog_HONDA_SEAT_MANUAL_STATUS, {0, 0}, PowerBehavior::NO_ACTION),
    keptWrite(static_cast<int32_t>(0x2541B086), "HONDA_DIGIKEY_USERID",
              kLog_HONDA_DIGIKEY_USERID, kCheck_HONDA_DIGIKEY_USERID,
              std::vector<int32_t>(16U, 0)),
};
// GCOVR_EXCL_STOP
constexpr std::size_t kBindingCount = sizeof(kBindings) / sizeof(kBindings[0]);

} // namespace

HondaSeatModule::HondaSeatModule(::honda::oem::VehiclePropertyStore *propStore,
                                 ::honda::oem::IVehicleHardware *vehicleHal)
    : HondaModuleBase(propStore, vehicleHal) {}
HondaSeatModule::~HondaSeatModule() {
  // Stop the timer threads while this class's members are alive: the
  // 300 ms move cycle and the answer timers use them.
  mRequestTimer.reset();
  mRevertTimer.reset();
}

bool HondaSeatModule::isManagedProperty(int32_t propId) {
  return std::binary_search(kManagedIds, kManagedIds + kManagedIdCount, propId) ||
         isSeatMoveInput(propId) || isAospSeatMemory(propId) || isSeatMemoryInput(propId);
}

void HondaSeatModule::onCreate() {
  initStaticConfig(kHondaConfigSeat, kHondaConfigSeatCount);
  seedBindings(kBindings, kBindingCount);
  restorePersisted();
  seatMoveCreated();
  seatMemoryCreated();
}

VehiclePropValuePtr HondaSeatModule::get(const VehiclePropValue &request,
                                         StatusCode *outStatus) {
  if (isAospSeatMemory(request.prop)) {
    if (outStatus) *outStatus = StatusCode::ACCESS_DENIED;  // write only
    return nullptr;
  }
  return handleGet(request, outStatus);
}

StatusCode HondaSeatModule::set(const VehiclePropValue &value) {
  if (isAospSeatMemory(value.prop)) {
    return seatMemoryWrite(value);
  }
  StatusCode result = StatusCode::OK;
  if (seatMoveWrite(value, &result)) {
    return result;
  }
  return handleSet(value);
}

void HondaSeatModule::onPowerStateChanged(bool fullPower) {
  HondaModuleBase::onPowerStateChanged(fullPower);
  seatMovePower(fullPower);
}

bool HondaSeatModule::setPropertyFromVehicle(const VehiclePropValue &value) {
  takeSeatAnswer(value);
  takeSeatMemoryInput(value);
  if (isSeatMemoryInput(value.prop)) {
    return true;  // no property of its own
  }
  bool lost = false;
  {
    std::lock_guard<std::mutex> lock(mMoveMutex);
    if (value.prop == kIndsetCmdSignal) {
      mIndsetLost = false;
      const uint32_t gen = ++mIndsetGen;
      scheduleKeyed(kIndsetLossKey, kCommLossMs, [this, gen] { indsetLost(gen); });
    }
    lost = mIndsetLost && value.prop == kManualStatus;
  }
  const bool taken = handleInbound(value);
  if (lost) {
    // Element 0 arrived on MSC_11FA7195; the property stays in error while
    // element 1 is lost.
    showIndsetLost();
  }
  return taken;
}

void HondaSeatModule::indsetLost(uint32_t gen) {
  {
    std::lock_guard<std::mutex> lock(mMoveMutex);
    if (gen != mIndsetGen) {
      return;  // GCOVR_EXCL_LINE: received again as the timer fired
    }
    mIndsetLost = true;
  }
  showIndsetLost();
  notifyPropertyError(kManualStatus, 0, StatusCode::NOT_AVAILABLE);
}

void HondaSeatModule::showIndsetLost() {
  // Element 1 at its initial value, the property in communication error,
  // as the base does for the frame of element 0.
  std::vector<int32_t> shown;
  if (!readStoredInt32(kManualStatus, 0, &shown) || shown.size() < 2U) {
    return;
  }
  shown[1] = 0;
  setStatus(kManualStatus, 0, PropStatus::ERROR_COMM);
  VehiclePropValue lost{};
  lost.prop = kManualStatus;
  lost.value.int32Values = shown;
  lost.status = statusFor(PropStatus::ERROR_COMM);
  (void)writeAndNotify(lost);
}

std::vector<int32_t> HondaSeatModule::memorySignals(const std::vector<int32_t> &op) {
  if (op.size() != 2U) {
    return {};
  }
  const int32_t p1 = op[0];
  const int32_t p2 = op[1];
  return {
      (p1 < 3 && p2 == 0) ? p1 : 0,     // NAVI_C_POS1_DA
      (p1 == 0 && p2 < 3) ? p2 : 0,     // NAVI_C_POS2_DA
      (p1 == 3 || p2 == 3) ? 1 : 0,     // NAVI_C_POS_DA_STME
      (p1 == 4 || p2 == 4) ? 1 : 0,     // NAVI_C_POS_DA_STRE
  };
}

StatusCode HondaSeatModule::sendValue(const HondaBinding &b,
                                      const VehiclePropValue &value) {
  const SeatWrite *w = seatWrite(b.propId);
  if (w == nullptr) {
    return HondaModuleBase::sendValue(b, value);  // GCOVR_EXCL_LINE: as above
  }
  const bool memory = b.propId == kSeatMemory;
  const std::vector<int32_t> raws =
      memory ? memorySignals(value.value.int32Values) : value.value.int32Values;
  if (raws.size() != w->count) {
    return StatusCode::INVALID_ARG;
  }
  HondaWritePlan plan;
  plan.frameId = w->frameId;
  for (std::size_t i = 0; i < w->count; ++i) {
    plan.fields.push_back({w->signals[i], raws[i]});
  }
  {
    std::lock_guard<std::mutex> lock(mTxMutex);
    const StatusCode sent = transmitMulti(plan);
    if (sent != StatusCode::OK) {
      return sent;
    }
    logWrittenOutputs(b, value.areaId, raws);
    if (memory) {
      // A later operation owns the frame; its own 0 follows it.
      const uint32_t gen = ++mPulseGen[b.propId];
      const bool operation =
          std::any_of(raws.begin(), raws.end(), [](int32_t r) { return r != 0; });
      if (operation) {
        HondaWritePlan zero = plan;
        for (HondaWriteField &f : zero.fields) {
          f.raw = 0;
        }
        const int32_t key = b.propId;
        scheduleRevert(key, kMemoryEventMs, [this, zero, key, gen] {
          std::lock_guard<std::mutex> guard(mTxMutex);
          if (mPulseGen[key] == gen) {
            (void)transmitMulti(zero);
          }
        });
      }
    }
  }
  // The store keeps what the client wrote, not the signals it became.
  return writeAndNotify(value);
}

} // namespace modules
} // namespace oem
} // namespace honda

