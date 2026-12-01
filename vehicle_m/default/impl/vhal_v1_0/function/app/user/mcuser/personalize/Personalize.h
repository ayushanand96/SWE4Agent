#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_H_

#include <memory>
#include <functional>
// #include "CanCommunicator.h"
#include "PsnlCommon.h"
#include "PsnlCreateUser.h"
#include "PsnlSwitchUser.h"

#include <OemVehicleHalTypes.h>
#include <VehiclePropertyStore.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{

using android::base::Error;
using android::base::Result;
using namespace android::hardware;
using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;

constexpr int CALLBACK_ARRAY_SIZE = 4;

/**
 * @brief Personalize class.
 */
class Personalize
{
private:
    Personalize(VehiclePropertyStore* propStore);
    std::function<void(int[CALLBACK_ARRAY_SIZE])> mCallback;
    std::function<void(const std::vector<int>&, const int32_t)> mPersistantCallback;
    PsnlCommon mPsnlCommon;
    PsnlCreateUser mPsnlCreateUser;
    PsnlSwitchUser mPsnlSwitchUser;
   
    static void initInstance(VehiclePropertyStore* propStore);

    // 自身のアドレス
    static Personalize* sInstance;

    // 初期化フラグ
    static std::once_flag initInstanceFlag;

    VehiclePropertyStore* mPropStore;

    // 初期化処理
    // 引数なし
    static void initialize(); // MISRA C++-2008 Rule 9-3-3 CID:5053653

    // 現在処理しているイベントProperty
    VehiclePropValue mPropValue;

    //切り替える先の車両ID
    //SWITCH_USER時のみ使用
    int mTargetSwitchVehicleUserId;

    // 作成中の車両ID
    int mTargetCreateVehicleUserId;

    // 切り替え前の車両ID
    int mBeforeSwitchVehicleUserId;

public:
    ~Personalize();
    // コピーコンストラクタと代入演算子を削除して、インスタンスのコピーを防ぐ
    Personalize(const Personalize&) = delete;
    Personalize& operator=(const Personalize&) = delete;

    //Personalizeのインスタンス取得するため関数
    static Personalize* getInstance(VehiclePropertyStore* propStore);

    // 永続的なコールバックを設定するための関数
    void setPersistantCallback(const std::function<void(const std::vector<int>&, const int32_t)> callback);

    /** 
     * @brief UserHalからのイベント受信と分岐処理
     * @param propValue: UserHalから通知されるVehicleProperty
     * @param callback: VehiclePropertyに応じたCAN非同期通信結果を返すためのコールバック関数
     * @return 登録/切替要求に対するCAN通信実施の成否, 0(成功)/1(失敗)/2(未実施)
     */
    int onEvent(const VehiclePropValue& propValue, std::function<void(int[CALLBACK_ARRAY_SIZE])> callback);
    
    /**
     * @brief CanCommunicaterからのドライバ登録応答受信処理  
     *        ドライバ登録要求に対する応答受信,ドライバ登録要求の送信停止を行う
     * @param response_type: PrsnlSys_BCM_CMU_Comm[PrsnlSys_Res1]の値, 登録要求に対する応答種別
     * @return CAN書き込みの成否, 0(成功)/1(失敗)
     */
    int onDriverRegisterResponse(const int response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576298

    /**
     * @brief 現在選択IDの受信処理
     *        CreateUser時は新規に登録されたUserId, UserIdを紐付け情報としてVehiclePropertyに保持する必要がある
     *        SwitchUser時は切替先のUserId, 切替先があっていることの確認に使用
     * @param driverId: PrsnlSys_BCM_Status_Comm[PrsnlSys_ID_State]の値、現在選択中のドライバID
     */
    void onReceiveCurrentDriverId(const int driverId); // MISRA C++-2008 Rule 7-1-1 CID:5053576

    /**
     * @brief CAN非同期通信の結果通知, CanCommunicatorから通知される
     * @param CAN通信結果, 0(成功)/1(失敗)
     */
    void onResult(const int result); // MISRA C++-2008 Rule 7-1-1 CID:5576331

    /**
     * @brief 空きID情報受信処理, 空きID情報をPsnlCommonに渡し、そこで保持
     * @param id: PrsnlSys_BCM_Status_Comm[PrsnlSys_ID[n]_Regist_State]の値
     *            [n]は1~6まで, 値の意味は以下の通り
     *            0: not registered
     *            1: registered without Camera
     *            2: registered with Camera1
     *            3: registered with Camera1 and Camera2
     */
    void onDriverRegisterState(const std::vector<int>& id);

    /**
     * @fn Personalize::onNotifySysState
     * @brief 状態通知
     * @param sys_state: PrsnlSys_BCM_Status_Commの値
    */
    void onNotifySysState(const std::vector<int>& sys_state);

    /**
     * @fn Personalize::onNotifySysRes
     * @brief 応答通知
     * @param sys_res: PrsnlSys_BCM_CMU_Commの値
    */
    void onNotifySysRes(const std::vector<int>& sys_res);

    /**
     * @fn Personalize::onNotifyBcmCustomizeRes
     * @brief BCMカスタマイズ応答通知
     * @param bcm_customize_res: Bcm_Customize_Response_01の値
    */
    void onNotifyBcmCustomizeRes(const std::vector<int>& bcm_customize_res);

    /**
     * @fn Personalize::onNotifyBcmCustomizeStatus
     * @brief BCMカスタマイズ状態通知
     * @param bcm_customize_state: Bcm_Customize_Status_01の値
    */
    void onNotifyBcmCustomizeStatus(const std::vector<int>& bcm_customize_state);

    /**
     * @fn Personalize::onNotifyAduCustomizeRes
     * @brief ADUカスタマイズ応答通知
     * @param adu_customize_res: Adu_Customize_Response_01の値
    */
    void onNotifyAduCustomizeRes(const std::vector<int>& adu_customize_res);

    /**
     * @fn Personalize::onNotifyPushStartStatus
     * @brief 電源状態通知
     * @param start_status: Push_Start_Statusの値
    */
    void onNotifyPushStartStatus(const std::vector<int>& start_status);

    /**
     * @brief ID切替要求の受信処理
     * @param request_type: PrsnlSys_BCM_Status_Comm[PrsnlSys_Switch_ID_CDC_Req]の値, $0(No Action)/$1 (Request)
     * @param driverId: PrsnlSys_BCM_Status_Comm[PrsnlSys_ID_State]の値, 現在選択中のID
     * @return CAN書き込みの成否, 0(成功)/1(失敗)
     */
    int onDriverIdSwitchRequest(const uint8_t request_type, const int driverId); // MISRA C++-2008 Rule 7-1-1 CID:5205838 5205753

    /**
     * @brief ID切替要求受信処理の分岐処理, PersonalizeHalの状態とrequest_typeに応じて応答を変える
     * @param request_type: PrsnlSys_BCM_Status_Comm[PrsnlSys_Switch_ID_CDC_Req]の値, $0(No Action)/$1 (Request)
     * @return CAN書き込みの成否, 0(成功)/1(失敗)
     */
    int handleDriverIdSwitchRequest(const uint8_t request_type); // MISRA C++-2008 Rule 7-1-1 CID:5205842

    /**
     * @brief ドライバ登録状態通知の受信処理
     * @param state_type: PrsnlSys_BCM_Status_Comm[PrsnlSys_State1]の値, 登録状態
     */
    void onDriverRegisterStatus(const int state_type); // MISRA C++-2008 Rule 7-1-1 CID:5576337

    /**
     * @brief ドライバ切替状態通知の受信処理
     * @param state_type: PrsnlSys_BCM_Status_Comm[PrsnlSys_State1]の値, 切替状態
     * @return タイマー停止条件
               true : タイマー停止
               false: タイマー続行
     */
    bool onDriverSwitchStatus(const int state_type); // MISRA C++-2008 Rule 7-1-1 CID:5619759

    /**
     * @brief UserHalに対するCreateUserのCAN通信結果通知
     * @param result: CAN通信結果, 0(登録成功)/1(失敗)
     * @param driverId: 新規作成したdriverId
     */
    void returnCreateUserResultToUserHal(const int result, const int driverId);// MISRA C++-2008 Rule 7-1-1 CID:5576449 5576295

    /**
     * @brief ドライバ切替応答の受信処理
     * @param response_type: PrsnlSys_BCM_CMU_Comm[PrsnlSys_Res1]の値, 切替要求に対する応答種別
     */
    int onDriverSwitchResponse(const int response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576326

    /** 
     * @brief UserHalに対するSwitchUserのCAN通信結果通知
     * @param result: CAN通信結果, 0(登録成功)/1(失敗)
     */  
    void returnSwitchUserResultToUserHal(const int result); // MISRA C++-2008 Rule 7-1-1 CID:5576339

    /** 
     * @brief UserHalに対するCURRENT_IDのCAN通信結果通知
     * @param result: CAN通信結果, 0(登録成功)/1(失敗)
     */
    void completeOnVendorCurrentIdSet(const int result); // MISRA C++-2008 Rule 7-1-1 CID:5576378

    std::shared_ptr<VehiclePropValuePool> getValuePool() const;
};

}  // namespace personalize
}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic

#endif //vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_mcuser_personalize_H_