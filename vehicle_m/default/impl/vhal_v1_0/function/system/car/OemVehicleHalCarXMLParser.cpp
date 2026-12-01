/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#define LOG_TAG "OemVehicleCarXMLParser"

#include <logger.h>
#include "OemVehicleHalCarXMLParser.h"
#include "OemVehicleHalCarDataParser.h"
#include "OemVehicleHalCarInfoDefine.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {


namespace impl {
namespace Car {
// constractor.
OemVehicleCarXMLParser::OemVehicleCarXMLParser()
{
    mFrameData_map.clear();
    mCanData_map.clear();
    find_frame_tag = false;
    mSignalData = {0, 0U, 0U, 0U, 0U};
}

// destractor.
OemVehicleCarXMLParser::~OemVehicleCarXMLParser()
{
    // erase data.
    for(auto FrameData = mFrameData_map.begin(); FrameData != mFrameData_map.end(); FrameData++){
        // Delete signal data configuration information in Map.
        auto tmpData = FrameData->second;
        if(false == tmpData.getSignalData().empty()){
            tmpData.clearSignalData();
        }
    }
    // Delete frame data configuration information.
    if(false == mFrameData_map.empty()){
        mFrameData_map.clear();
    }
    // Delete data that CanFrame information.
    if(false == mCanData_map.empty()){
        mCanData_map.clear();
    }


    find_frame_tag = false;
    return;
}

bool OemVehicleCarXMLParser::Open(const int type)
{
    string filename = "";

    if(CAR_XML == type){
        filename = XML_CAR_SIGNAL_FILE;
    }else{
        return false;
    }

    mifs.open(filename);
    if(true == mifs.fail()){
        return false;
    }
    return true;
}

void OemVehicleCarXMLParser::Close()
{
    mifs.close();
    return;
}

bool OemVehicleCarXMLParser::Read(const int type)
{
    bool ret = false;
    if(CAR_XML == type){
        ret = ReadCanXML();
    }else{
        ret = false;
    }
    return ret;
}

bool OemVehicleCarXMLParser::ReadCanXML()
{
    bool ret = true;
    if(mifs.fail()){
        ret = false;
    }
    else
    {
        string read_str;
        bool find_model = false;
        bool find_root = false;
        bool comment_line = false;
        bool find_signal_tag = false;

        while(getline(mifs, read_str)){
            if (!find_model) {
                if (read_str.find(START_MODEL) != string::npos) {
                    find_model = true;
                    ACLOGI("%s(%d):Model is %s", __FUNCTION__, __LINE__, getModelData(read_str).c_str());
                }
            }
            else if (!find_root) {
                if (read_str.find(START_ROOT) != string::npos) {
                    find_root = true;
                }
            }
            else if (read_str.find(END_ROOT) != string::npos) {
                break;
            }
            else if (comment_line) {
                comment_line = (read_str.find(END_COMMENT) == string::npos);
            }
            else if (read_str.find(START_COMMENT) != string::npos) {
                comment_line = (read_str.find(END_COMMENT) == string::npos);
            }
            else if (read_str.find(START_FRAME) != string::npos) {
                find_frame_tag = true;
                getFrameData(read_str);
            }
            else if (read_str.find(END_FRAME) != string::npos) {
                (void)setFrameDataMap();
                find_frame_tag = false;
            }
            else if (read_str.find(START_SIGNAL) != string::npos) {
                find_signal_tag = getSignalID(read_str);
            }
            else if ((find_signal_tag) && (read_str.find(START_FIELD) != string::npos)) {
                getSignalDataField(read_str);
            }
            else if ((find_signal_tag) && (read_str.find(END_SIGNAL) != string::npos)) {
                setSignalData();
                find_signal_tag = false;
            }
            else
            {
                //do nothing
            }
        }
        ret = true;
    }
    return ret;
}

string OemVehicleCarXMLParser::getModelData(const string readStr) const
{
    string getStr;
    if(std::string::npos == readStr.find(">")){
        return getStr;
    }
    size_t analyze_pos = 0U;
    size_t data_last_pos = 0U;
    analyze_pos = readStr.find(START_MODEL) + std::string(START_MODEL).size();
    data_last_pos = readStr.find("'", analyze_pos) - analyze_pos;
    getStr = readStr.substr(analyze_pos, data_last_pos);
    return getStr;
}

void OemVehicleCarXMLParser::getFrameData(const string readStr)
{
    if(std::string::npos == readStr.find(">")){
        return ;
    }
    size_t analyze_pos = 0U;
    int val;
    if(readStr.find(START_FRAME, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, START_FRAME, analyze_pos, &val);
        mCanFrameData.setFrameId((uint32_t )val);
    }

    if(readStr.find(START_DLEN, analyze_pos) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_DLEN, analyze_pos, &val);
        mCanFrameData.setDataLen((uint8_t )val);
    }

    if(readStr.find(START_AUTOREG, analyze_pos) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_AUTOREG, analyze_pos, &val);
        mCanFrameData.setAutoReg((uint8_t )val);
    }

    if(readStr.find(START_DIR, analyze_pos) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_DIR, analyze_pos, &val);
        mCanFrameData.setDataDir((uint8_t )val);
    }

    if(readStr.find(START_EXTEND, analyze_pos) != std::string::npos){
        mCanFrameData.setDataType((uint8_t )EXTENDED_FRAME);
    }else{
        mCanFrameData.setDataType((uint8_t )STANDARD_FRAME);
    }
    return;
}

bool OemVehicleCarXMLParser::setFrameDataMap()
{
     bool ret = false;
     bool double_check = false;

    const size_t count = mFrameData_map.count(mCanFrameData.getFrameId());
    if(0U < count){
        const auto data_range = mFrameData_map.equal_range(mCanFrameData.getFrameId());
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            const auto target = *itr;
            if(target.second.getDataLen() == mCanFrameData.getDataLen()){
                double_check = true;
                break;
            }
        }
    }
    // If it is not duplicate, add the data.
    if(false == double_check){
         // Set the data structure.
        (void)mFrameData_map.insert({mCanFrameData.getFrameId(),
                OemVehicleCarFrameData(mCanFrameData.getFrameId(), mCanFrameData.getDataLen(), mCanFrameData.getAutoReg(),
                                        mCanFrameData.getDataDir(), mCanFrameData.getDataType(), mCanFrameData.getSignalData())});
        setCanDataMap();
        ret = true;
    }else{
        ret = false;
    }
    // Temporary area initialization for next information setting.
    if(false == mCanFrameData.getSignalData().empty()){
        mCanFrameData.clearSignalData();
    }
    mCanFrameData.setFrameId(0U);
    mCanFrameData.setDataLen(0U);
    mCanFrameData.setAutoReg(0U);
    mCanFrameData.setDataDir(0U);
    mCanFrameData.setDataType(0U);

    return ret;
}

void OemVehicleCarXMLParser::setCanDataMap()
{
    struct canfd_frame frame;
    (void)memset(&frame, 0x00, sizeof(struct canfd_frame));
    frame.can_id = mCanFrameData.getFrameId();
    frame.len = mCanFrameData.getDataLen();
    (void)mCanData_map.insert({mCanFrameData.getFrameId(), frame});
    return;
}

bool OemVehicleCarXMLParser::getSignalID(const string readStr)
{
    bool ret = false;

    if(std::string::npos == readStr.find(">")){
        return ret;
    }

    const size_t analyze_pos = 0U;
    int val;
    if(readStr.find(START_SIGNAL, analyze_pos) != std::string::npos){
        (void)getData(readStr, START_SIGNAL, analyze_pos, &val);
        mSignalData.signal_id = (int32_t )val;
        ret = true;
    }
    return ret;
}

void OemVehicleCarXMLParser::getSignalDataField(const string readStr)
{
    if(std::string::npos == readStr.find(END_FIELD)){
        return;
    }

    size_t analyze_pos = 0U;
    int val;
    if(readStr.find(START_DATA, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, START_DATA, analyze_pos, &val);
        mSignalData.data_start = (uint8_t )val;
    }

    if(readStr.find(END_DATA, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, END_DATA, analyze_pos, &val);
        mSignalData.data_end = (uint8_t )val;
    }

    if(readStr.find(START_DATA_BIT, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, START_DATA_BIT, analyze_pos, &val);
        mSignalData.start_bit_pos = (uint8_t )val;
    }

    if(readStr.find(END_DATA_BIT, analyze_pos) != std::string::npos){
        (void)getData(readStr, END_DATA_BIT, analyze_pos, &val);
        mSignalData.end_bit_pos = (uint8_t )val;
    }
    return;
}

void OemVehicleCarXMLParser::setSignalData()
{

    mCanFrameData.insertSignalData(mSignalData.signal_id,
                               OemVehicleCarSignalData{mSignalData.signal_id, mSignalData.data_start,
                               mSignalData.data_end, mSignalData.start_bit_pos,mSignalData.end_bit_pos});

    (void)memset(&mSignalData, 0x00, sizeof(struct OemVehicleCarSignalData));
}

size_t OemVehicleCarXMLParser::getData(const string readStr, const string target, const size_t readPos,int* const val) const
{
    size_t analyze_pos = readStr.find(target, readPos);
    string getStr;
    if (analyze_pos == std::string::npos) {
        return std::string::npos;
    }
    analyze_pos += target.size();
    const size_t end_pos = readStr.find("'", analyze_pos);
    if ((end_pos == std::string::npos) || (end_pos <= analyze_pos)) {
        return std::string::npos;
    }
    getStr = readStr.substr(analyze_pos , end_pos - analyze_pos);

    if(START_FRAME == target){
        *val = std::stoi(getStr, nullptr, 16);
    }else if(START_DLEN == target){
        if(getStr.find("*") != std::string::npos){
            *val = VARIABLE_LENGTH_DLC;
        }else{
             *val = std::stoi(getStr, nullptr, 10);
        }
    }else if(START_SIGNAL == target){
        *val = std::stoi(getStr, nullptr, 16);
    }else if(START_DIR == target){
        if(getStr.find("in") != std::string::npos){
            *val = DIR_IN;
        }else{
            *val = DIR_OUT;
        }
    }else{
        *val = std::stoi(getStr, nullptr, 10);
    }
    return end_pos;
}

unordered_multimap<uint32_t, OemVehicleCarFrameData> OemVehicleCarXMLParser::getCanFrameConfig()
{
    return mFrameData_map;
}

unordered_multimap<uint32_t, canfd_frame> OemVehicleCarXMLParser::getCanDataMap()
{
    return mCanData_map;
}

}  // Car
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
