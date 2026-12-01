/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */
#define LOG_TAG "StringUtils"
#include <Logger.h>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include "StringUtils.h"

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace ipc {
namespace StringUtils {

// Maximum string length of format: "<Index Number>:0xff"
static uint32_t MAX_HEX_STRING_LENGTH = std::string(std::to_string(MAX_BYTE_ARRAY_LENGTH - 1U) + ":0xff").length();


/**
 * @fn std::string formatByteArrayToHexArrayString(const uint8_t* const pData, const uint32_t length)
 * @brief Format byte array to hex array string like "0:0x00, 1:0x01, 2:0x02, ...".
 * @param pData[in] : Pointer to the byte array.
 * @param length[in] : Length of the byte array.
 */
std::string formatByteArrayToHexArrayString(const uint8_t* const pData, const uint32_t length)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::string hexArrayString = "";

    if ( pData == nullptr ) {
        APLOGE("[%s](%d) pData is NULL.", __func__, __LINE__);
    } else if ( length == 0U ) {
        APLOGE("[%s](%d) length is 0.", __func__, __LINE__);
    } else {
        std::vector<uint8_t> data(length);
        (void)std::copy_n(pData, length, data.data());
        hexArrayString = formatByteVectorToHexArrayString(data);
    }
    APLOGD("[%s](%d) result: %s", __func__, __LINE__, hexArrayString.c_str());

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return hexArrayString;
}

/**
 * @fn std::string formatByteVectorToHexArrayString(const std::vector<uint8_t>& data)
 * @brief Format byte vector to hex array string like "0:0x00, 1:0x01, 2:0x02, ...".
 * @param data[in] : vector of byte array.
 */
std::string formatByteVectorToHexArrayString(const std::vector<uint8_t>& data)
{
    APLOGD("[%s](%d) ENTER", __func__, __LINE__);
    std::string hexArrayString = "";
    char tempHexString[MAX_HEX_STRING_LENGTH + 1U];

    if ( data.empty() ) {
        APLOGE("[%s](%d) data is empty.", __func__, __LINE__);
    } else if ( data.size() > MAX_BYTE_ARRAY_LENGTH ) {
        APLOGE("[%s](%d) data size is too large: %zu.", __func__, __LINE__, data.size());
    } else {
        for (uint32_t i = 0U; i < data.size(); i++) {
            memset(tempHexString, 0, sizeof(tempHexString));
            snprintf(tempHexString, sizeof(tempHexString), "%d:0x%02x", i, data[i]);
            if (i > 0U) {
                // Add delimiter between elements
                hexArrayString += ", ";
            }
            hexArrayString += std::string(tempHexString);
        }
    }
    APLOGD("[%s](%d) result: %s", __func__, __LINE__, hexArrayString.c_str());

    APLOGD("[%s](%d) EXIT", __func__, __LINE__);
    return hexArrayString;
}

/**
 * @fn std::vector<std::string> splitString(const std::string& str, const char delimiter)
 * @brief Split string into vector of substrings using specified delimiter.
 * @param str[in] : Input string to be split.
 * @param delimiter[in] : String used as delimiter for splitting.
 * @return Vector of substrings after splitting.
 */
std::vector<std::string> splitString(const std::string& str, const char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string item;

    while (std::getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }

    return tokens;
}


}  // namespace StringUtils
}  // namespace ipc
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
