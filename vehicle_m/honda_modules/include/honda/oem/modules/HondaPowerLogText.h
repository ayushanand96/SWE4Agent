/*
 * HondaPowerLogText.h — the "Expected Log Output" line of the Boot_Shutdown
 * r4.09 properties the Honda modules log: "<PROPERTY>: <value>", the value
 * as a string. Each element is written as its enumerator name; an element
 * the sheet gives no names for, one the sheet says is unused for this
 * request, or a value outside the names, as its number. Where the sheet asks
 * for each index name, an element is "<index name>:<value>", as
 * HONDA_ICB_NOTIFICATION writes it.
 *
 *   HONDA_POWER_STATE_REQ: [PREPARE_OFF, REBOOT, OTA, 0]
 *   HONDA_POWER_STATE_REQ: [PREPARE_SUSPEND, 0, 0, 600]
 *   HONDA_INTERNAL_STATE_REQ: [POWER_SAVING]
 *   HONDA_INTERNAL_STATE_REPORT: [UNKNOWN]
 *   HONDA_POWER_TIMER_EVENT: [OFF, OFF, OFF, TIME_OUT]
 *   HONDA_POWER_GUIDE_DISP: [PowerGuideDisp:ON,PowerGuideAutoOffDisp:OFF]
 *   HONDA_POWER_GUIDE_REQ: [PowerGuideOperation:ON,PowerGuideAuto:OFF]
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace honda {
namespace oem {
namespace modules {

constexpr int32_t kLogPowerStateReq = 0x21414100;      // HONDA_POWER_STATE_REQ
constexpr int32_t kLogPowerTimerEvent = 0x21414103;    // HONDA_POWER_TIMER_EVENT
constexpr int32_t kLogPowerGuideDisp = 0x21414104;     // HONDA_POWER_GUIDE_DISP
constexpr int32_t kLogPowerGuideReq = 0x21414105;      // HONDA_POWER_GUIDE_REQ
constexpr int32_t kLogInternalStateReq = 0x21414106;   // HONDA_INTERNAL_STATE_REQ
constexpr int32_t kLogInternalStateReport = 0x21414107;  // HONDA_INTERNAL_STATE_REPORT

namespace power_log {

struct Names {
    int32_t first;  // the value of names[0]
    std::size_t count;
    const char* const* names;
};

inline const char* nameOf(const Names& n, int32_t v) {
    const int64_t i = static_cast<int64_t>(v) - n.first;
    return i >= 0 && i < static_cast<int64_t>(n.count) ? n.names[i] : nullptr;
}

// VehicleHondaPowerStateReq, VehicleHondaPowerStateReqParam,
// VehicleHondaRebootParam, VehicleHondaInternalStateReq,
// VehicleHondaInternalStateReport.
constexpr const char* kPowerStateReq[] = {"NORMAL_RUNNING", "PREPARE_SUSPEND", "PREPARE_OFF"};
constexpr const char* kPowerStateReqParam[] = {"SHUTDOWN", "REBOOT"};
constexpr const char* kRebootParam[] = {"OTA", "REFRESH", "ICB_RESET"};
constexpr const char* kInternalStateReq[] = {"PREPARE_RUNNING", "POWER_SAVING",
                                             "POWER_EXTENSION"};
constexpr const char* kInternalStateReport[] = {"UNKNOWN", "PREPARE_RUNNING", "POWER_SAVING",
                                                "POWER_EXTENSION"};
// KeyOffTimer, PrepareRunning, Refresh, Sleep.
constexpr const char* kTimerState[] = {"UNKNOWN", "OFF", "TIME_OUT"};
// PowerGuideDisp, PowerGuideAutoOffDisp; PowerGuideOperation, PowerGuideAuto.
constexpr const char* kGuideDisp[] = {"UNKNOWN", "OFF", "ON"};
constexpr const char* kGuideReq[] = {"OFF", "ON"};

constexpr int32_t kPrepareOff = 2;  // VehicleHondaPowerStateReq.PREPARE_OFF
constexpr int32_t kReboot = 1;      // VehicleHondaPowerStateReqParam.REBOOT

// The names of element `index` of the value, or null. HONDA_POWER_STATE_REQ
// [1] is used only after PREPARE_OFF, [2] only after PREPARE_OFF, REBOOT.
inline const Names* namesOf(int32_t propId, const std::vector<int32_t>& v, std::size_t index) {
    static const Names powerStateReq[] = {{0, 3, kPowerStateReq},
                                          {0, 2, kPowerStateReqParam},
                                          {0, 3, kRebootParam}};
    static const Names internalStateReq = {0, 3, kInternalStateReq};
    static const Names internalStateReport = {-1, 4, kInternalStateReport};
    static const Names timerState = {0, 3, kTimerState};
    static const Names guideDisp = {-1, 3, kGuideDisp};
    static const Names guideReq = {0, 2, kGuideReq};
    const bool prepareOff = !v.empty() && v[0] == kPrepareOff;
    switch (propId) {
        case kLogPowerStateReq:
            if (index == 0U || (index == 1U && prepareOff) ||
                (index == 2U && prepareOff && v.size() > 1U && v[1] == kReboot)) {
                return &powerStateReq[index];
            }
            return nullptr;
        case kLogPowerTimerEvent:
            return index < 4U ? &timerState : nullptr;
        case kLogInternalStateReq:
            return index == 0U ? &internalStateReq : nullptr;
        case kLogInternalStateReport:
            return index == 0U ? &internalStateReport : nullptr;
        case kLogPowerGuideDisp:
            return index < 2U ? &guideDisp : nullptr;
        case kLogPowerGuideReq:
            return index < 2U ? &guideReq : nullptr;
        default:
            return nullptr;
    }
}

// The index name of element `index`, for a property whose sheet asks for
// one; otherwise null.
inline const char* labelOf(int32_t propId, std::size_t index) {
    static const char* const guideDisp[] = {"PowerGuideDisp", "PowerGuideAutoOffDisp"};
    static const char* const guideReq[] = {"PowerGuideOperation", "PowerGuideAuto"};
    if (index >= 2U) {
        return nullptr;
    }
    switch (propId) {
        case kLogPowerGuideDisp: return guideDisp[index];
        case kLogPowerGuideReq: return guideReq[index];
        default: return nullptr;
    }
}

inline bool labelled(int32_t propId) { return labelOf(propId, 0U) != nullptr; }

inline const char* propertyName(int32_t propId) {
    switch (propId) {
        case kLogPowerStateReq: return "HONDA_POWER_STATE_REQ";
        case kLogPowerTimerEvent: return "HONDA_POWER_TIMER_EVENT";
        case kLogInternalStateReq: return "HONDA_INTERNAL_STATE_REQ";
        case kLogInternalStateReport: return "HONDA_INTERNAL_STATE_REPORT";
        case kLogPowerGuideDisp: return "HONDA_POWER_GUIDE_DISP";
        case kLogPowerGuideReq: return "HONDA_POWER_GUIDE_REQ";
        default: return "?";
    }
}

}  // namespace power_log

inline std::string powerLogLine(int32_t propId, const std::vector<int32_t>& values) {
    std::string line = power_log::propertyName(propId);
    line += ": [";
    const bool labelled = power_log::labelled(propId);
    for (std::size_t i = 0U; i < values.size(); ++i) {
        if (i != 0U) line += labelled ? "," : ", ";
        const char* label = power_log::labelOf(propId, i);
        if (label != nullptr) {
            line += label;
            line += ":";
        }
        const power_log::Names* n = power_log::namesOf(propId, values, i);
        const char* name = n != nullptr ? power_log::nameOf(*n, values[i]) : nullptr;
        line += name != nullptr ? std::string(name) : std::to_string(values[i]);
    }
    line += "]";
    return line;
}

// HAPPI Common r26: true when this thread output the same line last, which
// is then not output again.
inline bool powerLogRepeated(const std::string& line) {
    static thread_local std::string tlsLast;
    if (tlsLast == line) {
        return true;
    }
    tlsLast = line;
    return false;
}

}  // namespace modules
}  // namespace oem
}  // namespace honda
