/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "VhalState_AEventDispatcher"
#include "Logger.h"
#include "AEventDispatcher.h"

namespace vendor {

namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

AEventDispatcher::EndingAnimationStartReqCallbackType AEventDispatcher::mEndingAnimationStartReqCallback = nullptr;
AEventDispatcher::EndingAnimationCancelReqCallbackType AEventDispatcher::mEndingAnimationCancelReqCallback = nullptr;
AEventDispatcher::EndingAnimationStartResCallbackType AEventDispatcher::mEndingAnimationStartResCallback = nullptr;
AEventDispatcher::EndingAnimationCancelResCallbackType AEventDispatcher::mEndingAnimationCancelResCallback = nullptr;
AEventDispatcher::EndingAnimationFinishNtfCallbackType AEventDispatcher::mEndingAnimationFinishNtfCallback = nullptr;

/**
 * @fn int AEventDispatcher::registerEndingAnimationStartReqCallback(EndingAnimationStartReqCallbackType callback)
 * @brief  Registers a callback for sending a Ending Animation Start request to SyscmmService.
 * @return Response code.
 */
int AEventDispatcher::registerEndingAnimationStartReqCallback(EndingAnimationStartReqCallbackType const callback)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mEndingAnimationStartReqCallback = callback;

    return 0;
}

/**
 * @fn int AEventDispatcher::registerEndingAnimationCancelReqCallback(EndingAnimationCancelReqCallbackType callback)
 * @brief  Registers a callback for sending a Ending Animation Cancel request to SyscmmService.
 * @return Response code.
 */
int AEventDispatcher::registerEndingAnimationCancelReqCallback(EndingAnimationCancelReqCallbackType const callback)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mEndingAnimationCancelReqCallback = callback;

    return 0;
}

/**
 * @fn int AEventDispatcher::registerEndingAnimationStartResCallback(EndingAnimationStartResCallbackType callback)
 * @brief  Registers a callback for sending a Ending Animation Start response to SYSTEM IPC_gvm.
 * @return Response code.
 */
int AEventDispatcher::registerEndingAnimationStartResCallback(EndingAnimationStartResCallbackType const callback)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mEndingAnimationStartResCallback = callback;

    return 0;
}

/**
 * @fn int AEventDispatcher::registerEndingAnimationCancelResCallback(EndingAnimationCancelResCallbackType callback)
 * @brief  Registers a callback for sending a Ending Animation Cancel response to SYSTEM IPC_gvm.
 * @return Response code.
 */
int AEventDispatcher::registerEndingAnimationCancelResCallback(EndingAnimationCancelResCallbackType const callback)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mEndingAnimationCancelResCallback = callback;

    return 0;
}

/**
 * @fn int AEventDispatcher::registerEndingAnimationFinishNtfCallback(EndingAnimationFinishNtfCallbackType callback)
 * @brief  Registers a callback for sending a Ending Animation Finish notify to SYSTEM IPC_gvm.
 * @return Response code.
 */
int AEventDispatcher::registerEndingAnimationFinishNtfCallback(EndingAnimationFinishNtfCallbackType const callback)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    mEndingAnimationFinishNtfCallback = callback;

    return 0;
}


/**
 * @fn void AEventDispatcher::sendEndingAnimationStartRequest()
 * @brief  Sets the Ending Animation Start request.
 */
void AEventDispatcher::sendEndingAnimationStartRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mEndingAnimationStartReqCallback != nullptr)
    {
        mEndingAnimationStartReqCallback();
    }
}

/**
 * @fn void AEventDispatcher::sendEndingAnimationCancelRequest()
 * @brief  Sets the Ending Animation Cancel request.
 */
void AEventDispatcher::sendEndingAnimationCancelRequest()
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mEndingAnimationCancelReqCallback != nullptr)
    {
        mEndingAnimationCancelReqCallback();
    }
}

/**
 * @fn void AEventDispatcher::sendEndingAnimationStartResponse(const int32_t result)
 * @brief  Sets the Ending Animation start response.
 */
void AEventDispatcher::sendEndingAnimationStartResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mEndingAnimationStartResCallback != nullptr)
    {
        mEndingAnimationStartResCallback(result);
    }
}

/**
 * @fn void AEventDispatcher::sendEndingAnimationCancelResponse(const int32_t result)
 * @brief  Sets the Ending Animation Cancel response.
 */
void AEventDispatcher::sendEndingAnimationCancelResponse(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mEndingAnimationCancelResCallback != nullptr)
    {
        mEndingAnimationCancelResCallback(result);
    }
}

/**
 * @fn void AEventDispatcher::sendEndingAnimationFinishNtf(const int32_t result)
 * @brief  Sets the Ending Animation Finish notify.
 */
void AEventDispatcher::sendEndingAnimationFinishNtf(const int32_t result)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);

    if (mEndingAnimationFinishNtfCallback != nullptr)
    {
        mEndingAnimationFinishNtfCallback(result);
    }
}


}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor