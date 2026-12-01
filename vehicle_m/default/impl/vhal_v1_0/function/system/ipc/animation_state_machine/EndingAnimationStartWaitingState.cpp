/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_ABaseState"
#include "Logger.h"
#include "AEventDispatcher.h"
#include "ABaseState.h"
#include "AState.h"
#include "AStateId.h"
#include "EndingAnimationStartWaitingState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn EndingAnimationStartWaitingState::EndingAnimationStartWaitingState()
 * @brief Constructor.
 */
EndingAnimationStartWaitingState::EndingAnimationStartWaitingState(){}

/**
 * @fn EndingAnimationStartWaitingState::~EndingAnimationStartWaitingState()
 * @brief  Destructor.
 */
EndingAnimationStartWaitingState::~EndingAnimationStartWaitingState(){}

/**
 * @fn StateId EndingAnimationStartWaitingState::getStateId()
 * @brief  Retrieves the state ID of the ABaseState.
 * @return The state ID of the ABaseState.
 */
AStateId EndingAnimationStartWaitingState::getStateId() const
{
    return AStateId::ENDING_ANIMATION_START_WAITING;
}


/**
 * @fn ABaseState* EndingAnimationStartWaitingState::onEndingAnimationStartRequest()
 * @brief  Request Ending Animation Start.
 * @return The current state.
 */
ABaseState* EndingAnimationStartWaitingState::onEndingAnimationStartRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationStartResponse(ANIMATION_RES_OK);
    return this;
}

/**
 * @fn ABaseState* EndingAnimationStartWaitingState::onEndingAnimationCancelRequest()
 * @brief  Request Ending Animation Cancel.
 * @return The current state.
 */
ABaseState* EndingAnimationStartWaitingState::onEndingAnimationCancelRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationCancelRequest();
    return getState(AStateId::ENDING_ANIMATION_CANCELING);
}

/**
 * @fn ABaseState* EndingAnimationStartWaitingState::onEndingAnimationStartResponse(const int32_t result)
 * @brief  Response Ending Animation Start.
 * @return The current state.
 */
ABaseState* EndingAnimationStartWaitingState::onEndingAnimationStartResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationStartResponse(result);

    if ( result == ANIMATION_RES_OK ) {
        return getState(AStateId::ENDING_ANIMATION_STARTED);
    }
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
