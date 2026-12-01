/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "VhalState"
#include <typeinfo>
#include "Logger.h"
#include "State.h"
#include "BaseState.h"
#include "ColdbootInitState.h"
#include "ColdbootSMClientReadyState.h"
#include "ColdbootAndroidReadyState.h"
#include "ColdbootSMClientAndroidReadyState.h"
#include "IdleDeactivatedState.h"
#include "FullOperationSysCmmCarServiceReadyState.h"
#include "FullOperationInitState.h"
#include "FullOperationSysCmmReadyState.h"
#include "FullOperationCarServiceReadyState.h"
#include "IdleActivatedState.h"
#include "SleepPrepareInitState.h"
#include "SleepPrepareCarServiceReadyState.h"
#include "SleepPrepareSysCmmReadyState.h"
#include "SleepPrepareSysCmmCarServiceReadyState.h"
#include "HotbootState.h"
#include "FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState.h"
#include "IdleActivatedTimedOnKeepDisplayState.h"
#include "FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting.h"
#include "SleepPrepareInitCarServiceCancellingState.h"
#include "SleepPrepareSysCmmReadyCarServiceCancellingState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

BaseState* State::mBase = new BaseState();
BaseState* State::mColdbootInit = new ColdbootInitState();
BaseState* State::mColdbootSMClientReady = new ColdbootSMClientReadyState();
BaseState* State::mColdbootAndroidReady = new ColdbootAndroidReadyState();
BaseState* State::mColdbootSMClientAndroidReady = new ColdbootSMClientAndroidReadyState();
BaseState* State::mIdleDeactivated = new IdleDeactivatedState();
BaseState* State::mFullOperationInit = new FullOperationInitState();
BaseState* State::mFullOperationSysCmmReady = new FullOperationSysCmmReadyState();
BaseState* State::mFullOperationCarServiceReady = new FullOperationCarServiceReadyState();
BaseState* State::mFullOperationSysCmmCarServiceReady = new FullOperationSysCmmCarServiceReadyState();
BaseState *State::mIdleActivated = new IdleActivatedState();
BaseState* State::mSleepPrepareInit = new SleepPrepareInitState();
BaseState* State::mSleepPrepareCarServiceReady = new SleepPrepareCarServiceReadyState();
BaseState* State::mSleepPrepareSysCmmReady = new SleepPrepareSysCmmReadyState();
BaseState* State::mSleepPrepareSysCmmCarServiceReady = new SleepPrepareSysCmmCarServiceReadyState();
BaseState* State::mHotboot = new HotbootState();
BaseState *State::mFullOperationSysCmmCarServiceReadyTimedOnKeepDisplay = new FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState();
BaseState *State::mIdleActivatedTimedOnKeepDisplay = new IdleActivatedTimedOnKeepDisplayState();
BaseState* State::mFullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting = new FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting();
BaseState* State::mSleepPrepareInitCarServiceCancelling = new SleepPrepareInitCarServiceCancellingState();
BaseState* State::mSleepPrepareSysCmmReadyCarServiceCancelling = new SleepPrepareSysCmmReadyCarServiceCancellingState();

/**
 * @fn BaseState* State::getState(const StateId state)
 * @brief  Returns the state based on the given state ID.
 * @param  state[in] : State ID.
 * @return Pointer to the corresponding state.
 */
BaseState *State::getState(const StateId state)
{
    BaseState* ret;
    APLOGD("[%s](%d) getState(%d)", __func__, __LINE__, state);
    switch(state) {
        case StateId::COLDBOOT_INIT:
            ret = mColdbootInit;
            break;
        case StateId::COLDBOOT_SMCLIENT_READY:
            ret = mColdbootSMClientReady;
            break;
        case StateId::COLDBOOT_ANDROID_READY:
            ret = mColdbootAndroidReady;
            break;
        case StateId::COLDBOOT_SMCLIENT_ANDROID_READY:
            ret = mColdbootSMClientAndroidReady;
            break;
        case StateId::IDLE_DEACTIVATED:
            ret = mIdleDeactivated;
            break;
        case StateId::FULL_OPERATION_INIT:
            ret = mFullOperationInit;
            break;
        case StateId::FULL_OPERATION_SYSCMM_READY:
            ret = mFullOperationSysCmmReady;
            break;
        case StateId::FULL_OPERATION_CARSERVICE_READY:
            ret = mFullOperationCarServiceReady;
            break;
        case StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY:
            ret = mFullOperationSysCmmCarServiceReady;
            break;
        case StateId::IDLE_ACTIVATED:
            ret = mIdleActivated;
            break;
        case StateId::SLEEP_PREPARE_INIT:
            ret = mSleepPrepareInit;
            break;
        case StateId::SLEEP_PREPARE_CARSERVICE_READY:
            ret = mSleepPrepareCarServiceReady;
            break;
        case StateId::SLEEP_PREPARE_SYSCMM_READY:
            ret = mSleepPrepareSysCmmReady;
            break;
        case StateId::SLEEP_PREPARE_SYSCMM_CARSERVICE_READY:
            ret = mSleepPrepareSysCmmCarServiceReady;
            break;
        case StateId::HOTBOOT:
            ret = mHotboot;
            break;
        case StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_TIMED_ON_KEEP_DISPLAY:
            ret = mFullOperationSysCmmCarServiceReadyTimedOnKeepDisplay;
            break;
        case StateId::IDLE_ACTIVATED_TIMED_ON_KEEP_DISPLAY:
            ret = mIdleActivatedTimedOnKeepDisplay;
            break;
        case StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_ENDING_ANIMATION_FINISH_WAITING:
            ret = mFullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting;
            break;
        case StateId::SLEEP_PREPARE_INIT_CAR_SERVICE_CANCELLING:
            ret = mSleepPrepareInitCarServiceCancelling;
            break;
        case StateId::SLEEP_PREPARE_SYSCMM_READY_CAR_SERVICE_CANCELLING:
            ret = mSleepPrepareSysCmmReadyCarServiceCancelling;
            break;
        default:
            ret = mBase;
            break;
    }
    return ret;
}

/**
 * @fn string State::getStateName(const StateId state)
 * @brief  Returns the state name based on the given state ID.
 * @param  state[in] : State ID.
 * @return Name of the corresponding state.
 */
string State::getStateName(const StateId state)
{
    string ret;
    APLOGD("[%s](%d) getStateName(%d)", __func__, __LINE__, state);
    switch (state)
    {
    case StateId::COLDBOOT_INIT:
        ret = "ColdbootInitState";
        break;
    case StateId::COLDBOOT_SMCLIENT_READY:
        ret = "ColdbootSMClientReadyState";
        break;
    case StateId::COLDBOOT_ANDROID_READY:
        ret = "ColdbootAndroidReadyState";
        break;
    case StateId::COLDBOOT_SMCLIENT_ANDROID_READY:
        ret = "ColdbootSMClientAndroidReadyState";
        break;
    case StateId::IDLE_DEACTIVATED:
        ret = "IdleDeactivatedState";
        break;
    case StateId::FULL_OPERATION_INIT:
        ret = "FullOperationInitState";
        break;
    case StateId::FULL_OPERATION_SYSCMM_READY:
        ret = "FullOperationSysCmmReadyState";
        break;
    case StateId::FULL_OPERATION_CARSERVICE_READY:
        ret = "FullOperationCarServiceReadyState";
        break;
    case StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY:
        ret = "FullOperationSysCmmCarServiceReadyState";
        break;
    case StateId::IDLE_ACTIVATED:
        ret = "IdleActivatedState";
        break;
    case StateId::SLEEP_PREPARE_INIT:
        ret = "SleepPrepareInitState";
        break;
    case StateId::SLEEP_PREPARE_CARSERVICE_READY:
        ret = "SleepPrepareCarServiceReadyState";
        break;
    case StateId::SLEEP_PREPARE_SYSCMM_READY:
        ret = "SleepPrepareSysCmmReadyState";
        break;
    case StateId::SLEEP_PREPARE_SYSCMM_CARSERVICE_READY:
        ret = "SleepPrepareSysCmmCarServiceReadyState";
        break;
    case StateId::HOTBOOT:
        ret = "HotbootState";
        break;
    case StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_TIMED_ON_KEEP_DISPLAY:
        ret = "FullOperationSysCmmCarServiceReadyTimedOnKeepDisplayState";
        break;
    case StateId::IDLE_ACTIVATED_TIMED_ON_KEEP_DISPLAY:
        ret = "IdleActivatedTimedOnKeepDisplayState";
        break;
    case StateId::FULL_OPERATION_SYSCMM_CARSERVICE_READY_ENDING_ANIMATION_FINISH_WAITING:
        ret = "FullOperationSysCmmCarServiceReadyState_EndingAnimationFinishWaiting";
        break;
    case StateId::SLEEP_PREPARE_INIT_CAR_SERVICE_CANCELLING:
        ret = "SleepPrepareInitCarServiceCancellingState";
        break;
    case StateId::SLEEP_PREPARE_SYSCMM_READY_CAR_SERVICE_CANCELLING:
        ret = "SleepPrepareSysCmmReadyCarServiceCancellingState";
        break;
    default:
        ret = "BaseState";
        break;
    }
    return ret;
}

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor