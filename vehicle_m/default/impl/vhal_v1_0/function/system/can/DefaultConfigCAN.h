/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigCAN_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfigCAN_H_

#include <VehicleUtils.h>
#include "OemDefaultConfig.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace can {

using namespace android;
using namespace android::hardware;
using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;
using namespace aidl::vendor::panasonic::hardware::automotive::vehicle_m;

const ConfigDeclaration kVehiclePropertiesCan[] {
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID04A_E2E_CRCPROFILE5_RCM_CDT_FST_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID04A_E2E_CNTPROFILE5_RCM_CDT_FST_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CDT_FST_RCM_CDT_FST_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID04A_NO_CNT_RCM_CDT_FST_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID04A_NO_CS_RCM_CDT_FST_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID04A_FVTX_RCM_CDT_FST_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID04A_MACTX_RCM_CDT_FST_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::POWERCONTROLSTATUS_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IG_MODE_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IG_OFF_DELAY_STATE_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AUTOP_REQUEST_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CRANKSTAT_B_ACTL_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SKE_SISS_MODE_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SKE_SISS_STATUS_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SKE_IR_REQUEST_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CLUTCH_CUT_SWITCH_STATUS_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::POWERCON_NO_CS_PUSH_START_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID070_E2E_CRCPROFILE5_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID070_E2E_CNTPROFILE5_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SIGNAL_STAT_YAW_RATE_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::YAW_RATE_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "10000" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SIGNAL_STAT_LAT_ACCELERATION_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LATERAL_ACCELERATION_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3000" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SIGNAL_STAT_LONG_ACCELERATION_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LONGITUDINAL_ACCELERATION_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3000" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RCM_LONG_ACC_FVTX_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RCM_LONG_ACC_MACTX_RCM_YAW_RATE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BRKMSTPRS_A_ACTL_YAW_RATE_BRAKE_CONTROL_1_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "152" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BRKMSTAACTL_D_QF_YAW_RATE_BRAKE_CONTROL_1_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SLACTL_D_ACTL_YAW_RATE_BRAKE_CONTROL_1_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHSENSSIG_2_NO_CNT_YAW_RATE_BRAKE_CONTROL_1_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHSENSSIG_2_NO_CS_YAW_RATE_BRAKE_CONTROL_1_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::YAW_RATE_BRAKE_CONTROL_1_2_FVTX_YAW_RATE_BRAKE_CONTROL_1_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::YAW_RATE_BRAKE_CONTROL_1_2_MACTX_YAW_RATE_BRAKE_CONTROL_1_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHYAWCOMP_W_ACTL_1_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4094" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HLACTL_D_ACTL_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_SPORTS_REQ_DSC_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DYC_STATUSFLAG_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VACRELATIVEPRES_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1000" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VACRELATIVEPRES_QF_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_NORMAL_REQ_DSC_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_OFFROAD_REQ_DSC_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_TOWING_REQ_DSC_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HDC_STATE_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::YAW_RATE_BRAKE_CONTROL_NO_CNT_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::YAW_RATE_BRAKE_CONTROL_NO_CS_YAW_RATE_BRAKE_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANGRELAN_NO_CRC_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANG_CALIBSTATUS_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANGRELTVANSNS_D_QF_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANGRELAN_NO_CNT_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANG_CALSTART_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANGRELTV_AN_SNS_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "32766" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EPAS_SAS_INFO_1_FVTX_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EPAS_SAS_INFO_1_MACTX_EPAS_SAS_INFO_1_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANGESTAN_NO_CS_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEWHLCOMPANEST_D_QF_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SAS_FAILSTATUS_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANGESTAN_NO_CNT_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SASCNTCOMPLT_B_ACTL_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEWHLCOMP_AN_EST_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "32766" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EPAS_SAS_INFO_2_FVTX_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EPAS_SAS_INFO_2_MACTX_EPAS_SAS_INFO_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LGHTSW_D_QF_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TNSSW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HEADLGHTLOSW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HEADLGHTHISW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REARFOGSW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PASSNGSW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HEADLGHTOFFSW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MFS_TURN_STALK_SW_STATUS_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MFS_TURN_NEUTRAL_SW_STATUS_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALH_HBC_SW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WIPRSW_D_QF_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRNTWIPRSTATS_D_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REARWIPRSTATS_D_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRNTWASHERSW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REARWASHERSW_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PADDLESHIFTUP_D_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PADDLESHIFTDWN_D_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRNTWIPRINT_V_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "20" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WIPRTESTMODE_B_ACTL_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HECSWTCHA_CNT_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HECSWTCHA_CS_STEERING_COLUMN_SWITCH),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEH_V_ACTLBRK_WHEELDATA_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHVACTLBRK_D_QF_WHEELDATA_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHICLE_STATIONARY_WHEELDATA_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHVACTLBRK_NO_CNT_WHEELDATA_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHVACTLBRK_NO_CS_WHEELDATA_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WHEELDATA_2_FVTX_WHEELDATA_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WHEELDATA_2_MACTX_WHEELDATA_2_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HIBEAMIPCDSPLY_B_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REARFOGIPCDSPLY_B_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AUTOWIPRIND_B_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REARWIPRLO_B_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CBDA_SLEEP_B_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RESENGCONT_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RESHEATCONT_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LIGHTWARNING_D_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TURNLAMP_KODO_B_REQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TURNLAMP_ESS_B_REQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TURN_IND_CMD_RIGHT_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TURN_IND_CMD_LEFT_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TNS_IPCDSPLY_D_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WSHRLVL_D_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SEATVENTCUTLVL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RDEFCUTLVL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SEATHEATCUTLVL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BMOTCUTLVL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PTCCUTLVL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEERINGHEATCUTLVL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRNTWIPR_D_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BLWCONT_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RSRMID_DISPLAYREQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RSRMID_INDICATOR_REQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BURGLARHORN_B_REQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WIPRGUID_B_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TURN_SND_CMD_RIGHT_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TURN_SND_CMD_LEFT_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TNS_BUZZER_CNTL_REQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRL_TAIL_LAMP_B_RQ_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HAZARD_LAMP_STATE_D_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REFUEL1_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REFUEL2_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FUELCALCCMPLT_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNDFSP_FAIL_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNDRSP_FAIL_B_ACTL_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LED_HI_B_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BCMINFO1_NO_CNT_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BCMINFO1_NO_CS_BCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FUEL_LEVEL_INSTANTANEOUS_MAIN_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FUEL_LEVEL_INSTANTANEOUS_SUB_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INDICATEDFUELLEVEL_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FUEL_LVL_FLG_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FUEL_LVL_FLG2_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REFILL_WRN_D_RQ_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FUELSEGEMENT_D_ACTL_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REMDRVDIST_D_ACTL_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BCMINFO2_NO_CNT_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BCMINFO2_NO_CS_FBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_WSHR_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SBR1_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SBR2_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SBR3_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SBR4_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SBR5_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SBR6_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DROPN1_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DROPN2_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_KEYGREEN_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_KEYRED_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ENGSD_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_WIPROBJ_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_WIPRE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_PUSHSWE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_KEYLESSE1_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_KEYLESSE2_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RSRMID_DISPLAY_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_RSRMID_DISPLAY_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RSRMID_INDICATOR_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RSRMID_ALERTSND_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RSRMID_OPERATESND_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_LIGHTW_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SLAMP_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PEDAL_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ESCL_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_DRL_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_TURNL_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PWGGUID_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_WIPRGUIDB_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_POWNOFF_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SFTLTOP_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SFTPTOP_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_TLAMP_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_MIDRNSELECT_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_AUTOMIDR_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TRLCON_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SLAMPE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_RRFOGLAMPE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_RVRLAMPE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_RLSE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TNSDISP_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_REARFOGON_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TNSON_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HIBEAMON_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ALOFF_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_IDMSTG_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SEATPOSITION_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PLGOPEBZ_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TURNON_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DIMINGON_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SOUNDON_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_TPMS_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PWSAVMODE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_REFILLWRN_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_MNTREQ_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CARMDE_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PERSONALIZEOFF_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_REVERSESOUND_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_ESCL_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_DASH_ESU_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SAS_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_HEC_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_PLG_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_LCM_L_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_LCM_R_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_DRESUDRV_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_DRESUPSG_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_AT_IND_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_R_ESU_TIMEOVER_RQ_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_ACTIVATION_RQ_BODY_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_BODY_NO_CNT_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_BODY_NO_CS_HMI_REQUEST_BODY),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ROOMFUSESTAT_D_ACTL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AUDIOMUTE_B_ACTL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ILLUM_POWERCONTROLSTATUS_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ILUMIMDE_D_ACTL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REVERSELAMP_B_REQ_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REVSWVLD_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PANELBRIGHTLEVEL_PC_ACTL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CARMDE_D_ACTL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_ENABLED_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_FLASHREQ_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGOFF_T_ACTL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65534" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DIMMERCANCEL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CBCM_CONTROL_NO_CNT_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CARGOLAMP_D_RQ_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DOORCOURTESYLAMP_D_RQ_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FOOTLAMP_D_RQ_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WELCOMILLUMINATION_D_RQ_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INDIRECTILLUMINATION_D_RQ_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BPEDDRVAPPL_D_ACTL_CBCM_ILLUMSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_STATUS_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_LIST_INFO_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_NORMAL_PERMISSION_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_SPORT_PERMISSION_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_OFFROAD_PERMISSION_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_TOWING_PERMISSION_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::XEV_MODE_STATUS_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::XEV_MODE_EV_PERMISSION_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::XEV_MODE_CHARGE_PERMISSION_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_LIST_POPUP_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRAILER_CONNECT_D_RQ_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOT_SELECT_DRIVEMODE_D_RQ_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AUTO_NORMAL_MODE_D_RQ_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOT_SELECT_XEVMODE_D_RQ_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AUTO_XEVNORMAL_MODE_D_RQ_CBCM_DRIVESELECTION_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::POWERSOURCESTATUS_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SHIFTINDICATORLIGHT_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::KEYSTATE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VSPLMTWARN_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SILGEARPOS_D_DSPLY_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SRLY_STATE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PTGENERALWARN_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VSPLMTALARM_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::XEV_EV_REQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "6" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SILGEARPOSACTL_D_DSPLY_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CRANK_WAIT_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IG_OFF_DELAY_REQUEST_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::APEDONN_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CRANKINGTIME_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::GLOBALCONFGWARN_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVEMODE_HOLD_RQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BOS_ACTIVE_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BRAKESW_FAIL_WARNING_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SMTACLINH_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BMSWARN_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REGENBRKFAILWARNING_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BATTRGENSTAT_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ATFALSESTARTWARNING_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_NORMAL_REQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_SPORT_REQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_OFFROAD_REQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_TOWING_REQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRIVE_MODE_REQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PTGENERALWARN_MIRROR_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::XEV_CHARGE_REQ_PCM_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "6" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PLACTL_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SRLYUPPER_CONNECT_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SISSSTATUS_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SISS_ALARMBUZZER_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SISS_WARNINGLAMP_G_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SISS_WARNINGLAMP_R_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SLACTL_B_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPDENYBATT_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPREADY_RQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SISS_MODE_FOR_SKE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SKE_CONTROL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SISS_IRCUTREQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SISS_ENGINESTATE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPDOOROPEN_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BATTERYWEAKENFLAG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ELM_IRCUTREQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_ISTPCANCEL_ONOFF_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPDENYDPF_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPDENYNRANGE_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPDENYAC_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPKEYSTA_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPDENYPWSTR_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISTPDENYBRK_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PTISTPRDY_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_ISTPCANCEL_ONOFF_GUI_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CLUTCH_STROKE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEH_MODE_SIG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEH_STATE_SIG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ECUSTARTSTOP_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EATCSTARTSTOP_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRVSTARTSTOP_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CHGSTARTSTOP_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SUPSTARTSTOP_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::GENSTARTSTOP_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::READY_ON_SIG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CHARGE_ON_SIG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SUPPLY_ON_SIG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AIRCONDITIONER_ON_SIG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BATTERYHEATER_ON_SIG_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DISCHARGE_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::COASTDOWNMODE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CELLBALANCE_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HIVOLT_ENABLE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENG_ENABLE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CHRG_ENABLE_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PERMIT_ISOLATE_DETECT_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CDTHVANS_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HIVOLTCONT_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CHGHIVOLTCONT_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGCRANK_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REXRELAY_REQ_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IG_ONOFF_PT_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HEVIG_B_ACTL_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID0B0_NO_CNT_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID0B0_NO_CS_ECM_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWRQ_TCS_ONOFF_CIDSW_REQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWRQ_DSC_ONOFF_CIDSW_REQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWRQ_OTA_ONOFF_CIDSW_REQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWRQ_HDC_ONOFF_CIDSW_REQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWRQ_ISTPCANCEL_ONOFF_CIDSW_REQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSW_REQUEST_BRAKE_FVTX_CIDSW_REQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSW_REQUEST_BRAKE_MACTX_CIDSW_REQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SBW_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_PLW_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EDS1_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_BCT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_BLW_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EDS2_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EDS3_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_CHRGSYS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_LEAKADVAN_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_HVBSW_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_BMS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_BSF_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_PTGENERAL_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_OILLEVELSENS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SMTACLINH_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_ATINDLVL_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_OILPRESSURE_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_OLW1_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_4X4AUTO1_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_DPF_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_GPF_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_FCO_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_PCMINDLVL_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SISSLAMPR_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SEDIMENT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_OLW2_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_DGT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_HTTL_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_BPT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_MHWT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_MHBWT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_ATOILHI_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_4X4AUTO2_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_LTTL_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_RPS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_GSS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_ATFSL_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_ESI_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SCR_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ISKS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ISDO_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SOW1_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_IUI_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_READYONLEAVE_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RRM_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BTW_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BCPT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_USERACTREJ_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ABM_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BATTHEATER_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_TRQDWN_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CHGSYS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SOW2_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TRQDWN_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_VSPLMT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RPS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FLC_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_GSS1_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PSU_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_V2HV2L_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PWRDWN1_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_WEP_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PWRDWN2_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SOCCG_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_GSN_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DSP_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_GSS2_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_GODR_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SISSLAMPG_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_COUPLER_GBT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EV_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BOOST_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_WRENCH_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ATTELLTALE_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_MWTELLTALE_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_MILTELLTALE_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_PWRSUPPLYSTOP_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_READYONOFF_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_CRANKDELAY_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EEDWS_INDCMNT_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_CATALYSTP_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_CATALYSTD_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_CATALYSTTEMP_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CHCPREVENTION_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_ENGOIL_V_HIGH1_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ENGOIL_V_HIGH2_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EEDWS_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HIVOLTAGE_RQ_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_PT_NO_CNT_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_PT_NO_CS_HMI_REQUEST_PT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AWDTRGT_I_REQ_165_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BRKONOFFSWTCH_D_ACTL_2_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGAOUTIDL_N_RQVSC_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BRAKESW_FAIL_WARNING2_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::GEARRVRSEACTV_B_ACTL_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::GEARPOS_D_TRGMT_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NEUTRALSWACTV_D_ACTL_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHVLIM_OVERVS_KD_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AWD_STATE_REQ_165_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AIRCONDREC_B_RQ_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VEHVLIM_WARNING_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRNTOTTQ_RT_EST_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGAOUT_N_ACTL_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGAOUT_D_REQTACHOGAIN_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGAOUT_N_REQTACHO_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::APEDPOS_PC_ACTLARB_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DCDCWARNINGDISP_B_RQ_202_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID202_E2E_CNTPROFILE1_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::APEDPOSPCACTL_D_QF_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID202_E2E_CRCPROFILE1_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CLOSEDFUELTANKSYSTEM_PCM_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HEATERCORETEEST_D_QF_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HEATERCOREEST_TE_ACTL_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRNAIN_TQ_ACTL1_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRNAINTQ_D_QF1_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CYLSTATE_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGCLTFLOW_CNT_VLV_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FUELLID_UNLOCK_B_REQ_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HEATERCNTVLV_STATE_ENGCONTROLDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLWHEELSPEED_WHEELSPEED),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65534" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRWHEELSPEED_WHEELSPEED),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65534" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RLWHEELSPEED_WHEELSPEED),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65534" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RRWHEELSPEED_WHEELSPEED),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65534" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AVN_ON_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CC_MODE_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IRQ_MM_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CMD_MODE_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DI_MODE_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MM_RESET_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::X_COORD_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DN_DISP_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MMD_MODE_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SW_PVM_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CUST_TRA_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CUST_APP_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::Y_COORD_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::VR_STATE_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MIC_POS_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::X2_COORD_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CD_SIZE_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SW_AP_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::Y2_COORD_AVN1S73),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DISPGEARPOS_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DISPATLVRPOS_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DISPATLVRPOS_FLASHREQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OD_HOLD_SPORT_FLASH_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DISPGEARPOS_FLASHREQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRNCNVTCLU_D_ACTL_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AT_OILTEMPHI_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRNSHIFACTV_B_ACTL_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRNSLACTLFLAG_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRNSLACTL_B_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRANSMPARKING_D_ACT_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SBWWARNINGLAMP_B_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SHIFTRPOS_D_QF_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PARKLOCKWARNING_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SBW_INDLVL_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PWRDWN_D_REQ_BYTCM_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AT_FAILSAFELVL_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AT_INDLVL_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DISPATLVRPOS_OFF_REQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SHIFTPOS_D_TRG_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DISPATLVRPOS_ARROWREQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRANSMCHANGELEVERPOSITION_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SHIFTPOS_D_ACT_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SHIFTOPEWARNING_D_RQ_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID228_NO_CNT_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID228_NO_CS_TRANSGEARDATA),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEERINGCOLUMNTORQUE_EPAS_INFO_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "254" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EPAS_CONTSTATUS_EPAS_INFO_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEANGCHRATE_NO_CNT_EPAS_INFO_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEERINGANGLECHANGERATE_EPAS_INFO_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EPAS_INFO_FVTX_EPAS_INFO_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EPAS_INFO_MACTX_EPAS_INFO_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_VOLUMEGROUP_01_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_VOLUMEGROUP_02_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_VOLUMEGROUP_03_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_VOLUMEGROUP_04_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_VOLUMEGROUP_05_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_VOLUMEGROUP_06_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_AUDIO_ALLMUTE_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_01_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_01_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_01_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_01_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_02_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_02_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_02_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_02_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_03_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_03_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_03_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_03_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_04_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_04_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_04_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_04_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_05_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_05_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_05_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_05_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_06_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_06_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_06_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_06_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_07_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_07_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_07_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_07_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_08_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_08_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_08_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_08_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_09_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_09_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_09_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_09_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_10_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_10_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_10_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_10_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_11_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_11_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_11_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_11_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_12_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_12_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_12_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_12_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_13_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_13_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_13_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_13_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_14_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_14_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_14_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_14_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_15_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_15_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_15_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_15_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_16_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_16_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_16_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_16_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_17_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_17_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_17_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_17_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_18_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_18_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_18_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_18_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_19_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_19_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_19_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_19_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_20_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_20_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_20_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_20_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_21_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_21_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_21_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_21_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_22_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_22_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_22_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_22_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_23_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_23_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_23_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_23_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_24_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_24_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_24_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_24_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_25_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_25_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_25_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_25_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_26_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_26_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_26_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_26_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_27_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_27_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_27_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_27_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_28_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_28_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_28_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_28_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_29_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_29_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_29_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_29_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_30_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_30_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_30_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_30_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_31_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_31_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_31_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_31_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_32_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_32_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_32_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_32_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_33_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_33_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_33_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_33_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_34_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_34_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_34_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_34_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_35_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_35_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_35_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_35_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_36_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_36_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_36_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_36_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_37_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_37_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_37_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_37_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_38_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_38_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_38_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_38_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_39_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_39_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_39_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_39_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUPDATE_40_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDREQUEST_40_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDVOLUME_40_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISB_SOUNDLOCALIZATION_40_CDC_ISBREQUEST),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_AEBFCW1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_AEBFCW2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PTC1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PTC2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CTB1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CTB2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CTB3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CTB4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CTB5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FCTA1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FCTA2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FCTA3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FCTA4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDP1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDP2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDP3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDP4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDW1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDW2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDW3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDW4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LDW5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RDPRDW1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RDPRDW2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RDPRDW3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RDPRDW4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP6_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP7_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSP8_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSM1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSM2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSM3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSM4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CBDA1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CBDA2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CBDA3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP6_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP7_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OCP8_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PAEB1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PAEB2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RPTC1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RPTC2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RCTB1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RPTB2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RCTA1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RCTA2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC6_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC7_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC8_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC9_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC10_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC11_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACC12_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DAS3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ASC1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ASC2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ASC3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACCASC1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACCASC2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACCASC3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACCASC4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ISA1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ISA2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACCASCISA_OVSP_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACCASCISA1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_ACCASCISA2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA6_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA7_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA8_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA9_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LKA10_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TSR1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TSR2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TSR3_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DAS1_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DAS2_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSM5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_BSM6_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CBDA4_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_CBDA5_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TSROFFMUTE_RQ_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS1_NO_CNT_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS1_NO_CS_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS1_FVTX_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS1_MACTX_HMI_REQUEST_ADU_CATS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PAS1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASR1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASR2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASR3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASR4_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR4_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR5_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR6_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR7_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PASFR8_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM4_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM5_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM6_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM7_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM8_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM9_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM10_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM11_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM12_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM13_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM14_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_DM18_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_APSRPC1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EDA1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EDA2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EDA3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_REDKEY1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_REDKEY2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PDA1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PDA2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PDA5_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_PDA6_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_AESESA1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF4_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF5_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF6_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF7_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF8_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF9_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF10_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOF11_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA4_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA5_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA6_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA7_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA8_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA9_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA10_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA11_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_LCA12_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TMN1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_TMN2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FSC1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FSC2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FSC3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FRDR1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FRDR2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FRDR3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FSRDR1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FSRDR2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_FSRDR3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RSRDR1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RSRDR2_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_RSRDR3_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_SONAR1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_VMC1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OMC1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_VCUNIT1_RQ_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS2_NO_CNT_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS2_NO_CS_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS2_FVTX_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_ADU_CATS2_MACTX_HMI_REQUEST_ADU_CATS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FACEPIT_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "241" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FACEYAW_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "241" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FACEROL_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "241" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::GAZEH_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "241" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::GAZEV_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "241" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRVRFACERELI_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRVREYELRELI_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DRVREYERRELI_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OCPNTUPDTCNT_DMC1S03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PAD_IND_REQ_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OCS_STATUS_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FIRSTROWBUCKLEPSNGR_FD_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EDRTRIGGER_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RCM_EDRTYPE_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EVENT_TYPE_INFO_LATEST_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EVENT_TYPE_INFO_SECOND_OLD_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAX_LONG_DELTAV_LATEST_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAX_LAT_DELTAV_LATEST_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAX_LONG_DELTAV_SECOND_OLD_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAX_LAT_DELTAV_SECOND_OLD_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TIME_FROM_1TO2_AT_MULTI_EVENT_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "254" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AB_CONFIG_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SENSOR_FAULT_CONDITION_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID340_NO_CNT_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ID340_NO_CS_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RCMSTATUSMESSAGE_FVTX_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RCMSTATUSMESSAGE_MACTX_RCMSTATUSMESSAGE_MAC),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRMSID1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SENSST_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SENSORF_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RTGUIDST_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAPMCNFD_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MLTMDST_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAPCVR_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAPCNFLG_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MOBNAVST_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DAYFMUPD_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4294967295" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CNTRYCD_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RERTCNTR_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPRDTYP_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWRDTYP1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RDTYPDU1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RDTYPD1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWRDTYP2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RDTYPDU2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RDTYPD2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPLNKTYP_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPMEDFLG_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPLNNUM_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUMDU1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUMDU2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUMDU3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENSIG3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUM1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUM2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUM3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUMD1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUMD2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LNNUMD3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTDIS3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENLNTY3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTDISU3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTNLN3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENSIBD3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENRDTY3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DFLGDU1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DFLGD1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DFLGD2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL11_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAPTYRO_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPOSDFLG_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF11_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DWAYFLG1_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DWAYFLG2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DFLGDU2_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTID3_AVN1SA2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRMSID2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTDISU1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTDISU2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TOLDU1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTDIS1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTDIS2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTNLN1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTNLN2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENRDTY1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENRDTY2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENSIG1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENSIG2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENLNTY1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALANG1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENLNTY2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALANG2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALTYP1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALRDTY1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRLUNT1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALTYP2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALRDTY2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRLUNT2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TOLDIST1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TOLSTY1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PAYMTA1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PAYMTB1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRLDIST1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::TRLDIST2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RLDXDST1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RLDXDST2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL9_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALNLN1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF9_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENSIBD1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENSIBD2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL10_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALNLN2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF10_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALNLN3_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALANG3_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RLDXUNT1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RLDXUNT2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTID1_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INTID2_AVN1SA3),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRMSID3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALINT1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALTYP1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNLN1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNEN1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALANG1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALINT2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALTYP2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNLN2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNEN2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALANG2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALINT3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALTYP3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNLN3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNEN3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALANG3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALINT4_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALTYP4_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNLN4_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNEN4_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALANG4_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALINT5_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALTYP5_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNLN5_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNEN5_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALANG5_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALINT6_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALTYP6_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNLN6_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALNEN6_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALANG6_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALRDTY1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALRDTY2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALRDTY3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALRDTY4_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALRDTY5_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NALRDTY6_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPSP1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPSPTY1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MPSPAU1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWSPD1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWSPTY1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWSPAU1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPDISTU1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPDIST1_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWSPD2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWSPTY2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FWSPAU2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPDISTU2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPDIST2_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALRDTY3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ALTYP3_AVN1SA4),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRMSID5_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINFO2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL1_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF1_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL3_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF3_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL4_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF4_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL5_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF5_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL6_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF6_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL7_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF7_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURVAL8_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CURINF8_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "2047" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNBINF1_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNBUNT1_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNBDIST1_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNBINF2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNBUNT2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SNBDIST2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPLUNT1_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPLDIST1_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPLUNT2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPLDIST2_AVN1SA5),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTA3RSLT_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SRVC_STT_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTA3CNCL_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTA_SUPPIGONREQ_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SRVC_PC_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SRVC_VC_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SRVC_AC_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTACDRLT_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTAACTTP_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTAACTPH_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTASWACT_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::OTASTAT_AVN1S95),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LCASGAPR_MET1S70),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PLUSSW_MET1S70),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HOFOK_MET1S70),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HOFDIOPE_MET1S70),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::EDA_ONSW_DISPFLAG_MET1S70),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CMU_FAIL_STATE_MET1S70),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RM_DISP_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAV_ERR_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAV_BP_S_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAV_BP_L_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENBLMMSW_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAVTYPE_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BGMMUTE_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::R_CROP_0_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAV_WASH_BCC1S05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BZ_M_SW_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CS_R_SW_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::BM_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SUR_STAT_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_YN_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_CO_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_P_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_CI_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_S1_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_S2_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_S3_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_S4_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_S5_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NOP_S6_AVN1S08),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPTSETDR_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPTSETPS_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPBLWLVL_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPACMODE_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPADMODE_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPAIMODE_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPECOMODE_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPREARMODE_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SEATHEATERSWITCHIN_LH_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SEATVENTILATIONSWITCHIN_LH_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SEATHEATERSWITCHIN_RH_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SEATVENTILATIONSWITCHIN_RH_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STEERINGHEATERSWITCHIN_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PANELHEATERSWITCHIN_LH_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PANELHEATERSWITCHIN_RH_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRONTDEF_B_RQ_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REARDEF_B_RQ_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IPREARDEF_IND_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVCOUNTRYCODE_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVDATAAVAILABLE_FLG_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVBUILDUPAREA_FLG_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVFUNCTIONALROADCLASS_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_FORMOFWAY_EGO_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_LINK_TYPE_EGO_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_TUNNEL_INF_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_DISTANCE_TO_TUNNEL_IP_SWITCH_INFORMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "511" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INCARTE_D_ACTL_IP_SWITCH_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::INCARTE_D_QF_IP_SWITCH_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FRONTDEF_SWITCHIN_IP_SWITCH_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::REARDEF_SWITCHIN_IP_SWITCH_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HAZARDSW_D_ACTL_IP_SWITCH_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DTC_IP_SSRINCAR_CIRCUITOPEN_IP_SWITCH_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::DTC_IP_SSRINCAR_CIRCUITGNDSHORT_IP_SWITCH_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_SOUNDFAIL_RQ_HMI_REQUEST_ISPU),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_AVAS_RQ_HMI_REQUEST_ISPU),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ACTIVATION_STATUS_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AUD_FEEDBACKSTREAMSTATUS_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_RESTARTREQUEST_INFO_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_GCC_REFLECTIONSTATUS_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_SWVERSION_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_DSP1_FWVERSION_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_DSP2_FWVERSION_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ISBVERSION_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_A2BTYPE_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_COMPATIBLEA2BTYPE_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_01_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_02_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_03_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_04_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_05_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_06_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_07_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_08_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_09_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_10_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_11_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_12_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUHARDWARENUMBER_13_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_01_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_02_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_03_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_04_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_05_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_06_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_07_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_08_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_09_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_10_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_11_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_12_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_ECUSOFTWARENUMBER_13_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ISPU_VOLUMELIMITATIONREQUEST_ISPU_INFORMATION),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONFIDENCE_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_SUB_DISTANCE_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_SUB_ATTRIBUTE_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "7" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE0_2DIGIT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE0_INDEX_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE100_2DIGIT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE100_INDEX_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE200_2DIGIT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE200_INDEX_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE300_2DIGIT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_CURVATURE300_INDEX_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_MAP_ACCURACY_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_DR_CONFIDENCE_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVFUNCTIONALROADCLASS_EGO_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVFUNCTIONALROADCLASS_DIST_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4095" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVFUNCTIONALROADCLASS_NEXT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "31" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPEED_LIMIT_EGO_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPEED_LIMIT_DIST_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4095" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPEED_LIMIT_NEXT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPEED_LIMIT_ACCURACY_EGO_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPEED_LIMIT_SIGN_EGO_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IMPLICIT_SPEED_SIGN_EGO_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVZONEAREA_FLAG_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVZONEAREA_FLAG_100M_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVZONEAREA_FLAG_200M_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVZONEAREA_FLAG_300M_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPEED_LIMIT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SPEED_LIMIT_UNIT_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVCOUNTRY_ROADSIDE_ADAS_MAP_INFORMATION1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SUPPLYMENTAL_SPEED_LIMIT_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SUPPLYMENTAL_SPEED_SIGN_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ONE_WAY_CODE_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ONE_WAY_CODE_DIST_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STOP_INFO_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::STOP_INFO_DIST_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ROUTE_DESTINATION_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ROUTE_DESTINATION_DIST_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4095" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_SUB_ATTRIBUTE_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_SUB_DISTANCE_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_LINK_TYPE_DIST_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LANE_NUM_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LANE_NUM_DIST_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4095" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::LANE_NUM_NEXT_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MULTI_CARRIAGEWAY_EGO_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MULTI_CARRIAGEWAY_DIST_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVROUTEGUIDANCE_FLG_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVREGIONCODE_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CMU_PACKAGE_VERSION_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::MAP_VERSION_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONFIDENCE1_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONFIDENCE2_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONFIDENCE3_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONFIDENCE4_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONF_COST12_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONF_COST23_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONF_COST34_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONF_COST45_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONF_COST56_EGOPATH_INFO2),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_BRAKE_MAC_NO_CS_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_BRAKE_MAC_NO_CNT_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EBD_FLUID_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EPBFAIL_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EBB_BFS_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EPB_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_ABS_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_DSC_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_WARNING_EBBSERIOUSFAIL_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HOLD_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_OFF_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HDCON_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EPBSWFAIL_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HHDSERIOUSFAIL_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HHDBRKRQ_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EPBAPPLY_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EPBRELEASEMIS_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HHDRELEASEMIS_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HHDCONDITIONMIS_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_HDCDISP_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_STATUS_EPBSTATUSBUZZER_RQ_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PRKBRKACTV_D_ACTL_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HDC_TRGT_VEH_V_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_BRAKE_FVTX_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HMI_REQUEST_BRAKE_MACTX_HMI_REQUEST_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_TCS_ONOFF_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_DSC_ONOFF_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_OTA_ONOFF_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_HDC_ONOFF_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_TCS_ONOFF_GUI_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_DSC_ONOFF_GUI_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_OTA_ONOFF_GUI_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CIDSWSTAT_HDC_ONOFF_GUI_CIDSWSTAT_BRAKE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_TNNL_DIST_LSB0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_TNNL_DIST0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_TNNL_DIST_TYPE0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_TNNL_SCTN_DIST_TYPE0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BRDG_DIST_LSB0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BRDG_DIST0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BRDG_DIST_TYPE0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BRDG_SCTN_DIST0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BUILDUPAREA_MM_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BUILDUPAREA_FLG1_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BUILDUPAREA_DIST_LSB1_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BUILDUPAREA_DIST1_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BUILDUPAREA_FLG2_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BUILDUPAREA_DIST_LSB2_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_BUILDUPAREA_DIST2_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_ONEWAY_MM_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_ONEWAY_FLG0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_ONEWAY_DIST_LSB0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_ONEWAY_DIST0_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::NAVI_GRAD_MM_NAVI_TNNL_BRDG_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::PRESSURECOMPDISCHARGE_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65534" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::RATIONALITYFAIL_SSRALL_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_COMPFAIL_ALL_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_COMPFAIL_WARMING_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_COMPFAIL_COOLING_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_COMPFAIL_CABINCOOLING_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_COMPFAIL_BATTCOOLING_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::CSCDMODE_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_RATIONALITYFAIL_TEMP_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_RATIONALITYFAIL_PRESS_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_CLCN_FAIL_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::FLAG_ECV_FAIL_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::WATERHEATER_FAILFLG_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGCLNT_TE_ACTL_WTRCONDOUT_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ENGCLNTTE_D_WTRCONDOUT_QF_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HP_OPERATIONCYCLE_FB_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::HP_STATE_FB_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_ACCELEVALUATION_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_BRAKEEVALUATION_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_STEEREVALUATION_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_CALC_KIBIKIBI_NUM_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_CALC_CLUCH_POINT_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "60" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_CLUTCHEVALUATION_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_CALC_KIBIKIBI_POINT_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "850" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_CALC_SMOOTH_POINT_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "510" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_CALC_SMOOTH_NUM_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::IDM_SD_CALC_CLUCH_NUM_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ACTUALCURRENT_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::AVAILABLECURRENT_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SOCECM_A_EST_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "254" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ELM_GENPWRFAILSAFE_B_RQ_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::GARAGEMODE_FLG_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::ELMPRKCUT_B_REQ_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SDSSMOTHSTAT_D_RQ_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SDSACTVSTAT_D_RQ_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SDS_TOTSD_POINT_D_ACTL_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(Pana_VehicleProperty::SDS_TOTNG_PAR_D_RQ_PCM_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PTCHEATER_POWER_ACTUAL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::COMPRESSOR_REV_ACTUAL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::COMPRESSOR_POWER_ACTUAL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PERMIT_POWER_AC_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PTCHEATER_WIN_ACTUAL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FAN_AC_STATE_ACTL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BAT_REFCOOLING_LVL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AC_MODE_SIG_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HPECU_DTC_CLEAR_RQ_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCLNT_TE_ACTL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELPULSE_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_INDLVL_D_RQ_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AIRAMB_P_ACTL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "62" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ECMMILREQUEST_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILLEVELWARNING_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BATTERYPERFORMANCETELLTALE_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MILDHEVWARNINGTELLTALE_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MILDHEVBATTERYWARNINGTELLTALE_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HIGHTEMPTORQLIMIT_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LOWTEMPTORQLIMIT_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVERSTATUS_DISP_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_BPS_DRESUPWR_FAIL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GPF_SOOTDEPOWARNING_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OIL_DETERIORATE_WARN_RST_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DIESELGLOWPLUGTELLTALE_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BATTERYCHARGINGTELLTALE_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGINEIDLESTATUS_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUEL_CAP_OFF_TELTAL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OVERREVBZ_D_RQ_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILPRESSUREWARNING_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELFILTERWARNING_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OIL_DETERIORATE_WARNING_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILDTRWRN_INIT_B_ECO_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DPFTELLTALE_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCLNTTE_D_QF_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AIRAMBTE_D_QF_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEDIMENTWARNING_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILDTRWRN_STAT_B_ACTL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AIRAMB_TE_ACTL_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EVDATA_PCM_ELEC_AC_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID1_VEHLONG_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4000" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID1_VEHLAT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4000" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID1_VEHYAWCOMP_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "4094" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID1_TOTAL_DISTANCE_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_APEDPOS_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_BRKMSTPRS_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "152" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_STEWHLCOMP_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "32766" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_GEARPOS_D_TRGMT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_GEARPOS_D_TRG2_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_CLUTCH_STROKE_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_TURN_IND_CMD_RIGHT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_TURN_IND_CMD_LEFT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_OCS_STATUS_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_RL_OCS_STAT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_RC_OCS_STAT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID2_RR_OCS_STAT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_VEH_V_ACTLBRK_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_ENGAOUT_N_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_FUELPULSE_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_FRNTWIPRSTATS_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_FRNTWIPR_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_REARFOG_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_RLS_CONTROL_REQ_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_LIGHT_COMBISW_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_LIGHT_LEVERSW_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_HAZARDSW_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_DRIVE_MODE_STATUS_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_SET_PRSNL_DRIVERNO_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID3_SDS_SD_STAGE_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_SDSSMOTHSTAT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_SDSACTVSTAT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_SDS_TOTSD_POINT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_SDS_TOTNG_PAR_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_EVL_D_NUM_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_SMOOTH_POINT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "510" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_SMOOTH_NUM_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_KIBIKIBI_POINT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "850" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_KIBIKIBI_NUM_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_CLUCH_POINT_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "60" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_CLUCH_NUM_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_INFO_CATEGORY_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::C300ID4_IDM_INFO_VALUE_CAN300ID1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GCC_CFGDATA_GCC_CONFIG_MGMT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DEALER_CONFIG_CFGPARAM_DATA_SERVICE_CONFIG_MGMT),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GCC_CFGDATA_40C_GCC_CONFIG_MGMT2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_BASS_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_MIDDLE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_TREBLE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_LISTENINGPOSITION_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_FADER_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_BALANCE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_ALC_ENABLE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_ALC_LEVEL_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_ASE_ENABLE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_ASE_LEVEL_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_ENABLE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_GENRE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND01_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND02_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND03_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND04_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND05_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND06_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND07_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND08_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND09_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND10_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND11_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND12_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_EQ_BAND13_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_AUDIOPILOT_ENABLE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_AUDIOPILOT_LEVEL_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_SURROUND_ENABLE_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSET_SURROUND_LEVEL_CDC_AUDIOFUNCTIONSETTING),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_BASS_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_MIDDLE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_TREBLE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_LISTENINGPOSITION_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_FADER_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_BALANCE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_ALC_ENABLE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_ALC_LEVEL_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_ASE_ENABLE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_ASE_LEVEL_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_ENABLE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_GENRE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND01_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND02_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND03_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND04_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND05_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND06_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND07_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND08_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND09_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND10_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND11_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND12_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_EQ_BAND13_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_AUDIOPILOT_ENABLE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_AUDIOPILOT_LEVEL_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_SURROUND_ENABLE_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUD_FNCSTS_SURROUND_LEVEL_ISPU_AUDIOFUNCTIONSTATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RDC_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CONFID01_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CONFID11_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LYT_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DM_PGSW_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRVW_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MWMP_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BRANCH_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TUNL_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SENSPFM_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SENSFAIL_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::A_CLR_S_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CONFMMC_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SPTTGTRD_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AVNINFST_MAZAVN01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUTOHOLDSTDBYLAMP_D_RQ_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPB_ENABLEEXTERNALAPPLY_VCM_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPB_ENABLEDECELREQUEST_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPB_ENABLEEXTERNALAPPLY_PT_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPB_SWITCHPOSITION_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPB_STATUS_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DSC_B_FALT_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TCS_BRK_FAILD_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TCS_ENG_FAILD_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DSC_ONOFF_STATUS_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BRKFLUIDLVL_D_ACTL_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BRKSUPWHLTQ_B_FALT_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RGN_STPLMP_FAIL_FLAG_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPB_IGOFF_APPLY_INHIBIT_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPB_TRQREQUIRE_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BRAKESYSFEATURES_NO_CNT_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BRAKESYSFEATURES_NO_CS_BRAKESYSFEATURES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCLNT_TE_ACTL_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELPULSE_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_INDLVL_D_RQ_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AIRAMB_P_ACTL_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "62" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ECMMILREQUEST_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILLEVELWARNING_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BATTERYPERFORMANCETELLTALE_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MILDHEVWARNINGTELLTALE_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MILDHEVBATTERYWARNINGTELLTALE_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HIGHTEMPTORQLIMIT_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LOWTEMPTORQLIMIT_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVERSTATUS_DISP_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_BPS_DRESUPWR_FAIL_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GPF_SOOTDEPOWARNING_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OIL_DETERIORATE_WARN_RST_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DIESELGLOWPLUGTELLTALE_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BATTERYCHARGINGTELLTALE_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGINEIDLESTATUS_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUEL_CAP_OFF_TELTAL_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OVERREVBZ_D_RQ_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILPRESSUREWARNING_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELFILTERWARNING_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OIL_DETERIORATE_WARNING_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILDTRWRN_INIT_B_ECO_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DPFTELLTALE_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCLNTTE_D_QF_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AIRAMBTE_D_QF_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEDIMENTWARNING_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILDTRWRN_STAT_B_ACTL_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AIRAMB_TE_ACTL_POWERTRAINDATA_1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GENERATOR_POWER_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "30000" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELCONSUMPTIONFORRANGE_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "511" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RGNPWR_LVL_D_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CPCTCRG_LVL_D_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CAPTOELC_B_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ENG_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_FTIRE_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_RTIRE_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_BAT_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_MOT_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_RMOT_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWMOT_TO_FTIRE_L_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWMOT_TO_FTIRE_R_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWMOT_TO_BAT_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWRMOT_TO_BAT_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWRMOT_TO_RTIRE_L_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWRMOT_TO_RTIRE_R_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWMOT_TO_RTIRE_L_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWMOT_TO_RTIRE_R_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWMOT_TO_ENG_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWENG_TO_FTIRE_L_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWENG_TO_FTIRE_R_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWENG_TO_RTIRE_L_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EFLOW_ALLWENG_TO_RTIRE_R_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SVDFUELRATE_D_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENERGYFLOWSTATE_REQ_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CBUSTSTATS_B_REQ_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LIB_SOC_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "254" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RGNPWR_D_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRVPWR_D_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REGEN_STATE_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RGNPWRRATIO_LEVEL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CBUSTSTATS_D_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRESSURECONDOUT_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ACMAGNETCLUTCH_B_ACTL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::IDLE_UP_INJ_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUEL_TRANSSYSWARN_REQ_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCINT_WRN_D_RQ_PCM_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILSTRAINER_ICING_WARNING_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LIB_SOC_DISP_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CONVFUEL2ELEC_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGOIL_TEMPERATURE_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "62" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DR_OIL_DETERIORATE_LEVEL_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::IDM_SD_CALCINFO_CATEGORY_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::IDM_SD_CALCINFO_VALUE_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILLEVELSTATUSMONITOR_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILLEVELSENSWARN_B_RQ_XEVDATA_3),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_R_HI_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_R_LO_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_R_POS_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_R_DRL_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FRONTTURN_R_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LED1_TEMP_R_DATA_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LED2_TEMP_R_DATA_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCM_R_ERR_STATUS_INFO_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCM_R_FAN_ROTATE_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FSM_R_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OUTLET_R1_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OUTLET_R2_D_ACT_LCM_STATUS1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_L_HI_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_L_LO_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_L_POS_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HEADLIGHT_L_DRL_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FRONTTURN_L_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LED1_TEMP_L_DATA_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LED2_TEMP_L_DATA_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCM_L_ERR_STATUS_INFO_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCM_L_FAN_ROTATE_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FSM_L_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OUTLET_L1_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OUTLET_L2_D_ACT_LCM_STATUS2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_BCM_STD1_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_PCM_ODR1_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_VCM_ODR1_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_BCM_STD2_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_PCM_ODR2_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_TCM_ODR2_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_VCM_ODR2_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_BCM_STD3_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EMERGENCY_CALL_EDR_STATUS_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EMERGENCY_CALL_STATUS_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECORDING_TRIGGER_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CALL_TRIGGER_TYPE_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DATA_TRANSMISSION_RESULT_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VOICE_COMMUNICATION_RESULT_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FIALURE_REASON_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_BECM_ODR2_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TCU_COMSTATUS_NOTIFICATION_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_RCM_ODR1_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_ECM_ODR1_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_INV_ODR2_RESTCU_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CONNECTED_SRV_STATUS_DCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_WARNING_DCMFAIL_RQ_HMI_REQUEST_DCM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_WARNING_DCMCHECK_RQ_HMI_REQUEST_DCM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DCM_SOS_SWITCH_STATUS_HMI_REQUEST_DCM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TPMS_DATA_TPMS_CONTROL),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HVACENGSTOPDIS_B_RQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HVACENGSTOPDIS_B_RQ_EXCEPTTEVA_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HVACAIRCOND_B_RQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HVACENGSTOPINPUTFAIL_D_RQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BLOWERSPEED_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATHEATINDICRL_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HVACENGSTOPCTRL_D_ACTL_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ATCBLWLVLDISP_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ATCADMODEDISP_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ATCAIMODEDISP_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ATCACMODEDISP_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATHEATINDICFL_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATHEATINDICFR_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATVENTINDICFL_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATVENTINDICFR_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ATCCONTROLSTATUS_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVE_MODE_ENABLED_SWITCH_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_MODE_ENABLED_SW_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATHEAT_ELM_ENABLE_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::STEERHEAT_ELM_ENABLE_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATHEATINDICRR_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATVENTINDICRL_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATVENTINDICRR_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::STEERHEATINDIC_D_REQ_HVAC_CONTROL_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRLOCK_MESSAGE_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRLOCKUNLOCK_CTL_RQ_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRNKLG_MOTOR_REQUEST_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GLOBALOPENCLOSE_REQUEST_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PWSAVMODEDISP_D_REQ_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SECURITYSTATUS_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATC_D_QF_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PWSAVMODE_D_ACTL_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATRR_B_ACTL_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FWD_LIGHT_SENSOR_QF_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FWD_LIGHT_SENSOR_MEAS_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUEL_LID_MOTOR_LOCK_REQUEST_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REMDRVDISTPER_D_ACTL_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATCTRL_REMOTE_DR_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATCTRL_REMOTE_PS_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::STEERINGHEATER_REMOTE_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATCTRL_REMOTE_RR_RH_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATCTRL_REMOTE_RR_LH_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PREAIRCON_REMOTE_CANCEL_FLAG_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PREAIRCON_REMOTE_FLAG_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PREAIRCON_REMOTETEMPERATURE_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DEFROSTER_FRONT_REMOTE_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DEFROSTER_REAR_REMOTE_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_REMOTE_FLAG_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OTA_SUPPIGONSTAT_CBCM_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BURGLAR_STATUS_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATHOOD_B_ACTL_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILDTRWRNB_D_RQ_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::UP_LIGHT_SENSOR_QF_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::UP_LIGHT_SENSOR_MEAS_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILDTR_INITDISTK_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILDTR_INITTIME_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "63" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BALARM_REASON_D_ACTL_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RSVTIME_CHARGE_STATUS_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_AVAILABLE_DISTANCE_UPPER_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "511" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_SOCDISTANCE_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_DISTANCE_IMPOSSIBLE_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RSVTIME_PREAIRCON_STATUS_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_TIMER_RESERVATION_FS_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PREAIRCON_TIMER_RESERVATION_FS_GATEWAY_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELLVLACTVSIDE_NO_RAW_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELLVLDSSVSIDE_NO_RAW_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELLVLVREF_NO_RAW_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1023" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRAILER_HITCH_B_ACTL_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRAILER_TOWING_B_ACTL_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REARWIPR_CTRL_STATUS_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REARWIPR_STALL_STATUS_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REARTURNR_D_ACT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REARTURNL_D_ACT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TAILLAMP1_D_ACT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TAILLAMP2_D_ACT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::STOPLAMP_D_ACT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REVERSE_D_ACT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REARFOG_D_ACT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REARWIPR_POS_ACTL_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RBCMINFO1_NO_CNT_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RBCMINFO1_NO_CS_RBCM_INFORMATION1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATDRV_B_ACTL_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATDRV_D_QF_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LOCKLINKSWDRV_D_ACTL_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CTRL_DLSW_DRV_STAT_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRVDLMOTORDRIVESTAT_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PWCUT_D_ACTL_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PW_MOVE_P_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PW_MOVE_R_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECORD_MIRRORMEM_RES_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECALL_MIRRORMEM_RES_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERASE_MIRRORMEM_RES_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MIRRORADJST_STATUS_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MIRRORADJST_MANUAL_STATUS_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MIRRORADJUSTREQUEST_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MIRRORFOLDREQUEST_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MIRROR_AJUSTSELSW_STATUS_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVINGPOSITIONREQUEST_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRLOCK_MESSAGE_D_RSP_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MIRRORLED1_STATUS_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BACKUPBATTERYOUT_DRV_U_ACT_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MOVE_AUTODPOSMIRROR_RES_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DOORDMSG_NO_CNT_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DOORDMSG_NO_CS_DOOR_D_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AVPWRE_BCM_TRIPDATA_CONTROL2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AVLPWRG_BCM_TRIPDATA_CONTROL2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ODODISTANCE_TRIPDATA_CONTROL2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AVLFUELE_BCM_TRIPDATA_CONTROL2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AVLFUELG_BCM_TRIPDATA_CONTROL2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATPSNGR_B_ACTL_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATPSNGR_D_QF_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LOCKLINKSWPSNGR_D_ACTL_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVINGPOSITIONSTATUS_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CTRL_DLSW_PSG_STAT_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PSGDLMOTORDRIVESTAT_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRLOCK_MESSAGE_P_RSP_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MIRRORLED2_STATUS_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BACKUPBATTERYOUT_PSG_U_ACTL_DOOR_P_MESSAGE),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTREQ_YEAR_MAINTENANCE_CMU),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTREQ_MONTH_MAINTENANCE_CMU),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTREQ_DATE_MAINTENANCE_CMU),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTREQ_DIST_MAINTENANCE_CMU),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65535" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTSET_OIL_REQ_MAINTENANCE_CMU),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRIPINFO_DATA_TRIPINFO_DATA1),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTRES_YEAR_MAINTENANCE_RES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTRES_MONTH_MAINTENANCE_RES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTRES_DATE_MAINTENANCE_RES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "255" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MNTRES_DIST_MAINTENANCE_RES),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "65535" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRLRELI_FSC1_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRRRELI_FSC1_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRLY0_FSC1_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1001" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRRY0_FSC1_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1001" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRLYAW_FSC1_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "241" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRRYAW_FSC1_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "241" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRLCRV_FSC2_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1001" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LMKRRCRV_FSC2_01_ADAS_HMI_INFORMATION6),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1001" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LKA_STATE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LKA_CONTROLLIMIT_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HOF_STATE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HOF_REC_STATE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HOF_APPROVAL_REC_STATE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HOF_HANDSON_REQUEST_MUTE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_STATE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_STATE_RH_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_STATE_LH_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_EV_CALCEL_LKA_ON_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_EV_CALCEL_LKA_OFF_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_EV_AUTO_STANDBY_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_EV_WARN_APPROACH_LH_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCA_EV_WARN_APPROACH_RH_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_STATE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_WARNING_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_EV_NOTIFICATION_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_EV_FAILURE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_MAIN_SPEED_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_NEXT_SPEED_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_MAIN_VALUE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_MAIN_SUP_VALUE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_EV_CHANGE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_SOUND_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_NEXT_VALUE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_NEXT_DISTANCE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_FALLBACK_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_EV_FALLBACK_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_EV_TMP_FAILURE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_SUB_SPEED_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_SUB_VALUE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_SUB_SUP_VALUE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TSR_GRAY_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAS_STATE_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAS_EV_SILENT_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSMUTESW_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSRDISP1_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RL_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RR_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RLC_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RRC_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RL_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RR_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RLC_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RRC_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FL_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FR_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FLC_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FRC_POS_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FL_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FR_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FLC_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FRC_WRN_ADU_HMI_INFORMATION_5),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJID1_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJX1_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJY1_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJYA1_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJTY1_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJST1_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJID2_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJX2_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJY2_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJYA2_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJTY2_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJST2_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJID3_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJX3_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJY3_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJYA3_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJTY3_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJST3_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJID4_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJX4_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJY4_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJYA4_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJTY4_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJST4_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJID5_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJX5_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJY5_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJYA5_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJTY5_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJST5_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJID6_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJX6_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJY6_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJYA6_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJTY6_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJST6_ADU_HMI_INFORMATION_7B),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PABSMR_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PABSML_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALCSP_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALCTRJ_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALCY1_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALCY2_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALCY3_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAAMBST_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAALNTYR_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAALNTYL_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PARDSTR_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PARDSTL_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAMODE_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAVLOST_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PARSRCGL_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PARSRCGR_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PATRJSPD_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PATRJX_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PATRJY_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PATGTX_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PATGTY_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PATGTYA_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PATGTST_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALNMKST_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALDAY_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN1Y1_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN1Y2_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN1Y3_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN1Y4_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN1Y5_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN1Y6_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN1Y7_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALNTYR_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALDAR_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALNMID1_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN2Y1_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN2Y2_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN2Y3_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN2Y4_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN2Y5_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN2Y6_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALN2Y7_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALNTYL_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALDAL_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PALNMID2_ADU_HMI_INFORMATION_7F),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_L_SIDE_X_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_L_SIDE_Y_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_L_SIDE_REL_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_REAR_L_SIDE_X_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_REAR_L_SIDE_Y_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_REAR_L_SIDE_REL_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_R_SIDE_X_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_R_SIDE_Y_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_R_SIDE_REL_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_REAR_R_SIDE_X_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_REAR_R_SIDE_Y_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PAOBJ_BSM_REAR_R_SIDE_REL_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DM_STATE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DM_EV_ENGAGE_AWAKE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DM_EV_TIME_INTRVL_DROWSY_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DAA_STATE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ALH_STATE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ALH_HIGH_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HBC_STATE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HBC_HIGH_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::APS_RPC_STATE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TVM_STATE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EDA_STATE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EDA_EV_CANCEL_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LKA_EV_RMF_CANCEL_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EDA_CANCEL_TIMER_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RMF_CMU_DISP_SELECT_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LKA_HANDSFREE_ADU_HMI_INFORMATION_7N),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REDKEY_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FSC_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FRDR_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FSRDR_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RSRDR_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE1_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE2_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE3_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE4_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE5_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE6_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE7_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE8_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE9_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE10_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE11_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SONAR_STATE12_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VMC_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VMC1_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VMC2_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VMC3_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VMC4_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::V2X_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AMAP_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OMC_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OMC_SENSING_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DAS_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VCU_MUTE_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VCU_STATE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VCU_FRONT_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VCU_FRONTSIDE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VCU_SIDE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VCU_REARSIDE_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VCU_REAR_ADU_HMI_INFORMATION_8),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUTOHOLDSW_B_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PARKBRKACTV_D_ACTL2_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATTRNKLG_B_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SEATBELTSTAT_D_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "128" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::STOPLAMPCON_STATUS_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUEL_LID_OPEN_STATUS_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRNKLG_MOTOR_STAT_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATR_D_QF_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRSTATRL_B_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RL_OCS_STAT_D_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RC_OCS_STAT_D_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RR_OCS_STAT_D_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRLOCK_MESSAGE_R_RSP_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BACKUPBATTERYMID_U_ACTL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OCS_STAT_D_ACTL_3RDR_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OCS_STAT_D_ACTL_3RDL_RBCM_INFORMATION2),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LOCATETIME_INFO_DATA_LOCATETIME_INFO),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SETTIME_CHARGE_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1048575" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RESETTIME_CHARGE_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1048575" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_TIMER_RESERVATION_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_TIMER_CANCEL_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_SOC_UPPER_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_DISTANCE_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "511" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::V2H_SW_INF_CMU_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BATT_COLING_SW_INF_CMU_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BAT_CHGRSV_STATUS_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BAT_THERM_STATUS_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_REQ1_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_REQ2_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_REQ3_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_REQ4_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_SWITCH_ID_CDC_RES_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::INPUT_DRIVERHEIGHT_REQ_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVERHEIGHTLEVEL_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::START_AUTODPOS_REQ_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECORD_AUTODPOS_REQ_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECALL_DPOS_REQ_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DELETE_DPOS_REQ_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECORD_KEYFOBDPOS_REQ_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DELETE_KEYFOBDPOS_REQ_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SETTIME_PREAIRCON_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1048575" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RESETTIME_PREAIRCON_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "1048575" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PREAIRCON_TIMER_RESERVATION_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PREAIRCON_TIMERTEMPERATURE_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DEFROSTER_FRONT_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DEFROSTER_REAR_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_PRIORITY_CMU_CHARGE_INFO1),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_STATUS_SUB_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_AVAILABLE_SOC_UPPER_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGE_AVAILABLE_SOC_LOWER_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::QBC_AVAILABLE_SOC_UPPER_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::QBC_AVAILABLE_SOC_LOWER_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "127" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::REMOTE_CHARGE_ACTL_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FAILE_LEVEL_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_NUMBER_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO1_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO2_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO3_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO4_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO5_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO6_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO7_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ERROR_INFO8_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "15" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGINEDISPLACEMENT_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FUELTYPE_DELIVERY_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRANSMISSIONTYPE_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AXLERATIOFRONT_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGINETYPE_CALIBRATION_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OLS_MONITOR_VARIANTS_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CYLINDERDEACTIVATION_VARIANTS_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCLTFLOW_CNT_VLV_VARIANTS_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TURBO_VARIANTS_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FILTER_VARIANTS_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SCR_VARIANTS_PCM_CHARGE_INFO),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CONTENTS_BRQ01_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_DISPCHRT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TEMPUNIT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_DISTNCUNIT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FUELUNIT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TPMSUNIT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PRSNL_ENABLE_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PRSNL_DRIVERNO_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ATDRLCK_MDE_AT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ATDRLCK_MDE_MT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_KYLSSATLCK_T_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_KYLSSUNLCK_MDE_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_KYLSSWAL_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_KYLSSCHM_VOL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ATWPR_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ATSTORAGEMIRROR_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_SMTTRN_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_REARDEF_T_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AIRCON_COOPERATION_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AB_P_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AB_R_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_INIT_ALL_BODY_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AUTOLIGHT_SENS_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ATLTOFF_T_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_DRL_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ALH_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_HBC_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AFS_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_LIGHTLEVELING_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CHL_T_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_LHL_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RMLMPOFFDRCLOSE_T_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_INDRCTILLMNTIN_LVL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_DRVPOS_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RIDEPOS_LVL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PEDALWARNING_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TRIP_RST_MDE_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_IND_CLR_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FUELLCKDELAY_T_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PLG_OPEN_KEYLOCK_MDE_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PLG_HANDSFREE_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PADDLE_MDE_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_HUD_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_HUD_TILTLVL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_HUD_ROTATLVL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CHG_W_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CHG_W_FREQSHIFTONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PRSNL_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AIRCON_AUTO_WSEAT_DR_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AIRCON_AUTO_WSEAT_PS_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AIRCON_AUTO_WSTRHEAT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_BATHEAT_AUTOSW_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CONNECTORLOCKREQ_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_SUPPLYSTOPSOC_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FULLSOC_QBC_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FULLSOC_AC_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_EV_DEFAULT_RQ_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CHARGE_TGTSOC_RQ_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_REGEN_SELECT_RQ_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RSRMID_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AC_AUTO_WSEATHEATLV_DR_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AC_AUTO_WSEATVENTLV_DR_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AC_AUTO_WSEATHEATLV_PS_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AC_AUTO_WSEATVENTLV_PS_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AC_AUTO_WSTRHEATLV_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AIRCON_AUTO_BLWLV_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AIRCON_AUTO_AIMODE_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AIRCON_AUTO_AIMODE_CO2_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TOWING_WT_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FACIAL_IDEN_ONOFF_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_INIT_ALL_BODY_PRSNL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PANELBRIGHTLEVEL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_DIMMERCANCEL_BCM_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CONTENTS_BRSP01_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_STATUS_BRSP01_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_DISPCHRT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TEMPUNIT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_DISTNCUNIT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FUELUNIT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TPMSUNIT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PRSNL_ENABLE_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PRSNL_DRIVERNO_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ATDRLCK_MDE_AT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ATDRLCK_MDE_MT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_KYLSSATLCK_T_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_KYLSSUNLCK_MDE_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_KYLSSWAL_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_KYLSSCHM_VOL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ATWPR_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ATSTORAGEMIRROR_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_SMTTRN_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_REARDEF_T_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AIRCON_COOPERATION_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AB_P_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AB_R_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_INIT_ALL_BODY_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AUTOLIGHT_SENS_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ATLTOFF_T_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_DRL_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ALH_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_HBC_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AFS_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_LIGHTLEVELING_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CHL_T_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_LHL_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RMLMPOFFDRCLOSE_T_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_INDRCTILLMNTIN_LVL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_DRVPOS_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RIDEPOS_LVL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PEDALWARNING_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TRIP_RST_MDE_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_IND_CLR_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FUELLCKDELAY_T_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PLG_OPEN_KEYLOCK_MDE_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PLG_HANDSFREE_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PADDLE_MDE_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_HUD_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_HUD_TILTLVL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_HUD_ROTATLVL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CHG_W_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CHG_W_FREQSHIFTONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PRSNL_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AIRCON_AUTO_WSEAT_DR_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AIRCON_AUTO_WSEAT_PS_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AIRCON_AUTO_WSTRHEAT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_BATHEAT_AUTOSW_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CONNECTORLOCKREQ_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_SUPPLYSTOPSOC_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FULLSOC_QBC_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FULLSOC_AC_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_EV_DEFAULT_RQ_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CHARGE_TGTSOC_RQ_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_REGEN_SELECT_RQ_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RSRMID_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AC_AUTO_WSEATHEATLV_DR_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AC_AUTO_WSEATVENTLV_DR_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AC_AUTO_WSEATHEATLV_PS_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AC_AUTO_WSEATVENTLV_PS_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AC_AUTO_WSTRHEATLV_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AIRCON_AUTO_BLWLV_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AIRCON_AUTO_AIMODE_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AIRCON_AUTO_AIMODE_CO2_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TOWING_WT_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FACIAL_IDEN_ONOFF_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_INIT_ALL_BODY_PRSNL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PANELBRIGHTLEVEL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_DIMMERCANCEL_BCM_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_DISPCHRT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TEMPUNIT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_DISTNCUNIT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FUELUNIT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TPMSUNIT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PRSNL_ENABLE_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PRSNL_DRIVERNO_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ATDRLCK_MDE_AT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ATDRLCK_MDE_MT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_KYLSSATLCK_T_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_KYLSSUNLCK_MDE_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_KYLSSWAL_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_KYLSSCHM_VOL_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ATWPR_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ATSTORAGEMIRROR_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_SMTTRN_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_REARDEF_T_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AIRCON_COOPERATION_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AB_P_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AB_R_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AUTOLIGHT_SENS_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ATLTOFF_T_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_DRL_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ALH_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HBC_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AFS_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LIGHTLEVELING_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CHL_T_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LHL_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RMLMPOFFDRCLOSE_T_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_INDRCTILLMNTIN_LVL_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_DRVPOS_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RIDEPOS_LVL_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PEDALWARNING_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TRIP_RST_MDE_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_IND_CLR_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FUELLCKDELAY_T_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PLG_OPEN_KEYLOCK_MDE_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PLG_HANDSFREE_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PADDLE_MDE_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ALH_ONOFF_GUI_ON_W_M_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HUD_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HUD_TILTLVL_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HUD_ROTATLVL_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CHG_W_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CHG_W_FREQSHIFTONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PRSNL_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AIRCON_AUTO_WSEAT_DR_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AIRCON_AUTO_WSEAT_PS_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AIRCON_AUTO_WSTRHEAT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_BATHEAT_AUTOSW_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CONNECTORLOCKREQ_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_SUPPLYSTOPSOC_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FULLSOC_QBC_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FULLSOC_AC_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_EV_DEFAULT_RQ_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CHARGE_TGTSOC_RQ_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_REGEN_SELECT_RQ_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RSRMID_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RSRMID_GUI_OFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RSRMID_GUI_IN_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RSRMID_GUI_INANDEX_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AC_AUTO_WSEATHEATLV_DR_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AC_AUTO_WSEATVENTLV_DR_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AC_AUTO_WSEATHEATLV_PS_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AC_AUTO_WSEATVENTLV_PS_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AC_AUTO_WSTRHEATLV_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AIRCON_AUTO_BLWLV_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AIRCON_AUTO_AIMODE_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AIRCON_AUTO_AIMODE_CO2_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TOWING_WT_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FACIAL_IDEN_ONOFF_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PANELBRIGHTLEVEL_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_DIMMERCANCEL_BCM_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SET_DISPCHRT_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SET_TEMPUNIT_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SET_DISTNCUNIT_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SET_FUELUNIT_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SET_TPMSUNIT_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SET_PRSNL_ENABLE_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SET_PRSNL_DRIVERNO_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRV1ISTPTM_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TOTALISTIME_BCM_CUSTOMIZE_STATUS_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_RES1_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_RES2_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_RES3_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_RES4_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::INPUT_DRIVERHEIGHT_RES_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::START_AUTODPOS_RES_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECORD_AUTODPOS_RES_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECALL_DPOS_RES_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DELETE_DPOS_RES_PRSNLSYS_BCM_CMU_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_STATE1_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_STATE2_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_ID1_REGIST_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_ID2_REGIST_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_ID3_REGIST_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_ID4_REGIST_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_ID5_REGIST_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_ID6_REGIST_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_ID_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_SWITCH_ID_CDC_REQ_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_TRANSITION_PROHIBIT_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::KEY_VARIANTS_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AUTODPOS_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECALL_DPOS_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_IDDB_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_STATE3_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_SWITCH_ID_ADU_REQ_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MEM1DPOS_STORAGESTATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MEM2DPOS_STORAGESTATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::KEYFOBDPOS_STORAGESTATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLDPOS_STORAGESTATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RECORD_KEYFOBDPOS_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DELETE_KEYFOBDPOS_STATE_PRSNLSYS_BCM_STATUS_COMM),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CONTENTS_VRQ01_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_MRCC_ASC_MODE_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_MRCC_TSR_MODE_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_IACC_TSR_ADJST_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ISA_TSR_ADJST_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TSR_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TSR_NEXTINFO_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TSR_CHANGE_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TSR_WARN_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TSRWARNTHRES_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FCTA_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FCTA_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RCTA_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_LDW_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_BSM_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_BSM_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_LDW_ELK_WARN_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_INIT_ALL_ADAS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CONTENTS_VRQ02_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CBDA_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CBDA_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_LDP_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_FAEB_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_AEB_VOL_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CTB_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TAP_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_HEADON_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RAEB_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ELK_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RDP_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_BSP_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_OCP_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_DM_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_EDA_SLEEP_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_EDA_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PAS_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PAS_VOL_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_INIT_ALL_ADAS_PRSNL_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CONTENTS_VRQ03_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TVM_PAS_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TVM_PASFRONT_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TVM_PASREAR_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TVM_AUTOOFF_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TVM_MOA_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TVM_MOAAUTO_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PDA_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PDA_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ESA_AES_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_HOF_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_HOF_REC_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_LCA_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TMN_TS_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TMN_LV_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ACC_OVTK_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ACC_CURVE_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ACC_ACCL_SENS_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_ACC_GCR_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_CONTENTS_VRQ04_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RPC_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_GUIDE_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_APVSPD_LVL_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PK_VEH_DIR_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PK_TRV_LINE_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PK_RD_WID_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PKOUT_CROSSDIR_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PKOUT_PALLALELDIR_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PKIN_VIEW_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PKOUT_VIEW_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PK_VEHBLEN_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PK_TRVF_ENDP_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_PK_TRVB_ENDP_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_APS_RPC_DISTANCE_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_TAP_ALERT_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRQ_RCD_ONOFF_ADU_CUSTOMIZE_REQUEST_01),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CONTENTS_VRSP01_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_STATUS_VRSP01_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_MRCC_ASC_MODE_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_MRCC_TSR_MODE_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_IACC_TSR_ADJST_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ISA_TSR_ADJST_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TSR_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TSR_NEXTINFO_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TSR_CHANGE_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TSR_WARN_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TSRWARNTHRES_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FCTA_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FCTA_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RCTA_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_LDW_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_BSM_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_BSM_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_LDW_ELK_WARN_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_INIT_ALL_ADAS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CONTENTS_VRSP02_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_STATUS_VRSP02_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CBDA_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CBDA_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_LDP_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_FAEB_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_AEB_VOL_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CTB_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TAP_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_HEADON_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RAEB_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ELK_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RDP_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_BSP_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_OCP_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_DM_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_EDA_SLEEP_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_EDA_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PAS_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PAS_VOL_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_INIT_ALL_ADAS_PRSNL_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CONTENTS_VRSP03_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_STATUS_VRSP03_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TVM_PAS_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TVM_PASFRONT_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TVM_PASREAR_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TVM_AUTOOFF_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TVM_MOA_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TVM_MOAAUTO_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PDA_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PDA_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ESA_AES_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_HOF_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_HOF_REC_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_LCA_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TMN_TS_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TMN_LV_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ACC_OVTK_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ACC_CURVE_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ACC_ACCL_SENS_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_ACC_GCR_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_CONTENTS_VRSP04_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_STATUS_VRSP04_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RPC_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_GUIDE_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_APVSPD_LVL_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PK_VEH_DIR_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PK_TRV_LINE_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PK_RD_WID_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PKOUT_CROSSDIR_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PKOUT_PALLALELDIR_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PKIN_VIEW_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PKOUT_VIEW_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PK_VEHBLEN_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PK_TRVF_ENDP_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_PK_TRVB_ENDP_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_APS_RPC_DISTANCE_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_TAP_ALERT_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZRSP_RCD_ONOFF_ADU_CUSTOMIZE_RESPONSE_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_MRCC_ASC_MODE_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_MRCC_TSR_MODE_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_IACC_TSR_ADJST_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ISA_TSR_ADJST_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_NEXTINFO_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_CHANGE_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_WARN_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSRWARNTHRES_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FCTA_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FCTA_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RCTA_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LDW_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_BSM_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_BSM_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LDW_ELK_WARN_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CBDA_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CBDA_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LDP_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FAEB_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AEB_VOL_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CTB_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TAP_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HEADON_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RAEB_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ELK_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RDP_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_BSP_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_OCP_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_DM_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_EDA_SLEEP_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_EDA_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PAS_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PAS_VOL_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_SWITCH_ID_ADU_RES_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_PAS_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_PASFRONT_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_PASREAR_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_AUTOOFF_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_MOA_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_MOAAUTO_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PDA_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PDA_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ESA_AES_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HOF_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HOF_REC_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LCA_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TMN_TS_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TMN_LV_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_OVTK_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_CURVE_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_ACCL_SENS_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_GCR_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RPC_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_GUIDE_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_APVSPD_LVL_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_VEH_DIR_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_TRV_LINE_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_RD_WID_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKOUT_CROSSDIR_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKOUT_PALLALELDIR_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKIN_VIEW_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKOUT_VIEW_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_VEHBLEN_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_TRVF_ENDP_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_TRVB_ENDP_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_APS_RPC_DISTANCE_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TAP_ALERT_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RCD_ONOFF_ADU_CUSTOMIZE_STATUS_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_MRCC_ASC_MODE_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_MRCC_TSR_MODE_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_IACC_TSR_ADJST_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ISA_TSR_ADJST_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_NEXTINFO_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_CHANGE_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSRWARNTHRES_GUI_0_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSRWARNTHRES_GUI_3_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSRWARNTHRES_GUI_5_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSRWARNTHRES_GUI_10_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FCTA_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FCTA_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RCTA_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LDW_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_BSM_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_BSM_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LDW_ELK_WARN_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_WARN_GUI_OFF_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_WARN_GUI_SIGN_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TSR_WARN_GUI_SIGNBZ_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CBDA_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CBDA_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LDP_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_FAEB_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_AEB_VOL_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_CTB_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TAP_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HEADON_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RAEB_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ELK_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RDP_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_BSP_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_OCP_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_DM_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_EDA_SLEEP_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_EDA_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PAS_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PAS_VOL_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_PAS_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_PASFRONT_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_PASREAR_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_AUTOOFF_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_MOA_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TVM_MOAAUTO_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PDA_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PDA_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ESA_AES_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HOF_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_HOF_REC_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_LCA_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TMN_TS_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TMN_LV_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_OVTK_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_CURVE_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_ACCL_SENS_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_ACC_GDMS_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RPC_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_GUIDE_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_APVSPD_LVL_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_VEH_DIR_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_TRV_LINE_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_RD_WID_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKOUT_CROSSDIR_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKOUT_PALLALELDIR_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKIN_VIEW_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PKOUT_VIEW_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_VEHBLEN_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_TRVF_ENDP_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_PK_TRVB_ENDP_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_APS_RPC_DISTANCE_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_TAP_ALERT_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSTMZSTAT_RCD_ONOFF_GUI_ADU_CUSTOMIZE_STATUS_GUI_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MDBATTSTAT_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGINGSTAT_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGINGMODE_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MDPLACED_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HIGHTEMPDETECTED_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FODETECTED_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHARGEFREQSHIFTSTAT_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MDERROR_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHG_W_ERROR_CHG_W_STATUS),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HELPREQ_DS11S27),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AVGFUELECO_RST_CMU_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VDT_REJECT_USER_REQUEST_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TCU_COMSTATUS_CHANGE_REQUEST_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::WARNINGINFORMATION_SEND_REQUEST_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AM_FREQUENCY_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::OILLVLMEAS_D_REQ_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CDC_TOUCHSW_STATUS_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRIPAFUELECO_RST_HEC_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRIPBFUELECO_RST_HEC_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ODODISPVALUE_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_TILTLVL_STATUS_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "14" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_EQUIP_B_STATUS_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_CNTALLW_B_REQ_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GLOWLAMPVOLTAGE_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MULTIDISPDRS_D_INIT_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MULTIDISPDRS_INH_B_ACTL_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_ACTIVE_B_REQ_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_VERSION_D_STATUS_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_ROTATLVL_STATUS_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "3" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_TYPE_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::IELOOPCHARGEWG_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_TILTLVL_RES_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HUD_ROTATLVL_RES_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCINT_WRN_D_RQ_CMU_CONTROL),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RSRMID_TMPOFFREQ_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VEH_SPEED_UNIT_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VEH_SPEED_FAULT_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::VEH_SPEED_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AVGFUELECO_RST_HEC_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::AEB_HEC_FAIL_FLAG_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVE_MODE_REQ_CDC_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVE_MODE_SW_ERRSTS_STRG_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DRIVE_MODE_SW_ERRSTS_TOUCH_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PANELBRIGHTLEVEL_RQ_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "254" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DIMMERCANCEL_RQ_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TVMOFSW_B_ACTL_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DISP_STATUS_B_ACTL_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DIMMERCANCEL_STAT_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::METERINFO_CNT_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::METERINFO_CS_METER_INFOMATION),
                .access = VehiclePropertyAccess::WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },

/* Disconnection */
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND1_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND2_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND3_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND4_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND5_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND6_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND7_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKSEND8_CAN_NOTIFICATION_01),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKID_MACKUSAGE_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKVERI1_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKVERI2_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKVERI3_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MACKVERI4_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CGW_SYNC_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RCM_CDT_FST_MAC_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PUSH_START_STATUS_CAN_NOTIFICATION_02),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RCM_YAW_RATE_MAC_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::YAW_RATE_BRAKE_CONTROL_1_2_MAC_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::YAW_RATE_BRAKE_CONTROL_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPAS_SAS_INFO_1_MAC_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPAS_SAS_INFO_2_MAC_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::STEERING_COLUMN_SWITCH_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::WHEELDATA_2_MAC_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LIGHT_CONTROL_CAN_NOTIFICATION_03),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BCM_INFORMATION1_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FBCM_INFORMATION2_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_BODY_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CBCM_ILLUMSTATUS_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CBCM_DRIVESELECTION_INFO_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ECM_STATUS_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_PT_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ENGCONTROLDATA_CAN_NOTIFICATION_04),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::WHEELSPEED_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRANSGEARDATA_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::EPAS_INFO_MAC_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_EPS_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S79_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RCP1S01_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S76_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S78_CAN_NOTIFICATION_05),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_ADU_CATS1_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_ADU_CATS2_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_ADU_CATS3_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::INFORMATION4X4_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SMARTKEYLESSREQUEST_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU1S01_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S77_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU1S07_CAN_NOTIFICATION_06),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S55_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S96_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S92_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S70_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S88_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DMC1S03_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RCP1S02_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S91_CAN_NOTIFICATION_07),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S81_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S39_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S40_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S41_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S51_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RCMSTATUSMESSAGE_MAC_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_RCM_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S52_CAN_NOTIFICATION_08),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S54_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S58_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S63_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S66_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S67_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S68_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S69_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRA1S01_CAN_NOTIFICATION_09),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BSR1S03_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DS11S37_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S26_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DS11S35_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BCC1S05_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::IP_SWITCH_INFORMATION2_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_ISPU_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ISPU_AUDIOSTREAMSTATUS_CAN_NOTIFICATION_10),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ISPU_INFORMATION_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSR1S07_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSR1S08_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BCC1S06_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BSR1S01_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_BRAKE_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CIDSWSTAT_BRAKE_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HP_ECU_INFOMATION_CAN_NOTIFICATION_11),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_AC_INFO_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_ELEC_AC_INFO_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_ACCOMP_GATEWAY_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CAN300ID1_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GCC_CONFIG_MGMT_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::SERVICE_CONFIG_MGMT_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ISPU_AUDIOFUNCTIONSTATUS_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU1S06_CAN_NOTIFICATION_12),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BRAKESYSFEATURES_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MAZCBCM02_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::XEVDATA_1_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::XEVDATA_3_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCM_STATUS1_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LCM_STATUS2_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HVAC_CONTROL_INFORMATION2_MAC_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DCM_MESSAGE_CAN_NOTIFICATION_13),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_DCM_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HMI_REQUEST_CHG_W_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TPMS_CONTROL_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::HVAC_CONTROL_INFORMATION2_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CBCM_MESSAGE_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GATEWAY_INFORMATION1_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RBCM_INFORMATION1_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DOOR_D_MESSAGE_CAN_NOTIFICATION_14),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRIPDATA_CONTROL2_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DOOR_P_MESSAGE_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::TRIPINFO_DATA1_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::MAINTENANCE_RES_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADAS_HMI_INFORMATION6_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_HMI_INFORMATION_1_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_HMI_INFORMATION_5_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_HMI_INFORMATION_7B_CAN_NOTIFICATION_15),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_HMI_INFORMATION_7F_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_HMI_INFORMATION_7J_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_HMI_INFORMATION_7N_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_HMI_INFORMATION_8_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::RBCM_INFORMATION2_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PCM_CHARGE_INFO_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DS12F02_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DS12F03_CAN_NOTIFICATION_16),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CSR1S04_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::IPA1S05_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BCM_CUSTOMIZE_RESPONSE_01_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BCM_CUSTOMIZE_STATUS_01_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::BCM_CUSTOMIZE_STATUS_02_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_BCM_CMU_COMM_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::PRSNLSYS_BCM_STATUS_COMM_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_CUSTOMIZE_RESPONSE_01_CAN_NOTIFICATION_17),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_CUSTOMIZE_STATUS_01_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ADU_CUSTOMIZE_STATUS_GUI_01_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S10_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S11_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::FCM1S12_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::LVN1S01_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CHG_W_STATUS_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DS11S27_CAN_NOTIFICATION_18),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::DS11S40_CAN_NOTIFICATION_19),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::CBCM_AUTOSAR_NM_CAN_NOTIFICATION_19),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::ISPU_AUTOSAR_NM_CAN_NOTIFICATION_19),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },
    {
        .config = {
                .prop = toInt(VehicleProperty1::GCC_CONFIG_MGMT2_CAN_NOTIFICATION_19),
                .access = VehiclePropertyAccess::READ_WRITE,
                .changeMode = VehiclePropertyChangeMode::ON_CHANGE,
        },
        .initialValue = {.stringValue = "0" },
    },

};
}  // namespace can
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
#endif // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_DefaultConfig_H_