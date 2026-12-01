/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_ABaseState"
#include "Logger.h"
#include "AEventDispatcher.h"
#include "ABaseState.h"
#include "AState.h"
#include "AStateId.h"
#include "EndingAnimationStartedState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn EndingAnimationStartedState::EndingAnimationStartedState()
 * @brief Constructor.
 */
EndingAnimationStartedState::EndingAnimationStartedState(){}

/**
 * @fn EndingAnimationStartedState::~EndingAnimationStartedState()
 * @brief  Destructor.
 */
EndingAnimationStartedState::~EndingAnimationStartedState(){}

/**
 * @fn StateId EndingAnimationStartedState::getStateId()
 * @brief  Retrieves the state ID of the ABaseState.
 * @return The state ID of the ABaseState.
 */
AStateId EndingAnimationStartedState::getStateId() const
{
    return AStateId::ENDING_ANIMATION_STARTED;
}

/**
 * @fn ABaseState* EndingAnimationStartedState::onEndingAnimationStartRequest()
 * @brief  Request Ending Animation Start.
 * @return The current state.
 */
ABaseState* EndingAnimationStartedState::onEndingAnimationStartRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationStartResponse(ANIMATION_RES_OK);
    return this;
}

/**
 * @fn ABaseState* EndingAnimationStartedState::onEndingAnimationCancelRequest()
 * @brief  Request Ending Animation Cancel.
 * @return The ENDING_ANIMATION_CANCELING state.
 */
ABaseState* EndingAnimationStartedState::onEndingAnimationCancelRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationCancelRequest();
    return getState(AStateId::ENDING_ANIMATION_CANCELING);
}

/**
 * @fn ABaseState* EndingAnimationStartedState::onEndingAnimationFinishNotify(const int32_t& result)
 * @brief  Notify Ending Animation finish.
 * @return The IDLE state.
 */
ABaseState* EndingAnimationStartedState::onEndingAnimationFinishNotify(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationFinishNtf(result);
    return getState(AStateId::IDLE);
}


}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
