/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2023
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_OemVehicleHalIpcCommon_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_OemVehicleHalIpcCommon_H_

#include <OemVehicleHalTypes.h>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

/**
 * Message ID (MUST be 2Byte value)
 */
enum
{
    // from StateManager
    MSG_IPC_STATE_CHANGE_REQ_SLEEP = 0,
    MSG_IPC_STATE_CHANGE_REQ_FULLOPERATION,
    MSG_IPC_STATE_CHANGE_REQ_IDLE,
    MSG_IPC_STATE_CHANGE_REQ_DEEPSLEEP,
    MSG_IPC_STATE_CHANGE_REQ_FORCESLEEP,
    MSG_IPC_STATE_CHANGE_REQ_UNKNOWN,
    MSG_IPC_SUSPEND_REQ,
    MSG_IPC_SHUTDOWN_REQ,
    MSG_IPC_INIT_COMP,
    MSG_IPC_STARTUP_CONFIRM,
    MSG_IPC_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_REQ,
    // MSG_IPC_STATE_CHANGE_REQ_TIMED,
    // MSG_IPC_STATE_CHANGE_REQ_PARTIAL_OPERATION,
    // MSG_IPC_STATE_CHANGE_REQ_SHIPPING,
    // MSG_IPC_STATE_CHANGE_REQ_BENCH,
    // MSG_IPC_STATE_CHANGE_REQ_FAIL_SAFE,
    // MSG_IPC_STATE_CHANGE_REQ_RESET,
    // MSG_IPC_STATE_CHANGE_REQ_STANDBY,
    // MSG_IPC_STATE_CHANGE_REQ_STANDBY_RESUME,
    // MSG_IPC_STATE_CHANGE_REQ_STANDBY_SUSPEND,
    MSG_IPC_PVM_DATA_RESET_PREPARE_RES,
    MSG_IPC_PVM_DATA_RESET_START_RES,
    MSG_IPC_PVM_DATA_RESET_COMPLETE_RES,
    MSG_IPC_RESUME_RESERVATION,

    // from SYSTEM IPC
    MSG_IPC_ACC_ON = 100,
    MSG_IPC_ACC_OFF,
    MSG_IPC_SYS_STARTUP_TYPE_RES,
    MSG_IPC_SYS_DATA_RESET_PREPARE_RES,
    MSG_IPC_SYS_DATA_RESET_START_RES,
    MSG_IPC_SYS_DATA_RESET_COMPLETE_RES,
    MSG_IPC_REFRESH_REQ,
    MSG_IPC_ENDING_START_REQ,
    MSG_IPC_ENDING_CANCEL_REQ,

    // from VhalCompanionService
    MSG_VHALCOMPANION_BOOT_COMP = 200,
    MSG_VHALCOMPANION_DISP_OFF,
    MSG_VHALCOMPANION_APPLY_POWER_POLICY_DISP_OFF,
    MSG_VHALCOMPANION_USER_STARTING_FROM_FIRST_FOREGROUND_USER,


    // from CarService
    MSG_POWER_STATE_REPORT_WAIT_FOR_VHAL = 300,
    MSG_POWER_STATE_REPORT_ON,
    MSG_POWER_STATE_REPORT_SHUTDOWN_PREPARE,
    MSG_POWER_STATE_REPORT_DEEP_SLEEP_ENTRY,
    MSG_POWER_STATE_REPORT_DEEP_SLEEP_EXIT,
    MSG_POWER_STATE_REPORT_SHUTDOWN_POSTPONE,
    MSG_POWER_STATE_REPORT_SHUTDOWN_START,
    MSG_POWER_STATE_REPORT_SHUTDOWN_CANCELED,

    // from SysCmmService
    MSG_SYSCMM_COMPLETE_RESPONSE = 400,
    MSG_SYSCMM_DEACTIVATION_SUPPRESSION_ENABLE,
    MSG_SYSCMM_DEACTIVATION_SUPPRESSION_DISABLE,
    MSG_SYSCMM_DEACTIVATION_SUPPRESSION_KEEP_ALIVE_RES,
    MSG_SYSCMM_RESET_REQ,
    MSG_SYSCMM_DATA_RESET_PREPARE_REQ,
    MSG_SYSCMM_DATA_RESET_REQ,
    MSG_SYSCMM_REFRESH_RESPONSE,

    // from Hal Internal
    MSG_INTERNAL_FACTORY_RESET_REQ = 500,
    MSG_INTERNAL_STARTUP_TYPE_REQ,
    MSG_INTERNAL_STARTUP_NOTIFICATION_SENT,
    MSG_SYSCMM_ENDING_START_RES,
    MSG_SYSCMM_ENDING_CANCEL_RES,
    MSG_SYSCMM_ENDING_FINISH_RES,

    // for apply power policy sequentially
    MSG_POWER_POLICY_APPLY_FINISHED = 600,
    MSG_POWER_POLICY_APPLY_RESERVATION,
    MSG_POWER_POLICY_APPLY_TIMEOUT,

    // from Hal Internal (for Retry)
    MSG_INTERNAL_RETRY_PVM_DATA_RESET_PREPARE_REQ = 700,
    MSG_INTERNAL_RETRY_PVM_DATA_RESET_START_REQ,
    MSG_INTERNAL_RETRY_PVM_DATA_RESET_COMPLETE_REQ,
    MSG_INTERNAL_RETRY_SYS_DATA_RESET_PREPARE_REQ,
    MSG_INTERNAL_RETRY_SYS_DATA_RESET_START_REQ,
    MSG_INTERNAL_RETRY_SYS_DATA_RESET_COMPLETE_REQ,

    MSG_IPC_PVM_DATA_RESET_PREPARE_RES_TIMEOUT,
    MSG_IPC_PVM_DATA_RESET_START_RES_TIMEOUT,
    MSG_IPC_PVM_DATA_RESET_COMPLETE_RES_TIMEOUT,
    MSG_IPC_SYS_DATA_RESET_PREPARE_RES_TIMEOUT,
    MSG_IPC_SYS_DATA_RESET_START_RES_TIMEOUT,
    MSG_IPC_SYS_DATA_RESET_COMPLETE_RES_TIMEOUT,

    // from Hal Internal (for Boot with No HAL Client)
    MSG_INTERNAL_DUMMY_COLD_BOOT_COMPLETED = 800,
    MSG_INTERNAL_DUMMY_HOT_BOOT_COMPLETED,

    // from Hal Internal (for timeout handling)
    MSG_INTERNAL_DEACTIVATION_RES_TIMEOUT = 900,
    MSG_INTERNAL_ENDING_FINISH_RES_TIMEOUT,

    // Message ID should be less than this value
    MSG_ID_MAX = 65535,

};


const int32_t smIF_OK = 0;
const int32_t smIF_NOK = 1;


const int EXPECTED_DISPLAY_STATE_ANY = 0;
const int EXPECTED_DISPLAY_STATE_ON  = 1;
const int EXPECTED_DISPLAY_STATE_OFF = 2;

/**
 * The data reset response received status. The response is from PVM/GVM/SYS.
 */
const unsigned int DATA_RESET_RES_RCV_NONE = 0x00U;
const unsigned int DATA_RESET_RES_RCV_SYS = 0x01U;
const unsigned int DATA_RESET_RES_RCV_PVM = 0x02U;
const unsigned int DATA_RESET_RES_RCV_GVM = 0x04U;
const unsigned int DATA_RESET_RES_RCV_ALL = DATA_RESET_RES_RCV_SYS | DATA_RESET_RES_RCV_PVM | DATA_RESET_RES_RCV_GVM;

/**
 * Internal flag to determine whether StartupNotification can be sent.
 */
const uint32_t STARTUP_STATE_INIT                           = 0x00U;
const uint32_t STARTUP_STATE_DISP_OFF_READY                 = 0x01U;
const uint32_t STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY      = 0x02U;
const uint32_t STARTUP_STATE_BOOT_COMP_READY                = 0x04U;
const uint32_t STARTUP_STATE_STARTUP_NOTIFICATION_SENT      = 0x08U;
const uint32_t STARTUP_STATE_FOREGROUND_USER_STARTING_READY = 0x10U;
const uint32_t STARTUP_STATE_ANDROID_READY                  = STARTUP_STATE_BOOT_COMP_READY | STARTUP_STATE_FOREGROUND_USER_STARTING_READY;
const uint32_t STARTUP_STATE_STARTUP_NOTIFICATION_READY     = STARTUP_STATE_DISP_OFF_READY | STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY | STARTUP_STATE_ANDROID_READY;
const uint32_t STARTUP_STATE_ALL                            = STARTUP_STATE_DISP_OFF_READY | STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY | STARTUP_STATE_ANDROID_READY | STARTUP_STATE_STARTUP_NOTIFICATION_SENT;
const uint32_t STARTUP_STATE_SUSPEND_REQUEST_READY          = STARTUP_STATE_ALL & ~STARTUP_STATE_STARTUP_TYPE_NOTIFY_READY & ~STARTUP_STATE_ANDROID_READY & ~STARTUP_STATE_STARTUP_NOTIFICATION_SENT;
const uint32_t STARTUP_STATE_SHUTDOWN_REQUEST_READY         = STARTUP_STATE_SUSPEND_REQUEST_READY;

/**
 * System Property Name
 */
const std::string SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS          = "vendor.com.panasonic.autopf_b_status";
const std::string SYSTEM_PROPERTY_AUTOPF_ACC_STATUS                = "vendor.com.panasonic.autopf_acc_status";
const std::string SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE              = "vendor.com.panasonic.autopf_vup_startup_type";
const std::string SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE          = "vendor.com.panasonic.autopf_soc_startup_type";
const std::string SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS             = "vendor.com.panasonic.autopf_canbus_status";
const std::string SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING = "vendor.com.panasonic.autopf_welcome_direction_setting";
const std::string SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING = "vendor.com.panasonic.autopf_opening_direction_setting";
const std::string SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS          = "vendor.com.panasonic.autopf_direction_status";
const std::string SYSTEM_PROPERTY_AUTOPF_CAR_MODE                  = "vendor.com.panasonic.autopf_car_mode";

/**
 * System Property Value
 */
const std::string SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_WARM             = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_COLD             = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_BOOT_TYPE_STATUS_UNKNOWN          = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_OFF                    = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_ON                     = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_ACC_STATUS_UNKNOWN                = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_NORMAL               = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_VUP                  = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_FACTORY_RESET        = "2";
const std::string SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_USER_DATA_RESET      = "3";
const std::string SYSTEM_PROPERTY_AUTOPF_STARTUP_TYPE_UNKNOWN              = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_CAR_MODE_NORMAL                   = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_CAR_MODE_FACTORY                  = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_CAR_MODE_TRANSPORT                = "2";
const std::string SYSTEM_PROPERTY_AUTOPF_CAR_MODE_UNKNOWN                  = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_COLDBOOT         = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_WARMBOOT         = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_REBOOT           = "2";
const std::string SYSTEM_PROPERTY_AUTOPF_SOC_STARTUP_TYPE_UNKNOWN          = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_SLEEP               = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_WAKEUP              = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_CANBUS_STATUS_UNKNOWN             = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING_OFF     = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING_ON      = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_WELCOME_DIRECTION_SETTING_UNKNOWN = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING_OFF     = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING_ON      = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_OPENING_DIRECTION_SETTING_UNKNOWN = "-1";

const std::string SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_NONE             = "0";
const std::string SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_WELCOME          = "1";
const std::string SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_OPENING          = "2";
const std::string SYSTEM_PROPERTY_AUTOPF_DIRECTION_STATUS_UNKNOWN          = "-1";

/**
 * GarageMode Property Value
 */
enum class CanPropertyGarageModeResult : uint64_t {
    DISABLE    = 0,
    ENABLE     = 1,
    INVALID    = 2,
};

// ----------------------------------------------------------
// global functions
// ----------------------------------------------------------
using VendorPowerState = aidl::vendor::panasonic::hardware::automotive::vehicle_m::VendorPowerState;
std::string getVendorPowerStateString(const VendorPowerState powerState);

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_OemVehicleHalIpcCommon_H_