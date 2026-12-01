/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleDataParser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleDataParser_H_

#include <VehicleHalTypes.h>
#include <VehicleUtils.h>

#include <string>
#include <netinet/in.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <algorithm>
#include <bitset>
#include <unordered_map>
#include <mutex>
#include <system_error>

#include "OemVehicleXMLParser.h"
#include "OemVehicleCanInfoDefine.h"
#include "OemVehiclekeymapInfoDefine.h"

#define CAN_DATA_MAX_BIT_NUM    (512)   // CAN data Max bit num.  (CAN data Max size is 64Byte ).
#define CAN_DATA_MAX_DATA_NUM   (64)    // CAN data Max DATA num.
#define CAN_SIGNAL_TOP_POSITION (7)    // The most significant bit position of the signal.

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {

using namespace std ;
using namespace android::hardware::automotive::vehicle;
using namespace aidl::android::hardware::automotive::vehicle;

class OemVehicleDataParser{

public:
struct VehiclePropData {
    int32_t prop;                   // PropID.
    vector<int32_t> int32Values;    // PropValue.
    vector<float> floatValues;
    vector<int64_t> int64Values;
    vector<uint8_t> bytes;
    string stringValue;
};
    OemVehicleDataParser();
    ~OemVehicleDataParser();
    StatusCode ConvertVehiclePropValueToCanFrame(const VehiclePropValue &propValue, struct canfd_frame &candata);
    bool isCanFrameID(const int32_t prop);
    StatusCode getCanFrameID(int32_t prop, uint32_t &frame_id, uint8_t &frame_dlc);
    // The property and element a signal fills (prop= / index= in
    // signalconf.xml). INVALID_ARG when the signal names neither.
    StatusCode getSignalTarget(const int32_t signal_id, int32_t &prop, int32_t &index) const;
    StatusCode ConvertCanFrameToVehiclePropValue(const struct OemVehicleCanSignalData CanSignalData, const struct canfd_frame candata, struct VehiclePropData &PropData);
    static StatusCode setVehiclePropValue(const VehiclePropertyType data_type, const VehiclePropData PropData, VehiclePropValue* const outValue);
    StatusCode setCanframeData(const uint32_t frame_id, const struct canfd_frame candata);
    int  getCanframeData(const uint32_t frame_id, const uint8_t data_dlc, struct canfd_frame &candata);
    StatusCode get_signal_data_config(const uint32_t frame_id, const int32_t prop, OemVehicleCanSignalData* const data_config);
    std::vector< OemVehicleCanSignalData> get_signal_data_map(const uint32_t frame_id, const uint8_t len);
    bool isKeyCodeSignal(const int32_t prop);
    StatusCode getKeyMapInfo(int32_t prop, int value, struct OemVehicleKeyMapData &KeyMap);
    unordered_multimap<uint32_t, OemVehicleCanFrameData> getCanFrameConfig();
    bool CheckAnalizeEnd(const OemVehicleCanSignalData SignalData, const uint8_t frame_dlc);

private:
    static StatusCode setPropValue(const VehiclePropertyType data_type, const string value, struct VehiclePropData &PropData);

    string make_bit_mask(const OemVehicleCanSignalData CanSignalData);
    string make_flipbit_mask(const OemVehicleCanSignalData CanSignalData);
    string convertBinary(const string s_value);
    static int ctoi(char c);

    StatusCode checkPropValueAllowable(const OemVehicleCanSignalData data_config);
    static StatusCode getDataAnalyzeInfo(const OemVehicleCanSignalData CanSignalData, int* const startpos, int* const endpos, int* const width);
    bool xmlOpenRead(const int type);
    bool isSteeringSW = true;
    OemVehicleXMLParser *mXMLParser;

    using MuxGuard = std::lock_guard<std::mutex>;
    mutable std::mutex mLock;

    unordered_multimap<uint32_t, OemVehicleCanFrameData> FrameData_map;
    // signal_id -> {prop, index} for every signal that states prop=, built
    // once from FrameData_map; looked up on every inbound value.
    unordered_map<int32_t, std::pair<int32_t, int32_t>> SignalTarget_map;
    unordered_multimap<uint32_t, canfd_frame> CanData_map;
    unordered_multimap<uint32_t, OemVehicleKeyMapData> KeyData_map;
    // Debugging method
    // There is a possibility of logging too much and stopping on the way.

};
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor


#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleDataParser
