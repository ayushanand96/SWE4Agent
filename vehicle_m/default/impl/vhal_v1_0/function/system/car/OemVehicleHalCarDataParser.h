/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024-2025
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarDataParser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarDataParser_H_

#include <VehicleHalTypes.h>

#include <string>
#include <linux/can.h>
#include <mutex>
#include <VehicleObjectPool.h>
#include "OemVehicleHalCarXMLParser.h"
#include "OemVehicleHalCarInfoDefine.h"

#define CAR_DATA_MAX_BIT_NUM    (512U)   // CAN data Max bit num.  (CAN data Max size is 64Byte ).
#define CAR_DATA_MAX_DATA_NUM   (64U)    // CAN data Max DATA num.
#define CAR_SIGNAL_TOP_POSITION (7U)    // The most significant bit position of the signal.

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {

namespace impl {
namespace Car {
extern int32_t g_speed_direction;
extern std::vector<uint64_t> g_WheelTick;
using namespace std ;

using VehiclePropValuePtr = android::hardware::automotive::vehicle::recyclable_ptr<VehiclePropValue>;

class OemVehicleCarDataParser{

public:

struct VehiclePropData {
private:
    int32_t prop = 0;               // PropID.
    vector<int32_t> int32Values;    // PropValue.
    vector<float> floatValues;
    vector<int64_t> int64Values;
    vector<uint8_t> bytes;
    string stringValue;

public:
    // Getter and Setter for prop
    int32_t getProp() const { return prop; }
    void setProp(const int32_t value) { prop = value; }

    // Getter and Setter for int32Values
    const std::vector<int32_t>& getInt32Values() const { return int32Values; }
    void setInt32Values(const int32_t value) { int32Values.push_back(value); }
    void setInt32ValueAt(const size_t index, const int32_t value) {
        if (index >= int32Values.size()) {
            int32Values.resize(index + 1U);
        }
        int32Values[index] = value;
    }

    // Getter and Setter for floatValues
    const std::vector<float>& getFloatValues() const { return floatValues; }
    void setFloatValues(const float value) { floatValues.push_back(value); }
    void setFloatValueAt(const size_t index, const float value) {
        if (index >= floatValues.size()) {
            floatValues.resize(index + 1U);
        }
        floatValues[index] = value;
    }

    // Getter and Setter for int64Values
    const std::vector<int64_t>& getInt64Values() const { return int64Values; }
    void setInt64Values(const int64_t value) { int64Values.push_back(value); }
    void setInt64ValueAt(const size_t index, const int64_t value) {
        if (index >= int64Values.size()) {
            int64Values.resize(index + 1U);
        }
        int64Values[index] = value;
    }

    // Getter and Setter for bytes
    const std::vector<uint8_t>& getBytes() const { return bytes; }
    void setBytes(const uint8_t value) { bytes.push_back(value); }

    // Getter and Setter for stringValue
    const std::string& getStringValue() const { return stringValue; }
    void setStringValue(const std::string& value) { stringValue = value; }
};

    OemVehicleCarDataParser();
    ~OemVehicleCarDataParser();
    StatusCode ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue, struct canfd_frame &candata);
    bool isCanFrameID(int32_t prop);
    StatusCode getCanFrameID(const int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc);
    StatusCode ConvertCanFrameToVehiclePropValue(const struct OemVehicleCarSignalData CanSignalData, const struct canfd_frame candata, struct VehiclePropData &PropData,int32_t* const area_id);
    StatusCode setVehiclePropValue(const VehiclePropertyType data_type, const VehiclePropData PropData, VehiclePropValue * const outValue) const;
    StatusCode setCanframeData(const uint32_t frame_id, const struct canfd_frame candata);
    int  getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata);
    StatusCode get_signal_data_config(const uint32_t frame_id, const uint32_t prop, OemVehicleCarSignalData* const data_config);
    std::vector< OemVehicleCarSignalData> get_signal_data_map(const uint32_t frame_id, const uint8_t len);

    unordered_multimap<uint32_t, OemVehicleCarFrameData> getCanFrameConfig();
    bool CheckAnalizeEnd(const OemVehicleCarSignalData SignalData, const uint8_t frame_dlc) const;
    StatusCode CarConvertVehiclePropValueToCanFrame(VehiclePropValue &propValue,struct canfd_frame &candata);
    StatusCode echopropdata(const VehiclePropertyType data_type, const VehiclePropData PropData) const;
    StatusCode echopropvalue(const VehiclePropValue& PropData) const;
    StatusCode GetdataFromCanData(const struct OemVehicleCarSignalData CanSignalData, const struct canfd_frame candata, string &Can_prop_data, string &s_prop_value);
    int isCandatamodified(const canfd_frame &candata, std::vector<uint32_t> &diff_prop_ids);

private:
    StatusCode setPropValue(const VehiclePropertyType data_type, const uint64_t value, struct VehiclePropData &PropData) const;
    StatusCode getPropData(const VehiclePropertyType data_type, const VehiclePropValue& PropValue, std::vector<uint64_t> &values) const;
    StatusCode getCarData(const uint32_t canframe_id, const int32_t prop_id,
                                                struct VehiclePropData &PropData, const string prop_value,int32_t* const area_id);
    string make_bit_mask(const OemVehicleCarSignalData CanSignalData);
    string make_flipbit_mask(const OemVehicleCarSignalData CanSignalData);
    StatusCode checkPropValueAllowable(const OemVehicleCarSignalData data_config);
    StatusCode getDataAnalyzeInfo(const OemVehicleCarSignalData CanSignalData, uint32_t* const startpos, uint32_t* const endpos, uint32_t* const width) const;
    StatusCode getcandatastartaddr(const OemVehicleCarSignalData CanSignalData, uint32_t* const startpos) const;
    bool xmlOpenRead(const int type);
    int64_t stringtoint64(const string values) const;
    uint64_t extractBitsToInt64(const string& binaryString, const int startBit, const int length) const;
    int getpropidfromCanid(const uint32_t can_id, const uint8_t data_dlc,std::vector<uint32_t> &prop_ids);
    OemVehicleCarXMLParser *mXMLParser;

    using MuxGuard = std::lock_guard<std::mutex>;
    mutable std::mutex mLock;

    unordered_multimap<uint32_t, OemVehicleCarFrameData> FrameData_map;
    unordered_multimap<uint32_t, canfd_frame> CanData_map;

};
}  // Car
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor


#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleDataParser
