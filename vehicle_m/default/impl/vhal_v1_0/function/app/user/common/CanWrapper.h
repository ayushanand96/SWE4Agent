/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_CanWrapper_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_CanWrapper_H_

#include "../OemVehicleHalUser.h"

#include <mutex>
#include <vector>
#include <linux/can.h>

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

typedef void (*FUNC)(void* arg, int type, struct canfd_frame candata);

class OemVehicleHalUser;

class CanWrapper{
private:
    CanWrapper();
    ~CanWrapper();
    static void initInstance();

    // 自身のアドレス
    static CanWrapper* sInstance;

    // 初期化フラグ
    static std::once_flag initInstanceFlag;

    // コールバック関数リスト
    std::vector<FUNC> mCallbackMethods;

    // コールバック関数引数リスト
    std::vector<void*> mCallbackArgs;

    // ラッパー元のOemVehicleHalUserポインタ
    OemVehicleHalUser* pOemVehicleHalUser;

public:
    // コピーコンストラクタと代入演算子を削除して、インスタンスのコピーを防ぐ
    CanWrapper(const CanWrapper&) = delete;
    CanWrapper& operator=(const CanWrapper&) = delete;

    static CanWrapper* getInstance();
    void registerWrapperSource(OemVehicleHalUser* oemVehicleHalUser);

    StatusCode write_CanData(const canfd_frame candata); // MISRA C++-2008 Rule 7-1-1 CID:5177419
    StatusCode setCanframeData(const uint32_t frame_id, const struct canfd_frame candata); // MISRA C++-2008 Rule 7-1-1 CID:5177400, 5177483
    void canCallback(const int type, const struct canfd_frame candata); // MISRA C++-2008 Rule 7-1-1 CID:5177405, 5177397
    void registerCallback(FUNC callback,void* arg);
    static void func(FUNC p_func, void* arg, const int type, const struct canfd_frame candata); // MISRA C++-2008 Rule 9-3-3 CID:5177468, MISRA C++-2008 Rule 7-1-1 CID:5177414, 5177368
    int getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata); // MISRA C++-2008 Rule 7-1-1 CID:5177392, 5177510
    std::vector<OemVehicleCanSignalData> get_signal_data_map(const uint32_t frame_id, const uint8_t len); // MISRA C++-2008 Rule 7-1-1 CID:5177418, 5177496
};

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_user_CanWrapper_H_