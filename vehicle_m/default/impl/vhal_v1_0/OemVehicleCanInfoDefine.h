/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCanInfoDefine_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCanInfoDefine_H_

#include "OemDefaultConfig.h"
#include <unordered_map>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {

namespace impl {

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

#define VARIABLE_LENGTH_DLC     (255)   // Frame data is Variable length data.

struct OemVehicleTempFrameData {
    uint32_t frame_id;                  // FrameID
    struct canfd_frame candata;           //can data
};

struct OemVehicleCanSignalData {
    int32_t signal_id;            // signal_id.
    uint8_t data_start;           // data start position(byte).
    uint8_t data_end;             // data end position(byte).
    uint8_t start_bit_pos;        // data start position(bit).
    uint8_t end_bit_pos;          // data end position(bit).
    // prop= / index=: the property and element this signal's value fills,
    // when that is not simply the property signal_id names. 0 / 0 when
    // the attributes are absent.
    int32_t prop;
    int32_t index;
    // skip='1': another component decodes this field; the CAN module
    // leaves it alone.
    uint8_t skip;
};

struct OemVehicleCanFrameData {
    uint32_t frame_id;                   // FrameID
    uint8_t  data_len;                   // data length
    uint8_t  auto_reg;                   // data num
    uint8_t  data_dir;                   // data num
    uint8_t  data_type;                  // Standard or Extend
    unordered_map<int32_t, OemVehicleCanSignalData> signal_data;
};

}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor

#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCanInfoDefine_H_
