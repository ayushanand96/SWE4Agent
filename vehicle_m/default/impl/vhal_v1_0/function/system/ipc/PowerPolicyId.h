/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_PolicyId_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_PolicyId_H_

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {

// Policy Id String defined in device/panasonic/cdc_components/custom_power_policy.xml
namespace PowerPolicyId
{
    const std::string ACC_ON                    = "vendor_power_policy_acc_on";
    const std::string ACC_OFF                   = "vendor_power_policy_acc_off";
    const std::string KEEP_DISPLAY_TIMED_START  = "vendor_power_policy_keep_display_timed_start";
    const std::string KEEP_DISPLAY_TIMED_END    = "vendor_power_policy_keep_display_timed_end";
    const std::string DISPLAY_ON                = "vendor_power_policy_display_on";
    const std::string DISPLAY_OFF               = "vendor_power_policy_display_off";
    const std::string ACC_OFF_ENDING_START      = "vendor_power_policy_acc_off_ending_start";
    const std::string ACC_OFF_ENDING_END        = "vendor_power_policy_acc_off_ending_end";
    const std::string NO_CHANGE                 = "vendor_power_policy_no_change";

    // for apply PowerPolicy from App via Vehicle HAL
    const std::string PERSONALIZE_RESULT_END            = "vendor_power_policy_personalize_result_end";
    const std::string PERSONALIZE_RESULT_START          = "vendor_power_policy_personalize_result_start";
    const std::string OPENING_START                     = "vendor_power_policy_opening_start";
    const std::string SOUND_START                       = "vendor_power_policy_sound_start";

    // System PowerPolicy
    const std::string SYSTEM_ALL_ON             = "system_power_policy_all_on";

} // PowerPolicyId

}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_ipc_PolicyId_H_