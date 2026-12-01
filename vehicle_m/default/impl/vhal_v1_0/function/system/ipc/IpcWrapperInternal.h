/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_IpcWrapperInternal_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_IpcWrapperInternal_H_

#include <cstdint>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * Category Code from SYSTEM IPC_GVM
 */
enum class CommandCategoryCode : uint8_t {
    SYSTEM = 0x00,
};

/**
 * Operation Code from SYSTEM IPC_GVM
 */
enum class CommandOperationCode : uint8_t {
    ACC_IG_STATUS                = 0x00,
    CAN_BUS_STATUS               = 0x0A,
    STARTUP_TYPE_CONFIRM         = 0x13,
    STARTUP_TYPE_NOTI            = 0x14,
    USER_DATA_RESET_PREPARE_REQ  = 0x15,
    USER_DATA_RESET_PREPARE_RES  = 0x16,
    USER_DATA_RESET_REQ          = 0x17,
    USER_DATA_RESET_RES          = 0x18,
    USER_DATA_RESET_COMPLETE_REQ = 0x19,
    USER_DATA_RESET_COMPLETE_RES = 0x1A,
    SHUTDOWN_NOTICE              = 0x1B,
    REFRESH_REQ                  = 0x1C,
    REFRESH_RES                  = 0x1D,
    GVM_ANIMATION_START_REQ      = 0x51,
    GVM_ANIMATION_START_RES      = 0x52,
    GVM_ANIMATION_CANCEL_REQ     = 0x53,
    GVM_ANIMATION_CANCEL_RES     = 0x54,
    GVM_ANIMATION_FINISH_NTF     = 0x55,
    INVALID_PARAM = 0xFF
};

/**
 * Index number of Startup Type Notification
 */
 enum class StartupTypeNotificationIndex : uint8_t {
    COLD_TYPE                           = 0,
    SOC_STARTUP_TYPE                    = 1,
    RESET_TYPE                          = 2,
    ACC_IG_STATUS                       = 3,
    CAN_BUS_STATUS                      = 4,
    OPERATION_WELCOME_DIRECTION_SETTING = 5,
    DIRECTION_STATUS                    = 6,
    CAR_MODE                            = 7,
    RESERVE_8                           = 8,
    RESERVE_9                           = 9,
    RESERVE_10                          = 10
};

/**
 * Index number of Acc Ig Status Notification
 */
 enum class AccIgStatusNotificationIndex : uint8_t {
    ACC_IG_STATUS                       = 0
};

/**
 * Index number of Can Bus Status Notification
 */
 enum class CanBusStatusNotificationIndex : uint8_t {
    CAN_BUS_STATUS                      = 0
};

/**
 * Acc and IG status params
 */
enum class CommandParamAccIgStatus : uint8_t {
    OFF_OFF         = 0x00,
    ON_OFF          = 0x01,
    ON_ON           = 0x02,
    INVALID_PARAM   = 0xFF
};

/**
 * Startup type params
 */
enum class CommandParamSocStartupType : uint8_t {
    NORMAL          = 0x00,
    USB_BOOT        = 0x01,
    VER_UP          = 0x02,
    ABNORMAL_RESET  = 0x03,
};

/* Startup Notification Params Start */
/**
 * Cold type params
 */
enum class CommandParamColdType : uint8_t {
    HOT_START       = 0x00,
    COLD_START      = 0x01
};

/**
 * Boot type params
 */
enum class CommandParamSocBootType : uint8_t {
    COLD_BOOT       = 0x00,
    HOT_BOOT        = 0x01,
    REBOOT          = 0x02
};

/**
 * Reset type.
 */
enum class CommandParamResetType : uint8_t {
    NORMAL          = 0x00,
    VUP             = 0x01,
    FACTORY_RESET   = 0x02,
    USER_DATA_RESET = 0x03,
    INVALID_PARAM   = 0xFF
};

/**
 * Can Bus Status
 */
enum class CommandParamCanBusStatus : uint8_t {
    SLEEP           = 0x00,
    WAKEUP          = 0x01
};

/**
 * Welcome And Opening Direction Setting, Reserve Area
 */
enum class CommandParamBitPosDirectionSetting : uint8_t {
    WELCOME_SETTING = 0,
    OPENING_SETTING = 1,
    RESERVE_2       = 2,
    RESERVE_3       = 3,
    RESERVE_4       = 4,
    RESERVE_5       = 5,
    RESERVE_6       = 6,
    RESERVE_7       = 7,
};

/**
 * Direction Status
 */
enum class CommandParamDirectionStatus : uint8_t {
    NONE            = 0x00,
    WELCOME         = 0x01,
    OPENING         = 0x02,
};

/**
 * CarMode
 */
enum class CommandParamCarMode : uint8_t {
    NORMAL          = 0x00,
    TRANSPORT       = 0x01,
    FACTORY         = 0x02
};
/* Startup Notification Params End */

/**
 * Refresh Request type params(PSDCD)
 */
enum class CommandParamRefreshResType : int32_t {
    NO_REQUIRED = 0x00,
    REQUIRED = 0x01,
};

/**
 * Ending Animation result params(PSDCD)
 */
enum class CommandParamAnimationResult : int32_t {
    OK = 0x00,
    NG = 0x01,
};

/**
 * Ending Animation status params(PSDCD)
 */
enum class CommandParamAnimationType : uint8_t {
    CID_ENDING = 0x20,
};

/**
 * Factory/User Reset data params(PSDCD)
 */
enum class CommandParamData : uint8_t {
    RESERVE = 0x00,
};

/**
 * Data reset result
 */
enum class CommandParamDataResetResult : uint8_t {
    OK = 0x00,
    NG = 0x01,
};

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_IpcWrapperInternal_H_
