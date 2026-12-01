#define LOG_TAG "PersonalizeHal_PsnlCommon"

#include "PsnlCommon.h"
#include "CanCommunicator.h"
#include "../../common/HalLog.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {
namespace mcuser{


/**
 * @brief Constructor of PsnlCommon
 */

PsnlCommon::PsnlCommon()
{
    HALLOGD("#IN");
}

/**
 * @brief Destructor of PsnlCommon
 */
PsnlCommon::~PsnlCommon()
{
}

/**
 * @fn PsnlCommon::onDriverRegisterState
 * @brief 空ID情報受信処理
 * 常時受信
 * 空ID情報を保持
 */
void PsnlCommon::onDriverRegisterState(const std::vector<int>& id)
{
    if (id.size() != static_cast<size_t>(VEHICLE_DRIVER_ID_MAX_COMMON)) {
        return;
    }

    // 値の変化がなかったときは更新を行わない
    if(memcmp(mDriverIdRegistStatus, id.data(), sizeof(mDriverIdRegistStatus)) == 0) {
        return;
    }
    HALLOGI("ID1[%d] ID2[%d] ID3[%d] ID4[%d] ID5[%d] ID6[%d]", id[1], id[2], id[3], id[4], id[5], id[6]);
    (void)memcpy(mDriverIdRegistStatus, id.data(), sizeof(mDriverIdRegistStatus)); // MISRA C++-2008 Rule 0-1-7 CID:5052859
}

/**
 * @fn PsnlCommon::getUnregisteredId
 * @brief 空きID取得, 空きID情報で最も小さい車両IDを返す
 */
int PsnlCommon::getUnregisteredId() const // MISRA C++-2008 Rule 9-3-3 CID:5053611
{
    //空きID情報で最も小さい車両IDを返す
    for(int minUnregisterdId = 1; minUnregisterdId < VEHICLE_DRIVER_ID_MAX_COMMON; minUnregisterdId++) {
        if(mDriverIdRegistStatus[minUnregisterdId] == 0) {
            return minUnregisterdId; //車両IDが ID1~ID6となっているため
        }
    }
    // 空IDなし
    return 0;
}

/**
 * @fn PsnlCommon::onDriverIdSwitchRequestNoAction
 * @brief ID切替要求受信処理
 */
int PsnlCommon::onDriverIdSwitchRequestNoAction()
{
    HALLOGD("#IN");
    return CanCommunicator::getInstance()->sendDriverIdSwitchResponse(0x0U, false); //0x0　No Action MISRA C++-2008 Rule 5-0-4 CID:5177203
}

/**
 * @fn PsnlCommon::onDriverIdSwitchRequestComplete
 * @brief ID切替要求受信処理
 * 要求処理中ではない場合にrequest_typeが1(request)の処理を行う
 * 即座にID切り替え応答で1を返す
 */
int PsnlCommon::onDriverIdSwitchRequestComplete()
{
    HALLOGI("#IN");
    return CanCommunicator::getInstance()->sendDriverIdSwitchResponse(0x1U, false); //0x1 Request MISRA C++-2008 Rule 5-0-4 CID:5205548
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