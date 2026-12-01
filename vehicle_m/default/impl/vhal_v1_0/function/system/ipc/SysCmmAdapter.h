/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_SysCmmAdapter_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_SysCmmAdapter_H_

#include <aidl/vendor/panasonic/hardware/automotive/vehicle_m/BnVehicleExtIpcSysCmm.h>
#include "ExtendedMessageHandler.h"
#include "vhal_v1_0/VehicleExtIpcHal.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;
using namespace std;
using namespace vendor;
using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0::ipc;
using namespace std::placeholders;
using ::android::sp;

static constexpr size_t MAX_TEXT_LENGTH                   = 1024U;

// SysCmmServiceからの応答受信タイムアウト時間
constexpr nsecs_t DEACTIVATION_RES_TIMEOUT_NSEC  = seconds_to_nanoseconds(10);
constexpr nsecs_t ENDING_FINISH_RES_TIMEOUT_NSEC = seconds_to_nanoseconds(40);

// Command arg string from/to Service
namespace SysCmmCommandString {
    /* The parameters below are the same as the definition of SysCmmManager.java. */
    const string CMD_RESPONSE = "response";
    const string RESPONSE_OK = "OK";
    const string RESPONSE_NG = "NG";
    const string CMD_DEACTIVATION_NOT_E911 = "not_e911";
    const string CMD_DEACTIVATION_E911_CANCEL = "e911_cancel";

    /*PSDCD Refresh*/
    const string CMD_REFRESH_RESPONSE = "refresh_response";
    const string REFRESH_REBOOT_NO_REQUIRED = "0";
    const string REFRESH_REBOOT_REQUIRED = "1";

    /* The parameters below are new. */
    const char SEPARATER = ' ';

    /* The following string is referenced when the startup type is either COLD_BOOT or WARM_BOOT. */
    const string BOOT_TYPE_COLD = "COLD_BOOT";
    const string BOOT_TYPE_WARM = "WARM_BOOT";

}  // SysCmmCommandArg

// Parse result of command from Service
enum class SysCmmCommand: int32_t {
    INVALID = -1,

    RESPONSE_OK = 0,
    RESPONSE_NG,
    RESPONSE_NOT_PARAM,
    REFRESH_REBOOT_REQUIRED,
    REFRESH_REBOOT_NO_REQUIRED,
    RESPONSE_INVALID_PARAMS,

};

//refresh response type from Service.
enum class RefreshResponseType: int32_t {
    NO_REQUIRED = 0,
    REQUIRED,
};

class SysCmmAdapter: public BnVehicleExtIpcSysCmm
{
public:
    SysCmmAdapter(const sp<ExtendedMessageHandler> messageHandler);
    ~SysCmmAdapter();

    bool hasCallback() const;

// IF for Service
public:
    // override of IVehicleExtIpcSysCmm
    ::ndk::ScopedAStatus registerSysCmmCallback(const std::shared_ptr<IVehicleExtIpcSysCmmCallback>& callback) override;
    ::ndk::ScopedAStatus sendCommand(const std::string& cmd, int32_t* const _aidl_return) override;
    ::ndk::ScopedAStatus sendDeactivationSuppressionEvent(const int32_t suppressionReason, const bool isKeepScreen, const bool isEnable, int32_t* const _aidl_return) override;
    ::ndk::ScopedAStatus sendDeactivationSuppressionKeepAliveResponse(const int32_t suppressionReason) override;
    ::ndk::ScopedAStatus requestReboot(const int32_t reason, const int32_t type, const int32_t startType, int32_t* const _aidl_return) override;
    ::ndk::ScopedAStatus requestDataResetPrepare(int32_t type, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus requestDataReset(int32_t type, int32_t* _aidl_return) override;
    ::ndk::ScopedAStatus sendAnimationResponse(const int32_t res, const int32_t result, int32_t* const _aidl_return) override;

// IF for HAL
public:
    void requestActivationToService();
    void requestDeactivationToService();
    void notifyAccStatusToService(const bool on);
    void onReceiveDeactivationSuppressionKeepAliveRequest(const int32_t suppressionReason);
    void sendDataResetPrepareResponseToService(const int32_t result, const int32_t type);
    void sendDataResetPrepareCompleteToService(const int32_t result, const int32_t type);
    void sendFactoryResetRequestToService();
    void requestEndingAnimationStart();
    void requestEndingAnimationCancel();
    void requestRefreshToService();
    void sendPowerStateChangeRequestToService(const VendorPowerState powerState);

// from Service -> HAL
private:
    int32_t handleCommandFromService(const string cmd);
    SysCmmCommand parseCommandFromService(const std::string& text) const;
    void sendMessageToHal(const int what);
    void sendDeactivationSuppressionToHal(const int32_t suppressionReason, const bool isKeepScreen, const bool isEnable);
    void sendDeactivationSuppressionKeepAliveResponseToHal(const int32_t suppressionReason);
    void sendMessageToHal(const ExtendedMessage message);
private:
    sp<ExtendedMessageHandler> mMessageHandler;

// for HAL -> Service
private:
    string createActivationCommand();
    string createDeactivationCommand();
    string createRefreshCommand();
    string createCommand(const string& eventCode, const string& optionParam) const;
    string getStartupCommand(const string& startupParam) const;
    void sendCommandToService(const int32_t code);
    void sendCommandToService(const int32_t code, const string cmd);
    void sendDeactivationSuppressionKeepAliveRequestToService(const int32_t suppressionReason);
    void sendAnimationRequestToService(const int32_t req);

// Delay for Animation Response(PSDCD)
    const int64_t ANIMATION_RESPONSE_INTERVAL = 1; /* 1s */
private:
    shared_ptr<IVehicleExtIpcSysCmmCallback> mSysCmmInterfaceCallback;

// for DeactivationSuppression
private:
    bool mIsSleepPreparing;
    std::mutex mMtx;
public:
    void setSleepPrepareState(const bool isSleepPreparing);
private:
    static string getDeactivationSuppressionReasonString(const int32_t suppressionReason);

// for measure response time
private:
    int64_t mLastCommonSynchronizedReqTime = 0;
    int64_t mLastEndingStartReqTime = 0;

// for PowerState Handling
private:
    bool sendPowerStateChangeRequestToServiceInternal(const VendorPowerState powerState);
private:
    VendorPowerState mLastRequestedPowerState = VendorPowerState::INVALID;
    std::mutex mLastRequestedPowerStateMtx;

#ifdef VHAL_IPC_TEST
public:
    friend class SysCmmAdapterTest;
#endif // VHAL_IPC_TEST
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_SysCmmAdapter_H_
