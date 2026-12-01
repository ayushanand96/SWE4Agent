/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#define LOG_TAG "OemVehicleCarDataParser"

#include "OemVehicleHalCar.h"
#include "OemVehicleHalCarDataParser.h"
#include "OemVehicleHalCarInfoDefine.h"
//#include "../../../../../../../../vendor/panasonic/libs/canlib/inc/canlib.h"
#include <logger.h>
#include "OemPropertyUtils.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {

namespace impl {
namespace Car {

int32_t g_speed_direction = 0;
std::vector<uint64_t> g_WheelTick = {0U,0U,0U,0U,0U};

OemVehicleCarDataParser::OemVehicleCarDataParser()
{
    const MuxGuard g(mLock);
    bool ret = false;

    mXMLParser = new OemVehicleCarXMLParser();

    ret = xmlOpenRead(CAR_XML);
    if(false == ret){
        delete mXMLParser;
        mXMLParser = NULL;
        ACLOGE("%s(%d):[ERR] Failed to read XML FILE (CAR_XML)", __FUNCTION__, __LINE__);
        return;
    }else{
        // set FrameData_map and CanData_map.
        FrameData_map = mXMLParser->getCanFrameConfig();
        CanData_map =  mXMLParser->getCanDataMap();
        const auto park_break_on = CanData_map.equal_range(HMI_Request_BRAKE_FRAMEID);
        for (auto itr = park_break_on.first; itr != park_break_on.second; itr++) {
            itr->second.data[12] = 0x0CU;
        }
        const auto door_lock = CanData_map.equal_range(DOOR_P_MESSAGE_FRAMEID);
        for (auto itr = door_lock.first; itr != door_lock.second; itr++) {
            itr->second.data[0] = 0x10U;
        }
    }

    delete mXMLParser;
    mXMLParser = NULL;
    return;
}

OemVehicleCarDataParser::~OemVehicleCarDataParser()
{
    const MuxGuard g(mLock);
    for(auto FrameData  = FrameData_map.begin(); FrameData != FrameData_map.end(); FrameData++){
        auto tmpData = FrameData->second;
        if(false == tmpData.getSignalData().empty()){
            tmpData.clearSignalData();
        }
    }
    if(false == FrameData_map.empty()){
        FrameData_map.clear();
    }
    if(false == CanData_map.empty()){
        CanData_map.clear();
    }

    return;
}

//whan
StatusCode OemVehicleCarDataParser::CarConvertVehiclePropValueToCanFrame(VehiclePropValue &propValue,
                                                                      canfd_frame &candata)
{
    struct CarFrameData {
        uint32_t frame_id;
        uint8_t data_dlc;
        uint8_t data_start;
        uint8_t start_bit_pos;
        uint8_t data_end;
        uint8_t end_bit_pos;
        int32_t datavalue;
        int32_t data_areaId;
    };

    std::vector<CarFrameData> frame_data_pairs;
    if (propValue.prop == toInt(Aosp_VehicleProperty::DOOR_LOCK)) {
        (void)frame_data_pairs.emplace_back(CarFrameData{DOOR_D_MESSAGE_FRAMEID, 8U, 0U, 5U, 0U, 4U, propValue.value.int32Values[0], DOOR_1_LEFT});
        (void)frame_data_pairs.emplace_back(CarFrameData{DOOR_P_MESSAGE_FRAMEID, 8U, 0U, 3U, 0U, 3U, propValue.value.int32Values[0], DOOR_1_RIGHT});
        //ACLOGD("We get DOOR_LOCK data in frame_data_pairs");
    } else if (propValue.prop == toInt(Aosp_VehicleProperty::DOOR_POS)) {
        (void)frame_data_pairs.emplace_back(CarFrameData{DOOR_D_MESSAGE_FRAMEID, 8U, 0U, 0U, 0U, 0U, propValue.value.int32Values[0], DOOR_1_LEFT});
        (void)frame_data_pairs.emplace_back(CarFrameData{DOOR_P_MESSAGE_FRAMEID, 8U, 0U, 0U, 0U, 0U, propValue.value.int32Values[0], DOOR_1_RIGHT});
        (void)frame_data_pairs.emplace_back(CarFrameData{RBCM_INFORMATION2_FRAMEID, 8U, 2U, 7U, 2U, 7U, propValue.value.int32Values[0], DOOR_2_LEFT});
        (void)frame_data_pairs.emplace_back(CarFrameData{CBCM_MESSAGE_FRAMEID, 32U, 4U, 7U, 4U, 7U, propValue.value.int32Values[0], DOOR_2_RIGHT});
        (void)frame_data_pairs.emplace_back(CarFrameData{RBCM_INFORMATION2_FRAMEID, 8U, 0U, 4U, 0U, 4U, propValue.value.int32Values[0], DOOR_REAR});
        (void)frame_data_pairs.emplace_back(CarFrameData{GATEWAY_INFORMATION1_FRAMEID, 32U, 3U, 3U, 3U, 3U, propValue.value.int32Values[0], DOOR_HOOD});
        //ACLOGD("We get DOOR_POS data in frame_data_pairs");
    } else {
        //do nothing
    }

    for (const auto& frame_data : frame_data_pairs) {
        if((int)frame_data.data_areaId != (int)propValue.areaId){
            continue;
        }
        //ACLOGD("We get data in data_areaId %d",(int)propValue.areaId);
        const uint32_t frame_id = frame_data.frame_id;
        const uint8_t data_dlc = frame_data.data_dlc;
        const uint8_t data_start = frame_data.data_start;
        const uint8_t start_bit_pos = frame_data.start_bit_pos;
        const uint8_t data_end = frame_data.data_end;
        const uint8_t end_bit_pos = frame_data.end_bit_pos;
        uint32_t get_start_pos = 0U;
        uint32_t get_end_pos = 0U;
        uint32_t width = 0U;
        // status = getDataAnalyzeInfo(data_config, &get_start_pos, &get_end_pos, &width);
        get_start_pos = (CAR_DATA_MAX_BIT_NUM - ((static_cast<uint32_t>(data_start) * 8U) + (CAR_SIGNAL_TOP_POSITION - static_cast<uint32_t>(start_bit_pos)))) - 1U;
        get_end_pos = (CAR_DATA_MAX_BIT_NUM - ((static_cast<uint32_t>(data_end) * 8U) + (CAR_SIGNAL_TOP_POSITION - static_cast<uint32_t>(end_bit_pos)))) - 1U;
        width = get_start_pos - get_end_pos + 1U;
        //ACLOGD("We are getting frameData");
        int get_data = DATA_NG;
        get_data = getCanframeData(frame_id, data_dlc, candata);
        if(DATA_NG == get_data){
            ACLOGE("%s(%d):[ERR]Failed to get CanframeData", __FUNCTION__, __LINE__);
            return StatusCode::INVALID_ARG;
        }else if(DATA_DLC_ZERO == get_data){
            return StatusCode::OK;
        }else{
            uint32_t set_start_pos = 0U;
            set_start_pos = (CAR_DATA_MAX_BIT_NUM - ((static_cast<uint32_t>(data_end) * 8U) + static_cast<uint32_t>(start_bit_pos))) - 1U;
            // Mask value creation.
            string ret_val = "0";
            //ret_val = make_flipbit_mask(data_config);
            bitset<CAR_DATA_MAX_BIT_NUM> bit;
            (void)bit.set();
            for(uint32_t i = 0U; i < width; i ++){
                (void)bit.reset(static_cast<uint64_t>(set_start_pos) + static_cast<uint64_t>(i));
            }
            ret_val = bit.to_string();

            uint64_t temp_data = 0U;
            bitset<CAR_DATA_MAX_BIT_NUM> make_data_Bit;

            for(uint64_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
                temp_data = static_cast<uint64_t>(candata.data[(CAR_DATA_MAX_DATA_NUM - 1U) - i]);
                const bitset<CAR_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data);
                make_data_Bit |= (temp_data_Bit << (8U * i));
            }

            const bitset<CAR_DATA_MAX_BIT_NUM> ret_val_Bit(ret_val);

            // Drop the bit at the setting target position.
            make_data_Bit &= ret_val_Bit;

            // Sift the value to be set to the corresponding bit position.
            //ACLOGD("Maskvalue: %s",(ret_val_Bit.to_string()).c_str());
            const uint64_t Value = static_cast<uint64_t>(frame_data.datavalue);
            bitset<CAR_DATA_MAX_BIT_NUM> ul_value_Bit(Value);
            // ul_value_Bit = (ul_value_Bit << get_end_pos);
            ul_value_Bit = (ul_value_Bit << static_cast<uint64_t>(set_start_pos));
            //ACLOGD("ul_value_Bit: %s",(ul_value_Bit.to_string()).c_str());
            // Set the manipulated value.
            make_data_Bit |= ul_value_Bit;
            uint8_t can_temp[CAR_DATA_MAX_DATA_NUM];
            (void)memcpy(&can_temp[0], &make_data_Bit, CAR_DATA_MAX_DATA_NUM);

            // put conversion data.
            for(uint32_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
                candata.data[i] = can_temp[(CAR_DATA_MAX_DATA_NUM - 1U) - i];
            }
            return StatusCode::OK;
        }
    }
        return StatusCode::INVALID_ARG;
}
StatusCode OemVehicleCarDataParser::ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue,
                                                                      struct canfd_frame &candata)
{
    StatusCode status = StatusCode::INVALID_ARG;
    uint32_t frame_id = 0U;
    uint8_t data_dlc = 0U;

    status = getCanFrameID(propValue.prop, frame_id, data_dlc);
    if(StatusCode::OK != status){
        ACLOGE("%s(%d):[ERR]Failed to get CanFrameID ", __FUNCTION__, __LINE__);
        return status;
    }

    int get_data = DATA_NG;
    get_data = getCanframeData(frame_id,data_dlc, candata);
    if(DATA_NG == get_data){
        ACLOGE("%s(%d):[ERR]Failed to get CanframeData", __FUNCTION__, __LINE__);
        return StatusCode::INVALID_ARG;

    }else if(DATA_DLC_ZERO == get_data){
        return StatusCode::OK;
    }else{

        VehiclePropertyType data_type;
        data_type = getPropType(propValue.prop);

        //whan
        std::vector<uint64_t> values;
        status = getPropData(data_type,propValue,values);
        if(StatusCode::OK != status){
            ACLOGE("%s(%d):[ERR]Failed to get getPropData ", __FUNCTION__, __LINE__);
            return status;
        }

        OemVehicleCarSignalData data_config;
        status = get_signal_data_config(frame_id, static_cast<uint32_t>(propValue.prop), &data_config);
        if(StatusCode::OK != status){
            ACLOGE("%s(%d):[ERR]Failed to get_signal_data_config", __FUNCTION__, __LINE__);
             return status;
        }

        string ret_val = "0";
        ret_val = make_flipbit_mask(data_config);
        uint32_t get_start_pos = 0U;
        uint32_t get_end_pos = 0U;
        uint32_t width = 0U;
        bitset<CAR_DATA_MAX_BIT_NUM> make_data_Bit;

        status = getDataAnalyzeInfo(data_config, &get_start_pos, &get_end_pos, &width);
        if(StatusCode::OK != status){
            ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
            return status;
        }

        uint32_t set_start_pos = 0U;
        status = getcandatastartaddr(data_config, &set_start_pos);
        if(StatusCode::OK != status){
            ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
            return status;
        }
        uint64_t temp_data = 0U;
        for(uint64_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
            temp_data = static_cast<uint64_t>(candata.data[(CAR_DATA_MAX_DATA_NUM - 1U) - i]);
            const bitset<CAR_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data);
            make_data_Bit |= (temp_data_Bit << (8U * i));
        }

        const bitset<CAR_DATA_MAX_BIT_NUM> ret_val_Bit(ret_val);

        // Drop the bit at the setting target position.
        //ACLOGD("make_data_Bit: %s",(make_data_Bit.to_string()).c_str());
        //ACLOGD("ret_val_Bit: %s",(ret_val_Bit.to_string()).c_str());
        make_data_Bit &= ret_val_Bit;
        //ACLOGD("after Maskvalue: %s",(make_data_Bit.to_string()).c_str());
        const uint64_t Value = values[0];
        //ACLOGD("Value: %d",(int)Value);
        // Sift the value to be set to the corresponding bit position.
        bitset<CAR_DATA_MAX_BIT_NUM> ul_value_Bit(Value);
        //ACLOGD("before ul_value_Bit: %s",(ul_value_Bit.to_string()).c_str());
        ul_value_Bit = (ul_value_Bit << static_cast<uint64_t>(set_start_pos));
        //ACLOGD("after ul_value_Bit: %s",(ul_value_Bit.to_string()).c_str());
        // Set the manipulated value.
        make_data_Bit |= ul_value_Bit;
        //ACLOGD("after make_data_Bit |= ul_value_Bit: %s",(make_data_Bit.to_string()).c_str());
        uint8_t can_temp[CAR_DATA_MAX_DATA_NUM];
        (void)memcpy(&can_temp[0], &make_data_Bit, CAR_DATA_MAX_DATA_NUM);

        for(uint32_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
            candata.data[i] = can_temp[(CAR_DATA_MAX_DATA_NUM - 1U) - i];
        }
    }
    return StatusCode::OK;
}

StatusCode OemVehicleCarDataParser::ConvertCanFrameToVehiclePropValue(const struct OemVehicleCarSignalData CanSignalData,
                                                              const struct canfd_frame candata, struct VehiclePropData &PropData,int32_t* const area_id)
{
    StatusCode ret = StatusCode::OK;
    uint64_t temp_data = 0U;
    uint32_t get_start_pos = 0U;
    uint32_t get_end_pos = 0U;
    uint32_t get_width = 0U;
    bitset<CAR_DATA_MAX_BIT_NUM> make_data_Bit;

    for(uint64_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
        temp_data = static_cast<uint64_t>(candata.data[(CAR_DATA_MAX_DATA_NUM - 1U) - i]);
        const bitset<CAR_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data);
        make_data_Bit |= (temp_data_Bit << (8U * i));
    }

    string s_test_prop_value = "0";
    string s_mask_value = "0";
    s_mask_value = make_bit_mask(CanSignalData);

    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &get_width);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return ret;
    }
    uint32_t set_addr = 0U;
    ret = getcandatastartaddr(CanSignalData, &set_addr);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getcandatastartaddr",__FUNCTION__, __LINE__);
        return ret;
    }

    const bitset<CAR_DATA_MAX_BIT_NUM> mask_value_Bit(s_mask_value);
    s_test_prop_value = ((make_data_Bit & mask_value_Bit)).to_string();

    //ACLOGD("after temp_data: %s",(make_data_Bit.to_string()).c_str());
    //ACLOGD("after Maskvalue: %s",(mask_value_Bit.to_string()).c_str());
    //ACLOGD("test_prop: %s",s_test_prop_value.c_str());
    //ACLOGD("propvalue: %s",s_prop_value.c_str());
    const uint32_t canframe_id = candata.can_id & CAN_ERR_MASK;

    if((canframe_id == WHEELSPEED_FRAMEID) || (canframe_id == DOOR_D_MESSAGE_FRAMEID) || (canframe_id == DOOR_P_MESSAGE_FRAMEID) || (canframe_id == RBCM_INFORMATION2_FRAMEID) ||
            (canframe_id == CBCM_MESSAGE_FRAMEID) || (canframe_id == GATEWAY_INFORMATION1_FRAMEID) || (canframe_id == CBCM_ILLUMSTATUS_FRAMEID) ||
            (canframe_id == WHEELDATA_2_MAC_FRAMEID) || (canframe_id == HMI_Request_BRAKE_FRAMEID) || (canframe_id == BCM_CUSTOMIZE_STATUS_02_FRAMEID))
    {
        ret = getCarData(canframe_id,CanSignalData.signal_id,PropData,s_test_prop_value,area_id);
        if(StatusCode::OK != ret){
            ACLOGE("%s(%d)[ERR] getCarData",__FUNCTION__, __LINE__);
        }
    }
    else{
        PropData.setProp(CanSignalData.signal_id);

        VehiclePropertyType data_type;
        data_type = getPropType(PropData.getProp());
        const uint64_t prop_value = ((make_data_Bit & mask_value_Bit) >> static_cast<uint64_t>(set_addr)).to_ullong();
        ret = setPropValue(data_type, prop_value, PropData);

        if(StatusCode::OK != ret){
            ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
        }
    }
    return ret;

}

bool OemVehicleCarDataParser::isCanFrameID(const int32_t prop)
{
    bool ret = false;
    for(auto itr = FrameData_map.begin(); itr != FrameData_map.end(); itr++){
        const auto tmpData = itr->second;
        const auto SignalData = tmpData.getSignalData().find(prop);
        if(SignalData !=  tmpData.getSignalData().end()){
            ret = true;
            break;
        }
    }
    return ret;
}

StatusCode OemVehicleCarDataParser::getCanFrameID(const int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    for(auto itr = FrameData_map.begin(); itr != FrameData_map.end(); itr++){
        const auto tmpData = itr->second;
        const auto SignalData = tmpData.getSignalData().find(prop);
        if(SignalData !=  tmpData.getSignalData().end()){
            frame_id = itr->first;
            frame_dlc = itr->second.getDataLen();
            ret = StatusCode::OK;
            break;
        }
    }
    return ret;
}

std::vector< OemVehicleCarSignalData> OemVehicleCarDataParser::get_signal_data_map(const uint32_t frame_id, const uint8_t len)
{
    std::vector<OemVehicleCarSignalData> value;
    const size_t data_count = FrameData_map.count(frame_id);

    if(1U == data_count){
        const auto temp_frame = FrameData_map.find(frame_id);
        for(auto data = temp_frame->second.getSignalData().begin(); data != temp_frame->second.getSignalData().end(); data++){
            struct OemVehicleCarSignalData sig_data;
            (void)memset(&sig_data, 0x00, sizeof(struct OemVehicleCarSignalData));
            sig_data.signal_id = data->second.signal_id;
            sig_data.data_start = data->second.data_start;
            sig_data.data_end = data->second.data_end;
            sig_data.start_bit_pos = data->second.start_bit_pos;
            sig_data.end_bit_pos = data->second.end_bit_pos;
            value.push_back(sig_data);
        }
    }else{
        uint8_t target_dlc = static_cast<uint8_t>(VARIABLE_LENGTH_DLC);
        const auto data_range = FrameData_map.equal_range(frame_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            const auto target = *itr;
            if(target.second.getDataLen() == len){
                target_dlc = target.second.getDataLen();
                break;
            }
        }
        if((len == target_dlc) || (static_cast<uint8_t>(VARIABLE_LENGTH_DLC) == target_dlc)){
            for(auto itr = data_range.first; itr != data_range.second; itr++){
                const auto target = *itr;
                if(target.second.getDataLen() == target_dlc){
                    for(auto data = target.second.getSignalData().begin(); data != target.second.getSignalData().end(); data++){
                        struct OemVehicleCarSignalData sig_data;
                        (void)memset(&sig_data, 0x00, sizeof(struct OemVehicleCarSignalData));
                        sig_data.signal_id = data->second.signal_id;
                        sig_data.data_start = data->second.data_start;
                        sig_data.data_end = data->second.data_end;
                        sig_data.start_bit_pos = data->second.start_bit_pos;
                        sig_data.end_bit_pos = data->second.end_bit_pos;
                        value.push_back(sig_data);
                    }
                    break;
                }
            }
        }
   }
   return value;
}

StatusCode OemVehicleCarDataParser::get_signal_data_config(const uint32_t frame_id, const uint32_t prop, OemVehicleCarSignalData* const data_config)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    const auto data_range = FrameData_map.equal_range(frame_id);

    for(auto itr = data_range.first; itr != data_range.second; itr++){
        auto& signal_data = itr->second.getSignalData();
        const auto data = signal_data.find(static_cast<int32_t>(prop));
        if(data != itr->second.getSignalData().end()){
            data_config->signal_id = data->second.signal_id;
            data_config->data_start = data->second.data_start;
            data_config->data_end = data->second.data_end;
            data_config->start_bit_pos = data->second.start_bit_pos;
            data_config->end_bit_pos = data->second.end_bit_pos;
            ret = StatusCode::OK;
            break;
        }
    }
    return ret;
}

StatusCode OemVehicleCarDataParser::setCanframeData(const uint32_t frame_id, const struct canfd_frame candata)
{
    const MuxGuard g(mLock);
    StatusCode ret = StatusCode::INTERNAL_ERROR;
    const size_t data_count = CanData_map.count(frame_id);

    if(1U == data_count){
        const auto temp_frame = CanData_map.find(frame_id);
        for(uint32_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
            temp_frame->second.data[i] = candata.data[i];
        }
        ret = StatusCode::OK;
    }else{
        uint8_t target_dlc = static_cast<uint8_t>(VARIABLE_LENGTH_DLC);
        const auto data_range = CanData_map.equal_range(frame_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            if(itr->second.len == candata.len){
                target_dlc = itr->second.len;
                break;
            }
        }
        if((candata.len == target_dlc) || (static_cast<uint8_t>(VARIABLE_LENGTH_DLC) == target_dlc)){
            for(auto itr = data_range.first; itr != data_range.second; itr++){
                if(itr->second.len ==target_dlc){
                    for(uint32_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
                        itr->second.data[i] = candata.data[i];
                    }
                    ret = StatusCode::OK;
                    break;
                }
            }
        }
    }
    return ret;
}

int OemVehicleCarDataParser::getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata)
{
    const MuxGuard g(mLock);
    int ret = DATA_NG;
    const size_t data_count = CanData_map.count(frame_id);

    if(1U == data_count){
        const auto temp_frame = CanData_map.find(frame_id);
        candata.can_id = temp_frame->second.can_id;
        candata.len = temp_frame->second.len;
        for(uint32_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
            candata.data[i] = temp_frame->second.data[i];
        }
        if(0U == temp_frame->second.len){
            ret = DATA_DLC_ZERO;
        }else if(static_cast<uint8_t>(VARIABLE_LENGTH_DLC) == temp_frame->second.len){
                ret = DATA_DLC_VARIABLE_LENGTH;
        }else{
            ret = DATA_OK;
        }
    }else{
        uint8_t target_dlc = static_cast<uint8_t>(VARIABLE_LENGTH_DLC);
        const auto data_range = CanData_map.equal_range(frame_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            if(itr->second.len == data_dlc){
                target_dlc = itr->second.len;
                ret = DATA_OK;
                break;
            }else{
                ret = DATA_DLC_VARIABLE_LENGTH;
            }
        }
        if((data_dlc == target_dlc) || (static_cast<uint8_t>(VARIABLE_LENGTH_DLC) == target_dlc)){
            for(auto itr = data_range.first; itr != data_range.second; itr++){
                if(itr->second.len == target_dlc){
                    candata.can_id = itr->second.can_id;
                    candata.len = itr->second.len;
                    for(uint32_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
                        candata.data[i] = itr->second.data[i];
                    }
                    break;
                }
            }
        }
    }
    return ret;
}

StatusCode OemVehicleCarDataParser::setVehiclePropValue(const VehiclePropertyType data_type,
                                             const VehiclePropData PropData,
                                             VehiclePropValue* const outValue) const
{
    StatusCode ret = StatusCode::OK;
    switch(data_type)
    {
        case VehiclePropertyType::INT32:{
            outValue->value.int32Values = PropData.getInt32Values();
            // for (const auto& val : PropData.int32Values) {
            //     ACLOGD("setVehiclePropValue INT32: %d", val);
            // }
            break;
        }
        case VehiclePropertyType::INT32_VEC:{
            outValue->value.int32Values = PropData.getInt32Values();
            // for (const auto& val : PropData.int32Values) {
            //     ACLOGD("setVehiclePropValue INT32_VEC: %d", val);
            // }
            break;
        }
        case VehiclePropertyType::BOOLEAN:{
            outValue->value.int32Values = PropData.getInt32Values();
            // for (const auto& val : PropData.int32Values) {
            //     ACLOGD("setVehiclePropValue BOOLEAN: %d", val);
            // }
            break;
        }
        case VehiclePropertyType::INT64:{
            outValue->value.int64Values = PropData.getInt64Values();
            // for (const auto& val : PropData.int64Values) {
            //     ACLOGD("setVehiclePropValue INT64: %d", static_cast<int32_t>(val));
            // }
            break;
        }
        case VehiclePropertyType::INT64_VEC:{
            outValue->value.int64Values = PropData.getInt64Values();
            // for (const auto& val : PropData.int64Values) {
            //     ACLOGD("setVehiclePropValue INT64_VEC: %d", static_cast<int32_t>(val));
            // }
            break;
        }
        case VehiclePropertyType::FLOAT:{
            outValue->value.floatValues = PropData.getFloatValues();
            // for (const auto& val : PropData.floatValues) {
            //     ACLOGD("setVehiclePropValue FLOAT: %f", val);
            // }
            break;
        }
        case VehiclePropertyType::BYTES:{
            outValue->value.byteValues = PropData.getBytes();
            // for (const auto& val : PropData.bytes) {
            //     ACLOGD("setVehiclePropValue BYTES: %02x", val);
            // }
            break;
        }
        case VehiclePropertyType::STRING:{
            outValue->value.stringValue = PropData.getStringValue();
            // ACLOGD("setVehiclePropValue STRING: %s", PropData.stringValue.c_str());
            break;
        }
        default:{
            ret = StatusCode::INVALID_ARG;
            break;
        }
    }
    return ret;
}

string OemVehicleCarDataParser::make_bit_mask(const OemVehicleCarSignalData CanSignalData)
{
    uint32_t get_start_pos = 0U;
    uint32_t get_end_pos = 0U;
    uint32_t width = 0U;
    StatusCode ret = StatusCode::OK;

    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &width);
    //ACLOGD("[%s(%d)]getDataAnalyzeInfo get_start_pos=%d get_end_pos=%d width=%d",__FUNCTION__, __LINE__,get_start_pos,get_end_pos,width);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return "0";
    }

    uint32_t set_start_pos = 0U;
    ret = getcandatastartaddr(CanSignalData, &set_start_pos);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getcandatastartaddr",__FUNCTION__, __LINE__);
        return "0";
    }

    bitset<CAR_DATA_MAX_BIT_NUM> bit;
    (void)bit.reset();
    for(uint32_t i = 0U; i < width; i ++){
        (void)bit.set(static_cast<uint64_t>(set_start_pos) + static_cast<uint64_t>(i));
    }
    const string ret_val = bit.to_string();
    return ret_val;
}

string OemVehicleCarDataParser:: make_flipbit_mask(const OemVehicleCarSignalData CanSignalData)
{

    // Calculate data acquisition bit position.
    //uint64_t ret_val = 0;
    uint32_t get_start_pos = 0U;
    uint32_t get_end_pos = 0U;
    uint32_t width = 0U;
    StatusCode ret = StatusCode::OK;

    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &width);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return "0";
    }

    uint32_t set_start_pos = 0U;
    ret = getcandatastartaddr(CanSignalData, &set_start_pos);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getcandatastartaddr",__FUNCTION__, __LINE__);
        return "0";
    }

    if((set_start_pos+width-1U) >512U){
        ACLOGE("%s(%d)[ERR] chack len errro",__FUNCTION__, __LINE__);
        return "0";
    }

    bitset<CAR_DATA_MAX_BIT_NUM> bit;
    (void)bit.set();
    for(uint32_t i = 0U; i < width; i ++){
        (void)bit.reset(static_cast<uint64_t>(set_start_pos) + static_cast<uint64_t>(i));
    }
    const string s_temp = bit.to_string();

    return s_temp;
}

StatusCode OemVehicleCarDataParser::checkPropValueAllowable(const OemVehicleCarSignalData data_config)
{
    string mask_value = "";
    uint32_t get_start_pos = 0U;
    uint32_t get_end_pos = 0U;
    uint32_t get_width = 0U;

    mask_value = make_bit_mask(data_config);
    StatusCode ret = StatusCode::OK;

    ret = getDataAnalyzeInfo(data_config, &get_start_pos, &get_end_pos, &get_width);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
    }

    return ret;
}

//whan
StatusCode OemVehicleCarDataParser::setPropValue(const VehiclePropertyType data_type,
                                          const uint64_t value,
                                          struct VehiclePropData &PropData) const
{
    StatusCode ret = StatusCode::OK;

    //ACLOGD("setPropValue %d", PropData.prop);
    switch(data_type)
    {
        case VehiclePropertyType::INT32:
        {
            PropData.setInt32Values((int32_t)value);
            break;
        }
        case VehiclePropertyType::INT32_VEC:
        {
            //ACLOGD("setPropValue  INT32_VEC %d", (int32_t)value);
            PropData.setInt32Values((int32_t)value);
            break;
        }
        case VehiclePropertyType::BOOLEAN:
        {
            PropData.setInt32Values((int32_t)value);
            break;
        }
        case VehiclePropertyType::INT64:
        {
            PropData.setInt64Values((int64_t)value);
            break;
        }
        case VehiclePropertyType::INT64_VEC:
        {
            //ACLOGD("setPropValue  INT64_VEC %d", (int32_t)value);
            PropData.setInt64Values((int64_t)value);
            break;
        }
        case VehiclePropertyType::FLOAT:
        {
            PropData.setFloatValues((float)value);
            break;
        }
        case VehiclePropertyType::BYTES:
        {
            PropData.setBytes((uint8_t )value);
            break;
        }
        case VehiclePropertyType::STRING:
        {
            const std::string s = std::to_string(value);
            PropData.setStringValue(s);
            break;
        }
        default:
            ret = StatusCode::INVALID_ARG;
            break;
    }
    return ret;
}

//whan
StatusCode OemVehicleCarDataParser::getPropData(const VehiclePropertyType data_type,
                                          const VehiclePropValue& propValue,
                                          std::vector<uint64_t> &values) const
{
    StatusCode ret = StatusCode::OK;
    values.clear();
    //ACLOGD("getPropData %d", propValue.prop);
    switch(data_type)
    {
        case VehiclePropertyType::INT32:
        {
            for (const int32_t val : propValue.value.int32Values) {
                values.push_back(static_cast<uint64_t>(val));
            }
            break;
        }
        case VehiclePropertyType::INT64:
        {
            for (const int64_t val : propValue.value.int64Values) {
                values.push_back(static_cast<uint64_t>(val));
            }
            break;
        }
        case VehiclePropertyType::FLOAT:
        {
            for (const float val : propValue.value.floatValues) {
                 values.push_back(static_cast<uint64_t>(val));
            }
            break;
        }
        case VehiclePropertyType::BYTES:
        {
            for (const uint8_t val : propValue.value.byteValues) {
                values.push_back(static_cast<uint64_t>(val));
            }
            break;
        }
        case VehiclePropertyType::STRING:
        {
            const std::string s_value = propValue.value.stringValue;
            const uint64_t value = stoull(s_value);
            values.push_back(static_cast<uint64_t>(value));
            break;
        }
        case VehiclePropertyType::BOOLEAN:
        {
            for (const int32_t val : propValue.value.int32Values) {
                values.push_back(static_cast<uint64_t>(val));
            }
            break;
        }
        default:
            ret = StatusCode::INVALID_ARG;
            break;
    }
    return ret;
}

StatusCode OemVehicleCarDataParser::getDataAnalyzeInfo(const OemVehicleCarSignalData CanSignalData, uint32_t* const startpos, uint32_t* const endpos, uint32_t* const width) const
{

    const uint32_t get_start_pos = (CAR_DATA_MAX_BIT_NUM - ((static_cast<uint32_t>(CanSignalData.data_start) * 8U) + (CAR_SIGNAL_TOP_POSITION - static_cast<uint32_t>(CanSignalData.start_bit_pos)))) - 1U;
    const uint32_t get_end_pos = (CAR_DATA_MAX_BIT_NUM - ((static_cast<uint32_t>(CanSignalData.data_end) * 8U) + (CAR_SIGNAL_TOP_POSITION - static_cast<uint32_t>(CanSignalData.end_bit_pos)))) - 1U;
    *startpos = get_start_pos;
    *endpos = get_end_pos;
    *width = get_start_pos - get_end_pos + 1U;

    return StatusCode::OK;
}

StatusCode OemVehicleCarDataParser::getcandatastartaddr(const OemVehicleCarSignalData CanSignalData, uint32_t* const startpos) const
{
    *startpos = (CAR_DATA_MAX_BIT_NUM - ((static_cast<uint32_t>(CanSignalData.data_end) * 8U) + (CAR_SIGNAL_TOP_POSITION - static_cast<uint32_t>(CanSignalData.end_bit_pos)))) - 1U;
    return StatusCode::OK;
}

bool OemVehicleCarDataParser::CheckAnalizeEnd(const OemVehicleCarSignalData SignalData, const uint8_t frame_dlc) const
{
    StatusCode status = StatusCode::INVALID_ARG;
    uint32_t  get_start_pos = 0U;
    uint32_t  get_end_pos = 0U;
    uint32_t  width = 0U;

    status = getDataAnalyzeInfo(SignalData, &get_start_pos, &get_end_pos, &width);

    if(StatusCode::OK != status){
        ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return true;
    }

    const uint32_t analize_end_pos = CAR_DATA_MAX_BIT_NUM - (static_cast<uint32_t>(frame_dlc) * 8U);
    if((analize_end_pos > get_start_pos) || (analize_end_pos > get_end_pos)){
        return true;
    }
    return false;
}

bool OemVehicleCarDataParser::xmlOpenRead(const int type)
{
    bool ret = true;
    bool open_ret = false;

    open_ret = mXMLParser->Open(type);

    if(false == open_ret){
        ACLOGE("%s(%d):[ERR] Failed to open XML FILE ", __FUNCTION__, __LINE__);
        ret = false;
    }else{
        const bool read_ret = mXMLParser->Read(type);

        if(false == read_ret){
            ACLOGE("%s(%d):[ERR] Failed to read XML FILE", __FUNCTION__, __LINE__);
            ret = false;
        }
        mXMLParser->Close();
    }
    return ret;
}

unordered_multimap<uint32_t, OemVehicleCarFrameData> OemVehicleCarDataParser::getCanFrameConfig()
{
    return FrameData_map;
}

uint64_t OemVehicleCarDataParser::extractBitsToInt64(const std::string& binaryString, const int startBit, const int length) const{
    const std::string::size_type uStartBit = static_cast<std::string::size_type>(startBit);
    const std::string::size_type uLength = static_cast<std::string::size_type>(length);
    const std::string subString = binaryString.substr(uStartBit, uLength);
    //ACLOGD("%s(%d):[extractBitsToInt64] Mask value: %s", __FUNCTION__, __LINE__,subString.c_str());
    return std::bitset<64>(subString).to_ullong();
}


//whan
StatusCode OemVehicleCarDataParser::getCarData(const uint32_t canframe_id, const int32_t prop_id,
                                                struct VehiclePropData &PropData, const string prop_value,int32_t* const area_id)
{
    const VehiclePropertyType data_type = getPropType(prop_id);
    StatusCode ret = StatusCode::OK;

    //ACLOGD("[%d]:getCarData", __LINE__);

    switch(prop_id)
    {
        case toInt(Aosp_VehicleProperty::WHEEL_TICK):{
            //ACLOGD("[%d]:getCarData WHEEL_TICK", __LINE__);
            if((canframe_id != WHEELSPEED_FRAMEID) && (canframe_id != HMI_Request_BRAKE_FRAMEID)){
                ret = StatusCode::INVALID_ARG;
            }else{
                if(canframe_id == WHEELSPEED_FRAMEID){
                    g_WheelTick[1] = extractBitsToInt64(prop_value, 0, 16); // FLwheelSpeed
                    g_WheelTick[2] = extractBitsToInt64(prop_value, 16, 16);//FRwheelSpeed
                    g_WheelTick[4] = extractBitsToInt64(prop_value, 32, 16);//RLwheelSpeed
                    g_WheelTick[3] = extractBitsToInt64(prop_value, 48, 16); //RRwheelSpeed
                }else if(canframe_id == HMI_Request_BRAKE_FRAMEID){
                    g_WheelTick[0] = extractBitsToInt64(prop_value, 23, 2); //resetcount
                }else{
                    //do nothing
                }

                PropData.setProp(prop_id);
                // Value setting.
                for(int i = 0; i < 5; i ++){
                    //ACLOGD("getCarData WHEEL_TICK[%d] = %d", i, (int)g_WheelTick[i]);
                    ret = setPropValue(data_type, g_WheelTick[i], PropData);
                    if(StatusCode::OK != ret){
                        ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
                        break;
                    }
                }
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::PARKING_BRAKE_ON):{
            if(canframe_id != HMI_Request_BRAKE_FRAMEID){
                ret = StatusCode::INVALID_ARG;
            }else{
                const uint64_t Value = extractBitsToInt64(prop_value, 100, 2);
                PropData.setProp(prop_id);
                ret = setPropValue(data_type, Value, PropData);
                if(StatusCode::OK != ret){
                    ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
                }
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::TIRE_PRESSURE_DISPLAY_UNITS):{
            if(canframe_id != BCM_CUSTOMIZE_STATUS_02_FRAMEID){
                ret = StatusCode::INVALID_ARG;
            }else{
                const uint64_t Value = extractBitsToInt64(prop_value, 205, 3);
                PropData.setProp(prop_id);
                ret = setPropValue(data_type, Value, PropData);
                if(StatusCode::OK != ret){
                    ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
                }
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::DOOR_LOCK):{

            //ACLOGD("[%d]:getCarData DOOR_LOCK", __LINE__);
            if((canframe_id != DOOR_D_MESSAGE_FRAMEID) && (canframe_id != DOOR_P_MESSAGE_FRAMEID)){
                ret = StatusCode::INVALID_ARG;
            }else{
                uint64_t Value = 0U;
                if(canframe_id == DOOR_D_MESSAGE_FRAMEID){//Driver
                    Value = extractBitsToInt64(prop_value, 4, 2);
                    area_id[0] = DOOR_1_LEFT;
                }
                else{//DOOR_P_MESSAGE_FRAMEID passenger
                    Value = extractBitsToInt64(prop_value, 3, 1);
                    area_id[0] = DOOR_1_RIGHT;
                }

                PropData.setProp(prop_id);
                // Value setting.
                ret = setPropValue(data_type, Value, PropData);
                if(StatusCode::OK != ret){
                    ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
                }
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::DOOR_POS):
        {
            // VehiclePropValue requestedPropValue;

            if((canframe_id != DOOR_D_MESSAGE_FRAMEID) && (canframe_id != DOOR_P_MESSAGE_FRAMEID) && (canframe_id != RBCM_INFORMATION2_FRAMEID) && (canframe_id != CBCM_MESSAGE_FRAMEID) && (canframe_id != GATEWAY_INFORMATION1_FRAMEID)){
                ret = StatusCode::INVALID_ARG;
            }else{
                uint64_t door_pos_value[2] = {0U,0U};
                //ACLOGD("[%d]:getCarData DOOR_POS", __LINE__);
                if(canframe_id == DOOR_D_MESSAGE_FRAMEID){
                    door_pos_value[0] = extractBitsToInt64(prop_value, 0, 1);//FL
                    area_id[0] = DOOR_1_LEFT;
                }
                else if(canframe_id == DOOR_P_MESSAGE_FRAMEID){
                    door_pos_value[0] = extractBitsToInt64(prop_value, 0, 1);//FL
                    area_id[0] = DOOR_1_RIGHT;
                }
                else if(canframe_id == RBCM_INFORMATION2_FRAMEID){//RL + REAR
                    door_pos_value[0] = extractBitsToInt64(prop_value, 4, 1);//REAR
                    door_pos_value[1] = extractBitsToInt64(prop_value, 23, 1);//RL
                    int32_t(&arr_area_id)[2] = *reinterpret_cast<int32_t(*)[2]>(area_id);
                    arr_area_id[0] = DOOR_REAR;
                    arr_area_id[1] = DOOR_2_LEFT;
                }
                else if(canframe_id == CBCM_MESSAGE_FRAMEID){
                    door_pos_value[0] = extractBitsToInt64(prop_value, 39, 1);//RR
                    area_id[0] = DOOR_2_RIGHT;
                    // tmp_values[3] = extractBitsToInt64(prop_value, 39, 1);//RR
                }
                else if(canframe_id == GATEWAY_INFORMATION1_FRAMEID) {
                    door_pos_value[0] = extractBitsToInt64(prop_value, 27, 1);//HOOD
                    area_id[0] = DOOR_HOOD;
                    // tmp_values[5] = extractBitsToInt64(prop_value, 27, 1);//HOOD
                }
                else {
                    //do nothing
                }
                PropData.setProp(prop_id);

                if(canframe_id != RBCM_INFORMATION2_FRAMEID){
                    ret = setPropValue(data_type, door_pos_value[0], PropData);
                    if(StatusCode::OK != ret){
                        ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
                    }
                }
                else{
                    for (int i = 0 ; i < 2 ; i++){
                        ret = setPropValue(data_type, door_pos_value[i], PropData);
                        if(StatusCode::OK != ret){
                            ACLOGE("%s(%d)[ERR] RBCM_INFORMATION2_FRAMEID setPropValue",__FUNCTION__, __LINE__);
                            break;
                        }
                    }
                }
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED):{
            //ACLOGD("[%d]:getCarData PERF_VEHICLE_SPEED", __LINE__);
            if((canframe_id != WHEELDATA_2_MAC_FRAMEID) && (canframe_id != CBCM_ILLUMSTATUS_FRAMEID)){
                ret = StatusCode::INVALID_ARG;
            }else{
                uint64_t speed_value = 0U;
                if(canframe_id == WHEELDATA_2_MAC_FRAMEID){
                    speed_value = extractBitsToInt64(prop_value, 0, 16);//speed
                }
                else{//CBCM_ILLUMSTATUS_FRAMEID direction
                    g_speed_direction = static_cast<int32_t>(extractBitsToInt64(prop_value, 6, 1));//direction
                }
                PropData.setProp(prop_id);
                // Value setting.
                ret = setPropValue(data_type, speed_value, PropData);
                if(StatusCode::OK != ret){
                    ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
                    ret = StatusCode::INVALID_ARG;
                }
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED_DISPLAY):{
            //ACLOGD("[%d]:getCarData PERF_VEHICLE_SPEED_DISPLAY", __LINE__);
            if(canframe_id != WHEELDATA_2_MAC_FRAMEID){
                ret = StatusCode::INVALID_ARG;
            }
            else{
                uint64_t speed_value = 0U;
                speed_value = extractBitsToInt64(prop_value, 0, 16);//speed
                PropData.setProp(prop_id);
                // Value setting.
                ret = setPropValue(data_type, speed_value, PropData);
                if(StatusCode::OK != ret){
                    ACLOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
                    ret = StatusCode::INVALID_ARG;
                }
            }
            break;
        }
        default:
            ret = StatusCode::INVALID_ARG;
            break;
    }
    return ret;
}
int64_t OemVehicleCarDataParser::stringtoint64(const string strvalue) const{
        return std::stoll(strvalue, nullptr, 2);
}

StatusCode OemVehicleCarDataParser::echopropdata(const VehiclePropertyType data_type,
                                             const VehiclePropData PropData) const
{
    StatusCode ret = StatusCode::OK;
    switch(data_type)
    {
        case VehiclePropertyType::INT32:{
            for (const auto& val : PropData.getInt32Values()) {
                ACLOGD("echopropdata INT32: %d", val);
            }
            break;
        }
        case VehiclePropertyType::INT32_VEC:{
            for (const auto& val : PropData.getInt32Values()) {
                ACLOGD("echopropdata INT32_VEC: %d", val);
            }
            break;
        }
        case VehiclePropertyType::BOOLEAN:{
            for (const auto& val : PropData.getInt32Values()) {
                ACLOGD("echopropdata BOOLEAN: %d", val);
            }
            break;
        }
        case VehiclePropertyType::INT64:{
            for (const auto& val : PropData.getInt64Values()) {
                ACLOGD("echopropdata INT64: %d", static_cast<int32_t>(val));
            }
            break;
        }
        case VehiclePropertyType::INT64_VEC:{
            for (const auto& val : PropData.getInt64Values()) {
                ACLOGD("echopropdata INT64_VEC: %d", static_cast<int32_t>(val));
            }
            break;
        }
        case VehiclePropertyType::FLOAT:{
            for (const auto& val : PropData.getFloatValues()) {
                ACLOGD("echopropdata FLOAT: %f", val);
            }
            break;
        }
        case VehiclePropertyType::BYTES:{
            for (const auto& val : PropData.getBytes()) {
                ACLOGD("echopropdata BYTES: %02x", val);
            }
            break;
        }
        case VehiclePropertyType::STRING:{
            ACLOGD("echopropdata STRING: %s", PropData.getStringValue().c_str());
            break;
        }
        default:{
            ret = StatusCode::INVALID_ARG;
            break;
        }
    }
    return ret;
}

StatusCode OemVehicleCarDataParser::echopropvalue(const VehiclePropValue& PropData) const
{
    const VehiclePropertyType data_type = getPropType(PropData.prop);
    StatusCode ret = StatusCode::OK;

    switch(data_type)
    {
        case VehiclePropertyType::INT32:{
            for (const auto& val : PropData.value.int32Values) {
                ACLOGD("echopropvalue INT32: %d", val);
            }
            break;
        }
        case VehiclePropertyType::INT32_VEC:{
            for (const auto& val : PropData.value.int32Values) {
                ACLOGD("echopropvalue INT32_VEC: %d", val);
            }
            break;
        }
        case VehiclePropertyType::BOOLEAN:{
            for (const auto& val : PropData.value.int32Values) {
                ACLOGD("echopropvalue BOOLEAN: %d", val);
            }
            break;
        }
        case VehiclePropertyType::INT64:{
            for (const auto& val : PropData.value.int64Values) {
                ACLOGD("echopropvalue INT64: %d", static_cast<int32_t>(val));
            }
            break;
        }
        case VehiclePropertyType::INT64_VEC:{
            for (const auto& val : PropData.value.int64Values) {
                ACLOGD("echopropvalue INT64_VEC: %d", static_cast<int32_t>(val));
            }
            break;
        }
        case VehiclePropertyType::FLOAT:{
            for (const auto& val : PropData.value.floatValues) {
                ACLOGD("echopropvalue FLOAT: %f", val);
            }
            break;
        }
        case VehiclePropertyType::BYTES:{
            for (const auto& val : PropData.value.byteValues) {
                ACLOGD("echopropvalue BYTES: %02x", val);
            }
            break;
        }
        case VehiclePropertyType::STRING:{
            ACLOGD("echopropvalue STRING: %s", PropData.value.stringValue.c_str());
            break;
        }
        default:{
            ret = StatusCode::INVALID_ARG;
            break;
        }
    }
    return ret;
}

StatusCode OemVehicleCarDataParser::GetdataFromCanData(const struct OemVehicleCarSignalData CanSignalData,
                                                                const struct canfd_frame candata, string &Can_prop_data, string &s_prop_value){
    StatusCode ret = StatusCode::OK;
    uint64_t temp_data = 0U;
    uint32_t get_start_pos = 0U;
    uint32_t get_end_pos = 0U;
    uint32_t get_width = 0U;
    bitset<CAR_DATA_MAX_BIT_NUM> make_data_Bit;

    for(uint64_t i = 0U; i < CAR_DATA_MAX_DATA_NUM; i++){
        temp_data = candata.data[(CAR_DATA_MAX_DATA_NUM - 1U) - i];
        const bitset<CAR_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data);
        make_data_Bit |= (temp_data_Bit << (8U * i));
    }

    string s_mask_value = "0";
    s_mask_value = make_bit_mask(CanSignalData);

    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &get_width);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return ret;
    }
    uint32_t set_addr = 0U;
    ret = getcandatastartaddr(CanSignalData, &set_addr);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d)[ERR] getcandatastartaddr",__FUNCTION__, __LINE__);
        return ret;
    }

    const bitset<CAR_DATA_MAX_BIT_NUM> mask_value_Bit(s_mask_value);
    Can_prop_data = ((make_data_Bit & mask_value_Bit)).to_string();
    s_prop_value = ((make_data_Bit & mask_value_Bit) >> static_cast<uint64_t>(set_addr)).to_string();

    return ret;
}

int OemVehicleCarDataParser::getpropidfromCanid(const uint32_t can_id, const uint8_t data_dlc, std::vector<uint32_t> &prop_ids)
{
    auto tmp = get_signal_data_map(can_id, data_dlc);

    if(tmp.size() == 0U){
        ACLOGE("%s(%d) [ERR] can_id[0x%x], len[%d]", __FUNCTION__, __LINE__, can_id, data_dlc);
        return DATA_NG;
    }
    for(auto itr = tmp.begin(); itr != tmp.end(); itr++){
        prop_ids.push_back(static_cast<uint32_t>(itr->signal_id));
    }
    return DATA_OK;
}

int OemVehicleCarDataParser::isCandatamodified(const canfd_frame &candata, std::vector<uint32_t> &diff_prop_ids)
{
    int get_data = DATA_NG;
    OemVehicleCarSignalData data_config = {};
    const uint32_t frame_id = candata.can_id & CAN_ERR_MASK;
    const uint8_t data_dlc = candata.len;
    struct canfd_frame tempdata = {};
    std::vector<uint32_t> prop_ids = {};
    string new_Can_prop_data = "";
    string new_s_prop_value = "";
    string old_Can_prop_data = "";
    string old_s_prop_value = "";

    //get last canfame data
    get_data = getCanframeData(frame_id, data_dlc, tempdata);
    if(get_data != DATA_OK){
        ACLOGE("%s(%d):[ERR]Failed to getCanframeData", __FUNCTION__, __LINE__);
        return DATA_NG;
    }
    //get propid from Canid
    get_data = getpropidfromCanid(frame_id, data_dlc, prop_ids);
    if(get_data != DATA_OK){
        ACLOGE("%s(%d):[ERR]Failed to getpropidfromCanid", __FUNCTION__, __LINE__);
        return DATA_NG;
    }

    int same_data_num = 0;
    int diff_data_num = 0;

    for (const auto& prop_id : prop_ids){
        StatusCode ret = StatusCode::OK;
        //get prop value position in Candata from signalconf_car.xml
        ret = get_signal_data_config(frame_id, prop_id, &data_config);
        if(StatusCode::OK != ret){
            ACLOGE("%s(%d):[ERR]Failed to get_signal_data_config", __FUNCTION__, __LINE__);
            return DATA_NG;
        }
        //Get data From new CanData
        ret = GetdataFromCanData(data_config, candata, new_Can_prop_data, new_s_prop_value);
        if(StatusCode::OK != ret){
            ACLOGE("%s(%d):[ERR]Failed to Get data From new CanData", __FUNCTION__, __LINE__);
            return DATA_NG;
        }
        //Get data From old CanData
        ret = GetdataFromCanData(data_config, tempdata, old_Can_prop_data, old_s_prop_value);
        if(StatusCode::OK != ret){
            ACLOGE("%s(%d):[ERR]Failed to Get data From old CanData", __FUNCTION__, __LINE__);
            return DATA_NG;
        }
        if((new_Can_prop_data != old_Can_prop_data) || (frame_id == WHEELSPEED_FRAMEID)){
            diff_data_num += 1;
            diff_prop_ids.push_back(prop_id);
        }else{
            same_data_num += 1;
        }
    }
    ACLOGD("%s(%d):There are %d same data, %d different data.", __FUNCTION__, __LINE__, same_data_num, diff_data_num);
    if(diff_data_num > 0){
        return DATA_OK;
    }else{
        return DATA_NG;
    }

}

}  //Car
}  // impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
