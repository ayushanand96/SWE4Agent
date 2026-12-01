/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */

#include <memory>
#include <OemVehicleHalTypes.h>
#include "HalLog.h"
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_StateContext_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_user_StateContext_H_

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace user {

template <class T>
class StateContext{
public:
    StateContext()
        : pCurrentState(nullptr),
          pNextState(nullptr){};
          
    virtual ~StateContext(){};
    
    // 次の状態をセット
    virtual void setNextState(const std::shared_ptr<T> nextState){
        HALLOGI("#IN");
        pNextState = nextState;
        HALLOGD("#OUT");
    };

    //　状態遷移を確定
    virtual void fixNextState(){
        HALLOGD("#IN");
        if(pNextState != nullptr){ // 次の状態が設定されていたら
            pCurrentState->onExit(); // 現在状態を抜ける
            pCurrentState = pNextState; //　現在状態を変更
            pCurrentState->onEntry(); //　現在状態に入る
            pNextState = nullptr; // 次状態をリセット
            HALLOGI("Fix next state");
        }
        HALLOGD("#OUT");
    };


protected:
    std::shared_ptr<T> pCurrentState;
    std::shared_ptr<T> pNextState;
};

}  // namespace user
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // android_hardware_automotive_vehicle_V2_0_impl_user_common_StateContext_H_