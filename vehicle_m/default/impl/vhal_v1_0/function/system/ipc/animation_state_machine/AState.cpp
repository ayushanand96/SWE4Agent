/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalAState"
#include <typeinfo>
#include "Logger.h"
#include "AState.h"
#include "ABaseState.h"
#include "IdleState.h"
#include "EndingAnimationStartWaitingState.h"
#include "EndingAnimationStartedState.h"
#include "EndingAnimationCancelingState.h"


namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

ABaseState* AState::mBase = new ABaseState();
ABaseState* AState::mIdleState = new IdleState();
ABaseState* AState::mEndingAnimationStartWaitingState = new EndingAnimationStartWaitingState();
ABaseState* AState::mEndingAnimationStartedState = new EndingAnimationStartedState();
ABaseState* AState::mEndingAnimationCancelingState = new EndingAnimationCancelingState();


/**
 * @fn BaseState* State::getState(StateId state)
 * @brief  Returns the state based on the given state ID.
 * @param  state[in] : State ID.
 * @return Pointer to the corresponding state.
 */
ABaseState* AState::getState(const AStateId state)
{
    ABaseState* ret;
    APLOGD("[%s](%d) getState(%d)", __func__, __LINE__, state);
    switch(state) {
        case AStateId::IDLE:
            ret = mIdleState;
            break;
        case AStateId::ENDING_ANIMATION_START_WAITING:
            ret = mEndingAnimationStartWaitingState;
            break;
        case AStateId::ENDING_ANIMATION_STARTED:
            ret = mEndingAnimationStartedState;
            break;
        case AStateId::ENDING_ANIMATION_CANCELING:
            ret = mEndingAnimationCancelingState;
            break;
        default:
            ret = mBase;
            break;
    }
    return ret;
}

/**
 * @fn string State::getStateName(StateId state)
 * @brief  Returns the state name based on the given state ID.
 * @param  state[in] : State ID.
 * @return Name of the corresponding state.
 */
string AState::getStateName(const AStateId state)
{
    string ret;
    APLOGD("[%s](%d) getStateName(%d)", __func__, __LINE__, state);
    switch (state) {
    case AStateId::IDLE:
        ret = "Idle";
        break;
    case AStateId::ENDING_ANIMATION_START_WAITING:
        ret = "EndingAnimationStartWaitingState";
        break;
    case AStateId::ENDING_ANIMATION_STARTED:
        ret = "EndingAnimationStartedState";
        break;
    case AStateId::ENDING_ANIMATION_CANCELING:
        ret = "EndingAnimationCancelingState";
        break;
    default:
        ret = "ABaseState";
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