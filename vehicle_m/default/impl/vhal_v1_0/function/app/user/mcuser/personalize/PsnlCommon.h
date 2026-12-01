#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlCommon_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlCommon_H_

#include <memory>
#include <functional>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser {

constexpr int VEHICLE_DRIVER_ID_MAX_COMMON = 7;

class PsnlCommon
{
private:
    // ID登録情報
    int mDriverIdRegistStatus[VEHICLE_DRIVER_ID_MAX_COMMON] = {0};

public:
    PsnlCommon();
    ~PsnlCommon();

    // 空ID情報受信処理
    //  常時受信
    //   空ID情報を保持
    //    Personlize::onDriverRegisterStateから呼び
    //   0: not registered
    //   1: registered without Camera
    //   2: registered with Camera1
    //   3: registered with Camera1 and Camera2
    void onDriverRegisterState(const std::vector<int>& id);

    // 空ID取得処理
    //　ID登録情報でもっとも小さい車両ID返す
    // 引数なし想定
    int getUnregisteredId() const; // MISRA C++-2008 Rule 9-3-3 CID:5053611

    // ID切替要求受信処理、CREATE_USER/SWITCH_USERどちらの処理中でもない場合はPsnlCommonクラスで処理
    //  Personalize::onDriverIdSwitchRequestから呼び出し
    //   引数要らない想定
    static int onDriverIdSwitchRequestNoAction(); // MISRA C++-2008 Rule 9-3-3 CID:5177526

    static int onDriverIdSwitchRequestComplete(); // MISRA C++-2008 Rule 9-3-3 CID:5205775
};



}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif ////vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_PsnlCommon_H_
