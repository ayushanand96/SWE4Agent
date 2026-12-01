/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarInfoDefine_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarInfoDefine_H_

#include "OemDefaultConfig.h"
//#include <cfg/cfglib.h>
#include <unordered_map>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {

namespace impl {
namespace Car {

using namespace std ;

enum{
    ENDIAN_BIG = 0,
    ENDIAN_LITTLE,
};

enum{
    BUS_TYPE_CAN = 0,
    BUS_TYPE_ANOTHER,
};

enum{
    AUTOREG_OFF = 0,
    AUTOREG_ON,
};

enum{
    STANDARD_FRAME = 0,
    EXTENDED_FRAME,
};

enum{
    DIR_IN = 0,
    DIR_OUT,
};

enum{
    DATA_NG = 0,
    DATA_OK,
    DATA_SAME,
    DATA_DLC_ZERO,
    DATA_DLC_VARIABLE_LENGTH,
};


// Added this dummy enum because variable definitions were not found
enum {
    VP_VEHICLE_HEIGHT,
    VP_VEHICLE_LENGTH,
    VP_VEHICLE_WIDTH,
    VP_STEERING_POSITION = 4261,
    VP_DRIVE  = 4262,
    VP_ENGINE = 4263,


};

#define VARIABLE_LENGTH_DLC     (255)   // Frame data is Variable length data.
#define DOOR_D_MESSAGE_FRAMEID          0x440U
#define DOOR_P_MESSAGE_FRAMEID          0x442U
#define RBCM_INFORMATION2_FRAMEID       0x460U
#define CBCM_MESSAGE_FRAMEID            0x43CU
#define GATEWAY_INFORMATION1_FRAMEID    0x43EU
#define GCC_CONFIG_MGMT_FRAMEID         0x40AU
#define CBCM_ILLUMSTATUS_FRAMEID        0x09FU
#define WHEELDATA_2_MAC_FRAMEID         0x098U
#define WHEELSPEED_FRAMEID              0x215U
#define WAGONEER_SPEED_FRAMEID          0x482U
#define WAGONEER_FUEL_FRAMEID           0x42AU
#define VEHICLE_MAP_SERVICEID           299895808
#define HMI_Request_BRAKE_FRAMEID       0x3E0U
#define BCM_CUSTOMIZE_STATUS_02_FRAMEID 0x485U

#define GCC_SUCCESS                     true
#define GCC_FAILED                      false
#define CFGLIB_READ_SUCCESS             0
#define GCC_BUFFER_SIZE                 10
#define ACC_ON                          "1"
#define CAN_RX_PERIOD                   100.0F

#define TIRE_WIDTH        225
#define ASPECT_RATIO      0.55
#define RIM_DIAMETER_INCH 19
#define INCH_TO_MM        25.4
#define PI                3.14
// 断面の高さ (mm)
#define SECTION_HEIGHT    (static_cast<double>(TIRE_WIDTH) * ASPECT_RATIO)
// タイヤ外径 (mm)
#define TIRE_OUTER_DIAMETER_MM \
    (SECTION_HEIGHT * 2.0 + static_cast<double>(RIM_DIAMETER_INCH) * INCH_TO_MM)
// タイヤの円周 (um)
#define WHEEL_CIRCUMFERENCE_UM \
    static_cast<int>(TIRE_OUTER_DIAMETER_MM * PI * 1000.0)

const int dimensions[] = {
    VP_VEHICLE_HEIGHT,
    VP_VEHICLE_LENGTH,
    VP_VEHICLE_WIDTH
};

struct OemVehicleTempFrameData {
    uint32_t frame_id;                  // FrameID
    struct canfd_frame candata;           //can data
};

struct OemVehicleCarSignalData {
    int32_t signal_id;            // signal_id.
    uint8_t data_start;           // data start position(byte).
    uint8_t data_end;             // data end position(byte).
    uint8_t start_bit_pos;        // data start position(bit).
    uint8_t end_bit_pos;          // data end position(bit).
};

struct OemVehicleCarFrameData {
private:
    uint32_t frame_id;                   // FrameID
    uint8_t  data_len;                   // data length
    uint8_t  auto_reg;                   // data num
    uint8_t  data_dir;                   // data num
    uint8_t  data_type;                  // Standard or Extend
    unordered_map<int32_t, OemVehicleCarSignalData> signal_data;

public:
    OemVehicleCarFrameData() = default;

    OemVehicleCarFrameData(const uint32_t fid, const uint8_t len, const uint8_t reg,
                           const uint8_t dir, const uint8_t type,
                           std::unordered_map<int32_t, OemVehicleCarSignalData> data)
        : frame_id(fid), data_len(len), auto_reg(reg),
          data_dir(dir), data_type(type), signal_data(std::move(data))
    {}

    uint32_t getFrameId() const { return frame_id; }
    void setFrameId(const uint32_t id) { frame_id = id; }

    uint8_t getDataLen() const { return data_len; }
    void setDataLen(const uint8_t len) { data_len = len; }

    uint8_t getAutoReg() const { return auto_reg; }
    void setAutoReg(const uint8_t reg) { auto_reg = reg; }

    uint8_t getDataDir() const { return data_dir; }
    void setDataDir(const uint8_t dir) { data_dir = dir; }

    uint8_t getDataType() const { return data_type; }
    void setDataType(const uint8_t type) { data_type = type; }

    const std::unordered_map<int32_t, OemVehicleCarSignalData>& getSignalData() const {
        return signal_data;
    }

    void clearSignalData() {
        return signal_data.clear();
    }

    void insertSignalData(int32_t key, OemVehicleCarSignalData&& value) {
        (void)signal_data.insert({key, value});
    }
};

}  // car
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCanInfoDefine_H_
