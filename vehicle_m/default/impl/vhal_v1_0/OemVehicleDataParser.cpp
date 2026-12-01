/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#define LOG_TAG "OemVehicleDataParser"

#include <android/log.h>
#include <log/log.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <string>
#include <stdexcept>
#include <cstdint>
#include <limits>
#include "OemVehicleDataParser.h"
#include "OemVehicleCanInfoDefine.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {

namespace impl {

OemVehicleDataParser::OemVehicleDataParser()
{
    const MuxGuard g(mLock);
    bool ret = false;

    // Start signal data analysis processing.
    mXMLParser = new OemVehicleXMLParser();
    // xml file open and read(CAN).
    ret = xmlOpenRead(CAN_XML);
    if(false == ret){
        delete mXMLParser;
        mXMLParser = NULL;
        ALOGE("%s(%d):[ERR] Failed to read XML FILE (CAN_XML)", __FUNCTION__, __LINE__);
        return;
    }else{
        // set FrameData_map and CanData_map.
        FrameData_map = mXMLParser->getCanFrameConfig();
        CanData_map =  mXMLParser->getCanDataMap();
        for(const auto& frame : FrameData_map){
            for(const auto& sig : frame.second.signal_data){
                if(0 != sig.second.prop){
                    SignalTarget_map[sig.second.signal_id] = {sig.second.prop, sig.second.index};
                }
            }
        }
    }
    //  SteeringSW is suppoeted.
    if(true == isSteeringSW){
        // xml file open and read(KEY_MAP).
        ret = xmlOpenRead(KEYMAP_XML);
        if(false == ret){
            ALOGE("%s(%d):[ERR] Failed to read XML FILE (KEY_MAP)", __FUNCTION__, __LINE__);
        }else{
            // set KeyData_map.
            KeyData_map = mXMLParser->getKeyDataMap();
        }
    }else{
        ALOGI("%s(%d):[INFO] SteeringSW is not supported by CAN Signal", __FUNCTION__, __LINE__);
    }

    delete mXMLParser;
    mXMLParser = NULL;
    return;
}

// Destructor.
OemVehicleDataParser::~OemVehicleDataParser()
{
    const MuxGuard g(mLock);
    // erase data.
    for(auto FrameData  = FrameData_map.begin(); FrameData != FrameData_map.end(); FrameData++){
            // Delete signal data configuration information in Map.
        auto tmpData = FrameData->second;
        if(false == tmpData.signal_data.empty()){
            tmpData.signal_data.clear();
        }
    }
    // Delete frame data configuration information.
    if(false == FrameData_map.empty()){
        FrameData_map.clear();
    }
    // CanFrame Delete data information.
    if(false == CanData_map.empty()){
        CanData_map.clear();
    }
    // Delete Keydatamap.
    if(false == KeyData_map.empty()){
        KeyData_map.clear();
    }
    return;
}

StatusCode OemVehicleDataParser::ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue,
                                                                      struct canfd_frame &candata)
{
    int get_data = DATA_NG;
    StatusCode status = StatusCode::INVALID_ARG;
    uint32_t frame_id = 0U;
    uint8_t data_dlc = 0U;
    // Get FrameID from PropID.
    status = getCanFrameID(propValue.prop, frame_id, data_dlc);
    if(StatusCode::OK != status){
        ALOGI("%s(%d):not CAN data", __FUNCTION__, __LINE__);
        return StatusCode::INVALID_ARG;
    }
    // Acquire the information of currently owned Can data from the frame ID.
    get_data = getCanframeData(frame_id,data_dlc, candata);
    if(DATA_NG == get_data){
        ALOGE("%s(%d):[ERR]Failed to get CanframeData", __FUNCTION__, __LINE__);
        return StatusCode::INTERNAL_ERROR;
    // DLC = 0.
    }else if(DATA_DLC_ZERO == get_data){
        return StatusCode::OK;
    }else{
        // Acquire data type.
        VehiclePropertyType data_type;
        data_type = getPropType(propValue.prop);
        // The encoder below works on the value as a DECIMAL STRING, which
        // convertBinary() turns into the bits written into the field. Take
        // that string from whichever member the property's type uses.
        //
        // A vector carries the element this signal is for in [0]: the map
        // is keyed by signal id, so a property spread over several signals
        // is sent as one VehiclePropValue per signal, each holding its own
        // element.
        //
        // A type not listed here returns INVALID_ARG, which set() and
        // setValues() treat as "not CAN data" and store without
        // transmitting.
        string s_value;
        switch(data_type){
            case VehiclePropertyType::STRING:
                s_value = propValue.value.stringValue;
                break;
            case VehiclePropertyType::BOOLEAN:
            case VehiclePropertyType::INT32:
            case VehiclePropertyType::INT32_VEC:
                if(propValue.value.int32Values.empty()){
                    return StatusCode::INVALID_ARG;
                }
                if(propValue.value.int32Values[0] < 0){
                    ALOGE("%s(%d):[ERR] negative raw %d for prop 0x%x",
                          __FUNCTION__, __LINE__,
                          propValue.value.int32Values[0], propValue.prop);
                    return StatusCode::INVALID_ARG;
                }
                s_value = std::to_string(propValue.value.int32Values[0]);
                break;
            case VehiclePropertyType::INT64:
            case VehiclePropertyType::INT64_VEC:
                if(propValue.value.int64Values.empty()
                   || propValue.value.int64Values[0] < 0){
                    return StatusCode::INVALID_ARG;
                }
                s_value = std::to_string(propValue.value.int64Values[0]);
                break;
            case VehiclePropertyType::BYTES:
                if(propValue.value.byteValues.empty()){
                    return StatusCode::INVALID_ARG;
                }
                s_value = std::to_string(
                        static_cast<unsigned>(
                                static_cast<uint8_t>(propValue.value.byteValues[0])));
                break;
            default:
                return StatusCode::INVALID_ARG;
        }
        if(s_value.empty()){
            return StatusCode::INVALID_ARG;
        }
        // ToDo
        // Compare with the current property value? In that case, do nothing if it does not change.

        // Acquire the data composition of the corresponding signal ID.
        OemVehicleCanSignalData data_config;
        status = get_signal_data_config(frame_id, propValue.prop, &data_config);
        if(StatusCode::OK != status){
            ALOGE("%s(%d):[ERR]Failed to get_signal_data_config", __FUNCTION__, __LINE__);
             return StatusCode::INTERNAL_ERROR;
        }
        // checkPropValueAllowable
        status = checkPropValueAllowable(data_config);
        if(status != StatusCode::OK){
            return StatusCode::INTERNAL_ERROR;
        }
        // Mask value creation.
        string ret_val = "0";
        ret_val = make_flipbit_mask(data_config);
        uint64_t temp_data = 0U;
        uint8_t  *tmp_can_data = NULL;
        int get_start_pos = 0;
        int get_end_pos = 0;
        int width = 0;
        bitset<CAN_DATA_MAX_BIT_NUM> make_data_Bit;

        status = getDataAnalyzeInfo(data_config, &get_start_pos, &get_end_pos, &width);

        if(StatusCode::OK != status){
            ALOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
            return StatusCode::INTERNAL_ERROR;
        }

        tmp_can_data = (uint8_t *)&candata.data[0];
        for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
            temp_data = (uint64_t)tmp_can_data[(CAN_DATA_MAX_DATA_NUM - 1) - i];
            const bitset<CAN_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data);
            make_data_Bit |= (temp_data_Bit << (static_cast<uint64_t>(8) * static_cast<uint64_t>(i)));
        }

        const bitset<CAN_DATA_MAX_BIT_NUM> ret_val_Bit(ret_val);

        // Drop the bit at the setting target position.
        make_data_Bit &= ret_val_Bit;

        // Sift the value to be set to the corresponding bit position.
        s_value = convertBinary(s_value);

        bitset<CAN_DATA_MAX_BIT_NUM> ul_value_Bit(s_value);
        ul_value_Bit = (ul_value_Bit << static_cast<uint64_t>(get_end_pos));

        ul_value_Bit &= (~ret_val_Bit);

        // Set the manipulated value.
        make_data_Bit |= ul_value_Bit;
        const uint8_t* const temp = (uint8_t *)&make_data_Bit;
        uint8_t can_temp[CAN_DATA_MAX_DATA_NUM];
        (void)memcpy(&can_temp[0], temp, static_cast<size_t>(CAN_DATA_MAX_DATA_NUM));

        // put conversion data.
        for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
            candata.data[i] = can_temp[(CAN_DATA_MAX_DATA_NUM - 1) - i];
        }
    }
    return StatusCode::OK;
}

string OemVehicleDataParser::convertBinary(const string s_value)
{
    string decimalValue = s_value;
    string temp_decimalValue = "";
    string binaryValue = "0";
    int valueArray[decimalValue.size()];
    int tempdivideValue =0;
    int binaryDigit = 0;
    int decimalDigit =1;
    int onesDigitCount =4;
    int tempValue =1;

    if( decimalDigit < (int)decimalValue.size() ){
        for( int i = 0;i<(int)decimalValue.size(); i++ ){
            valueArray[i] = ctoi(decimalValue[i]);
        }
    } else {
    	int value = 0;
        value = static_cast<int>(stoull(decimalValue));
        const bitset<CAN_DATA_MAX_BIT_NUM> make_data_Bit(static_cast<uint32_t>(value));
        binaryValue = make_data_Bit.to_string();
        return binaryValue;
    }

    if( 0 < (int)decimalValue.size()) {
        int tempremainderValue = 0;
        bitset<CAN_DATA_MAX_BIT_NUM> make_data_Bit;
        bitset<CAN_DATA_MAX_BIT_NUM> temp_make_data_Bit;
        while(CAN_DATA_MAX_BIT_NUM > binaryDigit){
            if((decimalDigit) < (int)decimalValue.size()){
                tempValue = (valueArray[decimalDigit-1] * 10) + valueArray[decimalDigit];
                tempremainderValue = tempValue % 2;
                tempdivideValue = tempValue / 2;
                temp_decimalValue += to_string(tempdivideValue);
                while(decimalDigit+1 < (int)decimalValue.size()){
                    tempdivideValue *= 10;
                    tempValue = tempremainderValue *10 + valueArray[decimalDigit+1];
                    tempremainderValue = tempValue % 2;
                    temp_decimalValue += to_string(tempValue / 2);
                    decimalDigit++;
                }
            }else {
                tempValue = valueArray[decimalDigit-1];
                tempremainderValue = tempValue % 2;
                temp_decimalValue += to_string(tempValue / 2);
                onesDigitCount--;
            }
            decimalValue = temp_decimalValue;
            temp_decimalValue= "";
            temp_make_data_Bit = static_cast<uint64_t>(tempremainderValue);
            temp_make_data_Bit = temp_make_data_Bit << static_cast<uint64_t>(binaryDigit);
            make_data_Bit |= temp_make_data_Bit;
            binaryDigit++;
            decimalDigit = 1;
            for( int i = 0;i<(int)decimalValue.size(); i++ ){
                valueArray[i] = ctoi(decimalValue[i]);
            }
            if(0==onesDigitCount){
                break;
            }
        }
        binaryValue = make_data_Bit.to_string();
    }
    return binaryValue;
}

int OemVehicleDataParser::ctoi(const char c) {
    if ((c >= '0') && (c <= '9')) {
        return (static_cast<int>(c) - static_cast<int>('0'));
    }
    return 0;
}

StatusCode OemVehicleDataParser::ConvertCanFrameToVehiclePropValue(const struct OemVehicleCanSignalData CanSignalData,
                                                                         const struct canfd_frame candata,
                                                                         struct VehiclePropData &PropData)
{
    StatusCode ret = StatusCode::OK;
    uint64_t temp_data = 0U;
    const uint8_t *tmp_can_data = NULL;
    int get_start_pos = 0;
    int get_end_pos = 0;
    int get_width = 0;
    bitset<CAN_DATA_MAX_BIT_NUM> make_data_Bit;

    tmp_can_data = candata.data;
    for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
        temp_data = (uint64_t)tmp_can_data[(CAN_DATA_MAX_DATA_NUM - 1) - i];
        const bitset<CAN_DATA_MAX_BIT_NUM> temp_data_Bit(temp_data);
        make_data_Bit |= (temp_data_Bit << (static_cast<uint64_t>(8) * static_cast<uint64_t>(i)));
    }

    string s_mask_value;
    string s_prop_value;

    s_mask_value = make_bit_mask(CanSignalData);

    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &get_width);
    if(StatusCode::OK != ret){
        ALOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return ret;
    }

    const bitset<CAN_DATA_MAX_BIT_NUM> mask_value_Bit(s_mask_value);
    s_prop_value = ((make_data_Bit & mask_value_Bit) >> static_cast<uint64_t>(get_end_pos)).to_string();

    // Signal ID setting (== PropID).
    PropData.prop = CanSignalData.signal_id;
    // Value setting.
    VehiclePropertyType data_type;
    data_type = getPropType(PropData.prop);
    ret = setPropValue(data_type, s_prop_value, PropData);

    if(StatusCode::OK != ret){
        ALOGE("%s(%d)[ERR] setPropValue",__FUNCTION__, __LINE__);
    }
    return ret;
}

// Check if property ID is subject to CAN data.
bool OemVehicleDataParser::isCanFrameID(const int32_t prop)
{
    bool ret = false;
    for(auto itr = FrameData_map.begin(); itr != FrameData_map.end(); itr++){
        auto tmpData = itr->second;
        const auto SignalData = tmpData.signal_data.find(prop);
        if(SignalData !=  tmpData.signal_data.end()){
            ret = true;
            break;
        }
    }
    return ret;
}

// Get CAN Frame data from property ID.
StatusCode OemVehicleDataParser::getCanFrameID(const int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    if ((prop >= toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONFIDENCE_ADAS_MAP_INFORMATION1)) &&
        (prop <= toInt(Pana_VehicleProperty::NAVCOUNTRY_ROADSIDE_ADAS_MAP_INFORMATION1))) { // ADAS_MAP_Information1 (id = 0x3D9, dlen = 32)
        frame_id = 0x3D9U;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else if ((prop >= toInt(Pana_VehicleProperty::SUPPLYMENTAL_SPEED_LIMIT_EGO_EGOPATH_INFO2)) &&
               (prop <= toInt(Pana_VehicleProperty::ADAS_MAP_POSITIONCONF_COST56_EGOPATH_INFO2))) { //  EgoPath_Info2 (id = 0x3DC, dlen = 32)
        frame_id = 0x3DCU;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else if ((prop >= toInt(Pana_VehicleProperty::NAVI_TNNL_DIST_LSB0_NAVI_TNNL_BRDG_INFO)) &&
               (prop <= toInt(Pana_VehicleProperty::NAVI_GRAD_MM_NAVI_TNNL_BRDG_INFO))) { //  Navi_Tnnl_Brdg_Info (id = 0x3E2, dlen = 32)
        frame_id = 0x3E2U;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else if ((prop >= toInt(Pana_VehicleProperty::FRMSID1_AVN1SA2)) &&
               (prop <= toInt(Pana_VehicleProperty::INTID3_AVN1SA2))) { //  AVN1SA2 (id = 0x351, dlen = 32)
        frame_id = 0x351U;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else if ((prop >= toInt(Pana_VehicleProperty::FRMSID2_AVN1SA3)) &&
               (prop <= toInt(Pana_VehicleProperty::INTID2_AVN1SA3))) { //  AVN1SA3 (id = 0x352, dlen = 32)
        frame_id = 0x352U;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else if ((prop >= toInt(Pana_VehicleProperty::FRMSID3_AVN1SA4)) &&
               (prop <= toInt(Pana_VehicleProperty::ALTYP3_AVN1SA4))) { //  AVN1SA4 (id = 0x353, dlen = 32)
        frame_id = 0x353U;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else if ((prop >= toInt(Pana_VehicleProperty::FRMSID5_AVN1SA5)) &&
               (prop <= toInt(Pana_VehicleProperty::SPLDIST2_AVN1SA5))) { //  AVN1SA5 (id = 0x356, dlen = 32)
        frame_id = 0x356U;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else if ((prop >= toInt(Pana_VehicleProperty::IPTSETDR_IP_SWITCH_INFORMATION)) &&
               (prop <= toInt(Pana_VehicleProperty::ADAS_MAP_DISTANCE_TO_TUNNEL_IP_SWITCH_INFORMATION))) { //  IP_Switch_Information (id = 0x3C0, dlen = 32)
        frame_id = 0x3C0U;
        frame_dlc = 32U;
        ret = StatusCode::OK;
    } else {
        for(auto itr = FrameData_map.begin(); itr != FrameData_map.end(); itr++){
            auto tmpData = itr->second;
            const auto SignalData = tmpData.signal_data.find(prop);
            if(SignalData !=  tmpData.signal_data.end()){
                frame_id = itr->first;
                frame_dlc = itr->second.data_len;
                ret = StatusCode::OK;
                break;
            }
        }
    }
    return ret;
}

StatusCode OemVehicleDataParser::getSignalTarget(const int32_t signal_id, int32_t &prop, int32_t &index) const
{
    const auto it = SignalTarget_map.find(signal_id);
    if(it == SignalTarget_map.end()){
        return StatusCode::INVALID_ARG;
    }
    prop = it->second.first;
    index = it->second.second;
    return StatusCode::OK;
}

std::vector< OemVehicleCanSignalData> OemVehicleDataParser::get_signal_data_map(const uint32_t frame_id, const uint8_t len)
{
    std::vector<OemVehicleCanSignalData> value;
    const size_t data_count = FrameData_map.count(frame_id);
    uint8_t target_dlc = 0U;

    if(1U == data_count){
        const auto temp_frame = FrameData_map.find(frame_id);
        for(auto data = temp_frame->second.signal_data.begin(); data != temp_frame->second.signal_data.end(); data++){
            value.push_back(data->second);
        }
    }else{
        const auto data_range = FrameData_map.equal_range(frame_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            const auto target = *itr;
            if(target.second.data_len == len){
                target_dlc = target.second.data_len;
                break;
            }else{
                target_dlc = static_cast<uint8_t>(VARIABLE_LENGTH_DLC);
            }
        }
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            auto target = *itr;
            if(target.second.data_len == target_dlc){
                for(auto data = target.second.signal_data.begin(); data != target.second.signal_data.end(); data++){
                    value.push_back(data->second);
                }
                break;
            }
        }
   }
   return value;
}

StatusCode OemVehicleDataParser::get_signal_data_config(const uint32_t frame_id, const int32_t prop, OemVehicleCanSignalData* const data_config)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    const auto data_range = FrameData_map.equal_range(frame_id);

    for(auto itr = data_range.first; itr != data_range.second; itr++){
        auto target = *itr;
        const auto data = target.second.signal_data.find(prop);
        if(data != target.second.signal_data.end()){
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

StatusCode OemVehicleDataParser::setCanframeData(const uint32_t frame_id, const struct canfd_frame candata)
{
    const MuxGuard g(mLock);
    StatusCode ret = StatusCode::INTERNAL_ERROR;
    uint8_t target_dlc = 0U;
    const size_t data_count = CanData_map.count(frame_id);

    if(1U == data_count){
        const auto temp_frame = CanData_map.find(frame_id);
        for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
            temp_frame->second.data[i] = candata.data[i];
        }
        ret = StatusCode::OK;
    }else{
        // multi DLC.
        const auto data_range = CanData_map.equal_range(frame_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            if(itr->second.len == candata.len){
                target_dlc = itr->second.len;
                break;
            }else {
                target_dlc = static_cast<uint8_t>VARIABLE_LENGTH_DLC;
            }
        }

        for(auto itr = data_range.first; itr != data_range.second; itr++){
            if(itr->second.len ==target_dlc){
                for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
                    itr->second.data[i] = candata.data[i];
                }
                ret = StatusCode::OK;
                break;
            }
        }
    }
    return ret;
}

int OemVehicleDataParser::getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata)
{
    const MuxGuard g(mLock);
    int ret = DATA_NG;
    const size_t data_count = CanData_map.count(frame_id);

    if(1U == data_count){
        const auto temp_frame = CanData_map.find(frame_id);
        candata.can_id = temp_frame->second.can_id;
        candata.len = temp_frame->second.len;
        for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
            candata.data[i] = temp_frame->second.data[i];
        }
        if(0U == temp_frame->second.len){
            ret = DATA_DLC_ZERO;
        }else if(VARIABLE_LENGTH_DLC == static_cast<int>(temp_frame->second.len)){
                ret = DATA_DLC_VARIABLE_LENGTH;
        }else{
            ret = DATA_OK;
        }
    }else{
        // multi DLC.
        uint8_t target_dlc = 0U;
        const auto data_range = CanData_map.equal_range(frame_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            if(itr->second.len == data_dlc){
                target_dlc = itr->second.len;
                ret = DATA_OK;
                break;
            }else{
                target_dlc = static_cast<uint8_t>(VARIABLE_LENGTH_DLC);
                ret = DATA_DLC_VARIABLE_LENGTH;
            }
        }
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            if(itr->second.len == target_dlc){
                candata.can_id = itr->second.can_id;
                candata.len = itr->second.len;
                for(int i = 0; i < CAN_DATA_MAX_DATA_NUM; i++){
                    candata.data[i] = itr->second.data[i];
                }
                break;
            }
        }
    }
    return ret;
}

StatusCode OemVehicleDataParser::setVehiclePropValue(const VehiclePropertyType data_type,
                                             const VehiclePropData PropData,
                                             VehiclePropValue* const outValue)
{
    StatusCode ret = StatusCode::OK;
    switch(data_type)
    {
        case VehiclePropertyType::BOOLEAN:
        case VehiclePropertyType::INT32:
        case VehiclePropertyType::INT32_VEC:
            outValue->value.int32Values = PropData.int32Values;
            break;
        case VehiclePropertyType::INT64:
        case VehiclePropertyType::INT64_VEC:
            outValue->value.int64Values = PropData.int64Values;
            break;
        case VehiclePropertyType::FLOAT:
        case VehiclePropertyType::FLOAT_VEC:
            outValue->value.floatValues = PropData.floatValues;
            break;
        case VehiclePropertyType::BYTES:
            outValue->value.byteValues = PropData.bytes;
            break;
        case VehiclePropertyType::STRING:
            outValue->value.stringValue = PropData.stringValue;
            break;
        default:
            ret = StatusCode::INVALID_ARG;
            break;
    }
    return ret;
}

string OemVehicleDataParser:: make_bit_mask(const OemVehicleCanSignalData CanSignalData)
{
    // Calculate data acquisition bit position.
    int get_start_pos = 0;
    int get_end_pos = 0;
    int width = 0;
    StatusCode ret = StatusCode::OK;

    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &width);
    if(StatusCode::OK != ret){
        ALOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return "0";
    }

    bitset<CAN_DATA_MAX_BIT_NUM> bit;
    (void)bit.reset();
    for(int i = 0; i < width; i ++){
        (void)bit.set(static_cast<uint64_t>(get_end_pos) + static_cast<uint64_t>(i));
    }
    const string s_temp = bit.to_string();
    return s_temp;
}

string OemVehicleDataParser:: make_flipbit_mask(const OemVehicleCanSignalData CanSignalData)
{
    // Calculate data acquisition bit position.
    //uint64_t ret_val = 0;
    int get_start_pos = 0;
    int get_end_pos = 0;
    int width = 0;
    StatusCode ret = StatusCode::OK;

    ret = getDataAnalyzeInfo(CanSignalData, &get_start_pos, &get_end_pos, &width);
    if(StatusCode::OK != ret){
        ALOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return "0";
    }
    bitset<CAN_DATA_MAX_BIT_NUM> bit;
    (void)bit.set();
    for(int i = 0; i < width; i ++){
        (void)bit.reset(static_cast<uint64_t>(get_end_pos) + static_cast<uint64_t>(i));
    }
    const string s_temp = bit.to_string();

    return s_temp;
}

StatusCode OemVehicleDataParser::checkPropValueAllowable(const OemVehicleCanSignalData data_config)
{
    string mask_value = "0";
    int get_start_pos = 0;
    int get_end_pos = 0;
    int get_width = 0;

    mask_value = make_bit_mask(data_config);
    StatusCode ret = StatusCode::OK;

    ret = getDataAnalyzeInfo(data_config, &get_start_pos, &get_end_pos, &get_width);

    if(StatusCode::OK != ret){
        ALOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return ret;
    }

    return ret;
}

StatusCode OemVehicleDataParser::setPropValue(const VehiclePropertyType data_type,
                                                    const string value,
                                                    struct VehiclePropData &PropData)
{
    StatusCode ret = StatusCode::OK;
    switch(data_type)
    {
        case VehiclePropertyType::STRING:
        {
            PropData.stringValue = value;
            break;
        }
        // An integer property gets the field as an unsigned raw: one
        // element, the field this signal carries; a BYTES property gets it
        // as one byte. A property spread over several signals receives one
        // value per signal id and its owner places each element.
        case VehiclePropertyType::BOOLEAN:
        case VehiclePropertyType::INT32:
        case VehiclePropertyType::INT32_VEC:
        case VehiclePropertyType::INT64:
        case VehiclePropertyType::INT64_VEC:
        case VehiclePropertyType::BYTES:
        {
            // value is the bit string of the field, right-aligned, with
            // the bits above it zero.
            uint64_t raw = 0U;
            const size_t top = value.find('1');
            if (top != string::npos) {
                if ((value.size() - top) > 64U) {
                    ret = StatusCode::INVALID_ARG;
                    break;
                }
                for (size_t i = top; i < value.size(); i++) {
                    raw = (raw << 1U) | ((value[i] == '1') ? 1U : 0U);
                }
            }
            if ((VehiclePropertyType::INT64 == data_type) ||
                (VehiclePropertyType::INT64_VEC == data_type)) {
                PropData.int64Values = {static_cast<int64_t>(raw)};
            } else if (VehiclePropertyType::BYTES == data_type) {
                if (raw > 0xFFU) {
                    ret = StatusCode::INVALID_ARG;
                } else {
                    PropData.bytes = {static_cast<uint8_t>(raw)};
                }
            } else if (raw > static_cast<uint64_t>(std::numeric_limits<int32_t>::max())) {
                ret = StatusCode::INVALID_ARG;
            } else {
                PropData.int32Values = {static_cast<int32_t>(raw)};
            }
            break;
        }
        default:
            ret = StatusCode::INVALID_ARG;
            break;
    }
    return ret;
}

StatusCode OemVehicleDataParser::getDataAnalyzeInfo(const OemVehicleCanSignalData CanSignalData,
                                                          int* const startpos, int* const endpos, int* const width)
{
    int get_start_pos = 0;
    int get_end_pos = 0;

    // CAN data is little endian.
    // Because the most significant bit position of the CAN data is 64 bits, calculate the data position by subtracting it from the top.
    // data is 0 origin.
    get_start_pos = ((CAN_DATA_MAX_BIT_NUM - ((static_cast<int>(CanSignalData.data_start) * 8) + (CAN_SIGNAL_TOP_POSITION - static_cast<int>(CanSignalData.start_bit_pos)))) - 1);
    get_end_pos = ((CAN_DATA_MAX_BIT_NUM - ((static_cast<int>(CanSignalData.data_end) * 8) + (CAN_SIGNAL_TOP_POSITION - static_cast<int>(CanSignalData.end_bit_pos)))) - 1);

    *startpos = get_start_pos;
    *endpos = get_end_pos;
    *width = get_start_pos - get_end_pos + 1;

    return StatusCode::OK;
}

bool OemVehicleDataParser::CheckAnalizeEnd(const OemVehicleCanSignalData SignalData, const uint8_t frame_dlc)
{
    StatusCode status = StatusCode::INVALID_ARG;
    int get_start_pos = 0;
    int get_end_pos = 0;
    int width = 0;

    status = getDataAnalyzeInfo(SignalData, &get_start_pos, &get_end_pos, &width);

    if(StatusCode::OK != status){
        ALOGE("%s(%d)[ERR] getDataAnalyzeInfo",__FUNCTION__, __LINE__);
        return true;
    }

    const int analize_end_pos = (CAN_DATA_MAX_BIT_NUM - (static_cast<int>(frame_dlc) * 8));
    if((analize_end_pos > get_start_pos) || (analize_end_pos > get_end_pos)){
        // analaize range is over. so analize is completed.
        return true;
    }
    return false;
}

bool OemVehicleDataParser::isKeyCodeSignal(const int32_t prop)
{
    if(false == isSteeringSW){
        return false;
    }

    bool ret = false;
    const size_t count = KeyData_map.count(static_cast<uint32_t>(prop));
    if(0U < count){
        ret = true;
    }
    return ret;
}

StatusCode OemVehicleDataParser::getKeyMapInfo(const int32_t prop, const int value, struct OemVehicleKeyMapData &KeyMap)
{
    StatusCode ret = StatusCode::INVALID_ARG;
    const size_t count = KeyData_map.count(static_cast<uint32_t>(prop));

    if(0U < count){
        const auto data_range = KeyData_map.equal_range(static_cast<uint32_t>(prop));
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            const auto target = *itr;
            if(static_cast<int>(target.second.value) == value){
                ret = StatusCode::OK;
                KeyMap.property_id = target.second.property_id;
                KeyMap.keycode = target.second.keycode;
                KeyMap.value = target.second.value;
                KeyMap.actionType = target.second.actionType;
                break;
            }
        }
    }
    return ret;
}

bool OemVehicleDataParser::xmlOpenRead(const int type)
{
    bool ret = true;
    bool open_ret = false;
    // xml file open.
    open_ret = mXMLParser->Open(type);

    if(false == open_ret){
        ALOGE("%s(%d):[ERR] Failed to open XML FILE ", __FUNCTION__, __LINE__);
        ret = false;
    }else{
        // read XML
        bool read_ret = false ;
        read_ret = mXMLParser->Read(type);

        if(false == read_ret){
            ALOGE("%s(%d):[ERR] Failed to read XML FILE", __FUNCTION__, __LINE__);
            ret = false;
        }
        mXMLParser->Close();
    }
    return ret;
}

unordered_multimap<uint32_t, OemVehicleCanFrameData> OemVehicleDataParser::getCanFrameConfig()
{
    return FrameData_map;
}

}  // impl


}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

