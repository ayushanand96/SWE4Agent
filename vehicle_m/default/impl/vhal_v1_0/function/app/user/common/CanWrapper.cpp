/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#define LOG_TAG "UserHal_CanWrapper"
#include "CanWrapper.h"

#include "HalLog.h"
#include "../OemVehicleHalUser.h"

#include <mutex>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

using namespace android;
using namespace android::hardware;
using namespace aidl::android::hardware::automotive::vehicle;

// 静的メンバー変数の定義
CanWrapper* CanWrapper::sInstance = nullptr;
std::once_flag CanWrapper::initInstanceFlag;

/**
 * @fn CanWrapper::CanWrapper(OemVehicleHalUser* oemVehicleHalUser)
 * @brief  Constructs for CanWrapper.
 */
CanWrapper::CanWrapper()
    : pOemVehicleHalUser(nullptr)
{
    HALLOGD("#IN");

    HALLOGD("#OUT");
}

/**
 * @fn CanWrapper::~CanWrapper()
 * @brief  Destructs a CanWrapper.
 */
CanWrapper::~CanWrapper()
{
    HALLOGD("#IN");

    HALLOGD("#OUT");
}

// 必ず一回しか呼ばれないインスタンス生成処理
/**
 * @fn CanWrapper::initInstance()
 * @brief  Initializes the CanWrapper instance only once.
 */
void CanWrapper::initInstance()
{
    HALLOGD("#IN");

    sInstance = new CanWrapper();

    HALLOGD("#OUT");
}

// インスタンス取得
// OemVehicleHalUserで先にインスタンスを作る。その後PersonalizeでgetInstace(nullptr)でインスタンス取得する
/**
 * @fn CanWrapper::getInstance()
 * @brief  Gets the CanWrapper instance.
 */
CanWrapper* CanWrapper::getInstance()
{
    std::call_once(initInstanceFlag, &CanWrapper::initInstance);
    return sInstance;
}

/**
 * @fn CanWrapper::getCanFrameData
 * @brief 現在送信されているCAN信号取得
 */
int CanWrapper::getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata){ // MISRA C++-2008 Rule 7-1-1 CID:5177392, 5177510
    int get_data = DATA_NG;
    get_data = pOemVehicleHalUser->getCanframeData(frame_id, data_dlc, candata);
    return get_data;
};

/**
 * @fn CanWrapper::get_signal_data_map
 * @brief CAN信号のマップ取得
 */
std::vector< OemVehicleCanSignalData> CanWrapper::get_signal_data_map(const uint32_t frame_id, const uint8_t len) // MISRA C++-2008 Rule 7-1-1 CID:5177418, 5177496
{
    std::vector<OemVehicleCanSignalData> value;
    value = pOemVehicleHalUser->get_signal_data_map(frame_id, len);
    return value;
};

// OemVehicleHalUserのインスタンス設定とコールバック登録
/**
 * @fn CanWrapper::registerWrapperSource(OemVehicleHalUser* oemVehicleHalUser)
 * @brief  Registers the OemVehicleHalUser.
 *         Registers the callback for OemVehicleHalUser.
 * @param  oemVehicleHalUser[in] : Pointer to the OemVehicleHalUser.
 */
void CanWrapper::registerWrapperSource(OemVehicleHalUser* oemVehicleHalUser)
{
    HALLOGD("#IN");

    pOemVehicleHalUser = oemVehicleHalUser;

    HALLOGD("#OUT");
}

/**
 * @fn CanWrapper::write_CanData(canfd_frame candata)
 * @brief  Writes Can data.
 * @param  candata[in] : Can data.
 */
StatusCode CanWrapper::write_CanData(const canfd_frame candata) // MISRA C++-2008 Rule 7-1-1 CID:5177419
{
    if(pOemVehicleHalUser == nullptr) {
        HALLOGE("pOemVehicleHalUser is nullptr");
        return StatusCode::INTERNAL_ERROR;
    }else{
        return pOemVehicleHalUser->write_CanData(candata);
    }
}

/**
 * @fn CanWrapper::setCanframeData(uint32_t frame_id, struct canfd_frame candata)
 * @brief  Update the values ​​held in OemVehicleHal.
 * @param  frame_id[in] : Can frame id.
 * @param  candata[in] : Can data.
 */
StatusCode CanWrapper::setCanframeData(const uint32_t frame_id, const struct canfd_frame candata) // MISRA C++-2008 Rule 7-1-1 CID:5177400, 5177483
{

    if(pOemVehicleHalUser == nullptr) {
        HALLOGE("pOemVehicleHalUser is nullptr");
        return StatusCode::INTERNAL_ERROR;
    }else{
        return pOemVehicleHalUser->setCanframeData(frame_id, candata);
    }
}

/**
 * @fn CanWrapper::canCallback(void* arg, int type, struct canfd_frame candata)
 * @brief  1. Callback from OemVehicleHalUser.
 *         2. Executes the callback function registered in CanWrapper.
 * @param  arg[in] : Any argument(No need).
 * @param  type[in] : QueueData.type.
 * @param  candata[in] : Can frame data.
 */
void CanWrapper::canCallback(const int type, const struct canfd_frame candata) // MISRA C++-2008 Rule 7-1-1 CID:5177405, 5177397
{
    ALOGD("(vehicle) VHAL::CanWrapper::canCallback");
    for(auto callbackMethod: mCallbackMethods) {
        for(auto callbackArg: mCallbackArgs) {
            func(callbackMethod, callbackArg, type, candata);
        }
    }
}

/**
 * @fn CanWrapper::registerCallback(FUNC callback, void* arg)
 * @brief  Registers the callback function.
 * @param  callback[in] : Callback function.
 * @param  arg[in] : Any argument.
 */
void CanWrapper::registerCallback(FUNC callback, void* arg)
{
    HALLOGD("#IN");
    
    // Register the callback function and arguments
    mCallbackMethods.push_back(callback);
    mCallbackArgs.push_back(arg);
    
    HALLOGD("#OUT");
}

/**
 * @fn CanWrapper::func(FUNC p_func, void* arg, int type, struct canfd_frame candata)
 * @brief  Executes the callback function.
 * @param  p_func[in] : Callback function.
 * @param  arg[in] : Any argument.
 * @param  type[in] : QueueData.type.
 * @param  candata[in] : Can frame data.
 */
void CanWrapper::func(FUNC p_func, void* arg, const int type, const struct canfd_frame candata) // MISRA C++-2008 Rule 7-1-1 CID:5177414, 5177368
{
    p_func(arg, type, candata);
}


}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor