/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include <memory>
#include <functional>
#include <string>

#include "StateContext.h"
#include "EventState.h"
#include "../mcuser/personalize/Personalize.h"

#include <OemVehicleHalTypes.h>

#include <UserHalHelper.h>
#include "HalLog.h"

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_Event_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_Event_H_

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

using android::base::Error;
using android::base::Result;
using namespace aidl::android::hardware::automotive::vehicle;

// ユーザーイベントに絞る
template<class T>
class Event  : public StateContext<T>{
public:
    Event(const std::shared_ptr<T> unlinkDataState, // MISRA C++-2008 Rule 7-1-1 CID:5177365
          const std::shared_ptr<T> linkedDataState, // MISRA C++-2008 Rule 7-1-1 CID:5177439
          const std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> callback, // MISRA C++-2008 Rule 7-1-1 CID:5177398
          mcuser::Personalize* personalize)
         : StateContext<T>(),
           pUnlinkDataState(unlinkDataState),
           pLinkedDataState(linkedDataState),
           mCallback(callback),
           pPersonalize(personalize) {};
           
    virtual ~Event(){};

    virtual Result<std::unique_ptr<VehiclePropValue>> onEvent(const VehiclePropValue& propValue) = 0;

    // // Personalizeからのコールバック関数
    // virtual void onNotify(int[CALLBACK_ARRAY_SIZE] canResponse) = 0;

    // // CAN通信要求 State->Context
    // virtual int setProperty(const VehiclePropValue& propValue) = 0;

    // // onEventに対するレスポンス作成
    // virtual Result<std::unique_ptr<VehiclePropValue>> setResponse(int canResponse, const VehiclePropValue& propValue) = 0;

    // デフォルトレスポンス作成
    virtual Result<std::unique_ptr<VehiclePropValue>> setDefaultResponse(const VehiclePropValue& propValue) = 0;

    // VehiclePropValueからリクエストID取得
    static Result<int32_t> getRequestId(const VehiclePropValue& value) { // MISRA C++-2008 Rule 9-3-3 CID:5053569
        if (value.value.int32Values.size() < 1U) { // MISRA C++-2008 Rule 5-0-4 CID:5053040
            const std::string errorMsg = value.toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052870
            return Error(static_cast<int>(StatusCode::INVALID_ARG)) << "Unsupported property: " << (errno == 0 ? errorMsg : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052870
        }
        return value.value.int32Values[0];
    }

    /**
     * Sends a user HAL response with the specified response and request ID.
     *
     * @param response The response to be sent.
     * @param requestId The ID of the request.
     * @return A Result object containing the response if successful, or an Error object if there was an error.
     */
    static Result<std::unique_ptr<VehiclePropValue>> sendUserHalResponse(std::unique_ptr<VehiclePropValue> response, const int32_t requestId) { // MISRA C++-2008 Rule 9-3-3 CID:5053583, MISRA C++-2008 Rule 7-1-1 CID:5053545
        const std::string stringToResponse = response->toString(); // MISRA C++-2008 Rule 0-3-2 CID:5052801
        switch (response->areaId) {
            case 1:
                HALLOGD("returning response with right request id");
                response->value.int32Values[0] = requestId;
                break;
            case 2:
                HALLOGD("returning response with wrong request id");
                response->value.int32Values[0] = -requestId;
                break;
            case 3:
                HALLOGD("not generating a property change event because of lshal prop: %s",
                    response->toString().c_str());
                return Error(static_cast<int>(StatusCode::NOT_AVAILABLE))
                    << "not generating a property change event because of lshal prop: "
                    <<  (errno == 0 ? stringToResponse : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052801
            default:
                HALLOGE("invalid action on lshal response: %s", response->toString().c_str());
                return Error(static_cast<int>(StatusCode::INTERNAL_ERROR))
                    << "invalid action on lshal response: " << (errno == 0 ? stringToResponse : "Error in toString()"); // MISRA C++-2008 Rule 0-3-2 CID:5052801
        }

        HALLOGD("updating property to: %s", response->toString().c_str());
        return response;
    }



    // データ未リンク状態を取得　(Stateが次状態のインスタンスを知りたいため)
    /**
     * Returns the shared pointer to the unlink data state.
     *
     * @return The shared pointer to the unlink data state.
     */
    std::shared_ptr<T> getUnlinkDataState(){
        return pUnlinkDataState;
    };

    // データリンク状態を取得
    /**
     * Returns the shared pointer to the linked data state.
     *
     * @return The shared pointer to the linked data state.
     */
    std::shared_ptr<T> getLinkedDataState(){
        return pLinkedDataState;
    };

protected:
    std::shared_ptr<T> pUnlinkDataState;
    std::shared_ptr<T> pLinkedDataState;
    std::function<void(Result<std::unique_ptr<VehiclePropValue>>)> mCallback;

protected:
    std::shared_ptr<mcuser::Personalize> pPersonalize;
};

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_Event_H_
