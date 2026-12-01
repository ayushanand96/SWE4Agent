/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2024
 */

#ifndef vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarXMLParser_H_
#define vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleCarXMLParser_H_

#include <string>
#include <fstream>
#include <linux/can.h>
#include "OemVehicleHalCarInfoDefine.h"
//#include "OemVehiclekeymapInfoDefine.h"

#define XML_CAR_SIGNAL_FILE     "/vendor/etc/car/signalconf_car.xml"
// #define XML_KEY_MAP_FILE        "/product/etc/car/keymapconf.xml"
// define XML TAG.
#define START_XML       "<?xml"
#define START_COMMENT   "<!--"
#define END_COMMENT     "-->"
#define START_MODEL     "<model name='"
#define START_ROOT      "<signalconf>"
#define END_ROOT        "</signalconf>"

#define START_FRAME     "<frame id='"
#define END_FRAME       "</frame>"
#define START_DLEN      "dlen='"
#define START_AUTOREG   "autoReg='"
#define START_DIR       "dir='"
#define START_EXTEND    "extended='"

#define START_SIGNAL    "<signal id='"
#define END_SIGNAL      "</signal>"

#define START_FIELD      "<field"
#define END_FIELD       "/>"
#define START_DATA      "start='"
#define END_DATA        "end='"
#define START_DATA_BIT  "sbit='"
#define END_DATA_BIT    "ebit='"

// define keymap XML TAG.
// #define START_KEYMAP_ROOT      "<keymapconf>"
// #define END_KEYMAP_ROOT        "</keymapconf>"
// #define START_KEYMAP_PROPERTY  "<property id='"
// #define END_KEYMAP_PROPERTY    "/>"
// #define START_KEYMAP_VALUE     "value='"
// #define START_KEYMAP_KEYCODE   "keycode='"
// #define START_KEYMAP_ACTION    "action='"

enum{
    CAR_XML = 0,
    // KEYMAP_XML,
};

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Car {
using namespace std ;

class OemVehicleCarXMLParser{

public:
    OemVehicleCarXMLParser();
    ~OemVehicleCarXMLParser();
    bool Open(const int type);
    void Close();
    bool Read(const int type);
    bool ReadCanXML();
    unordered_multimap<uint32_t, OemVehicleCarFrameData> getCanFrameConfig();
    unordered_multimap<uint32_t, canfd_frame> getCanDataMap();

private:
    unordered_multimap<uint32_t, OemVehicleCarFrameData> mFrameData_map;
    unordered_multimap<uint32_t, canfd_frame> mCanData_map;

    struct OemVehicleCarFrameData mCanFrameData;
    struct OemVehicleCarSignalData mSignalData;

    ifstream mifs;

    bool find_frame_tag;

    string getModelData(const string readStr) const;
    void getFrameData(const string readStr);
    bool setFrameDataMap();
    void setCanDataMap();
    bool getSignalID(const string readStr);
    void getSignalDataField(const string readStr);
    void setSignalData();

    size_t getData(const string readStr,const string target, const size_t readPos, int* const val) const;

};

}  // Car
}  // impl

}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor


#endif  // vendor_panasonic_hardware_automotive_vehicle_V1_0_impl_OemVehicleXMLParser_H_
