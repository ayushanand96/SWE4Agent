/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_StateId_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_StateId_H_

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * @enum class StateId
 * @brief  Defines the state IDs.
 */
enum class StateId : int
{
    BASE = 0,                                                     // 0
    COLDBOOT_INIT,                                                // 1
    COLDBOOT_SMCLIENT_READY,                                      // 2
    COLDBOOT_ANDROID_READY,                                       // 3
    COLDBOOT_SMCLIENT_ANDROID_READY,                              // 4
    IDLE_DEACTIVATED,                                             // 5
    FULL_OPERATION_INIT,                                          // 6
    FULL_OPERATION_SYSCMM_READY,                                  // 7
    FULL_OPERATION_CARSERVICE_READY,                              // 8
    FULL_OPERATION_SYSCMM_CARSERVICE_READY,                       // 9
    IDLE_ACTIVATED,                                               // 10
    SLEEP_PREPARE_INIT,                                           // 11
    SLEEP_PREPARE_CARSERVICE_READY,                               // 12
    SLEEP_PREPARE_SYSCMM_READY,                                   // 13
    SLEEP_PREPARE_SYSCMM_CARSERVICE_READY,                        // 14
    HOTBOOT,                                                      // 15
    FULL_OPERATION_SYSCMM_CARSERVICE_READY_TIMED_ON_KEEP_DISPLAY, // 16
    IDLE_ACTIVATED_TIMED_ON_KEEP_DISPLAY,                         // 17
    FULL_OPERATION_SYSCMM_CARSERVICE_READY_ENDING_ANIMATION_FINISH_WAITING,                              //18
    SLEEP_PREPARE_INIT_CAR_SERVICE_CANCELLING,                    // 19
    SLEEP_PREPARE_SYSCMM_READY_CAR_SERVICE_CANCELLING,            // 20
    // The following parameters are special IDs that do not associate with the StateMachine.
    // These represent IDs associated with the FakeCarPowerPolicy.
    CAR_POWER_POLICY_ACC_ON = 101,                  // 101
    CAR_POWER_POLICY_ACC_OFF,                       // 102
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_state_machine_StateId_H_