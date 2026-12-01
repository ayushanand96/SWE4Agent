/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */
#define LOG_TAG "OemVehicleHalSetting"
#include <android/log.h>
#include <android-base/macros.h>
#include <log/log.h>
#include "OemVehicleHalSetting.h"

#define VM_CSTMZSTAT_DISTNCUNIT_BCM_CUSTOMIZE_STATUS_01_PROPERTY    0x41102850
#define VM_CSTMZSTAT_FUELUNIT_BCM_CUSTOMIZE_STATUS_01_PROPERTY      0x41102851
#define VM_CSTMZRQ_DISTNCUNIT_BCM_CUSTOMIZE_REQUEST_01_PROPERTY     0x411027BE
#define VM_CSTMZRQ_FUELUNIT_BCM_CUSTOMIZE_REQUEST_01_PROPERTY       0x411027BF
#define VM_CSTMZSTAT_DISTNCUNIT_STATUS_NO_ADOPT    0
#define VM_CSTMZSTAT_DISTNCUNIT_STATUS_KM          1
#define VM_CSTMZSTAT_DISTNCUNIT_STATUS_MILE        10
#define VM_CSTMZSTAT_FUELUNIT_UNKNOWN              -1
#define VM_CSTMZSTAT_FUELUNIT_STATUS_KM            1
#define VM_CSTMZSTAT_FUELUNIT_STATUS_L             10
#define VM_CSTMZSTAT_FUELUNIT_STATUS_MPG_US        100
#define VM_CSTMZSTAT_FUELUNIT_STATUS_MPG_UK        101
#define VM_CSTMZSTAT_FUELUNIT_VALUE_NO_ADOPT       0
#define VM_CSTMZSTAT_FUELUNIT_VALUE_KM             1
#define VM_CSTMZSTAT_FUELUNIT_VALUE_L              2
#define VM_CSTMZSTAT_FUELUNIT_VALUE_MPG_US         4
#define VM_CSTMZSTAT_FUELUNIT_VALUE_MPG_UK         5
#define FUEL_CONSUMPTION_UNITS_KM_L                1
#define FUEL_CONSUMPTION_UNITS_L_100KM             0
#define VM_ILLUMI_STATUS_UNKNOWN                   0
#define VM_ILLUMI_STATUS_DAY_MODE                  1
#define VM_ILLUMI_STATUS_NIGHT_MODE                10
#define VM_DIMMER_CANCEL_STATUS_UNKNOWN            0
#define VM_DIMMER_CANCEL_STATUS_OFF                1
#define VM_DIMMER_CANCEL_STATUS_ON                 10
#define VM_CSTMZSTAT_TPMS_STATUS_NO_ADOPT      0
#define VM_CSTMZSTAT_TPMS_VALUE_PSI            1
#define VM_CSTMZSTAT_TPMS_VALUE_KILOPASCAL     10
#define VM_CSTMZSTAT_TPMS_VALUE_BAR            11
#define VM_CSTMZRQ_TPMS_VALUE_PSI            "1"
#define VM_CSTMZRQ_TPMS_VALUE_KILOPASCAL     "2"
#define VM_CSTMZRQ_TPMS_VALUE_BAR            "3"
#define VM_ILLUMI_ILLUM_POWERCONTROLSTATUS_ON       1
namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace setting {

OemVehicleHalSetting::OemVehicleHalSetting(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal),
    mPropStore(propStore)
{
    // 管轄するVehiclePropertyのconfigと初期値をVehiclePropertyStoreに登録
    const auto size = sizeof(kVehiclePropertiesSetting) / sizeof(kVehiclePropertiesSetting[0]);
    OemVehicleHalCommon::initStaticConfig(kVehiclePropertiesSetting, size);
    //CID 5612920
    mIllumStatusValue = std::vector<int> {VM_ILLUMI_STATUS_UNKNOWN, VM_DIMMER_CANCEL_STATUS_UNKNOWN};
}

OemVehicleHalSetting::~OemVehicleHalSetting()
{
    return;
}

void OemVehicleHalSetting::onCreate()
{
    ALOGI("[%s](%d)", __func__, __LINE__);
    /* callback */
    OemVehicleHalCommon::registerCallback(&OemVehicleHalSetting::callbackFunc, this);
}
// CID 5095040
StatusCode OemVehicleHalSetting::updateSpeedDistanceUnit(const VehiclePropData &PropData) {
//    ALOGI("[%s](%d)", __func__, __LINE__);
//    StatusCode ret = StatusCode::OK;
    // speed and display unit
    int32_t propDistValue = VM_CSTMZSTAT_DISTNCUNIT_STATUS_NO_ADOPT;
    int32_t propSpeedValue = VM_CSTMZSTAT_DISTNCUNIT_STATUS_NO_ADOPT;

    // Key information corresponding to the signal ID is acquired.
    // CID 5095036 / 5094997
    const int propValue = std::stoi(PropData.stringValue.c_str());
//    ALOGI("[%s](%d) : value = %d", __func__, __LINE__, propValue);
    if (VM_CSTMZSTAT_DISTNCUNIT_STATUS_KM == propValue) {
        propDistValue = (int)VehicleUnit::KILOMETER;
        propSpeedValue = (int)VehicleUnit::KILOMETERS_PER_HOUR;
    } else if (VM_CSTMZSTAT_DISTNCUNIT_STATUS_MILE == propValue) {
        propDistValue = (int)VehicleUnit::MILE;
        propSpeedValue = (int)VehicleUnit::MILES_PER_HOUR;
    } else {
        // nothing to do.
    }

    if (VM_CSTMZSTAT_DISTNCUNIT_STATUS_NO_ADOPT != propDistValue) {
        // CID 5736225
        const bool hasChange = checkChangeValueProperty(Aosp_VehicleProperty::DISTANCE_DISPLAY_UNITS, propDistValue);
        if (hasChange) {
            // Update vehicle properties: distance display
            //CID 5095038
            const auto vDistPropData = createIntPropertyValue(toInt(Aosp_VehicleProperty::DISTANCE_DISPLAY_UNITS),
                                                        propDistValue);
            // CID 5736219
            const bool result = setPropertyFromVehicle(*vDistPropData);
            if (!result) {
                ALOGE("%s(%d):[ERR] VehiclePropValue", __FUNCTION__, __LINE__);
                return StatusCode::INTERNAL_ERROR;
            }
        }
    }

    if (VM_CSTMZSTAT_DISTNCUNIT_STATUS_NO_ADOPT != propSpeedValue) {
        // CID 5736225
        const bool hasChange = checkChangeValueProperty(Aosp_VehicleProperty::VEHICLE_SPEED_DISPLAY_UNITS, propSpeedValue);
        if (hasChange) {
            // Update vehicle properties: speed display
            //CID 5095042
            const auto vSpeedPropData = createIntPropertyValue(toInt(Aosp_VehicleProperty::VEHICLE_SPEED_DISPLAY_UNITS),
                                                         propSpeedValue);
            // CID 5736219
            const bool result = setPropertyFromVehicle(*vSpeedPropData);
            if (!result) {
                ALOGE("%s(%d):[ERR] VehiclePropValue", __FUNCTION__, __LINE__);
                return StatusCode::INTERNAL_ERROR;
            }
        }
    }
    //CID  5095028 / 5094978
    return StatusCode::OK;
}

//CID 5095030
StatusCode OemVehicleHalSetting::updateFuelUnit(const VehiclePropData &PropData) {
//    ALOGI("[%s](%d)", __func__, __LINE__);
    // Units used by {@link VehiclePropertyIds#FUEL_VOLUME_DISPLAY_UNITS}.; other (-1) unknown
    int32_t propFuelVolumeValue = VM_CSTMZSTAT_FUELUNIT_UNKNOWN;
    // fuel consumption information: true is mpg and false is L/100; other (-1) unknown
    int32_t propFuelConsumptionValue = VM_CSTMZSTAT_FUELUNIT_UNKNOWN;

    // Key information corresponding to the signal ID is acquired.
    //CID 5094999 /5095033 MISRA C++-2008 Declarations
    const int propValue = std::stoi(PropData.stringValue.c_str());
//    ALOGI("[%s](%d) : propValue = %d", __func__, __LINE__, propValue);
    if (VM_CSTMZSTAT_FUELUNIT_STATUS_KM == propValue) {
        propFuelVolumeValue = (int)VehicleUnit::LITER;
        propFuelConsumptionValue = FUEL_CONSUMPTION_UNITS_KM_L;
    } else if (VM_CSTMZSTAT_FUELUNIT_STATUS_L == propValue) {
        propFuelVolumeValue = (int)VehicleUnit::LITER;
        propFuelConsumptionValue = FUEL_CONSUMPTION_UNITS_L_100KM;
    } else if (VM_CSTMZSTAT_FUELUNIT_STATUS_MPG_US == propValue) {
        propFuelVolumeValue = (int)VehicleUnit::US_GALLON;
    } else if (VM_CSTMZSTAT_FUELUNIT_STATUS_MPG_UK == propValue) {
        propFuelVolumeValue = (int)VehicleUnit::IMPERIAL_GALLON;
    } else {
        // nothing to do.
    }

    if (VM_CSTMZSTAT_FUELUNIT_UNKNOWN != propFuelVolumeValue) {
        // CID 5736220
        const bool hasChange = checkChangeValueProperty(Aosp_VehicleProperty::FUEL_VOLUME_DISPLAY_UNITS, propFuelVolumeValue);
        if (hasChange) {
            // Update vehicle properties: fuel volume display
            //CID 5095039
            const auto vFuelVolumePropData = createIntPropertyValue(
                    toInt(Aosp_VehicleProperty::FUEL_VOLUME_DISPLAY_UNITS), propFuelVolumeValue);
            // CID 5736226
            const bool result = setPropertyFromVehicle(*vFuelVolumePropData);
            if (!result) {
                ALOGE("%s(%d):[ERR] VehiclePropValue", __FUNCTION__, __LINE__);
                return StatusCode::INTERNAL_ERROR;
            }
        }
    }

    if (VM_CSTMZSTAT_FUELUNIT_UNKNOWN != propFuelConsumptionValue) {
        // CID 5736220
        const bool hasChange = checkChangeValueProperty(Aosp_VehicleProperty::FUEL_CONSUMPTION_UNITS_DISTANCE_OVER_VOLUME, propFuelConsumptionValue);
        if (hasChange) {
            // Update vehicle properties: fuel consumption display
            //CID 5095031
            const auto vFuelConsumptionPropData = createIntPropertyValue(
                    toInt(Aosp_VehicleProperty::FUEL_CONSUMPTION_UNITS_DISTANCE_OVER_VOLUME),
                    propFuelConsumptionValue);
            // CID 5736226
            const bool result = setPropertyFromVehicle(*vFuelConsumptionPropData);
            if (!result) {
                ALOGE("%s(%d):[ERR] VehiclePropValue", __FUNCTION__, __LINE__);
                return StatusCode::INTERNAL_ERROR;
            }
        }
    }
    //CID 5095041 /5095003
    return StatusCode::OK;
}

StatusCode OemVehicleHalSetting::updateTPMSUnit(const VehiclePropData &PropData) {
//    ALOGI("[%s](%d)", __func__, __LINE__);
    StatusCode ret = StatusCode::OK;
    // Units used by {@link VehiclePropertyIds#TIRE_PRESSURE_DISPLAY_UNITS};
    int32_t propTPMSValue = VM_CSTMZSTAT_TPMS_STATUS_NO_ADOPT;

    // Key information corresponding to the signal ID is acquired.
    const int propValue = std::stoi(PropData.stringValue.c_str());
    if (propValue == VM_CSTMZSTAT_TPMS_VALUE_BAR) {
        propTPMSValue = toInt(VehicleUnit::BAR);
    } else if (propValue == VM_CSTMZSTAT_TPMS_VALUE_PSI) {
        propTPMSValue = toInt(VehicleUnit::PSI);
    } else if (propValue == VM_CSTMZSTAT_TPMS_VALUE_KILOPASCAL) {
        propTPMSValue = toInt(
                VehicleUnit::KILOPASCAL);
    } else {
        // Do Nothing
    }

    if (VM_CSTMZSTAT_TPMS_STATUS_NO_ADOPT != propTPMSValue) {
        // CID 5736223
        const bool hasChange = checkChangeValueProperty(Aosp_VehicleProperty::TIRE_PRESSURE_DISPLAY_UNITS, propTPMSValue);
        if (hasChange) {
            // Update vehicle properties: fuel volume display
            const auto vTPMSPropData = createIntPropertyValue(
                toInt(Aosp_VehicleProperty::TIRE_PRESSURE_DISPLAY_UNITS), propTPMSValue);
            // CID 5736224
            const bool result = setPropertyFromVehicle(*vTPMSPropData);
            if (!result) {
                ALOGE("%s(%d):[ERR] VehiclePropValue", __FUNCTION__, __LINE__);
                ret = StatusCode::INTERNAL_ERROR;
            }
        }
    }
    return ret;
}

// CID 5613808
StatusCode OemVehicleHalSetting::updateNightModeStatus(const VehiclePropData &PropData) {
    StatusCode ret = StatusCode::OK;
    // Day night mode, 0: day mode, 1: night mode
    int32_t nightModeValue = -1;
    // CBCM_IllumStatus
    if(toInt(Pana_VehicleProperty::ILLUM_POWERCONTROLSTATUS_CBCM_ILLUMSTATUS) == PropData.prop){
        mPcsIllumi =  std::stoi(PropData.stringValue.c_str());
    }
    if(VM_ILLUMI_ILLUM_POWERCONTROLSTATUS_ON == mPcsIllumi){
        if (toInt(Pana_VehicleProperty::ILUMIMDE_D_ACTL_CBCM_ILLUMSTATUS) == PropData.prop) {
            mIllumStatusValue[0] = std::stoi(PropData.stringValue.c_str()); // IlumiMd_D_Actl
            mIsRevIlumiMode = true;
        } else {
            // CID 5612605
            mIllumStatusValue[1] = std::stoi(PropData.stringValue.c_str()); // DimmerCancel
            mIsRevDimmerCancel = true;
        }

        // For judgment condition day or night mode
        //CID 5613464
        if (mIsRevIlumiMode && mIsRevDimmerCancel)
        {
            mIsRevIlumiMode = false;
            mIsRevDimmerCancel = false;
            if ((mIllumStatusValue[0] == VM_ILLUMI_STATUS_DAY_MODE) || (mIllumStatusValue[1] == VM_DIMMER_CANCEL_STATUS_ON)) {
                nightModeValue = 0;
            } else if ((mIllumStatusValue[0] == VM_ILLUMI_STATUS_NIGHT_MODE) && (mIllumStatusValue[1] == VM_DIMMER_CANCEL_STATUS_OFF)) {
                nightModeValue = 1;
            } else {
                // do nothing
            }
            if (nightModeValue != -1) {
                // Update NIGHT_MODE vehicle property
                ret = setNightModeVehicleProperty(nightModeValue);
                if (ret != StatusCode::OK) {
                    ALOGE("%s(%d):[ERR] VehiclePropValue", __FUNCTION__, __LINE__);
                }
            }
        }
    }
    return ret;
}

StatusCode OemVehicleHalSetting::setNightModeVehicleProperty(const int value){
    StatusCode ret = StatusCode::OK;
    // CID 5736222
    const bool hasChange = checkChangeValueProperty(Aosp_VehicleProperty::NIGHT_MODE, value);
    if (hasChange) {
        const auto vNightModePropData = createIntPropertyValue(toInt(Aosp_VehicleProperty::NIGHT_MODE), value);
        // CID 5736221
        const bool result = setPropertyFromVehicle(*vNightModePropData);
        if (!result) {
            ret = StatusCode::INTERNAL_ERROR;
            ALOGE("%s(%d):[ERR] VehiclePropValue", __FUNCTION__, __LINE__);
        }
    }
    return ret;
}

StatusCode OemVehicleHalSetting::setSettingPropertyFromVehicle(const VehiclePropData &PropData)
{
//    ALOGI("[%s](%d) : propId=%d", __func__, __LINE__, PropData.prop);
    StatusCode ret = StatusCode::OK;
    if ((toInt(Pana_VehicleProperty::ILUMIMDE_D_ACTL_CBCM_ILLUMSTATUS) == PropData.prop)
        || (toInt(Pana_VehicleProperty::DIMMERCANCEL_CBCM_ILLUMSTATUS) == PropData.prop)
        || (toInt(Pana_VehicleProperty::ILLUM_POWERCONTROLSTATUS_CBCM_ILLUMSTATUS) == PropData.prop)) { // CID 5613638 MISRA C++-2008 Expressions
        ret = updateNightModeStatus(PropData);
    } else {
        // nothing to do
    }

    return ret;
}

bool OemVehicleHalSetting::checkChangeValueProperty(const Aosp_VehicleProperty propId, const int valueChange)
{
    VehiclePropValue requestedPropValue;
    StatusCode outStatus = StatusCode::OK;
    bool ret = false;
    requestedPropValue.prop = toInt(propId);
    requestedPropValue.areaId = 0;
    const auto value = get(requestedPropValue, &outStatus);
    if (StatusCode::OK != outStatus) {
        ret = true;
    }
    else {
        if (value->value.int32Values[0] == valueChange) {
            // not change so not send.
            ret = false;
        }
        else {
            // value is change so send.
            ret = true;
        }
    }
    return ret;
}

bool OemVehicleHalSetting::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
//    ALOGI("[%s](%d) ENTER propValue: %d", __func__, __LINE__, propValue.prop);
if(mPropStore->writeValue(getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER).ok()) {
        doHalEvent(propValue);
        return true;
    } else {
        return false;
    }
}
//CID 5070239
bool OemVehicleHalSetting::isOwnedProperty(const int32_t propId)
{
    // ALOGI("[%s](%d) ENTER propId = %d", __func__, __LINE__, propId);
    bool isOwned = false;
    // Refers to the value registered by kVehicleProperties.
    // (Owned property MUST be included in kVehicleProperties)
    for (auto& it : kVehiclePropertiesSetting) {
        //CID 5070215: (#1 of 1): MISRA C++-2008 Declarations (MISRA C++-2008 Rule 7-1-1)
        const VehiclePropConfig cfg = it.config;
        if (cfg.prop == propId) {
            ALOGD("%s(%d)%d is Setting Property", __FUNCTION__, __LINE__, propId);
            isOwned = true;
            break;
        }
    }
    return isOwned;
}

VehiclePropValuePtr OemVehicleHalSetting::get(
        const VehiclePropValue& requestedPropValue,
        StatusCode* const outStatus)
{
//    ALOGI("[%s](%d) ENTER", __func__, __LINE__);

    VehiclePropValuePtr v = nullptr;

    VehiclePropValue temp = requestedPropValue;
    if (temp.prop == toInt(Aosp_VehicleProperty::VEHICLE_SPEED_DISPLAY_UNITS) - 1) {
        temp.prop = toInt(Aosp_VehicleProperty::VEHICLE_SPEED_DISPLAY_UNITS);
    }
    //CID 5070216: (#1 of 1): MISRA C++-2008 Declarations (MISRA C++-2008 Rule 7-1-1)
    auto internalPropValue = mPropStore->readValue(temp);
    if (internalPropValue.ok()) {
        v = std::move(internalPropValue.value());
    }

    *outStatus = v != nullptr ? StatusCode::OK : StatusCode::INVALID_ARG;

    return v;
}

////CID 5095037 /5095029
// int32_t OemVehicleHalSetting::convertVehiclePropValueToCANDefine(const int propValue) {
////    ALOGI("[%s](%d) ENTER propValue = %d", __func__, __LINE__, propValue);
//    int32_t ret = 0;
//    //CID 5095008
//    if ((propValue == (int) VehicleUnit::KILOMETERS_PER_HOUR)
//        ||(propValue == (int) VehicleUnit::KILOMETER)){
//        ret = 1;
//    } else if ((propValue == (int) VehicleUnit::MILES_PER_HOUR)
//               ||(propValue == (int) VehicleUnit::MILE)){
//        ret = 2;
//    } else{
//        //do nothing CID 5095021
//    }
//
//    return ret;
//}

StatusCode OemVehicleHalSetting::set(const VehiclePropValue& propValue)
{
    StatusCode ret = StatusCode::OK;
//    ALOGI("[%s](%d) ENTER propValue = %d", __func__, __LINE__, propValue.prop);
    if( propValue.prop == toInt(Aosp_VehicleProperty::TIRE_PRESSURE_DISPLAY_UNITS)) {
        const int32_t units = propValue.value.int32Values[0];
        string value = VM_CSTMZRQ_TPMS_VALUE_PSI;
        if(units == toInt(VehicleUnit::BAR)){
            value = VM_CSTMZRQ_TPMS_VALUE_BAR;
        }else if (units == toInt(VehicleUnit::PSI)){
            value = VM_CSTMZRQ_TPMS_VALUE_PSI;
        }else if (units == toInt(VehicleUnit::KILOPASCAL)){
            value = VM_CSTMZRQ_TPMS_VALUE_KILOPASCAL;
        }else{
            // Do nothing
        }
        const auto vTPMSPropData = createStringPropertyValue(VehicleProperty1::CSTMZRQ_TPMSUNIT_BCM_CUSTOMIZE_REQUEST_01, value);
        ret = OemVehicleHalCommon::set(*vTPMSPropData);
        if(ret != StatusCode::OK) {
            ALOGE("%s(%d) [ERR] Covert As-is Property to VehicleProperty ", __FUNCTION__, __LINE__);
            return  ret;
        }
    }
    VehiclePropValue temp = propValue;
    if (temp.prop == toInt(Aosp_VehicleProperty::VEHICLE_SPEED_DISPLAY_UNITS) - 1) {
        temp.prop = toInt(Aosp_VehicleProperty::VEHICLE_SPEED_DISPLAY_UNITS);
    }
    ret = OemVehicleHalCommon::set(temp);
    return ret;
}

// INT32型のVehiclePropertyを生成するメソッド
// 参考実装: /hardware/interfaces/automotive/vehicle/2.0/default/impl/vhal_v2_0/DefaultVehicleHalServer.cpp
VehiclePropValuePtr OemVehicleHalSetting::createIntPropertyValue(
        const int32_t propId,
        const int32_t value
) {
    auto propValue = getValuePool()->obtain(VehiclePropertyType::INT32);
    propValue->prop = propId;
    propValue->areaId = 0;
    propValue->timestamp = elapsedRealtimeNano();
    propValue->status = VehiclePropertyStatus::AVAILABLE;
    propValue->value.int32Values[0] = value;
    return propValue;
}


VehiclePropValuePtr OemVehicleHalSetting::createStringPropertyValue(
        const VehicleProperty1 propId,
        const std::string& value
) {
    auto propValue = getValuePool()->obtain(VehiclePropertyType::STRING);
    propValue->prop = toInt(propId);
    propValue->areaId = 0;
    propValue->timestamp = elapsedRealtimeNano();
    propValue->status = VehiclePropertyStatus::AVAILABLE;
    propValue->value.stringValue = value;
    return propValue;
}

//CID 5070209: (#1 of 1): MISRA C++-2008 Declarations (MISRA C++-2008 Rule 7-1-1)
void OemVehicleHalSetting::callbackFunc(void* const arg, const int type, const struct canfd_frame candata)
{
//     ALOGI("[%s](%d) ENTER", __func__, __LINE__);
    //CID 5681264 MISRA C++-2008 Expressions
    if ((candata.can_id == CBCM_ILLUM_STATUS_CAN_ID) || (candata.can_id == BCM_CUSTOMIZE_STATUS_02_CAN_ID)) {
        //CID 5070182:MISRA C++-2008 Expressions (MISRA C++-2008 Rule 5-2-8)
        static_cast<OemVehicleHalSetting*>(arg)->SetVehicleSignal(type, candata);
    }
}
//CID 5070237 
//CID 5070241
void OemVehicleHalSetting::SetVehicleSignal(const int type, const struct canfd_frame candata)
{
//    ALOGI("[%s](%d) ", __func__, __LINE__);
    bool isVariableLength = false;
    // Compare it with the data held last time.
    int check_data = 0;
    check_data = checkCanData(candata);
    if (DATA_NG == check_data) {
//        ALOGE("%s(%d) [ERR] Received data is Unknown data", __FUNCTION__, __LINE__);
//        ALOGE("[CanFrame INFO]  frame_id[0x%x] dlc[%d] data[%x][%x][%x][%x][%x][%x][%x][%x]",
//        candata.can_id, candata.len, candata.data[0], candata.data[1], candata.data[2], candata.data[3],
//        candata.data[4], candata.data[5], candata.data[6], candata.data[7]);
        return;
    } else if (DATA_DLC_VARIABLE_LENGTH == check_data) {
        isVariableLength = true;
    } else {
//        ALOGD("%s(%d) [OK] Received data valid [CanFrame INFO] frame_id[0x%x]", __FUNCTION__, __LINE__, candata.can_id);
    }
    //CID 5070184: (#3 of 3): MISRA C++-2008 Expressions (MISRA C++-2008 Rule 5-0-4)
    canid_t can_id = 0U;
    // CID 5070133: (#1 of 1): MISRA C++-2008 Language Independent Issues (MISRA C++-2008 Rule 0-1-6) 1. misra_cpp_2008_rule_0_1_6_violation: Value is stored in len but is not subsequently used on this path.
    uint8_t len = 0U;
    can_id = candata.can_id & CAN_ERR_MASK;
    len = candata.len;
    auto tmp = OemVehicleHalCommon::get_signal_data_map(can_id, len);
    if (tmp.empty()) {
        ALOGE("%s(%d) [ERR] can_id[0x%x], type[%d] len[%d]", __FUNCTION__, __LINE__, can_id,
              type, len);
        return;
    }

    StatusCode ret = StatusCode::OK;
    for(auto itr = tmp.begin(); itr != tmp.end(); itr++){
        struct OemVehicleCanSignalData CanSignalData;
        //CID 5070144: (#1 of 1): MISRA C++-2008 Language Independent Issues (MISRA C++-2008 Rule 0-1-7)
        (void)memset(&CanSignalData, 0x00, sizeof(struct OemVehicleCanSignalData));
        CanSignalData.signal_id = itr->signal_id;
        CanSignalData.data_start = itr->data_start;
        CanSignalData.data_end = itr->data_end;
        CanSignalData.start_bit_pos = itr->start_bit_pos;
        CanSignalData.end_bit_pos = itr->end_bit_pos;
        // In the case of variable length data,
        // when the number of times of data analysis matches the value of DLC, processing exits
        if(true == isVariableLength){
            // data analyze is skipped.
            if(true == OemVehicleHalCommon::CheckAnalizeEnd(CanSignalData, len)){
                continue;
            }
        }

        VehiclePropData PropData;
        // Acquire data of the corresponding ID from Can data.
        ret = OemVehicleHalCommon::ConvertCanFrameToVehiclePropValue(CanSignalData, candata, PropData);
        if(StatusCode::OK != ret) {
            ALOGE("%s(%d): Not Create CanData -> VehiclePropValue: canfd_frame id[0x%x]", __FUNCTION__, __LINE__, candata.can_id);
            return;
        }
        if(true == OemVehicleHalCommon::isKeyCodeSignal(PropData.prop)) {
            //Perform processing for key code notification.
            ret = SendKeyCode(PropData);
            if(StatusCode::OK != ret){
                ALOGE("%s(%d):[ERR] SendKeyCode",__FUNCTION__, __LINE__);
                continue;
            }
        }
        ret = setSettingPropertyFromVehicle(PropData);
        if (StatusCode::OK != ret) {
            ALOGE("%s(%d):[ERR] setVehiclePropValue: canfd_frame id[0x%x]", __FUNCTION__, __LINE__, candata.can_id);
            return;
        }
    }
    // It holds the notified Can information.
    ret = OemVehicleHalCommon::setCanframeData(can_id, candata);
    if(StatusCode::OK != ret){
        ALOGE("%s(%d):[ERR] setCanframeData Set can_id:0x%x",__FUNCTION__, __LINE__, can_id);
    }
    return;
}

//CID 5095035
bool OemVehicleHalSetting::checkKeySend(const VehiclePropData PropData)
{
    VehiclePropValue requestedPropValue;
    StatusCode outStatus = StatusCode::OK;
    bool ret = false;

    requestedPropValue.prop = PropData.prop;
    requestedPropValue.areaId = 0;
    //CID 5095032
    const auto value = get(requestedPropValue, &outStatus);
    if(StatusCode::OK != outStatus){
        ret = false;
    }else{
        if(value->value.stringValue == PropData.stringValue){
            // not change so not send.
            ret = false;
        }else{
            // value is change so send.
            ret = true;
        }
    }
    return ret;
}

//CID 5095034
StatusCode OemVehicleHalSetting::SendKeyCode(const VehiclePropData PropData)
{
    StatusCode ret = StatusCode::OK;

    struct OemVehicleKeyMapData mMapData;

    // Confirm whether there was a change with the value of the previous key.
    if(false == checkKeySend(PropData)){
        // SameKey value. so not send.
        return ret;
    }

    // Key information corresponding to the signal ID is acquired.
    //CID 5094994/5094987
    int value = 0;
    value = std::stoi(PropData.stringValue.c_str());
    ret = OemVehicleHalCommon::getKeyMapInfo(PropData.prop, value, mMapData);

    /* actionType KEY_DOWN_UP is EncoderKey. When Value is 0 that means NULL, this key not send. */
    if((KEY_DOWN_UP == mMapData.actionType) && (0 == value)){
        return ret;
    }

    if ((KEY_DOWN != mMapData.actionType) && (KEY_DOWN_UP != mMapData.actionType) &&
        (KEY_UP != mMapData.actionType)) {
        ALOGE("%s(%d):[ERR] actionType is unknown[%d]", __FUNCTION__, __LINE__,
              mMapData.actionType);
        ret = StatusCode::INVALID_ARG;
        return ret;
    }

    // set send param.
    int action = 0;

    // Set ActonType.
    if((KEY_DOWN == mMapData.actionType) || (KEY_DOWN_UP == mMapData.actionType)) {
        action = toInt(VehicleHwKeyInputAction::ACTION_DOWN);
    } else if(KEY_UP == mMapData.actionType) {
        action = toInt(VehicleHwKeyInputAction::ACTION_UP);
    } else {
        //Do nothing
    }
    //CID 5095009
    auto vSignalData = createVehiclePropValueVec(VehiclePropertyType::INT32_VEC,
                                              static_cast<unsigned int>(3));
    // CID 5094989
    int keycode = 0;
    // set KeyCode.
    keycode = mMapData.keycode;
    vSignalData->prop = toInt(Aosp_VehicleProperty::HW_KEY_INPUT);
    vSignalData->timestamp = elapsedRealtimeNano();
    vSignalData->value.int32Values[0] = action;
    vSignalData->value.int32Values[1] = keycode;
    vSignalData->value.int32Values[2] = toInt(VehicleDisplay::MAIN);
    // send Key Info.
    bool set_ret = false;
    set_ret = setPropertyFromVehicle(*vSignalData);

    if(true != set_ret){
        ALOGE("%s(%d):[ERR] VehiclePropValue Set propID:0x%x",__FUNCTION__, __LINE__, PropData.prop);
        return  StatusCode::INTERNAL_ERROR;
    }
    // If the action type is DownUp, send KeyUp immediately after sending keyDown.
    if(KEY_DOWN_UP == mMapData.actionType){
        vSignalData->timestamp = elapsedRealtimeNano();
        vSignalData->value.int32Values[0] = toInt(VehicleHwKeyInputAction::ACTION_UP);

        set_ret = setPropertyFromVehicle(*vSignalData);

        if(true != set_ret){
            ALOGE("%s(%d):[ERR] VehiclePropValue Set propID:0x%x",__FUNCTION__, __LINE__, PropData.prop);
            ret = StatusCode::INTERNAL_ERROR;
        }
    }
    return ret;
}
//CID 5070232
int OemVehicleHalSetting::checkCanData(const struct canfd_frame candata)
{
    int check_data = DATA_NG;
    int get_data = DATA_NG;
    //CID 5070214: (#1 of 1): MISRA C++-2008 Declarations (MISRA C++-2008 Rule 7-1-1)
    const uint32_t frame_id = candata.can_id & CAN_ERR_MASK;
    //CID 5070242
    const uint8_t data_dlc = candata.len;
    struct canfd_frame tempdata;
    //CID 5070143: (#1 of 1): MISRA C++-2008 Language Independent Issues (MISRA C++-2008 Rule 0-1-7) 1. misra_cpp_2008_rule_0_1_7_violation: The return value of function memset(&tempdata, 0, 72UL) is not used.
    (void) memset(&tempdata, 0x00, sizeof(canfd_frame));

    get_data = OemVehicleHalCommon::getCanframeData(frame_id, data_dlc, tempdata);
    if (DATA_NG == get_data) {
        check_data = DATA_NG;
    } else if (DATA_DLC_ZERO == get_data) {
        check_data = DATA_DLC_ZERO;
    } else {
        if (0 == memcmp(&candata,&tempdata, sizeof(canfd_frame))) {
            check_data = DATA_SAME;
        } else {
            if (DATA_DLC_VARIABLE_LENGTH == get_data) {
                check_data = DATA_DLC_VARIABLE_LENGTH;
            } else {
                check_data = DATA_OK;
            }
        }
    }
    return check_data;
}

}  // namespace setting
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor