/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_ABaseState"
#include "Logger.h"
#include "AEventDispatcher.h"
#include "ABaseState.h"
#include "AState.h"
#include "AStateId.h"
#include "EndingAnimationCancelingState.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn EndingAnimationCancelingState::EndingAnimationCancelingState()
 * @brief Constructor.
 */
EndingAnimationCancelingState::EndingAnimationCancelingState(){}

/**
 * @fn EndingAnimationCancelingState::~EndingAnimationCancelingState()
 * @brief  Destructor.
 */
EndingAnimationCancelingState::~EndingAnimationCancelingState(){}

/**
 * @fn StateId EndingAnimationCancelingState::getStateId()
 * @brief  Retrieves the state ID of the ABaseState.
 * @return The state ID of the ABaseState.
 */
AStateId EndingAnimationCancelingState::getStateId() const
{
    return AStateId::ENDING_ANIMATION_CANCELING;
}

/**
 * @fn ABaseState* EndingAnimationCancelingState::onEndingAnimationStartRequest()
 * @brief  Request Ending Animation Start.
 * @return The current state.
 */
ABaseState* EndingAnimationCancelingState::onEndingAnimationStartRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationStartRequest();
    return getState(AStateId::ENDING_ANIMATION_START_WAITING);
}

/**
 * @fn ABaseState* EndingAnimationCancelingState::onEndingAnimationCancelRequest()
 * @brief  Request Ending Animation Cancel.
 * @return The current state.
 */
ABaseState* EndingAnimationCancelingState::onEndingAnimationCancelRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationCancelResponse(ANIMATION_RES_OK);
    return this;
}

/**
 * @fn ABaseState* EndingAnimationCancelingState::onEndingAnimationStartResponse(const int32_t result)
 * @brief  Response Ending Animation Start.
 * @return The current state.
 */
ABaseState* EndingAnimationCancelingState::onEndingAnimationStartResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER, result: %d", __func__, __LINE__, result);
    AEventDispatcher::sendEndingAnimationStartResponse(ANIMATION_RES_NG);
    return this;
}

/**
 * @fn ABaseState* EndingAnimationCancelingState::onEndingAnimationCancelResponse(const int32_t result)
 * @brief  Response Ending Animation Start.
 * @return The current state.
 */
ABaseState* EndingAnimationCancelingState::onEndingAnimationCancelResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER, result: %d", __func__, __LINE__, result);
    if( result == ANIMATION_RES_NG){
        AEventDispatcher::sendEndingAnimationCancelResponse(ANIMATION_RES_NG);
        return getState(AStateId::ENDING_ANIMATION_STARTED);
    }
    return this;
}

/**
 * @fn ABaseState* EndingAnimationCancelingState::onEndingAnimationFinishNotify(const int32_t result)
 * @brief  Notify Ending Animation finish.
 * @return The IDLE state.
 */
ABaseState* EndingAnimationCancelingState::onEndingAnimationFinishNotify(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationCancelResponse(result);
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
