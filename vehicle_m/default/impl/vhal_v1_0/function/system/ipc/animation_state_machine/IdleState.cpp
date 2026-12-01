/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_ABaseState"
#include "Logger.h"
#include "AEventDispatcher.h"
#include "ABaseState.h"
#include "AState.h"
#include "AStateId.h"
#include "IdleState.h"
#include "../OemVehicleHalIpcCommon.h"
namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @fn IdleState::IdleState()
 * @brief Constructor.
 */
IdleState::IdleState(){}

/**
 * @fn IdleState::~IdleState()
 * @brief  Destructor.
 */
IdleState::~IdleState(){}

/**
 * @fn StateId IdleState::getStateId()
 * @brief  Retrieves the state ID of the ABaseState.
 * @return The state ID of the ABaseState.
 */
AStateId IdleState::getStateId() const
{
    return AStateId::IDLE;
}

/**
 * @fn ABaseState* IdleState:onEndingAnimationStartRequest()
 * @brief  Request Ending Animation Start.
 * @return The current state.
 */
ABaseState* IdleState::onEndingAnimationStartRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationStartRequest();
    return getState(AStateId::ENDING_ANIMATION_START_WAITING);
}

/**
 * @fn ABaseState* IdleState::onEndingAnimationCancelRequest()
 * @brief  Request Ending Animation Cancel.
 * @return The current state.
 */
ABaseState* IdleState::onEndingAnimationCancelRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    AEventDispatcher::sendEndingAnimationCancelResponse(ANIMATION_RES_NG);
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
