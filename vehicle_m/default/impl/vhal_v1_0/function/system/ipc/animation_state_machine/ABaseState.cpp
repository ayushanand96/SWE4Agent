/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_ABaseState"
#include "Logger.h"
#include "AEventDispatcher.h"
#include "ABaseState.h"
#include "AState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn StateId ABaseState::getStateId()
 * @brief  Retrieves the state ID of the ABaseState.
 * @return The state ID of the ABaseState.
 */
AStateId ABaseState::getStateId() const
{
    return AStateId::BASE;
}

/**
 * @fn void ABaseState::printState(bool isDebug)
 * @brief  Prints the current state of the ABaseState for debugging purposes.
 * @param  isDebug[in] : Switch the log output destination to either Debug or Information.
 */
void ABaseState::printState(const bool isDebug) const
{
    if (isDebug) {
        APLOGD("[%s](%d) %s state now", __func__, __LINE__,
            AState::getStateName(this->getStateId()).c_str()); // debug
    } else {
        APLOGI("[%s](%d) %s state now", __func__, __LINE__,
            AState::getStateName(this->getStateId()).c_str());
    }
}

/**
 * @fn ABaseState* ABaseState::getState(StateId afterState)
 * @brief  Retrieves the state corresponding to the given state ID.
 * @param  afterState[in] : The ID of the state to retrieve.
 * @return The state corresponding to the given state ID.
 */
ABaseState* ABaseState::getState(const AStateId afterState) const
{
    APLOGD("[%s](%d) switchState(%d)", __func__, __LINE__, afterState);
    const AStateId beforeState = this->getStateId();

    if (beforeState != afterState) {
        APLOGI("*** AnimationState : [%s] -> [%s]",
                AState::getStateName(beforeState).c_str(), AState::getStateName(afterState).c_str());
    }
    return AState::getState(afterState);
}

/**
 * @fn ABaseState* ABaseState::onEndingAnimationStartRequest()
 * @brief  Request Ending Animation Start.
 * @return The current state.
 */
ABaseState* ABaseState::onEndingAnimationStartRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn ABaseState* ABaseState::onEndingAnimationCancelRequest()
 * @brief  Request Ending Animation Cancel.
 * @return The current state.
 */
ABaseState* ABaseState::onEndingAnimationCancelRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    return this;
}

/**
 * @fn ABaseState* ABaseState::onEndingAnimationStartResponse(const int32_t result)
 * @brief  Response Ending Animation Start.
 * @return The current state.
 */
ABaseState* ABaseState::onEndingAnimationStartResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER, result: %d", __func__, __LINE__, result);
    return this;
}

/**
 * @fn ABaseState* ABaseState::onEndingAnimationCancelResponse(const int32_t result)
 * @brief  Response Ending Animation finish.
 * @return The current state.
 */
ABaseState* ABaseState::onEndingAnimationCancelResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER, result: %d", __func__, __LINE__, result);
    return this;
}

/**
 * @fn ABaseState* ABaseState::onEndingAnimationFinishNotify(const int32_t result)
 * @brief  Notify Ending Animation finish.
 * @return The current state.
 */
ABaseState* ABaseState::onEndingAnimationFinishNotify(const int32_t result)
{
    APLOGD("[%s](%d) ENTER, result: %d", __func__, __LINE__, result);
    return this;
}


}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
