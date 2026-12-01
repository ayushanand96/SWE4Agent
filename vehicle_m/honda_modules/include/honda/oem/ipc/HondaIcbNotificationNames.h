/*
 * HondaIcbNotificationNames.h — GENERATED, do not hand-edit.
 *
 * Names for HONDA_ICB_NOTIFICATION's 18 elements, taken from the
 * golden .aidl enums by scripts/gen_icb_notification_names.py.
 * Regenerate when those enums change.
 */
#ifndef HONDA_OEM_IPC_HONDA_ICB_NOTIFICATION_NAMES_H
#define HONDA_OEM_IPC_HONDA_ICB_NOTIFICATION_NAMES_H

#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace honda {
namespace oem {
namespace ipc {

inline constexpr std::size_t kIcbFieldCount = 18U;

/* InlineDiagState */
inline const char* icbName_InlineDiag(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "IMCOMPLETE";
        case 1: return "COMPLETED";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* AntiTheftState */
inline const char* icbName_AntiTheft(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "LOCK";
        case 1: return "UNLOCK";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* AccState */
inline const char* icbName_AccState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 1: return "ON";
        case 2: return "OFF";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* FobDetectState */
inline const char* icbName_FobDetect(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "ON";
        case 1: return "OFF";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* WelcomeState */
inline const char* icbName_Welcome(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "STATE_1";
        case 1: return "STATE_2";
        case 2: return "STATE_3";
        case 3: return "STATE_4";
        case 4: return "STATE_5";
        case 5: return "STATE_6";
        case 6: return "STATE_7";
        case 7: return "STATE_8";
        case 8: return "STATE_9";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* KeyofftimerStartUpState */
inline const char* icbName_Keyofftimer(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "RUNNING";
        case 1: return "WARNING";
        case 2: return "TIME_OUT";
        case 3: return "OFF";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* DoorKeyLockState */
inline const char* icbName_DoorKey(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "UNLOCK";
        case 1: return "LOCK";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* LowVoltageState */
inline const char* icbName_LowVoltageState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "ON";
        case 1: return "OFF";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* HalInitializeState */
inline const char* icbName_HalInit(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "IMCOMPLETE";
        case 1: return "COMPLETED";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* OtaStartUpState */
inline const char* icbName_OtaState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "ON";
        case 1: return "OFF";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* OuterDoorKeyLockState */
inline const char* icbName_OuterDoorKeyLockState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "OFF";
        case 1: return "ALL_LOCK";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* DigikeyState */
inline const char* icbName_DigikeyState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "OFF";
        case 1: return "ON";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* PowerSavingState */
inline const char* icbName_PowerSavingState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "OFF";
        case 1: return "ON";
        case 2: return "FINISH";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* PowerExtensionState */
inline const char* icbName_PowerExtensionState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "OFF";
        case 1: return "ON";
        case 2: return "FINISH";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* LeaveAlarmState */
inline const char* icbName_LeaveAlarmState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "OFF";
        case 1: return "ON";
        case 2: return "FINISH_DISP";
        case 3: return "FINISH";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* UserNameWakeReqState */
inline const char* icbName_UserNameWakeReqState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "OFF";
        case 1: return "ON";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* BackLtState */
inline const char* icbName_BackLtState(std::int32_t v) {
    switch (v) {
        case -1: return "UNKNOWN";
        case 0: return "OFF";
        case 1: return "ON";
        default: return nullptr;   /* not a value the enum defines */
    }
}

/* One field as "Label:VALUE". A value the enum does not define is
 * printed as a number rather than hidden, because an undefined raw is
 * exactly what an integrator needs to see. */
inline void icbFormatField(std::size_t i, std::int32_t v,
                           char* out, std::size_t cap) {
    const char* name = nullptr;
    const char* label = "?";
    switch (i) {
        case 0U: label = "RunningType";
            break;   /* raw number */
        case 1U: label = "InlineDiag";
            name = icbName_InlineDiag(v); break;
        case 2U: label = "AntiTheft";
            name = icbName_AntiTheft(v); break;
        case 3U: label = "AccState";
            name = icbName_AccState(v); break;
        case 4U: label = "FobDetect";
            name = icbName_FobDetect(v); break;
        case 5U: label = "Welcome";
            name = icbName_Welcome(v); break;
        case 6U: label = "Keyofftimer";
            name = icbName_Keyofftimer(v); break;
        case 7U: label = "DoorKey";
            name = icbName_DoorKey(v); break;
        case 8U: label = "LowVoltageState";
            name = icbName_LowVoltageState(v); break;
        case 9U: label = "HalInit";
            name = icbName_HalInit(v); break;
        case 10U: label = "OtaState";
            name = icbName_OtaState(v); break;
        case 11U: label = "OuterDoorKeyLockState";
            name = icbName_OuterDoorKeyLockState(v); break;
        case 12U: label = "DigikeyState";
            name = icbName_DigikeyState(v); break;
        case 13U: label = "PowerSavingState";
            name = icbName_PowerSavingState(v); break;
        case 14U: label = "PowerExtensionState";
            name = icbName_PowerExtensionState(v); break;
        case 15U: label = "LeaveAlarmState";
            name = icbName_LeaveAlarmState(v); break;
        case 16U: label = "UserNameWakeReqState";
            name = icbName_UserNameWakeReqState(v); break;
        case 17U: label = "BackLtState";
            name = icbName_BackLtState(v); break;
        default: break;
    }
    if (name != nullptr) {
        (void)std::snprintf(out, cap, "%s:%s", label, name);
    } else {
        (void)std::snprintf(out, cap, "%s:%d", label, v);
    }
}

/* The whole payload as one line:
 *   HONDA_ICB_NOTIFICATION: [RunningType:1,InlineDiag:COMPLETED,...]
 * Writes nothing past cap and always terminates. */
inline void icbFormat(const std::int32_t* values, std::size_t count,
                      char* out, std::size_t cap) {
    if (out == nullptr || cap == 0U) { return; }
    std::size_t n = 0U;
    const int head = std::snprintf(out, cap, "HONDA_ICB_NOTIFICATION: [");
    if (head > 0) { n = static_cast<std::size_t>(head); }
    for (std::size_t i = 0U; i < count && n + 1U < cap; ++i) {
        char field[64];
        icbFormatField(i, values[i], field, sizeof(field));
        const int w = std::snprintf(out + n, cap - n, "%s%s",
                                    i == 0U ? "" : ",", field);
        if (w <= 0) { break; }
        n += static_cast<std::size_t>(w);
    }
    if (n + 1U < cap) {
        (void)std::snprintf(out + n, cap - n, "]");
    }
}

}  // namespace ipc
}  // namespace oem
}  // namespace honda

#endif  // HONDA_OEM_IPC_HONDA_ICB_NOTIFICATION_NAMES_H
