/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_OemVehicleHalIpc_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_OemVehicleHalIpc_H_

#include <list>
#include <queue>
#include "OemVehicleHalCommon.h"
#include "OemVehicleHalIpcCommon.h"
#include "DefaultConfigIpc.h"
#include "vhal_v1_0/VehicleExtIpcHal.h" // Add Vender Extention
#include "ExtendedMessageHandler.h" // for Event driven
#include "state_machine/BaseState.h" // for VhalState
#include "state_machine/StateId.h"
#include "animation_state_machine/AStateId.h"
#include "animation_state_machine/ABaseState.h"

// DomainManager and UsrCmm SYSTEM IPC communication
#include "IpcWrapper.h"
// for SysCmmService
#include "SysCmmAdapter.h"
// for RetryManager
#include "RetryManager.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;
using namespace vendor;
using namespace vendor::panasonic::hardware::automotive::vehicle_m::V1_0::ipc;
using namespace std::placeholders;

using ::android::sp;

// for GarageMode
constexpr bool GARAGE_MODE_FORCE_ENABLED_DEFAULT       = false;
constexpr uint8_t CAN_INTERRUPTED                      = 0x10U;
constexpr uint32_t CAN_DATA_CAN_STATUS_BIT_SIZE        = 5U;

// for Boot with No HAL Client
constexpr nsecs_t COLD_BOOT_COMPLETED_DELAY            = s2ns(10);

// for Car Power Policy change
constexpr nsecs_t APPLY_POLICY_TIMEOUT                 = ms2ns(500);
constexpr nsecs_t POWER_STATE_CHANGE_ON_TIMEOUT        = ms2ns(1000);

class OemVehicleHalIpc : public OemVehicleHalCommon, public VehicleExtIpcHal {
public:
    OemVehicleHalIpc(
        VehiclePropertyStore* const propStore,
        IVehicleHardware* const VehicleHal,
        /* specify for test only */
        ExtendedMessageHandler* messageHandler=nullptr
    );
    virtual ~OemVehicleHalIpc();
    void onCreate()  override;
    VehiclePropValuePtr get(const VehiclePropValue& requestedPropValue,
                            StatusCode* outStatus);
    bool isCanInterrupted();
    StatusCode set(const VehiclePropValue& propValue);
    bool setPropertyFromVehicle(const VehiclePropValue& propValue);
    bool setPropertyFromVehicleForStateMachine(const VehiclePropValue& propValue);
    bool isOwnedProperty(const int32_t propId) override;
    std::string getName() const override {return HAL_FUNC_ID_IPC;};

private:
    // for Callback to HAL Client
    ::ndk::ScopedAStatus applyPowerPolicy(const std::string policy) const override;
    ::ndk::ScopedAStatus setPowerPolicyGroup(const std::string policyGroup) const override;
    ::ndk::ScopedAStatus notifyCarServiceStarted() override;

private:
    void setSysCmmActivationRequest(const bool& active);
    bool acceptStatusChangeRequest(const VendorPowerState& powerState);
    int sendStatusChangeResponse(const SmIF_Result& result);
    int sendStartupNotification();
    void startupTypeConfirmReq();
    static void resetStartupSystemProperty();
    void initStartupState();
    uint32_t getStartupState() const;
    int getLastApPowerStateReport() const;
    static std::string getStartupStateBitName(const uint32_t bit);
    std::string getStartupStateNames(const uint32_t currentState) const;
    void updateStartupState(const uint32_t& add);
    bool checkStartupStateMatch(const uint32_t& inputStartupState);
    void setStartupState(const uint32_t& inputStartupState);

    static string getApPowerStateReqString(const int32_t value);
    static string getApPowerStateReportString(const int32_t value);
    static string getApPowerStateShutdownParamString(const int32_t value);

    // for Ending Animation(PSDCD)
    void sendEndingAnimationStartRequest();
    void sendEndingAnimationCancelRequest();
    void sendEndingAnimationStartResponse(const int32_t& result);
    void sendEndingAnimationCancelResponse(const int32_t& result);
    void sendEndingAnimationFinishNtf(const int32_t& result);
    AStateId getAnimationState();
    // for GarageMode
    void setGarageModeForceEnabled(const bool garagemode);
    bool isGarageModeEnabled();
    bool isLastGarageModeEnabled() const;
    void onReceiveDeactivationSuppressionKeepAliveRequest(const int suppressionReason);

    // for data reset
    void initDataResetResRcvState();
    uint32_t getDataResetResRcvState() const;
    void updateDataResetResRcvState(const uint32_t add);
    bool isDataResetResRcvComplete() const;
    bool isAndroidBootCompleted() const;
    void sendResetReqToPvm(const int32_t reason, const int32_t type);
    void sendFactoryResetEndNtfToPvm();
    int readDataResetType();
    void sendDataResetPrepareReqToPvm(const int type);
    void sendDataResetStartReqToPvm();
    void sendDataResetCompleteReqToPvm();
    void sendDataResetPrepareReqToSys();
    void sendDataResetStartReqToSys();
    void sendDataResetCompleteReqToSys();
    void sendDataResetPrepareResponse(const int32_t result, const int32_t type);
    void sendDataResetPrepareComplete(const int32_t result, const int32_t type);
    void sendFactoryResetRequest();

    bool hasClient();
    bool isColdBooting();

private:
    VehiclePropertyStore* mPropStore;
    std::shared_ptr<VehiclePropValuePool> mValuePool;
    // for SysCmmService
    std::shared_ptr<SysCmmAdapter> mSysCmmAdapter;
    // for RetryMananger
    sp<RetryManager> mRetryManager;

protected:
    IpcWrapper* mIpcWrapper;

private:
    VehiclePropValuePtr createApPowerStateReq(const VehicleApPowerStateReq req);
    VehiclePropValuePtr createApPowerStateReq(const VehicleApPowerStateReq req, const VehicleApPowerStateShutdownParam param);
    VehiclePropValuePtr createApPowerStateReq(const int32_t state, const int32_t param);
    VehiclePropValuePtr createApPowerStateReq(const int32_t state, const int32_t param, const bool isStore);
    VehiclePropValuePtr createLastApPowerStateReq(const bool& forceGarageModeDisable);
    static int32_t convertGarageModeToDisabled(const int32_t vehicleApShutdownParam);
    VehiclePropValuePtr createRequiredPowerComponentState(const StateId& id);
    VehiclePropValuePtr getFakeCarPowerPolicyData();
    CanPropertyGarageModeResult getGarageModeData();

// Add Vender Extention START
public:
    bool dump(const int& handle, const std::vector<std::string>& options) override;
    void sendBootCompleted() const override;
    void sendUserStartingFromFirstForegroundUser() const override;
    void notifyDisplayState(const bool dispState) const override;
    void setDebug(const bool debug) const override;
    bool isDebug() const override;

    // for SysCmmService
    IVehicleExtIpcSysCmm* getSysCmmAdapter() const override {return mSysCmmAdapter.get();};

private:
    int mLastApPowerStateReport = 0;
    uint32_t mDataResetResRcvState;
    uint32_t mStartupState;
    // int mStatusChangeResponseCount = 0; // (TODO): used for sendFactoryResetEndNtfToPvm() - currently not supported!
    int32_t lastVehicleApShutdownState = -1;
    int32_t lastVehicleApShutdownParam = 0;
    void setVendorRequiredPowerComponentStates(const string section, const string param);
    void cmdHelp(const int fd) const;
// Add Vender Extention END

// for VhalState
private:
    BaseState* mVhalState;
    // for Ending Animation State(PSDCD)
    ABaseState* mAState;
    void updateVhalState(BaseState* const newState);

// for Deactivation suppression monitor
private:
    class DeactivationSuppressionItem
    {
    public:
        int suppressionReason;
        bool isKeepScreen;
    };
    std::list<DeactivationSuppressionItem> mDeactivationSuppressionReasonList;
    void addDeactivationSuppressionReason(const int suppressionReason, const bool isKeepScreen);
    void removeDeactivationSuppressionReason(const int suppressionReason);
    bool isKeepScreenReasonExist();
    bool isDeactivationSuppressionReasonExist(const int suppressionReason);
    bool isKeepScreenReason(const int suppressionReason);
    void clearAllDeactivationSuppressionReason();

// for Event driven START
private:
    class MessageHandlerImpl : public ExtendedMessageHandler {
        public:
            MessageHandlerImpl(OemVehicleHalIpc* oemVehicleHalIpc);

        private:
            void handleMessage(const ExtendedMessage& message) override;
            string getMessageString(const int messageId) const override;

        private:
            OemVehicleHalIpc *mOemVehicleHalIpc;
    };

protected:
    sp<ExtendedMessageHandler> mMessageHandler;
// for Event driven END

// for GarageMode
private:
    bool mIsGarageModeForceEnabled = GARAGE_MODE_FORCE_ENABLED_DEFAULT;

// for CarPowerPolicy Setting
private:
    bool sendApPowerStateReqFromPolicy(const string& policy);
    static bool isApPowerStateRelatedPowerPolicy(const string& policy);
    void reserveApplyPowerPolicy(const string& policy);
    bool applyPowerPolicyIfNeeded(const string& policy);
    void handlePolicyApplyFinished(const string& policy, const bool timeout);
    void runNextPolicyChange();
    void printPolicyQueue();
    queue<string> mPolicyQueue;

#ifdef VHAL_IPC_TEST
public:
    friend class OemVehicleHalIpcTest;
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

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_OemVehicleHalIpc_H_
