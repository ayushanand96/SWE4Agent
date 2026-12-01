/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#define LOG_TAG "OemVehicleHalCan"
#include <android/log.h>
#include <android-base/macros.h>

#include <log/log.h>
#include "OemVehicleHalCAN.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace can {

// constractor.
OemVehicleHalCAN::OemVehicleHalCAN(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
    : OemVehicleHalCommon(propStore, VehicleHal),
      mPropStore(propStore)
{
    initStaticConfig();
}

OemVehicleHalCAN::~OemVehicleHalCAN()
{
    return;
}

void OemVehicleHalCAN::onCreate()
{
    for(auto& it : kVehiclePropertiesCan){
        VehiclePropConfig cfg = it.config;
        int32_t numAreas = static_cast<int32_t>(cfg.areaConfigs.size());

        //  A global property will have supportedAreas = 0
        if(isGlobalProp(cfg.prop)){
            numAreas = 1;
        }

        for (int i = 0; i < numAreas; i++) {
            int32_t curArea;

            if (isGlobalProp(cfg.prop)) {
                curArea = 0;
            } else {
                curArea = cfg.areaConfigs[i].areaId;
            }

            // Create a separate instance for each individual zone
            VehiclePropValue prop = {
                .prop = cfg.prop,
                .areaId = curArea,
            };

            if (it.initialAreaValues.size() > 0U) {
                const auto valueForAreaIt = it.initialAreaValues.find(curArea);
                if (valueForAreaIt != it.initialAreaValues.end()) {
                    prop.value = valueForAreaIt->second;
                } else {
                    ALOGW("%s failed to get default value for prop 0x%x area 0x%x",
                            __func__, cfg.prop, curArea);
                }
            } else {
                if (it.initialValue == RawPropValues{}) {
                    // Skip empty initial values.
                    continue;
                }
                prop.value = it.initialValue;
            }
            const auto result = mPropStore->writeValue(getValuePool()->obtain(prop), false, VehiclePropertyStore::EventMode::NEVER);
            if (!result.ok()) {
                ALOGE("failed to write default config value, error: %s, status: %d",
                    getErrorMsg(result).c_str(), getIntErrorCode(result));
            }
        }
    }
    /* callback */
    OemVehicleHalCommon::registerCallback(&OemVehicleHalCAN::callbackFunc,this);
}

void OemVehicleHalCAN::callbackFunc(void* const arg, const int type, const struct canfd_frame candata)
{
    ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHalCAN::callbackFunc");
    reinterpret_cast<OemVehicleHalCAN*>(arg)->SetVehicleSignal(type, candata);
}

void OemVehicleHalCAN::initStaticConfig()
{
    for(auto& cfg : kVehiclePropertiesCan){
        const VehiclePropertyStore::TokenFunction tokenFunction = nullptr;
        mPropStore->registerProperty(cfg.config, tokenFunction);
    }
}

bool OemVehicleHalCAN::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    const auto result = mPropStore->writeValue(getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER);
    if(result.ok()){
        doHalEvent(propValue);
        return true;
    }else{
        return false;
    }
}
VehiclePropValuePtr OemVehicleHalCAN::get(const VehiclePropValue& requestedPropValue, StatusCode* const outStatus)
{
    VehiclePropValuePtr v = nullptr;

    auto internalPropValue = mPropStore->readValue(requestedPropValue);
    if(internalPropValue.ok()){
        v = std::move(internalPropValue.value());
    }

    *outStatus = v != nullptr ? StatusCode::OK : StatusCode::INVALID_ARG;

    return v;
}
StatusCode OemVehicleHalCAN::set(const VehiclePropValue& propValue)
{
    StatusCode ret = StatusCode::OK;
    ret = OemVehicleHalCommon::set(propValue);
    return ret;
}

StatusCode OemVehicleHalCAN::setValues(const std::vector<VehiclePropValue> propValue)
{
    StatusCode ret = StatusCode::OK;
    ret = OemVehicleHalCommon::setValues(propValue);
    return ret;
}

std::vector<VehiclePropConfig> OemVehicleHalCAN::listProperties() const
{
    return mPropStore->getAllConfigs();
}

std::vector<VehiclePropValue> OemVehicleHalCAN::getValues(
                            const std::vector<VehiclePropValue> requestedPropValue,
                            StatusCode* const outStatus)
{
    std::vector <VehiclePropValue> PropValue;
    for(auto itr = requestedPropValue.begin(); itr != requestedPropValue.end(); itr++){
        StatusCode status;
        const auto value = get(*itr, &status);
        if(StatusCode::OK != status){
            *outStatus = StatusCode::INVALID_ARG;
            return PropValue;
        }
        PropValue.push_back(*value);
    }
    *outStatus = StatusCode::OK;

    return PropValue;
}

void OemVehicleHalCAN::SetVehicleSignal(const int type, const struct canfd_frame candata)
{
    ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHalCAN::SetVehicleSignal");
    canid_t can_id = 0U;
    uint8_t len = 0U;
    can_id = candata.can_id & CAN_ERR_MASK;
    len = candata.len;
    bool isVariableLength = false;
    // Compare it with the data held last time.
    int check_data = 0;
    check_data = checkCanData(candata);
    if(DATA_NG == check_data){
        ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHalCAN::SetVehicleSignal");
        ALOGE("SYSCMM::USRCMM -> VHAL : %s(%d) [ERR] Received data is Unknown data frame_id[0x%x] dlc[%d] data[%x][%x][%x][%x][%x][%x][%x][%x]",
            __FUNCTION__, __LINE__, candata.can_id, candata.len,
            candata.data[0], candata.data[1], candata.data[2], candata.data[3],
            candata.data[4], candata.data[5], candata.data[6], candata.data[7]);
        return;
    }else if(DATA_DLC_VARIABLE_LENGTH == check_data){
        isVariableLength = true;
    }else{
        /* nothing to do */
        ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHalCAN::SetVehicleSignal : nothing to do...");
    }
    auto tmp = OemVehicleHalCommon::get_signal_data_map(can_id, len);

    if(tmp.size() == 0U){
        ALOGE("%s(%d) [ERR] can_id[0x%x], type[%d] len[%d]", __FUNCTION__, __LINE__, can_id, type, len);
        return;
    }

    StatusCode ret = StatusCode::OK;
    const FrameEventScope frameEvents(*this);
    for(auto itr = tmp.begin(); itr != tmp.end(); itr++){
        if(0U != itr->skip){
            continue;   // another component decodes and publishes this field
        }
        struct OemVehicleCanSignalData CanSignalData;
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

        OemVehicleDataParser::VehiclePropData PropData;
        // Acquire data of the corresponding ID from Can data.
        ret = OemVehicleHalCommon::ConvertCanFrameToVehiclePropValue(CanSignalData, candata, PropData);
        // A signal that cannot be decoded is skipped; the frame's other
        // signals are still published and the frame is still held.
        if(StatusCode::OK != ret){
            ALOGE("Not Create CanData -> VehiclePropValue: canfd_frame id[0x%x] signal[0x%x]",
                  candata.can_id, CanSignalData.signal_id);
            continue;
        }
        if(true == OemVehicleHalCommon::isKeyCodeSignal(PropData.prop)){
            //Perform processing for key code notification.
            ret = SendKeyCode(PropData);
            if(StatusCode::OK != ret){
                ALOGE("%s(%d):[ERR] SendKeyCode",__FUNCTION__, __LINE__);
                continue;
            }
        }
        VehiclePropertyType data_type;
        data_type = getPropType(PropData.prop);
        // create strage area.
        const auto vSignalData = createVehiclePropValue(data_type);
        // set PropID
        vSignalData->prop = PropData.prop;
        vSignalData->timestamp = elapsedRealtimeNano();
        // Set PropValue.
        ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHalCAN::SetVehicleSignal CAN data parsed to prop: %d", (int)PropData.prop);
        ret = OemVehicleHalCommon::setVehiclePropValue(data_type, PropData, vSignalData.get());
        if(StatusCode::OK != ret){
            ALOGE("[ERR] setVehiclePropValue: canfd_frame id[0x%x] signal[0x%x]",
                  candata.can_id, PropData.prop);
            continue;
        }

        check_data = checkPropValue(*vSignalData);
        if(DATA_NG == check_data){
            // check next data.
            continue;
        }
        bool set_ret = false;

        // STRING values are this module's own signals and are written
        // here. Any other type goes to the owning component, which for a
        // Honda property applies its value table and error actions and
        // places a vector element; OemVehicleHalBase owns whatever no one
        // else claims, so the value is never lost.
        const bool routed = (VehiclePropertyType::STRING != data_type)
                            && static_cast<bool>(mRouteToOwner);
        ALOGV("SYSCMM::USRCMM -> VHAL : OemVehicleHalCAN::SetVehicleSignal property has been set from vehicle. Calling setPropertyFromVehicle()");
        set_ret = routed ? mRouteToOwner(*vSignalData)
                         : setPropertyFromVehicle(*vSignalData);
        if(true != set_ret){
            ALOGE("%s(%d):[ERR] VehiclePropValue Set propID:0x%x",__FUNCTION__, __LINE__, PropData.prop);
            continue;
        }
    }
    // It holds the notified Can information.
    ret = OemVehicleHalCommon::setCanframeData(can_id, candata);
    if(StatusCode::OK != ret){
        ALOGE("%s(%d):[ERR] setCanframeData Set can_id:0x%x",__FUNCTION__, __LINE__, can_id);
    }

    return;
}

int OemVehicleHalCAN::checkCanData(const struct canfd_frame candata)
{
    int check_data = DATA_NG;
    int get_data = DATA_NG;
    const uint32_t frame_id = candata.can_id & CAN_ERR_MASK;
    const uint8_t data_dlc = candata.len;
    struct canfd_frame tempdata;
    (void)memset(&tempdata, 0x00, sizeof(canfd_frame));

    get_data = OemVehicleHalCommon::getCanframeData(frame_id, data_dlc, tempdata);
    if(DATA_NG == get_data){
        check_data = DATA_NG;
    }else if(DATA_DLC_ZERO == get_data){
        check_data = DATA_DLC_ZERO;
    }else{
        if(0 == memcmp(&candata,&tempdata, sizeof(canfd_frame))){
            check_data = DATA_SAME;
        }else{
            if(DATA_DLC_VARIABLE_LENGTH == get_data){
                check_data = DATA_DLC_VARIABLE_LENGTH;
            }else{
                check_data = DATA_OK;
            }
        }
    }
    return check_data;
}

int OemVehicleHalCAN::checkPropValue(const VehiclePropValue& PropValue)
{
    int check_data =  0;//DATA_NG;
    VehiclePropertyType data_type;
    auto value = mPropStore->readValuesForProperty(PropValue.prop);

    // Only a STRING value is compared with the stored one here. Any other
    // type goes on: its owner decides what a repeat or a change means,
    // and a signal decoded under an id with no config of its own (one
    // element of a property's vector) has nothing stored to compare.
    if((!value.ok()) || (0U == value.value().size()) ||
       (VehiclePropertyType::STRING != getPropType(PropValue.prop))) {
        check_data = DATA_OK;
    }else{
        data_type = getPropType(PropValue.prop);
        for(auto itr = value.value().begin(); itr != value.value().end(); itr++){
            switch(data_type){
                case VehiclePropertyType::INT32:
                case VehiclePropertyType::INT64:
                case VehiclePropertyType::FLOAT:
                case VehiclePropertyType::BYTES:
                {
                    break;
                }
                case VehiclePropertyType::STRING:
                {
                    const std::string target = (itr->get()->value).stringValue;
                    const std::string param = PropValue.value.stringValue;
                    if(target.size() == param.size()){
                        if(target.find(param.c_str()) != std::string::npos){
                            check_data = DATA_SAME;
                        }else{
                            check_data = DATA_OK;
                        }
                    }else{
                            check_data = DATA_OK;
                    }
                    break;
                }
                default:
                {
                    check_data = DATA_NG;
                    break;
                }
            }
        }
    }
    return check_data;
}

StatusCode OemVehicleHalCAN::SendKeyCode(const OemVehicleDataParser::VehiclePropData PropData)
{
    StatusCode ret = StatusCode::OK;
    int value = 0;
    struct OemVehicleKeyMapData mMapData;

    // Confirm whether there was a change with the value of the previous key.
    if(false == checkKeySend(PropData)){
        // SameKey value. so not send.
        return ret;
    }

    // Key information corresponding to the signal ID is acquired.
    value = stoi(PropData.stringValue.c_str());
    ret = OemVehicleHalCommon::getKeyMapInfo(PropData.prop, value, mMapData);

    /* actionType KEY_DOWN_UP is EncoderKey. When Value is 0 that means NULL, this key not send. */
    if((KEY_DOWN_UP == mMapData.actionType) && (0 == value)){
        return ret;
    }
    // set send param.
    int action = 0;
    // Set ActonType.
    if((KEY_DOWN == mMapData.actionType) || (KEY_DOWN_UP == mMapData.actionType)){
        action = toInt(VehicleHwKeyInputAction::ACTION_DOWN);
    }else if(KEY_UP == mMapData.actionType){
        action = toInt(VehicleHwKeyInputAction::ACTION_UP);
    }else{
        ALOGE("%s(%d):[ERR] actionType is unknown[%d]",__FUNCTION__, __LINE__,mMapData.actionType);
        return StatusCode::INVALID_ARG;
    }
    // Set Send KeyInfo.
    const auto vSignalData = createVehiclePropValue(VehiclePropertyType::INT32_VEC);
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

bool OemVehicleHalCAN::checkKeySend(const OemVehicleDataParser::VehiclePropData PropData)
{
    VehiclePropValue requestedPropValue;
    StatusCode outStatus = StatusCode::OK;
    bool ret = false;

    requestedPropValue.prop = PropData.prop;
    requestedPropValue.areaId = 0;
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

}  // can
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

