/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_State_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_State_H_

#include "BaseState.h"
#include <string>
#include "StateId.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

using namespace std;

/**
 * @brief State class.
 */
class State
{
public:
    static BaseState* getState(const StateId state);
    static string getStateName(const StateId state);

private:
    static BaseState* mBase;
    static BaseState* mColdbootInit;
    static BaseState* mColdbootSMClientReady;
    static BaseState* mColdbootAndroidReady;
    static BaseState* mColdbootSMClientAndroidReady;
    static BaseState* mIdleDeactivated;
    static BaseState* mFullOperationInit;
    static BaseState* mFullOperationSysCmmReady;
    static BaseState* mFullOperationCarServiceReady;
    static BaseState* mFullOperationSysCmmCarServiceReady;
    static BaseState* mIdleActivated;
    static BaseState* mSleepPrepareInit;
    static BaseState* mSleepPrepareCarServiceReady;
    static BaseState* mSleepPrepareSysCmmReady;
    static BaseState* mSleepPrepareSysCmmCarServiceReady;
    static BaseState* mHotboot;
    static BaseState* mFullOperationSysCmmCarServiceReadyTimedOnKeepDisplay;
    static BaseState* mIdleActivatedTimedOnKeepDisplay;
    static BaseState* mFullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting;
    static BaseState* mSleepPrepareInitCarServiceCancelling;
    static BaseState* mSleepPrepareSysCmmReadyCarServiceCancelling;
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_State_H_