/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#define LOG_TAG "OemVehicleXMLParser"
#include <android/log.h>
#include <log/log.h>
#include <string>
#include <stdexcept>

#include "OemVehicleXMLParser.h"
#include "OemVehicleDataParser.h"
#include "OemVehicleCanInfoDefine.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {


namespace impl {
// constractor.
OemVehicleXMLParser::OemVehicleXMLParser()
{
    mFrameData_map.clear();
    mCanData_map.clear();
    mKey_map.clear();
    find_frame_tag = false;     // SYST_SNSR CID:3127474.
    (void)memset(&mSignalData, 0x00, sizeof(struct OemVehicleCanSignalData));
    (void)memset(&mKeyMapData, 0x00, sizeof(struct OemVehicleKeyMapData));
}

// destractor.
OemVehicleXMLParser::~OemVehicleXMLParser()
{
    // erase data.
    for(auto FrameData = mFrameData_map.begin(); FrameData != mFrameData_map.end(); FrameData++){
        // Delete signal data configuration information in Map.
        auto tmpData = FrameData->second;
        if(false == tmpData.signal_data.empty()){
            tmpData.signal_data.clear();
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

    // Delete data that keymap information.
    if(false == mKey_map.empty()){
        mKey_map.clear();
    }

    find_frame_tag = false;
    return;
}

bool OemVehicleXMLParser::Open(const int type)
{
    string filename = "";

    if(CAN_XML == type){
        filename = XML_CAN_SIGNAL_FILE;
    }else if(KEYMAP_XML == type){
        filename = XML_KEY_MAP_FILE;
    }else{
        return false;
    }

    mifs.open(filename);
    if(true == mifs.fail()){
        return false;
    }
    return true;
}

void OemVehicleXMLParser::Close()
{
    mifs.close();
    return;
}

bool OemVehicleXMLParser::Read(const int type)
{
    bool ret = false;
    if(CAN_XML == type){
        ret = ReadCanXML();
    }else if(KEYMAP_XML == type){
        ret = ReadKeyMapXML();
    }else{
        ret = false;
    }
    return ret;
}

bool OemVehicleXMLParser::ReadCanXML()
{
    if(mifs.fail()){
        return false;
    }

    string read_str;
    string get_str;
    bool find_model = false;
    bool find_root = false;
    bool comment_line = false;
    bool find_signal_tag = false;

    while(getline(mifs, read_str)){
        // Read target model
        if(false == find_model){
            if(read_str.find(START_MODEL) != std::string::npos){
                find_model = true;
                get_str = getModelData(read_str);
                ALOGI("%s(%d):Model is %s", __FUNCTION__, __LINE__, get_str.c_str());
                continue;
            }else{
                continue;
            }
        }
        // First find the root string.
        if(false == find_root){
            if(read_str.find(START_ROOT) != std::string::npos){
                // Search start location discovery.
                find_root = true;
                continue;
            }else{
                // To the next line.
                continue;
            }
        }
        // Root end tag discovery.
        if(read_str.find(END_ROOT) != std::string::npos){
            // Loop break through because an end tag.
            break;
        }
        // Comment line check.
        if(read_str.find(START_COMMENT) != std::string::npos){
                // Comment end tag exist on the same line.
            if(read_str.find(END_COMMENT) != std::string::npos){
                // Go to next line.
                continue;
            }else{
                comment_line = true;
                continue;
            }
        }
        if(true == comment_line){
            // Comment end tag discovery.
            if(read_str.find(END_COMMENT) != std::string::npos){
                comment_line = false;
                continue;
            }else{
                continue;
            }
        }
        // Frame tag discovery.
        if(read_str.find(START_FRAME) != std::string::npos){
            find_frame_tag = true;
            getFrameData(read_str);
            continue;
        }

        // Frame end tag discovery.
        if(read_str.find(END_FRAME) != std::string::npos){
            (void)setFrameDataMap();
            find_frame_tag = false;
            continue;
        }
        // Signal tag discovery.
        if(read_str.find(START_SIGNAL) != std::string::npos){
            bool ret = false;
            ret = getSignalID(read_str);
            if(true == ret){
                find_signal_tag = true;
            }
            continue;
        }
        // Signal information field tag discovery.
        if(read_str.find(START_FIELD) != std::string::npos){
            // Signal tag discovery is mandatory before this tag is discovered.
            if(true == find_signal_tag){
                getSignalDataField(read_str);
            }
            continue;
        }

        // Signal end tag discovery
        if(read_str.find(END_SIGNAL) != std::string::npos){
            if(true == find_signal_tag){
                setSignalData();
                find_signal_tag = false;
            }
            continue;
        }

        // End tag discovery.
        if(read_str.find(END_ROOT) != std::string::npos){
            break;
        }

    } // end loop.
    return true;
}

string OemVehicleXMLParser::getModelData(const string readStr)
{
    string getStr;
    if(std::string::npos == readStr.find(">")){
        return getStr;
    }
    int analyze_pos = 0;
    int data_last_pos = 0;
    analyze_pos = (static_cast<int>(readStr.find(START_MODEL)) + static_cast<int>(strlen(START_MODEL)));
    data_last_pos = (static_cast<int>(readStr.find("'", static_cast<uint64_t>(analyze_pos))) - analyze_pos);
    getStr = readStr.substr(static_cast<uint64_t>(analyze_pos), static_cast<uint64_t>(data_last_pos));
    return getStr;
}

void OemVehicleXMLParser::getFrameData(const string readStr)
{
    int val;
    if(std::string::npos == readStr.find(">")){
        return ;
    }
    std::string::size_type analyze_pos = 0U;
    if(readStr.find(START_FRAME, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, START_FRAME, static_cast<int>(analyze_pos), &val);
        mCanFrameData.frame_id = (uint32_t )val;
    }

    if(readStr.find(START_DLEN, analyze_pos) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_DLEN, static_cast<int>(analyze_pos), &val);
        mCanFrameData.data_len = (uint8_t )val;
    }

    if(readStr.find(START_AUTOREG, analyze_pos) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_AUTOREG, static_cast<int>(analyze_pos), &val);
        mCanFrameData.auto_reg = (uint8_t )val;
    }

    if(readStr.find(START_DIR, analyze_pos) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_DIR, static_cast<int>(analyze_pos), &val);
        mCanFrameData.data_dir = (uint8_t )val;
    }

    if(readStr.find(START_EXTEND, analyze_pos) != std::string::npos){
        mCanFrameData.data_type = (uint8_t )EXTENDED_FRAME;
    }else{
        mCanFrameData.data_type = (uint8_t )STANDARD_FRAME;
    }
    return;
}

bool OemVehicleXMLParser::setFrameDataMap()
{
     bool ret = false;
     bool double_check = false;
    // Confirm whether this key is already registered.
    const size_t count = mFrameData_map.count(mCanFrameData.frame_id);
    // If already registered key, check the data size length.
    // Register if the size is different.
    // If there is something of the same size discard it.
    if(0U < count){
        const auto data_range = mFrameData_map.equal_range(mCanFrameData.frame_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            const auto target = *itr;
            if(target.second.data_len == mCanFrameData.data_len){
                double_check = true;
                break;
            }
        }
    }
    // If it is not duplicate, add the data.
    if(false == double_check){
         // Set the data structure.
        (void)mFrameData_map.insert({mCanFrameData.frame_id,
                OemVehicleCanFrameData {mCanFrameData.frame_id, mCanFrameData.data_len, mCanFrameData.auto_reg,
                                        mCanFrameData.data_dir, mCanFrameData.data_type, mCanFrameData.signal_data}});
        setCanDataMap();
        ret = true;
    }else{
        ret = false;
    }
    // Temporary area initialization for next information setting.
    if(false == mCanFrameData.signal_data.empty()){
        mCanFrameData.signal_data.clear();
    }
    mCanFrameData.frame_id = 0U;
    mCanFrameData.data_len = 0U;
    mCanFrameData.auto_reg = 0U;
    mCanFrameData.data_dir = 0U;
    mCanFrameData.data_type = 0U;

    return ret;
}

void OemVehicleXMLParser::setCanDataMap()
{
    struct canfd_frame frame;
    (void)memset(&frame, 0x00, sizeof(struct canfd_frame));
    frame.can_id = mCanFrameData.frame_id;
    frame.len = mCanFrameData.data_len;
    (void)mCanData_map.insert({mCanFrameData.frame_id, frame});
    return;
}

bool OemVehicleXMLParser::getSignalID(const string readStr)
{
    const std::string::size_type analyze_pos = 0U;
    int val;
    bool ret = false;

    if(std::string::npos == readStr.find(">")){
        return ret;
    }

    if(readStr.find(START_SIGNAL, analyze_pos) != std::string::npos){
        (void)getData(readStr, START_SIGNAL, static_cast<int>(analyze_pos), &val);
        mSignalData.signal_id = (int32_t )val;
        ret = true;
    }
    if(readStr.find(START_SIGNAL_PROP, analyze_pos) != std::string::npos){
        (void)getData(readStr, START_SIGNAL_PROP, static_cast<int>(analyze_pos), &val);
        mSignalData.prop = (int32_t )val;
    }
    if(readStr.find(START_SIGNAL_INDEX, analyze_pos) != std::string::npos){
        (void)getData(readStr, START_SIGNAL_INDEX, static_cast<int>(analyze_pos), &val);
        mSignalData.index = (int32_t )val;
    }
    if(readStr.find(START_SIGNAL_SKIP, analyze_pos) != std::string::npos){
        (void)getData(readStr, START_SIGNAL_SKIP, static_cast<int>(analyze_pos), &val);
        mSignalData.skip = (uint8_t )val;
    }
    return ret;
}

void OemVehicleXMLParser::getSignalDataField(const string readStr)
{
    std::string::size_type analyze_pos = 0U;
    int val;
    if(std::string::npos == readStr.find(END_FIELD)){
        return;
    }

    if(readStr.find(START_DATA, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, START_DATA, static_cast<int>(analyze_pos), &val);
        mSignalData.data_start = (uint8_t )val;
    }

    if(readStr.find(END_DATA, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, END_DATA, static_cast<int>(analyze_pos), &val);
        mSignalData.data_end = (uint8_t )val;
    }

    if(readStr.find(START_DATA_BIT, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, START_DATA_BIT, static_cast<int>(analyze_pos), &val);
        mSignalData.start_bit_pos = (uint8_t )val;
    }

    if(readStr.find(END_DATA_BIT, analyze_pos) != std::string::npos){
        (void)getData(readStr, END_DATA_BIT, static_cast<int>(analyze_pos), &val);
        mSignalData.end_bit_pos = (uint8_t )val;
    }
    return;
}

void OemVehicleXMLParser::setSignalData()
{
    // Set the data structure.
    (void)mCanFrameData.signal_data.insert({mSignalData.signal_id, mSignalData});
    // Temporary area initialization for next information setting..
    (void)memset(&mSignalData, 0x00, sizeof(struct OemVehicleCanSignalData));
}

std::string::size_type OemVehicleXMLParser::getData(const string readStr, const string target, const int readPos, int* const val)
{
    int analyze_pos = 0;
    std::string::size_type data_last_pos = 0U;
    string getStr;
    analyze_pos = (static_cast<int>(readStr.find(target, static_cast<uint64_t>(readPos))) + static_cast<int>(target.size()));
    data_last_pos = readStr.find("'", static_cast<uint64_t>(analyze_pos));
    getStr = readStr.substr(static_cast<uint64_t>(analyze_pos) , (data_last_pos - 1U));

    if(START_FRAME == target){
        *val = std::stoi(getStr, nullptr, 16);
    }else if(START_DLEN == target){
        if(getStr.find("*") != std::string::npos){
            *val = VARIABLE_LENGTH_DLC;
        }else{
             *val = std::stoi(getStr, nullptr, 10);
        }
    }else if((START_SIGNAL == target) || (START_SIGNAL_PROP == target)){
        *val = std::stoi(getStr, nullptr, 16);
    }else if(START_DIR == target){
        if(getStr.find("in") != std::string::npos){
            *val = DIR_IN;
        }else{
            *val = DIR_OUT;
        }
    }else if(START_KEYMAP_PROPERTY == target){
        *val = std::stoi(getStr, nullptr, 16);
    }else if(START_KEYMAP_ACTION == target){
        if(getStr.find("keyup") != std::string::npos){
            *val = KEY_UP;
        }else if(getStr.find("keydownup") != std::string::npos){
            *val = KEY_DOWN_UP;
        }else if(getStr.find("keydown") != std::string::npos){
            *val = KEY_DOWN;
        }else{
            *val = KEY_UNKNOWN;
        }
    }else{
        *val = std::stoi(getStr, nullptr, 10);
    }
    return  data_last_pos;
}

unordered_multimap<uint32_t, OemVehicleCanFrameData> OemVehicleXMLParser::getCanFrameConfig()
{
    return mFrameData_map;
}

unordered_multimap<uint32_t, canfd_frame> OemVehicleXMLParser::getCanDataMap()
{
    return mCanData_map;
}


bool OemVehicleXMLParser::ReadKeyMapXML()
{
    if(mifs.fail()){
        return false;
    }

    string read_str;
    string get_str;
    bool find_model = false;
    bool find_root = false;
    bool comment_line = false;

    while(getline(mifs, read_str)){
        // Read target model
        if(false == find_model){
            if(read_str.find(START_MODEL) != std::string::npos){
                find_model = true;
                get_str = getModelData(read_str);
                ALOGI("%s(%d):Model is %s", __FUNCTION__, __LINE__, get_str.c_str());
            }
        // First find the root string.
        } else if(false == find_root){
            if(read_str.find(START_KEYMAP_ROOT) != std::string::npos){
                // Search start location discovery.
                find_root = true;
            }
        // Root end tag discovery.
        } else if(read_str.find(END_KEYMAP_ROOT) != std::string::npos){
            // Loop break through because an end tag.
            break;
        // Comment line check.
        } else if(read_str.find(START_COMMENT) != std::string::npos){
                // Comment end tag exist on the same line.
            if(read_str.find(END_COMMENT) == std::string::npos){
                comment_line = true;
            }
        } else if(true == comment_line){
            // Comment end tag discovery.
            if(read_str.find(END_COMMENT) != std::string::npos){
                comment_line = false;
            }
        // property tag discovery.
        } else if(read_str.find(START_KEYMAP_PROPERTY) != std::string::npos){
            if(read_str.find(END_KEYMAP_PROPERTY) != std::string::npos){
                getkeyMapData(read_str);
                (void)setKeyMap();
            }
        } else {
            /* nothing to do */
        }
    } // end loop.
    return true;
}

void OemVehicleXMLParser::getkeyMapData(const string readStr)
{
    std::string::size_type analyze_pos = 0U;
    int val;

    if(readStr.find(START_KEYMAP_PROPERTY, analyze_pos) != std::string::npos){
        analyze_pos = getData(readStr, START_KEYMAP_PROPERTY, static_cast<int>(analyze_pos), &val);
        mKeyMapData.property_id = (uint32_t )val;
    }

    if(readStr.find(START_KEYMAP_VALUE, static_cast<uint64_t>(analyze_pos)) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_KEYMAP_VALUE, static_cast<int>(analyze_pos), &val);
        mKeyMapData.value = (uint8_t )val;
    }

    if(readStr.find(START_KEYMAP_KEYCODE, analyze_pos) != std::string::npos){
        val = 0;
        analyze_pos = getData(readStr, START_KEYMAP_KEYCODE, static_cast<int>(analyze_pos), &val);
        mKeyMapData.keycode = (int32_t )val;
    }

    if(readStr.find(START_KEYMAP_ACTION, analyze_pos) != std::string::npos){
        val = 0;
        (void)getData(readStr, START_KEYMAP_ACTION, static_cast<int>(analyze_pos), &val);
        mKeyMapData.actionType = (uint8_t )val;
    }
    return;
}

bool OemVehicleXMLParser::setKeyMap()
{
     bool ret = false;
     bool double_check = false;
    // Confirm whether this key is already registered.
    const size_t count = mKey_map.count(mKeyMapData.property_id);
    // If already registered key, check the value.
    // Register if the value is different.
    // If there is something of the same value discard it.
    if(0U < count){
        const auto data_range = mKey_map.equal_range(mKeyMapData.property_id);
        for(auto itr = data_range.first; itr != data_range.second; itr++){
            const auto target = *itr;
            if(target.second.value == mKeyMapData.value){
                double_check = true;
                break;
            }
        }
    }
    // If it is not duplicate, add the data.
    if(false == double_check){
         // Set the data structure.
        (void)mKey_map.insert({mKeyMapData.property_id,
                        OemVehicleKeyMapData{mKeyMapData.property_id, mKeyMapData.keycode, mKeyMapData.value, mKeyMapData.actionType}});
        ret = true;
    }else{
        ret = false;
    }
    mKeyMapData.property_id = 0U;
    mKeyMapData.keycode = 0;
    mKeyMapData.value = 0U;
    mKeyMapData.actionType = 0U;

    return ret;
}

unordered_multimap<uint32_t, OemVehicleKeyMapData> OemVehicleXMLParser::getKeyDataMap()
{
    return mKey_map;
}
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
