#define LOG_TAG "PersonalizeHal_Personalize"

#include "Personalize.h"
#include "CanCommunicator.h"
#include <memory>
#include <functional>
#include <utils/SystemClock.h>
#include <OemVehicleHalTypes.h>
#include "../../common/HalLog.h"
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
using namespace aidl::android::hardware::automotive::vehicle;

constexpr int32_t PROPERTY_VALUE_SWITCH_USER = static_cast<int32_t>(Aosp_VehicleProperty::SWITCH_USER); // MISRA C++-2008 Rule 2-10-4 CID:5052938
constexpr int32_t CREATE_USER = static_cast<int32_t>(Aosp_VehicleProperty::CREATE_USER);
constexpr int32_t VENDOR_REQUIRED_CARUSR_LINK_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_LINK_ID);
constexpr int32_t VENDOR_REQUIRED_CARUSR_CURRENT_ID = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_REQUIRED_CARUSR_CURRENT_ID);

// constexpr int VEHICLE_DRIVER_ID_MAX = 6;

// 静的メンバー変数の定義
Personalize* Personalize::sInstance = nullptr;
std::once_flag Personalize::initInstanceFlag;

/**
 * @fn Personalize::Personalize
 * @brief Construct a new Personalize:: Personalize object
 */
Personalize::Personalize(VehiclePropertyStore* propStore)
    : mPsnlCommon(),
      mPsnlCreateUser(),
      mPsnlSwitchUser(),
      mPropStore(propStore),
      mPropValue(),
      mTargetSwitchVehicleUserId(0),
      mTargetCreateVehicleUserId(0),
      mBeforeSwitchVehicleUserId(0)
{
    HALLOGD("#IN");

    initialize();
    
    HALLOGD("#OUT");
}

/**
 * @fn Personalize::~Personalize
 * @brief Destroy the Personalize:: Personalize object
 */
Personalize::~Personalize()
{
    HALLOGD("#IN");

    HALLOGD("#OUT");
}

/**
 * @fn Personalize::initialize
 * @brief 初期化処理
 */
void Personalize::initialize(){
    HALLOGD("#IN");
    //CanCommunicator起動
    (void)CanCommunicator::getInstance(); // MISRA C++-2008 Rule 0-1-7 CID:5177086
}

// 必ず一回しか呼ばれないインスタンス生成処理
/**
 * @fn Personalize::initInstance()
 * @brief  Initializes the Personalize instance only once.
 */
void Personalize::initInstance(VehiclePropertyStore* propStore)
{
    HALLOGD("#IN");

    sInstance = new Personalize(propStore);

    HALLOGD("#OUT");
}

// インスタンス取得
// OemVehicleHalUserで先にインスタンスを作る。その後PersonalizeでgetInstace(nullptr)でインスタンス取得する
/**
 * @fn CanWrapper::getInstance()
 * @brief  Gets the CanWrapper instance.
 */
Personalize* Personalize::getInstance(VehiclePropertyStore* propStore)
{
    std::call_once(initInstanceFlag, &Personalize::initInstance, propStore);
    return sInstance;
}


void Personalize::setPersistantCallback(const std::function<void(const std::vector<int>&, const int32_t)> callback)
{
    HALLOGD("#IN setPersistantCallback");
    mPersistantCallback = callback;
    HALLOGD("#OUT setPersistantCallback");
}
/**
 * @fn Personalize::onEvent
 * @brief Userブロックからのイベント受信処理

 * @param propValue CreateUser or SwitchUser
 * @param callback Userブロックへの応答返却用関数
 * @return int 0(成功)/0以外(失敗)
 */
int Personalize::onEvent(const VehiclePropValue& propValue, const std::function<void(int[CALLBACK_ARRAY_SIZE])> callback) // MISRA C++-2008 Rule 7-1-1 CID:5053660
{
    HALLOGD("#IN propValue.prop:%d", propValue.prop);
    
    int ret = 0;
    mPropValue = propValue;
    mCallback = callback;
    mTargetSwitchVehicleUserId = 0; // 切替要求中の車両ID
    mTargetCreateVehicleUserId = 0; // 作成要求中の車両ID
    VehiclePropertyStore::ValuesResultType linkData = {};

    switch (propValue.prop){
        case CREATE_USER:{
            // C-BCMのドライバの空きIDのなかで最も小さなIDに登録
            mTargetCreateVehicleUserId = mPsnlCommon.getUnregisteredId();
            HALLOGI("TargetCreateVehicleUserId:%d", mTargetCreateVehicleUserId);
            if(mTargetCreateVehicleUserId == 0){
                HALLOGW("No unregistered ID");
                mPropValue = {}; // propValueを初期化
                return 1; // CAN通信の失敗
            }
            //Personalize::returnCreateUserResultToUserHalをコールバックとして、PsnlCreateUserに渡す
            ret = mPsnlCreateUser.sendCreateUserRequest(mTargetCreateVehicleUserId, std::bind(&Personalize::returnCreateUserResultToUserHal, this, std::placeholders::_1, std::placeholders::_2));
            break;
        }
        case PROPERTY_VALUE_SWITCH_USER:{ // MISRA C++-2008 Rule 2-10-4 CID:5052938
            //紐づけ情報取得
            linkData = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_LINK_ID);

            VehiclePropertyStore::ValuesResultType currentIds = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_CURRENT_ID);

            // CURRENT_IDのnull参照回避
            if ((!currentIds.ok()) || (currentIds.value().size() == 0U) || (currentIds.value()[0] == nullptr)) { // MISRA C++-2008 Rule 5-0-4 CID:5600336
                HALLOGW("Not set CURRENT_ID");
                mPropValue = {}; // propValueを初期化
                return 1; // CAN通信の失敗
            }
            const int selectedVehicleId{currentIds.value()[0]->value.int32Values[0]}; //現在選択中のドライバId MISRA C++-2008 Rule 0-1-6 CID:5177077
            const int targetAndroidUser{propValue.value.int32Values[2]}; //切替先のAndroidIdはSWITCH_USERのvalues.int32Valuesの2番目にある MISRA C++-2008 Rule 0-1-6 CID:5052757
            const int32_t targetAndroidUserFlag = propValue.value.int32Values[3]; //切替先のAndroidユーザのフラグはSWITCH_USERのvalues.int32Valuesの3番目にある // MISRA C++-2008 Rule 7-1-1 CID:5205755

            // Guestユーザの場合は、Guestユーザに切り替える
            if((static_cast<std::uint32_t>(targetAndroidUserFlag) & static_cast<std::uint32_t>(toInt(UserInfo::USER_FLAG_GUEST))) != 0U){ // MISRA C++-2008 Rule 5-0-13 CID:5205461 MISRA C++-2008 Rule 5-0-21 CID:5728436 5728218
                mTargetSwitchVehicleUserId = 7; // Guestユーザの車両IDは7
                HALLOGI("Guest User Switch");
                if((mTargetSwitchVehicleUserId == selectedVehicleId) || (0 == selectedVehicleId)){
                    // 切替先ドライバIDと現在選択ドライバIDが同じ または 現在選択ドライバIDが0(Initial Value)の場合
                    // 現在選択ドライバIDが0(Initial Value)はゲストとして扱う
                    HALLOGI("Switch ID[%d] and the selected ID[%d] are the same ", mTargetSwitchVehicleUserId, selectedVehicleId);
                    mPropValue = {}; // propValueを初期化
                    return 2; // CAN通信実施しない
                }
                ret = mPsnlSwitchUser.sendSwitchUserRequest(mTargetSwitchVehicleUserId, std::bind(&Personalize::returnSwitchUserResultToUserHal, this, std::placeholders::_1));
                break;
            }

            // 現在選択中のドライバIDと切り替え先のドライバIDが同じ場合 -> CAN通信行わない
            // 現在選択中のドライバIDと切り替え先のドライバIDが異なる場合 & 紐づけ情報から切り替え先のドライバIDが取得できた場合 -> CAN通信行う
            // 現在選択中のドライバIDと切り替え先のドライバIDが異なる場合 & 紐づけ情報から切り替え先のドライバIDが取得できなかった場合 -> CAN通信失敗(実施不可エラー)

            // VENDOR_REQUIRED_CARUSR_LINK_IDのnull参照回避
            if ((!linkData.ok()) || (linkData.value().size() == 0U) || (linkData.value()[0] == nullptr)) { // MISRA C++-2008 Rule 5-0-4 CID:5600336
                HALLOGW("Not set VENDOR_REQUIRED_CARUSR_LINK_ID");
                mPropValue = {}; // propValueを初期化
                return 1; // CAN通信の失敗
            }

            //切り替える先のドライバID取得
            //linkData(紐づけ情報)から車両IDを取り出す
            //linkData[0].value.int32Values[0]は使用しない
            for(int i = 1; i < 7; i++) {
                //最新情報を取得するためlinkData[0]をみる
                if (linkData.value()[0]->value.int32Values[i] == targetAndroidUser) {
                    mTargetSwitchVehicleUserId = i;
                }
            }

            // 一致する車両IDがない場合は車両ゲストドライバに切り替える
            if(mTargetSwitchVehicleUserId == 0){
                HALLOGW("TargetSwitchVehicleUserId is %d, switch to guest driver", mTargetSwitchVehicleUserId);
                mTargetSwitchVehicleUserId = 7; //　ターゲットが見つからない場合はゲストドライバに切り替える
            }

            // 現在選択中のドライバIDと切り替え先のドライバIDの比較
            if(mTargetSwitchVehicleUserId == selectedVehicleId){
                //同じ場合CAN通信行わない
                HALLOGI("Switch ID[%d] and the selected ID[%d] are the same ", mTargetSwitchVehicleUserId, selectedVehicleId);
                mPropValue = {}; // propValueを初期化
                return 2; // CAN通信実施しない
            }

            HALLOGI("TargetSwitchVehicleUserId:%d",  mTargetSwitchVehicleUserId);
            //Personalize::returnSwitchUserResultToUserHalをコールバックとして、PsnlSwitchUserに渡す
            ret = mPsnlSwitchUser.sendSwitchUserRequest(mTargetSwitchVehicleUserId, std::bind(&Personalize::returnSwitchUserResultToUserHal, this, std::placeholders::_1));
            break;
        }
        case VENDOR_REQUIRED_CARUSR_CURRENT_ID:{
            // 車両ドライバのみ切り替える処理
            mTargetSwitchVehicleUserId = propValue.value.int32Values[0]; // 切り替え先の車両ドライバID
            VehiclePropertyStore::ValuesResultType currentIds = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_CURRENT_ID);
            // CURRENT_IDのnull参照回避
            if ((!currentIds.ok()) || (currentIds.value().size() == 0U) || (currentIds.value()[0] == nullptr)) { // MISRA C++-2008 Rule 5-0-4 CID:5600336
                HALLOGW("Not set CURRENT_ID");
                mPropValue = {}; // propValueを初期化
                return 1; // CAN通信の失敗
            }
            mBeforeSwitchVehicleUserId = currentIds.value()[0]->value.int32Values[0]; // 切り替え前の車両ドライバID

            // 切り替え先の車両ドライバIDが1~6ではない場合、ゲストドライバに切り替える
            if((mTargetSwitchVehicleUserId < 1) || (mTargetSwitchVehicleUserId > 6)){ // MISRA C++-2008 Rule 5-2-1 CID:5576234
                HALLOGW("TargetSwitchVehicleUserId is %d, switch to guest driver", mTargetSwitchVehicleUserId);
                mTargetSwitchVehicleUserId = 7; //　ターゲットドライバが異常のため、ゲストドライバに切り替える
            }

            // 現在選択中のドライバIDと切り替え先のドライバIDの比較
            if(mTargetSwitchVehicleUserId == mBeforeSwitchVehicleUserId){
                //同じ場合CAN通信行わない
                HALLOGI("Switch ID[%d] and the selected ID[%d] are the same ", mTargetSwitchVehicleUserId, mBeforeSwitchVehicleUserId);
                mPropValue = {}; // propValueを初期化
                return 2; // CAN通信実施しない
            }

            HALLOGI("Switch Driver[%d] to Driver[%d]", mBeforeSwitchVehicleUserId, mTargetSwitchVehicleUserId);
            //Personalize::completeOnVendorCurrentIdSetをコールバックとして、PsnlSwitchUserに渡す
            ret = mPsnlSwitchUser.sendSwitchUserRequest(mTargetSwitchVehicleUserId, std::bind(&Personalize::completeOnVendorCurrentIdSet, this, std::placeholders::_1));
            break;
        }
        default:{
            ret = 1; // CAN通信の失敗
            break; // MISRA C++-2008 Rule 6-4-3 CID:5660185, MISRA C++-2008 Rule 6-4-5 CID:5053370
        }
    }
    
    HALLOGD("ret:%d", ret);
    if(ret == 1){ // CAN通信失敗したときにpropValueを初期化
        mPropValue = {};
    }
    return ret;
}

/**
 * @fn Personalize::onDriverRegisterResponse
 * @brief ドライバ登録応答受信処理
 * @param response_type ドライバ登録応答の種類
 */
int Personalize::onDriverRegisterResponse(const int response_type) // MISRA C++-2008 Rule 7-1-1 CID:5576298
{
    // ドライバ登録応答はPsnlCreateUserしか受け付けないのでPsnlCreateUserに通知
    const int ret = mPsnlCreateUser.onDriverRegisterResponse(response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576299
    HALLOGD("ret:%d", ret);
    return ret;
}

/**
 * @fn Personalize::onReceiveCurrentDriverId
 * @brief 現在選択ID受信処理
 */
void Personalize::onReceiveCurrentDriverId(const int driverId) // MISRA C++-2008 Rule 7-1-1 CID:5053576
{   
    // CURRENT_IDとPrsnl_ID_Stateが同じ場合、CURRENT_IDを更新しない
    VehiclePropertyStore::ValuesResultType currentIds = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_CURRENT_ID);

    //CURRENT_IDがNullではない時のみ、値を比較する(Null参照回避)
    if ((currentIds.ok()) && (currentIds.value().size() > 0U) && (currentIds.value()[0] != nullptr)) { // MISRA C++-2008 Rule 5-0-4 CID:5177160
        // nullではない時
        const int selectedVehicleId = currentIds.value()[0]->value.int32Values[0]; //現在選択中のドライバId // MISRA C++-2008 Rule 7-1-1 CID:5576419
        if(driverId == selectedVehicleId){
            // 現在選択IDとPrsnl_ID_Stateが同じ場合、CURRENT_IDを更新しないため即座にreturnする
            return;
        }
    }else{
        // nullの時はログを出力して、初期値を作成する
        HALLOGW("Not set CURRENT_ID");
    }

    HALLOGI("Changed driverId : %d", driverId);

    // 現在選択IDはPsnlCreateUserしか受け付けないのでPsnlCreateUserに通知
    mPsnlCreateUser.onReceiveCurrentDriverId(driverId);
   
    // Prepare temp propValue
    // Prop
    const auto temp_propValue = std::unique_ptr<VehiclePropValue>(new VehiclePropValue()); // MISRA C++-2008 Rule 7-1-1 CID:5177388
    temp_propValue->prop = static_cast<int32_t>(VENDOR_REQUIRED_CARUSR_CURRENT_ID);
    
    // Timestamp
    const int64_t temp_timestamp = elapsedRealtimeNano(); // MISRA C++-2008 Rule 7-1-1 CID:5177466
    temp_propValue->timestamp = temp_timestamp;

    //int32Values
    const int32_t temp_driverId = static_cast<int32_t>(driverId); // MISRA C++-2008 Rule 7-1-1 CID:5177421
    temp_propValue->value.int32Values.resize(1U); // MISRA C++-2008 Rule 5-0-4 CID:5177160
    temp_propValue->value.int32Values[0] = temp_driverId;

    //Write PropValue
    //mPropstore null check
    if(mPropStore != nullptr){
        const bool propvalue_write_result = mPropStore->writeValue(getValuePool()->obtain(*temp_propValue),false, VehiclePropertyStore::EventMode::NEVER).ok(); // MISRA C++-2008 Rule 7-1-1 CID:5177427
        HALLOGD("propvalue_write_result:%d", propvalue_write_result);
    }else{
        HALLOGW("mPropStore is nullptr ");
    }
}

/**
 * @fn Personalize::onResult
 * @brief ドライバ登録/切替結果(現在成功・失敗のみ)処理
 * @param result 登録/切替結果(現在成功・失敗のみ)
 */
void Personalize::onResult(const int result) // MISRA C++-2008 Rule 7-1-1 CID:5576331
{
    if(mPropValue.prop == CREATE_USER) {
        // CREATE_USER処理中はPsnlCreateUserで処理
        HALLOGI("CreateUser result : %d", result);
        mPsnlCreateUser.onDriverRegisterResult(result);
    } else if((mPropValue.prop == PROPERTY_VALUE_SWITCH_USER) || (mPropValue.prop == VENDOR_REQUIRED_CARUSR_CURRENT_ID)) { // MISRA C++-2008 Rule 5-2-1 CID:5576110, MISRA C++-2008 Rule 2-10-4 CID:5052938
        // SWITCH_USER処理中はPsnlSwitchUserで処理
        // VENDOR_REQUIRED_CARUSR_CURRENT_IDの場合はSWITCH_USER処理中
        HALLOGI("SwitchUser result : %d", result);
        mPsnlSwitchUser.onDriverSwitchResult(result);
    }else{
        HALLOGW("Invalid propValue.prop %d", mPropValue.prop);
    }

}

/**
 * @fn Personalize::onDriverRegisterState
 * @brief 空ID情報受信処理
 * 常時受信
 * 空ID情報をPsnlCommonクラスに渡し、そこで保持する
 */
void Personalize::onDriverRegisterState(const std::vector<int>& id) {
    if (id.size() != static_cast<size_t>(VEHICLE_DRIVER_ID_MAX_COMMON)) {
        return;
    }
    // PsnlCommonクラスに渡し、そこで保持する
    mPsnlCommon.onDriverRegisterState(id);
}

/**
 * @fn Personalize::onNotifySysState
 * @brief 状態通知
 * 常時受信
 */
void Personalize::onNotifySysState(const std::vector<int>& sys_state) {
    if ((mPersistantCallback == nullptr) || (sys_state.size() != static_cast<size_t>(13))) {
        return;
    }
    constexpr int32_t VENDOR_PRSNLSYSBCM_STATUS_COMM = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_STATUS_COMM);
    mPersistantCallback(sys_state, VENDOR_PRSNLSYSBCM_STATUS_COMM);
}

/**
 * @fn Personalize::onNotifySysRes
 * @brief 応答通知
 * 常時受信
 */
void Personalize::onNotifySysRes(const std::vector<int>& sys_res) {
    if ((mPersistantCallback == nullptr) || (sys_res.size() != static_cast<size_t>(5))) {
        return;
    }
    constexpr int32_t VENDOR_PRSNLSYSBCM_CMU_COMM = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PRSNLSYSBCM_CMU_COMM);
    mPersistantCallback(sys_res, VENDOR_PRSNLSYSBCM_CMU_COMM);
}

/**
 * @fn Personalize::onNotifyBcmCustomizeRes
 * @brief BCMカスタマイズ応答通知
 */
void Personalize::onNotifyBcmCustomizeRes(const std::vector<int>& bcm_customize_res) {
    if ((mPersistantCallback == nullptr) || (bcm_customize_res.size() != static_cast<size_t>(2))) {
        return;
    }
    constexpr int32_t VENDOR_BCM_CUSTOMIZE_RES_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_RES_01);
    mPersistantCallback(bcm_customize_res, VENDOR_BCM_CUSTOMIZE_RES_01);
}

/**
 * @fn Personalize::onNotifyBcmCustomizeStatus
 * @brief BCMカスタマイズ状態通知
 */
void Personalize::onNotifyBcmCustomizeStatus(const std::vector<int>& bcm_customize_state) {
    if ((mPersistantCallback == nullptr) || (bcm_customize_state.size() != static_cast<size_t>(1))) {
        return;
    }
    constexpr int32_t VENDOR_BCM_CUSTOMIZE_STATUS_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_BCM_CUSTOMIZE_STATUS_01);
    mPersistantCallback(bcm_customize_state, VENDOR_BCM_CUSTOMIZE_STATUS_01);
}

/**
 * @fn Personalize::onNotifyAduCustomizeRes
 * @brief ADUカスタマイズ応答通知
 */
void Personalize::onNotifyAduCustomizeRes(const std::vector<int>& adu_customize_res) {
    if ((mPersistantCallback == nullptr) || (adu_customize_res.size() != static_cast<size_t>(1))) {
        return;
    }
    constexpr int32_t VENDOR_ADU_CUSTOMIZE_RES_01 = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_ADU_CUSTOMIZE_RES_01);
    mPersistantCallback(adu_customize_res, VENDOR_ADU_CUSTOMIZE_RES_01);
}

/**
 * @fn Personalize::onNotifyPushStartStatus
 * @brief 電源状態通知
 */
void Personalize::onNotifyPushStartStatus(const std::vector<int>& start_status) {
    if ((mPersistantCallback == nullptr) || (start_status.size() != static_cast<size_t>(1))) {
        return;
    }
    constexpr int32_t VENDOR_PUSH_START_STATUS = static_cast<int32_t>(Pana_VehicleProperty::VENDOR_PUSH_START_STATUS);
    mPersistantCallback(start_status, VENDOR_PUSH_START_STATUS);
}

/**
 * @fn Personalize::onDriverIdSwitchRequest
 * @brief ID切替要求受信処理
 */
int Personalize::onDriverIdSwitchRequest(const uint8_t request_type, const int driverId) // MISRA C++-2008 Rule 7-1-1 CID:5205838,5205753
{
    HALLOGD("#IN  request_type : %d", request_type);

    VehiclePropertyStore::ValuesResultType linkData = mPropStore->readValuesForProperty(VENDOR_REQUIRED_CARUSR_LINK_ID);

    // nullチェック
    if ((!linkData.ok()) || (linkData.value().size() == 0U) || (linkData.value()[0] == nullptr) || (linkData.value()[0]->value.int32Values.size() < 6U)) { // MISRA C++-2008 Rule 5-0-4 CID:5205688
        HALLOGW("Not set LINK_ID");
        if(request_type == 0x0U) { // MISRA C++-2008 Rule 5-0-4 CID:5205688
            return mPsnlCommon.onDriverIdSwitchRequestNoAction();
        } else if (request_type == 0x1U) { // MISRA C++-2008 Rule 5-0-4 CID:5205688
            return mPsnlCommon.onDriverIdSwitchRequestComplete();
        } else {
            HALLOGW("Invalid request_type: %d", request_type);
            return mPsnlCommon.onDriverIdSwitchRequestNoAction();
        }
    }

    // 現在選択IDが7(ゲスト)ではないことを確認する
    if(driverId != 7) {
        // 現在選択IDが1以上　かつ　linkDataのサイズ以内であることを確認する
        if((driverId > 0) && (driverId < static_cast<int>(linkData.value()[0]->value.int32Values.size()))) {
            // 現在選択IDが1以上　かつ　現在選択IDがlinkDataのサイズ以内の場合
            // 現在選択IDが登録済みではない場合、または作成中の車両IDと異なる場合は何もしない
            if ((linkData.value()[0]->value.int32Values[driverId] == -1)&&(driverId != mTargetCreateVehicleUserId)) {
                HALLOGW("driverId[%d] is not registered", driverId);
                return mPsnlCommon.onDriverIdSwitchRequestNoAction();
            }
        } else {
            // 現在選択IDが1未満　または　linkDataのサイズ以内ではない場合
            HALLOGW("Invalid driverId: %d", driverId);
            return mPsnlCommon.onDriverIdSwitchRequestNoAction();
        }
    }

    // 現在選択IDが、登録されている または 作成中の車両IDと同じ または ゲストの場合
    const int ret{handleDriverIdSwitchRequest(request_type)}; // MISRA C++-2008 Rule 0-1-6 CID:5205366
    return ret;
}

/**
 * @fn Personalize::handleDriverIdSwitchRequest
 * @brief ID切替要求受信処理の分岐処理
 *        イベント処理中の場合は、各クラスで処理
 * 　　　　イベント処理中でない場合は、Commonで処理
 * @param request_type
 */
int Personalize::handleDriverIdSwitchRequest(const std::uint8_t request_type) // MISRA C++-2008 Rule 7-1-1 CID:5205842
{
    int ret = 0;
    if(request_type == 0x1U) { // $1 Request MISRA C++-2008 Rule 5-0-4 CID:5205613
        if (mPropValue.prop == CREATE_USER) {
            ret = mPsnlCreateUser.onDriverIdSwitchRequestComplete();
        } else if ((mPropValue.prop == PROPERTY_VALUE_SWITCH_USER) || (mPropValue.prop == VENDOR_REQUIRED_CARUSR_CURRENT_ID)) {  // MISRA C++-2008 Rule 5-2-1 CID:5205527, MISRA C++-2008 Rule 2-10-4 CID:5052938
            ret = mPsnlSwitchUser.onDriverIdSwitchRequestComplete();
        } else {
            ret = mPsnlCommon.onDriverIdSwitchRequestComplete();
        }
    } else if (request_type == 0x0U) { // $0 No Action MISRA C++-2008 Rule 5-0-4 CID:5205613
        ret = mPsnlCommon.onDriverIdSwitchRequestNoAction();
    } else {
        HALLOGW("Invalid request_type: %d", request_type);
    }
    return ret;
}

/**
 * @fn Personalize::onDriverRegisterStatus
 * @brief ドライバ登録状態通知受信処理
 * @param int state_type 登録状態
 */
void Personalize::onDriverRegisterStatus(const int state_type){ // MISRA C++-2008 Rule 7-1-1 CID:5576337
    mPsnlCreateUser.onDriverRegisterStatus(state_type);
}

/**
 * @fn Personalize::onDriverSwichStatus
 * @brief ドライバ切替状態通知の受信処理
 * @param state_type: PrsnlSys_BCM_Status_Comm[PrsnlSys_State1]の値, 切替状態
 * @return タイマー停止条件
           true : タイマー停止
           false: タイマー続行
*/
bool Personalize::onDriverSwitchStatus(const int state_type){ // MISRA C++-2008 Rule 7-1-1 CID:5619759
    return mPsnlSwitchUser.onDriverSwitchStatus(state_type);
}

/**
 * @fn Personalize::returnCreateUserResultToUserHal
 * @brief Userブロックに登録完了を通知
 * 本関数内でUserブロックのCallback関数をコール
 */
void Personalize::returnCreateUserResultToUserHal(const int result, const int driverId) // MISRA C++-2008 Rule 7-1-1 CID:5576449,5576295
{
    HALLOGI("#IN CreateUser result: %d, driverId:%d", result, driverId);
    int mCreateUser_return[4] = {0};
    mCreateUser_return[0] = mPropValue.value.int32Values[0];     //PropValueのリクエストID
    mCreateUser_return[1] = result;                              //成功:0/失敗:1
    mCreateUser_return[2] = driverId;                            //登録したドライバID
    mCreateUser_return[3] = mPropValue.value.int32Values[1];     //車両ドライバに紐づいたAndroid User ID
    if(mCallback != nullptr){
        mCallback(mCreateUser_return);
    }else{
        HALLOGW("mCallback is nullptr");
    }
    
    // propValueを初期化
    mPropValue = {};

    // 作成中の車両ID初期化
    mTargetCreateVehicleUserId = 0;

    // コールバック関数の初期化
    mCallback = nullptr;
    HALLOGD("#OUT");
}

/**
 * @fn Personalize::onDriverSwitchResponse
 * @brief ドライバ変更応答受信処理
 * @param response_type ドライバ切り替え応答の種類
 * @return int 
 */
int Personalize::onDriverSwitchResponse(const int response_type) // MISRA C++-2008 Rule 7-1-1 CID:5576326
{
    // ドライバ変更応答はPsnlSwitchUserしか受け付けないのでPsnlSwitchUserに通知
    const int ret = mPsnlSwitchUser.onDriverSwitchResponse(response_type); // MISRA C++-2008 Rule 7-1-1 CID:5576294
    HALLOGD("ret:%d", ret);
    return ret;
}

/**
 * @fn Personalize::returnSwitchUserResultToUserHal
 * @brief Userブロックに変更結果(成功・失敗)を通知
 * 本関数内でUserブロックのCallback関数をコール
 */
void Personalize::returnSwitchUserResultToUserHal(const int result) // MISRA C++-2008 Rule 7-1-1 CID:5576339
{
    HALLOGI("#IN SwitchUser result: %d", result);
    int mSwitchUser_return[4] = {0};
    mSwitchUser_return[0] = mPropValue.value.int32Values[0];     //PropValueのリクエストID
    mSwitchUser_return[1] = result;                                   //成功:0/失敗:1
    mSwitchUser_return[2] = mTargetSwitchVehicleUserId;
    mSwitchUser_return[3] = -1;                       //SWITCH_USERの場合で要らないため、-1にする
    if(mCallback != nullptr){
        mCallback(mSwitchUser_return);
    }else{
        HALLOGW("mCallback is nullptr");
    }

    // propValueを初期化
    mPropValue = {};

    // 切り替える先の車両ID初期化
    mTargetSwitchVehicleUserId = 0;

    // コールバック関数の初期化
    mCallback = nullptr;
    HALLOGD("#OUT");
}

/**
 * @fn Personalize::completeOnVendorCurrentIdSet
 * @brief Userブロックに現在選択ID通知する
 * 本関数内でUserブロックのCallback関数をコール
 */
void Personalize::completeOnVendorCurrentIdSet(const int result) // MISRA C++-2008 Rule 7-1-1 CID:5576378
{
    HALLOGI("#IN CurrentId result: %d", result);
    int mCurrentIdSet_return[4] = {0};
    mCurrentIdSet_return[0] = mTargetSwitchVehicleUserId;          //切替先のドライバーID
    mCurrentIdSet_return[1] = result;                                   //成功:0/失敗:1
    mCurrentIdSet_return[2] = mBeforeSwitchVehicleUserId; // 切り替え前の車両ドライバID
    mCurrentIdSet_return[3] = -1;                       //この場合で要らないため、-1にする
    if(mCallback != nullptr){
        mCallback(mCurrentIdSet_return);
    }else{
        HALLOGW("mCallback is nullptr");
    }

    // propValueを初期化
    mPropValue = {};

    // 切り替える先の車両ID初期化
    mTargetSwitchVehicleUserId = 0;

    // 切り替え前の車両ID初期化
    mBeforeSwitchVehicleUserId = 0;

    // コールバック関数の初期化
    mCallback = nullptr;
    HALLOGD("#OUT");

}

std::shared_ptr<VehiclePropValuePool> Personalize::getValuePool() const {
    if (nullptr == mPropStore) {
        HALLOGW("VehiclePropertyStore not set!");
    }
    return mPropStore->getValuePool();
}


}  // namespace mcuser
}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
