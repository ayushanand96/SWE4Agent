/*
 * Copyright (c) Honda Motor Co., Ltd. All rights reserved.
 *
 * HondaVehicleHalIpc.cpp — see HondaVehicleHalIpc.h.
 */
#include <honda/oem/ipc/HondaVehicleHalIpc.h>

#include <honda/oem/ipc/HondaIpcWrapper.h>
#include <honda/oem/modules/HondaPowerLogText.h>

#include <honda/oem/ipc/HondaIcbNotificationNames.h>

#include <honda/oem/modules/HondaGoldenAidl.h>

#include <honda/oem/modules/HondaMeterLink.h>
#include <honda/oem/modules/HondaPowerDispatcher.h>
#include <honda/oem/modules/HondaPowerMsg.h>
#include "state_machine/EventDispatcher.h"   // pasa_ipc::EventDispatcher
#include <power/ss_power_modes.h>   // full SS::OperatingConditionData
#include <vector>
#include <utils/SystemClock.h>   // android::elapsedRealtimeNano
#include "../domains/bootshutdown/HondaBootshutdownModule.h"
#include "../domains/bootshutdown/HondaPowerTimerManager.h"
namespace honda {
namespace oem {
namespace ipc {

namespace {

using ConfigDeclaration =
    ::android::hardware::automotive::vehicle::ConfigDeclaration;
using ::aidl::android::hardware::automotive::vehicle::VehiclePropertyAccess;
using ::aidl::android::hardware::automotive::vehicle::VehiclePropertyChangeMode;
using ::aidl::android::hardware::automotive::vehicle::StatusCode;
using ::android::hardware::automotive::vehicle::toInt;
// HONDA_ICB_NOTIFICATION (READ) — inbound SystemOperating_Conditions target;
// declared once in HondaPowerMsg.h.
using ::honda::oem::modules::kHondaIcbNotificationPropId;
namespace g = ::honda::oem::golden;

// Configs this module owns (ON_CHANGE / GLOBAL, INT32_VEC). The generator
// excludes them from the Honda per-domain FunctionStore modules, so this is
// their sole registration — required for the store I/O below to succeed.
//   two WRITE requests + one READ report (the SystemOperating_Conditions target)
const std::vector<ConfigDeclaration>& hondaIpcConfigs()
{
    static const std::vector<ConfigDeclaration> kConfigs = [] {
        std::vector<ConfigDeclaration> configs;

        // HONDA_POWER_STATE_REQ
        {
            ConfigDeclaration config{};

            config.config.prop =
                    ::honda::oem::modules::
                            kHondaPowerStateReqPropId;

            config.config.access =
                    VehiclePropertyAccess::WRITE;

            config.config.changeMode =
                    VehiclePropertyChangeMode::ON_CHANGE;

            configs.push_back(config);
        }

        // HONDA_INTERNAL_STATE_REQ
        {
            ConfigDeclaration config{};

            config.config.prop =
                    ::honda::oem::modules::
                            kHondaInternalStateReqPropId;

            config.config.access =
                    VehiclePropertyAccess::WRITE;

            config.config.changeMode =
                    VehiclePropertyChangeMode::ON_CHANGE;

            configs.push_back(config);
        }

        /*
         * HONDA_ICB_NOTIFICATION
         * Property ID: 0x21414102
         *
         * The initial value prevents SystemUI from receiving
         * an empty vector before the first PVM notification.
         */
        {
            ConfigDeclaration config{};

            config.config.prop =
                    kHondaIcbNotificationPropId;

            config.config.access =
                    VehiclePropertyAccess::READ;

            config.config.changeMode =
                    VehiclePropertyChangeMode::ON_CHANGE;

            config.initialValue.int32Values = {
                toInt(g::RunningType::UNKNOWN),
                toInt(g::InlineDiagState::UNKNOWN),
                toInt(g::AntiTheftState::UNKNOWN),
                toInt(g::AccState::UNKNOWN),
                toInt(g::FobDetectState::UNKNOWN),
                toInt(g::WelcomeState::UNKNOWN),
                toInt(g::KeyofftimerStartUpState::UNKNOWN),
                toInt(g::DoorKeyLockState::UNKNOWN),
                toInt(g::LowVoltageState::UNKNOWN),
                toInt(g::HalInitializeState::UNKNOWN),
                toInt(g::OtaStartUpState::UNKNOWN),
                toInt(g::OuterDoorKeyLockState::UNKNOWN),
                toInt(g::DigikeyState::UNKNOWN),
                toInt(g::PowerSavingState::UNKNOWN),
                toInt(g::PowerExtensionState::UNKNOWN),
                toInt(g::LeaveAlarmState::UNKNOWN),
                toInt(g::UserNameWakeReqState::UNKNOWN),
                toInt(g::BackLtState::UNKNOWN)
            };

            configs.push_back(config);
        }

        return configs;
    }();

    return kConfigs;
}
 

}  // namespace

HondaVehicleHalIpc::~HondaVehicleHalIpc() {
    ::honda::oem::modules::HondaPowerTimerManager::instance().detach();
}

void HondaVehicleHalIpc::onCreate() {
    // Swap the base IpcWrapper for HondaIpcWrapper BEFORE base init, so the
    // one DomainManagerClient connection belongs to the Honda wrapper (which
    // adds sendOemPowerModeChangeInd). The base ctor created a plain, not-yet
    // -initialized IpcWrapper; IpcWrapper::initialize() runs in base onCreate.
    delete mIpcWrapper;
    mIpcWrapper = new HondaIpcWrapper(mMessageHandler);
    pasa_ipc::OemVehicleHalIpc::onCreate();  // initStaticConfig(ipc) + initialize()

    // Register HONDA_POWER_STATE_REQ alongside the Panasonic ipc props.
    initStaticConfig(hondaIpcConfigs().data(), hondaIpcConfigs().size());

    // INBOUND: register for SystemOperating_Conditions_Ntf. The Domain
    // Manager invokes this callback (see §4b) on eSystemOperatingConditionsNtf.
    auto* const hondaIpc = static_cast<HondaIpcWrapper*>(mIpcWrapper);
    hondaIpc->setSystemOperatingConditionsHandler(
            [this](const SS::OperatingConditionData& c) {
                this->onSystemOperatingConditions(c);
            });

    // HONDA_POWER_TIMER_EVENT goes out through the module that owns it;
    // the garage-mode end goes to CarService from here.
    using ::honda::oem::modules::HondaPowerTimerManager;
    HondaPowerTimerManager::instance().attach(
            [](const std::vector<int32_t>& slots) {
                return ::honda::oem::modules::HondaBootshutdownModule::
                        publishPowerTimerEvent(slots);
            },
            [this] { return sendGarageModeEnd(); });

    hondaIpc->setDeepSleepTimerExpiryHandler(
            [](const SS::DeepSleepTimerExpiryNotificationStatus& status) {
                HondaPowerTimerManager::instance().onDeepSleepTimerExpiry(
                        status == SS::DeepSleepTimerExpiryNotificationStatus::eExpired);
            });
    hondaIpc->setRefreshTimerExpiryHandler(
            [](const SS::RefreshTimerExpiryNotificationStatus& status) {
                HondaPowerTimerManager::instance().onRefreshTimerExpiry(
                        status == SS::RefreshTimerExpiryNotificationStatus::eExpired);
            });

    pasa_ipc::EventDispatcher::setIsShutdownRequestedCallback(
            [this] { return isShutdownRequested(); });

    ::honda::oem::modules::HondaPowerDispatcher::instance()
            .addPowerModeWithReasonListener(
                    [this](modules::PowerMode mode, uint8_t reason) {
                        this->onPowerModeWithReason(mode, reason);
                    });

    // The FunctionStore adds this module after every Honda domain module,
    // so their configs are registered by now and a value from the METER
    // unit has somewhere to be stored.
    if (honda_meter_link_start != nullptr) {
        honda_meter_link_start();
    }
}

bool HondaVehicleHalIpc::isOwnedProperty(int32_t propId) {
    return ::honda::oem::modules::HondaPowerMsg::isOwnedByHondaIpc(propId) ||
           pasa_ipc::OemVehicleHalIpc::isOwnedProperty(propId);
}

::aidl::android::hardware::automotive::vehicle::StatusCode HondaVehicleHalIpc::set(
    const ::aidl::android::hardware::automotive::vehicle::VehiclePropValue& value) {
    // Qualify via the bridge alias — an UNqualified StatusCode would bind to
    // OemVehicleHalIpc's private `using StatusCode` (base-class scope is
    // searched before the namespace), which is inaccessible here.
    using SC = ::honda::oem::StatusCode;
    if (::honda::oem::modules::HondaPowerMsg::isPowerRequestProp(value.prop)) {
        // HAPPI "Expected Log Output", on every write (r26: not the same
        // line twice in a row from one thread).
        const std::string line =
                ::honda::oem::modules::powerLogLine(value.prop, value.value.int32Values);
        if (!::honda::oem::modules::powerLogRepeated(line)) {
            ALOGI("%s", line.c_str());
        }
        // SYS3: carry the request to the PVM as OemPowerModeChangeInd over
        // the DomainManagerClient the (Honda) IpcWrapper owns. Handles both
        // HONDA_POWER_STATE_REQ and HONDA_INTERNAL_STATE_REQ.
        //
        // These are WRITE-only command properties owned SOLELY by this module.
        // Do NOT delegate to pasa_ipc::OemVehicleHalIpc::set(): the Panasonic
        // base does not own HONDA_POWER_STATE_REQ / HONDA_INTERNAL_STATE_REQ and
        // returns INVALID_ARG for them — which would fail the app's
        // setProperty() (ServiceSpecificException code 2) even though the
        // indication was already sent. This module is the sole handler, so it
        // owns the return code too.
        ::honda::oem::modules::OemPowerModeChangeInd ind{};
        if (!::honda::oem::modules::HondaPowerMsg::oemIndForRequest(
                value.prop, value.value.int32Values.data(),
                value.value.int32Values.size(), ind)) {
            return SC::INVALID_ARG;  // unrecognized request vector
        }
        const bool sent = static_cast<HondaIpcWrapper*>(mIpcWrapper)
                              ->sendOemPowerModeChangeInd(ind);
        if (sent) {
            // oemIndForRequest() accepted vec[0], so it names a request.
            using namespace ::honda::oem::modules;
            const int32_t req = value.value.int32Values[0];
            if (value.prop == kHondaPowerStateReqPropId) {
                HondaPowerTimerManager::instance().onPowerStateReq(
                        static_cast<PowerStateReq>(req), ind.garageModeTimer);
                // CarService is told SHUTDOWN_PREPARE now rather than when
                // the VIP's PowerModeChangeReq arrives (Honda PF expects the
                // CarPowerState change within 3 s of the request; the VIP
                // round trip is longer). The parameter comes from the same
                // rule the state machine applies when the VIP request lands,
                // so the two requests agree.
                mShutdownRequested.store(req == static_cast<int32_t>(PowerStateReq::PREPARE_OFF));
                mSystemResetActive.store(ind.transitionState == transition::STANDBY_SYSTEM_RESET);
                if (req == static_cast<int32_t>(PowerStateReq::PREPARE_OFF) ||
                    req == static_cast<int32_t>(PowerStateReq::PREPARE_SUSPEND)) {
                    namespace v = ::aidl::android::hardware::automotive::vehicle;
                    const auto param = pasa_ipc::EventDispatcher::shutdownPrepareParam();
                    ALOGI("HONDA_POWER_STATE_REQ(%s): AP_POWER_STATE_REQ(SHUTDOWN_PREPARE, %d) ahead of the VIP request",
                          req == static_cast<int32_t>(PowerStateReq::PREPARE_OFF) ? "PREPARE_OFF" : "PREPARE_SUSPEND",
                          static_cast<int>(param));
                    sendApPowerStateReq(toInt(v::VehicleApPowerStateReq::SHUTDOWN_PREPARE), toInt(param));
                }
            } else {
                HondaPowerTimerManager::instance().onInternalStateReq(
                        static_cast<InternalStateReq>(req));
            }
        }
        // OK once the indication is on the DomainManagerClient; NOT_AVAILABLE
        // if the PVM channel didn't accept it (transient send failure).
        return sent ? SC::OK : SC::NOT_AVAILABLE;
    }
    // Base ipc properties (AP_POWER_STATE, CURRENT_POWER_POLICY, …) — the
    // Panasonic base owns and handles these unchanged.
    const SC result = pasa_ipc::OemVehicleHalIpc::set(value);
    namespace v = ::aidl::android::hardware::automotive::vehicle;
    if (result == SC::OK && value.prop == toInt(v::VehicleProperty::AP_POWER_STATE_REPORT) &&
        !value.value.int32Values.empty()) {
        // The answer to the PVM (PowerModeChangeResponse) and FINISHED to
        // CarService stay with the Panasonic state machine, which echoes
        // the pending request's own mode code through the request queue
        // (IpcWrapper::sendPowerModeChangeResponse). Only the Honda-side
        // reactions live here.
        const auto report = static_cast<v::VehicleApPowerStateReport>(value.value.int32Values[0]);
        if (report == v::VehicleApPowerStateReport::SHUTDOWN_START) {
            ::honda::oem::modules::HondaPowerDispatcher::instance().dispatchShutdownStart();
            publishHalInitializeState(toInt(g::HalInitializeState::IMCOMPLETE));
            mSystemResetActive.store(false);
        } else if (report == v::VehicleApPowerStateReport::DEEP_SLEEP_ENTRY) {
            publishHalInitializeState(toInt(g::HalInitializeState::IMCOMPLETE));
        } else if (report == v::VehicleApPowerStateReport::SHUTDOWN_PREPARE ||
                   report == v::VehicleApPowerStateReport::SHUTDOWN_POSTPONE) {
            if (mCancelShutdownReserved.exchange(false)) {
                ALOGI("[POWER_STATE] shutdown cancel reserved: CANCEL_SHUTDOWN on %s",
                      (report == v::VehicleApPowerStateReport::SHUTDOWN_PREPARE ? "SHUTDOWN_PREPARE" : "SHUTDOWN_POSTPONE"));
                sendApPowerStateReq(toInt(v::VehicleApPowerStateReq::CANCEL_SHUTDOWN), 0);
            }
        } else if (report == v::VehicleApPowerStateReport::SHUTDOWN_CANCELLED ||
                   report == v::VehicleApPowerStateReport::ON) {
            mShutdownRequested.store(false);
            mSystemResetActive.store(false);
            publishHalInitializeState(toInt(g::HalInitializeState::COMPLETED));
        }
    }
    return result;
}

void HondaVehicleHalIpc::onSystemOperatingConditions(
    const SS::OperatingConditionData& c) {

ALOGV("Enter onSystemOperatingConditions");

using ::aidl::android::hardware::automotive::vehicle::VehiclePropValue;

VehiclePropValue v{};
v.prop = kHondaIcbNotificationPropId;  // 0x21414102

constexpr std::size_t kExpectedIcbLength = 18U;

// Temporary values. Replace with generated HAPPI enum constants.
constexpr int32_t kStartTypeUnknown = 1;       // bit7 = UNKNOWN
constexpr int32_t kAntiTheftUnlock = 1;           // Verify enum value
constexpr int32_t kKeyOffTimerUnknown = 1;
constexpr int32_t kCrankLowVoltageUnknown = 1;
constexpr int32_t kHalInitIncomplete = 1;         // Verify enum value
constexpr int32_t kDigikeyOff = 0;                // Verify enum value
constexpr int32_t kPowerExtensionUnknown = 0;
constexpr int32_t kDoorKeyLockedStatus = 1;

int32_t startType = ((c.WakeupInfo & (1<<0)) !=0 ? toInt(g::RunningType::NORMAL_RUNNING) : 0) + 
                        ((c.WakeupInfo & (1<<1)) !=0 ? toInt(g::RunningType::PREPARE_RUNNING) : 0) +
                        ((c.WakeupInfo & (1<<2)) !=0 ? toInt(g::RunningType::OTA) : 0) +
                        ((c.WakeupInfo & (1<<4)) !=0 ? toInt(g::RunningType::DOOR_OPEN) : 0);

int32_t welcomeState = toInt(g::WelcomeState::UNKNOWN);
switch(c.BoardingDoorStatus) {
    case 0x01:
        welcomeState = toInt(g::WelcomeState::STATE_1);
        break;
    case 0x02:
        welcomeState = toInt(g::WelcomeState::STATE_2);
        break;
    case 0x03:
        welcomeState = toInt(g::WelcomeState::STATE_3);
        break;
    case 0x04:
        welcomeState = toInt(g::WelcomeState::STATE_4);
        break;
    case 0x05:
        welcomeState = toInt(g::WelcomeState::STATE_5);
        break;
    case 0x06:
        welcomeState = toInt(g::WelcomeState::STATE_6);
        break;
    case 0x07:
        welcomeState = toInt(g::WelcomeState::STATE_7);
        break;
    case 0x08:
        welcomeState = toInt(g::WelcomeState::STATE_8);
        break;
    case 0x09:
        welcomeState = toInt(g::WelcomeState::STATE_9);
        break;
    default:
        welcomeState = toInt(g::WelcomeState::UNKNOWN);
        break;
}

::honda::oem::modules::HondaPowerTimerManager::instance().onConditions({
        /*accOn=*/c.AccStatus != 0,
        /*welcomeState2=*/welcomeState == toInt(g::WelcomeState::STATE_2),
        /*preOperationWakeup=*/(c.WakeupInfo & (1 << 1)) != 0,
});
/*
 * Complete HONDA_ICB_NOTIFICATION in HAPPI order.
 *
 * Matching fields use the latest received PVM values.
 * Missing fields use temporary defaults/workarounds.
 */
 
v.value.int32Values = {
    toInt(g::RunningType::NORMAL_RUNNING),

    // (c.InlineDiagStatus == 2 ? toInt(g::InlineDiagState::COMPLETED) : 
    //                             (c.InlineDiagStatus == 1 ? 
    //                                     toInt(g::InlineDiagState::IMCOMPLETE) : toInt(g::InlineDiagState::UNKNOWN))),
    toInt(g::InlineDiagState::COMPLETED),

    // WA-A: PVM does not currently provide AntiTheft.
    toInt(g::AntiTheftState::UNLOCK),

    (c.AccStatus == 0 ? toInt(g::AccState::ACC_OFF) : toInt(g::AccState::ACC_ON)),

    (c.FobProximityDetectStatus==1 ? toInt(g::FobDetectState::FOB_DETECT_OFF) :
                                (c.FobProximityDetectStatus==2 ? 
                                        toInt(g::FobDetectState::FOB_DETECT_ON) : toInt(g::FobDetectState::UNKNOWN))),

    welcomeState,

    toInt(g::KeyofftimerStartUpState::OFF),

    (c.DoorKeyLockedStatus == 1 ? toInt(g::DoorKeyLockState::UNLOCK) : toInt(g::DoorKeyLockState::LOCK)),

    toInt(g::LowVoltageState::OFF),

    mHalInitState.load(),

    (c.OtaMgWakeupReqStatus == 1 ? toInt(g::OtaStartUpState::ON) :
         (c.OtaMgWakeupReqStatus == 2 ? toInt(g::OtaStartUpState::OFF) : toInt(g::OtaStartUpState::UNKNOWN))),

    (c.ExtDoorKeyLockingDetectStatus == 1 ? toInt(g::OuterDoorKeyLockState::ALL_LOCK) :
         (c.ExtDoorKeyLockingDetectStatus == 2 ? toInt(g::OuterDoorKeyLockState::OFF) : toInt(g::OuterDoorKeyLockState::UNKNOWN))),

    toInt(g::DigikeyState::OFF),
    (c.PowerSavingWakeupReqStatus == 1 ? toInt(g::PowerSavingState::OFF) : 
        (c.PowerSavingWakeupReqStatus == 2 ? toInt(g::PowerSavingState::ON) : toInt(g::PowerSavingState::UNKNOWN))),

    toInt(g::PowerExtensionState::UNKNOWN),
    (c.AbandonedPersonAlarmStatus == 1 ? toInt(g::LeaveAlarmState::OFF) : 
        (c.AbandonedPersonAlarmStatus == 2 ? toInt(g::LeaveAlarmState::ON) : 
                (c.AbandonedPersonAlarmStatus == 3 ? toInt(g::LeaveAlarmState::FINISH_DISP) : toInt(g::LeaveAlarmState::UNKNOWN)))),

    (c.UserNameDispReqStatus == 1 ? toInt(g::UserNameWakeReqState::OFF) : 
        (c.UserNameDispReqStatus == 2 ? toInt(g::UserNameWakeReqState::ON) : toInt(g::UserNameWakeReqState::UNKNOWN))),

    (c.BackLtStatus == 1 ? toInt(g::BackLtState::OFF) : 
        (c.BackLtStatus == 2 ? toInt(g::BackLtState::ON) : toInt(g::BackLtState::UNKNOWN))),
};

if (v.value.int32Values.size() != kExpectedIcbLength) {
    ALOGE(
            "Invalid ICB length=%zu, expected=%zu",
            v.value.int32Values.size(),
            kExpectedIcbLength);
    return;
}

/*
 * Publish HONDA_ICB_NOTIFICATION only when the payload differs from the
 * one last published. The property is ON_CHANGE and the notification
 * repeats at the PVM's rate.
 *
 * The cache is updated after a successful publish, so a failed one is
 * retried on the next notification.
 *
 * Unsynchronised: the Domain Manager dispatches notifications on a single
 * thread. These two need a lock if that ever changes — assigning
 * icbLastPublished while another thread compares against it reallocates
 * the vector underneath the comparison.
 */
static uint64_t icbSuppressed = 0U;             /* since the last publish */

bool icbChanged = false;
{
    std::lock_guard<std::mutex> lock(mIcbLock);
    icbChanged = (mIcbLastPublished != v.value.int32Values);
}
if (!icbChanged) {
    ++icbSuppressed;
}

if (icbChanged) {
    {
        char line[1024];
        ::honda::oem::ipc::icbFormat(v.value.int32Values.data(),
                                     v.value.int32Values.size(),
                                     line, sizeof(line));
        ALOGI("%s", line);
    }

    /*
     * Stamp it first. initStaticConfig() seeded this property with
     * elapsedRealtimeNano() and VehiclePropertyStore::writeValue() rejects a
     * value older than the one it holds, so an unstamped VehiclePropValue{}
     * can never be published.
     */
    v.timestamp = android::elapsedRealtimeNano();
    v.status = ::aidl::android::hardware::automotive::vehicle::VehiclePropertyStatus::AVAILABLE;
    if (!setPropertyFromVehicle(v)) {
        ALOGE("Failed to publish HONDA_ICB_NOTIFICATION");
        return;
    }

    {
        std::lock_guard<std::mutex> lock(mIcbLock);
        mIcbLastPublished = v.value.int32Values;
    }
    ALOGV("Published HONDA_ICB_NOTIFICATION with %zu HAPPI elements "
          "(%llu identical notification(s) suppressed since the last)",
          v.value.int32Values.size(),
          static_cast<unsigned long long>(icbSuppressed));
    icbSuppressed = 0U;
}

ALOGV("Exit onSystemOperatingConditions");
}

void HondaVehicleHalIpc::onPowerModeWithReason(
    modules::PowerMode mode, uint8_t reason) {
    auto ssReason = static_cast<SS::PowerModeChangeReason>(reason);
    ALOGI("[POWER_STATE] onPowerModeWithReason: mode=%d, reason=%d",
          static_cast<int>(mode), static_cast<int>(reason));

    if (ssReason == SS::PowerModeChangeReason::eShutdownCancelled) {
        ALOGI("[POWER_STATE] eShutdownCancelled received from PVM/DomainManager. Reserving cancel shutdown.");
        mCancelShutdownReserved.store(true);
    } else if (ssReason == SS::PowerModeChangeReason::eSystemReset) {
        ALOGI("[POWER_STATE] eSystemReset from the PVM: power-off transition");
        mSystemResetActive.store(true);
        mShutdownRequested.store(true);
    }
}

bool HondaVehicleHalIpc::publishHalInitializeState(int32_t state) {
    using ::aidl::android::hardware::automotive::vehicle::VehiclePropValue;
    constexpr std::size_t kHalInitIndex = 9U;   // HONDA_ICB_NOTIFICATION[9], see HondaIcbNotificationNames.h
    if (mHalInitState.exchange(state) == state) {
        return true;   // already published with this value
    }
    VehiclePropValue v{};
    v.prop = kHondaIcbNotificationPropId;
    {
        std::lock_guard<std::mutex> lock(mIcbLock);
        if (mIcbLastPublished.empty()) {
            for (const auto& cfg : hondaIpcConfigs()) {
                if (cfg.config.prop == kHondaIcbNotificationPropId) {
                    v.value.int32Values = cfg.initialValue.int32Values;
                    break;
                }
            }
        } else {
            v.value.int32Values = mIcbLastPublished;
        }
        if (v.value.int32Values.size() <= kHalInitIndex) {
            ALOGW("[POWER_STATE] HONDA_ICB_NOTIFICATION has %zu elements; HalInit not published",
                  v.value.int32Values.size());
            return false;
        }
        v.value.int32Values[kHalInitIndex] = state;
    }
    v.timestamp = android::elapsedRealtimeNano();
    v.status = ::aidl::android::hardware::automotive::vehicle::VehiclePropertyStatus::AVAILABLE;
    const bool ok = setPropertyFromVehicle(v);
    if (ok) {
        std::lock_guard<std::mutex> lock(mIcbLock);
        mIcbLastPublished = v.value.int32Values;
    }
    const char* name = icbName_HalInit(state);
    ALOGI("[POWER_STATE] HONDA_ICB_NOTIFICATION HalInit=%s %s", name ? name : "?",
          ok ? "published" : "not stored");
    return ok;
}

bool HondaVehicleHalIpc::sendApPowerStateReq(int32_t state, int32_t param) {
    namespace v = ::aidl::android::hardware::automotive::vehicle;
    v::VehiclePropValue req{};
    req.prop = toInt(v::VehicleProperty::AP_POWER_STATE_REQ);
    req.areaId = 0;
    req.timestamp = android::elapsedRealtimeNano();
    req.status = v::VehiclePropertyStatus::AVAILABLE;
    req.value.int32Values = {state, param};
    ALOGI("[POWER_TIMER] sendApPowerStateReq: prop=0x%x, state=%d, param=%d",
          req.prop, state, param);
    return setPropertyFromVehicle(req);
}

bool HondaVehicleHalIpc::sendGarageModeEnd() {
    namespace v = ::aidl::android::hardware::automotive::vehicle;
    return sendApPowerStateReq(
            toInt(v::VehicleApPowerStateReq::SHUTDOWN_PREPARE),
            toInt(v::VehicleApPowerStateShutdownParam::SLEEP_IMMEDIATELY));
}


}  // namespace ipc
}  // namespace oem
}  // namespace honda
