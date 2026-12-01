/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */
#define LOG_TAG "OemVehicleHalCar"
#include <logger.h>
#include "OemVehicleHalCar.h"
#include "DefaultConfigCar.h"
//#include <cfg/cfglib.h>
#include <thread>

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {
namespace impl {
namespace Car {

OemVehicleHalCar::OemVehicleHalCar(VehiclePropertyStore* const propStore, IVehicleHardware* const VehicleHal)
     : OemVehicleHalCommon(propStore, VehicleHal),
       mPropStore(propStore)
{
    initCarConfig();
    mDataParser = new OemVehicleCarDataParser();
    mDataConverter = new OemVehicleCarDataConverter();
    // The ACC monitor (MonitorAccStatus) is not started: honda_aosp_other_ecu
    // serves WHEEL_TICK, the property it resets.
    running = false;
}

OemVehicleHalCar::~OemVehicleHalCar()
{
    delete mDataParser;
    delete mDataConverter;
    running = false;
    if (acc_monitor_thread.joinable()) {
        acc_monitor_thread.join();
    }
    return;
}

void OemVehicleHalCar::onCreate()
{
    for(auto& it : kVehiclePropertiesCar){
        VehiclePropConfig cfg = it.config;
        size_t numAreas = cfg.areaConfigs.size();

        //  A global property will have single area
        if(isGlobalProp(cfg.prop)) {
            //ACLOGV("[%s](%d) VehicleArea(0x%x) is GLOBAL", __FUNCTION__, __LINE__, cfg.prop);
            numAreas = 1U;
        }

        for (size_t i = 0U; i < numAreas; i++) {
            int32_t curArea;

            if (isGlobalProp(cfg.prop)) {
                curArea = 0;
            } else {
                curArea = cfg.areaConfigs[i].areaId;
            }

            // Create a separate instance for each individual zone
            VehiclePropValue prop = {};
            prop.prop = cfg.prop;
            prop.areaId = curArea;

            if (it.initialAreaValues.size() > 0U) {
                const auto valueForAreaIt = it.initialAreaValues.find(curArea);
                if (valueForAreaIt != it.initialAreaValues.end()) {
                    prop.value = valueForAreaIt->second;
                } else {
                    ACLOGW("%s failed to get default value for prop 0x%x area 0x%x",
                            __func__, cfg.prop, curArea);
                }
            }
            else if(GCC_SUCCESS == Set_Gcc_PropValue(prop))
            {
                ACLOGD("[%s](%d) Set_Gcc_PropValue = %d success", __func__, __LINE__, prop.prop);
                (void)mDataParser->echopropvalue(prop);
            }
            else {
                if (it.initialValue == RawPropValues{}) {
                    // Skip empty initial values.
                    continue;
                }
                prop.value = it.initialValue;
            }

            const auto result = mPropStore->writeValue(getValuePool()->obtain(prop),false, VehiclePropertyStore::EventMode::NEVER);
            if (!result.ok()) {
                ACLOGE("%s failed to write value for prop 0x%x area 0x%x, error: %s, status: %d",
                    __func__, cfg.prop, curArea, getErrorMsg(result).c_str(), getIntErrorCode(result));
            }
        }
    }
    OemVehicleHalCommon::registerCallback(&OemVehicleHalCar::callbackFunc,this);
}

void OemVehicleHalCar::callbackFunc(void* const arg, const int type, const struct canfd_frame candata)
{
    reinterpret_cast<OemVehicleHalCar*>(arg)->SetVehicleSignal(type, candata);
}

void OemVehicleHalCar::initCarConfig()
{
    for(auto& it : kVehiclePropertiesCar){
        // ACLOGD("[%s](%d) registering property: %d", __func__, __LINE__, (int)cfg->config.prop);
        mPropStore->registerProperty(it.config);
    }
}

bool OemVehicleHalCar::setPropertyFromVehicle(const VehiclePropValue& propValue)
{
    ACLOGD("[%s](%d) ENTER, prop = %d", __func__, __LINE__, propValue.prop);
    (void)mDataParser->echopropvalue(propValue);
    if(mPropStore->writeValue(getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER).ok()) {
        doHalEvent(propValue);
        return true;
    }else{
        return false;
    }
}

bool OemVehicleHalCar::isOwnedProperty(const int32_t propId)
{
    bool isOwned = false;

     for (auto& it : kVehiclePropertiesCar) {
        const VehiclePropConfig cfg = it.config;
        if (cfg.prop == propId) {
            ACLOGV("%d is Car Property", propId);
            isOwned = true;
            break;
        }
    }
    return isOwned;
}

VehiclePropValuePtr OemVehicleHalCar::get(
        const VehiclePropValue& requestedPropValue,
        StatusCode* const outStatus)
{
    ACLOGD("[%s](%d) ENTER,requestedPropValue = %d", __func__, __LINE__,requestedPropValue.prop);

    VehiclePropValuePtr v = nullptr;

    auto internalPropValue = mPropStore->readValue(requestedPropValue);
    if(internalPropValue.ok()){
        v = std::move(internalPropValue.value());
    }

    *outStatus = v != nullptr ? StatusCode::OK : StatusCode::INVALID_ARG;

    return v;
}

StatusCode OemVehicleHalCar::set(const VehiclePropValue& propValue)
{
    ACLOGD("[%s](%d) ENTER propValue.prop: %d", __func__, __LINE__, propValue.prop);
    StatusCode ret = StatusCode::OK;
    VehiclePropValue newPropValue;
    newPropValue = copyVehiclePropValue(propValue);

    if (VEHICLE_MAP_SERVICEID == propValue.prop) {
        if(!mPropStore->writeValue(getValuePool()->obtain(propValue), false, VehiclePropertyStore::EventMode::NEVER).ok()){
            ACLOGE("VEHICLE_MAP_SERVICE value write failed: %s", propValue.value.toString().c_str());
            ret = StatusCode::INVALID_ARG;
            return ret;
        }

        doHalEvent(propValue);
    } else {
        ret = checkPropValue(newPropValue);
        if (ret != StatusCode::OK) {
            ACLOGE("invalid property value: %s", newPropValue.value.toString().c_str());
            return ret;
        }
        if( 0 == newPropValue.timestamp){
            newPropValue.timestamp = elapsedRealtimeNano();
            //ACLOGD("timestamp has been set = %s",toString(newPropValue).c_str());
        }
        if(!mPropStore->writeValue(getValuePool()->obtain(newPropValue), false, VehiclePropertyStore::EventMode::NEVER).ok()){
            return StatusCode::INVALID_ARG;
        }

        if(true == mDataParser->isCanFrameID(propValue.prop)){
            struct canfd_frame candata;
            (void)memset(&candata, 0x00, sizeof(canfd_frame));

            // ACLOGD("before convert get data:");
            (void)mDataParser->echopropvalue(newPropValue);
            ret = mDataConverter->Write_main_proc(newPropValue);
            if(StatusCode::OK != ret){
                ACLOGE("[ERR] Write_main_proc prop =0x%x",newPropValue.prop);
                return ret;
            }
            // ACLOGD("after convert data:");
            (void)mDataParser->echopropvalue(newPropValue);

            if((newPropValue.prop == toInt(Aosp_VehicleProperty::DOOR_LOCK)) || (newPropValue.prop == toInt(Aosp_VehicleProperty::DOOR_POS))){
                ret = mDataParser->CarConvertVehiclePropValueToCanFrame(newPropValue, candata);
            }else{
                ret = mDataParser->ConvertVehiclePropValueToCanFrame(newPropValue, candata);
            }
            if(StatusCode::OK != ret){
                ACLOGE("Not Create VehiclePropValue -> CanData: propId[0x%x]", newPropValue.prop);
                return ret;
            }
            ret = OemVehicleHalCommon::write_CanData(candata);
            if(StatusCode::OK != ret){
                return ret;
            }else{
                // CanData updates when canLib is successfully written.
                canid_t can_id = 0U;
                ACLOGD("[CanFrame INFO]  frame_id[0x%x] dlc[%d] data0-10[0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x]",
                candata.can_id, candata.len, candata.data[0],candata.data[1],candata.data[2], candata.data[3], candata.data[4], candata.data[5],
                candata.data[6], candata.data[7], candata.data[8], candata.data[9],candata.data[10]);

                can_id = candata.can_id & CAN_ERR_MASK;
                ret = mDataParser->setCanframeData(can_id, candata);
                if(StatusCode::OK != ret){
                    ACLOGE("[ERR] setCanframeData can_id =0x%x",can_id);
                    return StatusCode::INTERNAL_ERROR;
                }
            }
            doHalEvent(newPropValue);
        }else{
            ACLOGE("This prop is not our CanFrameID,prop id = 0x%x",newPropValue.prop);
            return StatusCode::INVALID_ARG;
        }

    }

    return ret;

}

void OemVehicleHalCar::SetVehicleSignal(const int type, const struct canfd_frame candata)
{
    // Compare it with the data held last time.
    // ACLOGD("%s(%d) ENTER" , __FUNCTION__, __LINE__);
    const int check_data = checkCanData(candata);
    if(DATA_NG == check_data){
        return;
    }else if(DATA_SAME == check_data){
        //ACLOGD("%s(%d) [ERR] Received data is same data", __FUNCTION__, __LINE__);
        return;
    }else{
        //do nothing
    }

    std::vector<uint32_t> diff_prop_ids;
    (void)mDataParser->isCandatamodified(candata,diff_prop_ids);

    ACLOGD("[CanFrame INFO]  frame_id[0x%x] type[%d] dlc[%d] data[0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x]",
    candata.can_id, type, candata.len, candata.data[0],candata.data[1],candata.data[2], candata.data[3], candata.data[4], candata.data[5],
    candata.data[6], candata.data[7], candata.data[8], candata.data[9],candata.data[10]);


    for(const auto& prop_id : diff_prop_ids){
        struct OemVehicleCarSignalData CanSignalData;
        StatusCode ret = StatusCode::OK;
        ret = mDataParser->get_signal_data_config(candata.can_id, prop_id, &CanSignalData);
        if(StatusCode::OK != ret){
            ACLOGE("%s(%d):[ERR]Failed to get_signal_data_config can_id[0x%x], prop_id[0x%x], type[%d]", __FUNCTION__, __LINE__, (candata.can_id & CAN_ERR_MASK), prop_id, type);
            return;
        }

        bool isVariableLength = false;
        if( DATA_DLC_VARIABLE_LENGTH == check_data){
            isVariableLength = true;
        }

        // when the number of times of data analysis matches the value of DLC, processing exits
        if(true == isVariableLength){
            // data analyze is skipped.
            if(true == mDataParser->OemVehicleCarDataParser::CheckAnalizeEnd(CanSignalData, candata.len)){
                continue;
            }
        }
        OemVehicleCarDataParser::VehiclePropData PropData;
        // Acquire data of the corresponding ID from Can data.
        int32_t area_id[2]={0,0};
        ret = mDataParser->ConvertCanFrameToVehiclePropValue(CanSignalData, candata, PropData, area_id);
        if(StatusCode::OK != ret){
            ACLOGE("Not Create CanData -> VehiclePropValue: canfd_frame id[0x%x]", candata.can_id);
            continue;
        }

        VehiclePropertyType data_type;
        data_type = getPropType(PropData.getProp());
        //ACLOGD("%s(%d) before DataConverter" , __FUNCTION__, __LINE__);
        (void)mDataParser->echopropdata(data_type,PropData);
        //convert
        const canid_t can_id = candata.can_id & CAN_ERR_MASK;
        ret = mDataConverter->Read_main_proc(PropData,can_id);
        if(StatusCode::OK != ret){
            //ACLOGE("[ERR] Read_main_proc prop =0x%x",PropData.prop);
            continue;
        }

        //ACLOGD("%s(%d) after DataConverter" , __FUNCTION__, __LINE__);
        (void)mDataParser->echopropdata(data_type,PropData);

        if((can_id == RBCM_INFORMATION2_FRAMEID) && (PropData.getProp() == toInt(Aosp_VehicleProperty::DOOR_POS))){
            for(int i = 0 ;i < 2;i++){
                const auto vSignalData = createVehiclePropValue(data_type);
                // set PropID
                vSignalData->prop = PropData.getProp();
                vSignalData->timestamp = elapsedRealtimeNano();
                vSignalData->areaId = area_id[i];
                // ACLOGE("%s(%d):can_id == RBCM_INFORMATION2_FRAMEID  %x",__FUNCTION__, __LINE__, area_id[i]);
                // Set PropValue.
                std::vector<int32_t> tmp_data;
                tmp_data.push_back(PropData.getInt32Values()[i]);
                vSignalData->value.int32Values = tmp_data;

                const StatusCode check_value = checkPropValue(*vSignalData);
                if(check_value != StatusCode::OK){
                    // check next data.
                    continue;
                }
                const bool set_ret = setPropertyFromVehicle(*vSignalData);
                if(true != set_ret){
                    ACLOGE("%s(%d):[ERR] VehiclePropValue Set propID:0x%x",__FUNCTION__, __LINE__, PropData.getProp());
                    return;
                }
            }
        }
        else{
            // create strage area.
            const auto vSignalData = createVehiclePropValue(data_type);
            // set PropID
            vSignalData->prop = PropData.getProp();
            vSignalData->timestamp = elapsedRealtimeNano();
            vSignalData->areaId = area_id[0];
            // Set PropValue.
            ret = mDataParser->setVehiclePropValue(data_type, PropData, vSignalData.get());

            if(StatusCode::OK != ret){
                ACLOGE("[ERR] setVehiclePropValue: canfd_frame id[0x%x]", candata.can_id);
                return;
            }

            const StatusCode check_value = checkPropValue(*vSignalData);
            if(check_value != StatusCode::OK){
                // check next data.
                continue;
            }
            const bool set_ret = setPropertyFromVehicle(*vSignalData);
            if(true != set_ret){
                ACLOGE("%s(%d):[ERR] VehiclePropValue Set propID:0x%x",__FUNCTION__, __LINE__, PropData.getProp());
                return;
            }
        }
    }

    const canid_t can_id = candata.can_id & CAN_ERR_MASK;
    // It holds the notified Can information.
    const StatusCode ret = mDataParser->setCanframeData(can_id, candata);
    if(StatusCode::OK != ret){
        ACLOGE("%s(%d):[ERR] setCanframeData Set can_id:0x%x",__FUNCTION__, __LINE__, can_id);
    }
    return;
}

StatusCode OemVehicleHalCar::checkPropValue(const VehiclePropValue& PropValue) const
{
    const int32_t property = PropValue.prop;
    StatusCode ret = StatusCode::OK;
    const VehiclePropertyType type = getPropType(property);
    switch (type) {
        case VehiclePropertyType::BOOLEAN:
        case VehiclePropertyType::INT32:
            if (PropValue.value.int32Values.size() != 1U) {
                ret = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::INT32_VEC:
            if (PropValue.value.int32Values.size() < 1U) {
                ret = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::INT64:
            if (PropValue.value.int64Values.size() != 1U) {
                ret = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::INT64_VEC:
            if (PropValue.value.int64Values.size() < 1U) {
                ret = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::FLOAT:
            if (PropValue.value.floatValues.size() != 1U) {
                ret = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::FLOAT_VEC:
            if (PropValue.value.floatValues.size() < 1U) {
                ret = StatusCode::INVALID_ARG;
            }
            break;
        case VehiclePropertyType::BYTES:
            // We allow setting an empty bytes array.
            break;
        case VehiclePropertyType::STRING:
            // We allow setting an empty string.
            break;
        default:
            ACLOGW("Unknown property type: %d", type);
            ret = StatusCode::INVALID_ARG;
            break;
    }
    return ret;
}

VehiclePropValue OemVehicleHalCar::copyVehiclePropValue(const VehiclePropValue& propValue) const
{
    VehiclePropValue copy;

    copy.timestamp = propValue.timestamp;
    copy.areaId = propValue.areaId;
    copy.prop = propValue.prop;
    copy.status = propValue.status;

    copy.value.int32Values = propValue.value.int32Values;
    copy.value.floatValues = propValue.value.floatValues;
    copy.value.int64Values = propValue.value.int64Values;
    copy.value.byteValues = propValue.value.byteValues;
    copy.value.stringValue = propValue.value.stringValue;

    return copy;
}

int OemVehicleHalCar::checkCanData(const canfd_frame candata)
{
    int check_data = DATA_NG;
    int get_data = DATA_NG;
    const uint32_t frame_id = candata.can_id & CAN_ERR_MASK;
    const uint8_t data_dlc = candata.len;
    struct canfd_frame tempdata;
    (void)memset(&tempdata, 0x00, sizeof(canfd_frame));
    get_data = mDataParser->getCanframeData(frame_id, data_dlc, tempdata);
    if(DATA_NG == get_data){
        check_data = DATA_NG;
    }else if(DATA_DLC_ZERO == get_data){
        check_data = DATA_DLC_ZERO;
    }else{
        if(0 == memcmp(&candata,&tempdata, sizeof(canfd_frame))){
            check_data = DATA_SAME;
        }else{
            if(DATA_DLC_VARIABLE_LENGTH == get_data){
                check_data = DATA_DLC_VARIABLE_LENGTH;
            }else{
                check_data = DATA_OK;
            }
        }
    }
    if(frame_id == WHEELSPEED_FRAMEID){
        check_data = DATA_OK;
    }
    return check_data;
}

bool OemVehicleHalCar::Get_GCC_data(const unsigned short id, const unsigned short size,unsigned char * const data) const{
    //INFO_EXTERIOR_DIMENSIONS
    ACLOGD("%s(%d)  Get_GCC_data" , __FUNCTION__, __LINE__);
    /********************** iveksler: commented out for PSDK *****************
    const bool ret = (cfglib_read(id, size, data) == CFGLIB_READ_SUCCESS);
    if(ret == GCC_SUCCESS){
        ACLOGD("%s(%d)  Get_GCC_data success" , __FUNCTION__, __LINE__);
    }else{
        ACLOGE("%s(%d)  Get_GCC_data NG = %d" , __FUNCTION__, __LINE__,id);
    }
    return ret;
    **************************************************************************/
   return false;
}

bool OemVehicleHalCar::Set_Gcc_PropValue(VehiclePropValue &property){
    bool ret = GCC_SUCCESS;
    const int32_t property_id = property.prop;
    std::vector<int32_t> fuel_value;
    fuel_value.push_back(0);

    const int32_t init_info_values[] = {0, 0, 0, 2085, 2815, 1605, 1626, 5500};
    std::vector<int32_t> info_value(std::begin(init_info_values), std::end(init_info_values));

    std::vector<float> fuelinfo_value;
    fuelinfo_value.push_back(0.0F);

    std::vector<int32_t> seat_value;
    seat_value.push_back(0);

    switch(property_id){
        case toInt(Aosp_VehicleProperty::INFO_EXTERIOR_DIMENSIONS):
        {
            unsigned char value[GCC_BUFFER_SIZE] = {0U};
            for (int i = 0; i < 3; i++) {
                if (GCC_SUCCESS == Get_GCC_data(static_cast<unsigned short>(dimensions[i]), (static_cast<unsigned short>(sizeof(value)) - static_cast<unsigned short>(1)), value)){
                    info_value[i] = std::stoi(reinterpret_cast<const char*>(value));
                }else{
                    ACLOGE("%s(%d)Get INFO_EXTERIOR_DIMENSIONS Data(%d) failed", __FUNCTION__, __LINE__, dimensions[i]);
                    ret = GCC_FAILED;
                    break;
                }
            }
            property.value.int32Values = info_value;
            break;
        }
        case toInt(Aosp_VehicleProperty::INFO_FUEL_TYPE):
        {
            unsigned char value[GCC_BUFFER_SIZE] = {0U};
            ret = Get_GCC_data(static_cast<unsigned short>(VP_ENGINE), (static_cast<unsigned short>(sizeof(value)) - static_cast<unsigned short>(1)), value);
            if(ret == GCC_SUCCESS){
                char temp_value_buf[GCC_BUFFER_SIZE] = {};
                (void)memcpy(temp_value_buf, value, sizeof(temp_value_buf));
                const std::string strValue(temp_value_buf,3U);
                if(strValue == "gas"){
                    fuel_value[0] = 1;
                }else{
                    fuel_value[0] = 0;
                }
                //get gcc data success
                property.value.int32Values = fuel_value;
            }else{
                ACLOGE("%s(%d)Get VP_ENGINE data failed" , __FUNCTION__, __LINE__);
                ret = GCC_FAILED;
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::INFO_FUEL_CAPACITY):
        {
            unsigned char value[GCC_BUFFER_SIZE] = {0U};
            ret = Get_GCC_data(static_cast<unsigned short>(VP_DRIVE), (static_cast<unsigned short>(sizeof(value)) - static_cast<unsigned short>(1)), value);
            if(ret == GCC_SUCCESS){
                char temp_value_buf[GCC_BUFFER_SIZE] = {};
                (void)memcpy(temp_value_buf, value, sizeof(temp_value_buf));
                const std::string strValue(temp_value_buf,3U);
                if(strValue == "2WD"){
                    fuelinfo_value[0] = 56.0F;
                    g_fuel_capacity = 56.0F;
                }else{
                    fuelinfo_value[0] = 58.0F;
                    g_fuel_capacity = 58.0F;
                }
                //get gcc data success
                property.value.floatValues = fuelinfo_value;
            }else{
                ACLOGE("%s(%d)Get VP_DRIVE data failed" , __FUNCTION__, __LINE__);
                ret = GCC_FAILED;
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::INFO_DRIVER_SEAT):
        {
            unsigned char value[GCC_BUFFER_SIZE] = {0U};
            ret = Get_GCC_data(static_cast<unsigned short>(VP_STEERING_POSITION), (static_cast<unsigned short>(sizeof(value)) - static_cast<unsigned short>(1)), value);
            if(ret == GCC_SUCCESS){
                char temp_value_buf[GCC_BUFFER_SIZE] = {};
                (void)memcpy(temp_value_buf, value, sizeof(temp_value_buf));
                const std::string strValue(temp_value_buf,3U);
                if(strValue == "LHD"){
                    seat_value[0] = SEAT_1_LEFT;
                }else{
                    seat_value[0] = SEAT_1_RIGHT;
                }
            }else{
                ACLOGE("%s(%d)Get VP_DRIVE data failed" , __FUNCTION__, __LINE__);
                ret = GCC_FAILED;
            }
            property.value.int32Values = seat_value;
            break;
        }
        default:
            ret = GCC_FAILED;
            break;
    }
    return ret;
}
//Reset the value of wheel_tick
StatusCode OemVehicleHalCar::init_wheel_tick(){
    StatusCode ret = StatusCode::OK;
    const VehiclePropertyType data_type = getPropType(toInt(Aosp_VehicleProperty::WHEEL_TICK));
    auto const vSignalData = createVehiclePropValueVec(data_type, 5U);
    vSignalData->prop =  toInt(Aosp_VehicleProperty::WHEEL_TICK);
    vSignalData->timestamp = elapsedRealtimeNano();
    vSignalData->areaId = 0;
    vSignalData->value.int64Values[0] = mDataConverter->getbufferdata(toInt(Aosp_VehicleProperty::WHEEL_TICK));
    vSignalData->value.int64Values[1] = 0;
    vSignalData->value.int64Values[2] = 0;
    vSignalData->value.int64Values[3] = 0;
    vSignalData->value.int64Values[4] = 0;
    (void)memset(s_accumulated_distance, 0, sizeof(s_accumulated_distance));
    (void)memset(s_wheel_ticks, 0, sizeof(s_wheel_ticks));
    s_sample_count = 0U;
    const StatusCode check_data = checkPropValue(*vSignalData);
    if(check_data != StatusCode::OK){
        ACLOGE("%s(%d):init wheel_tick checkPropValue error",__FUNCTION__, __LINE__);
        ret = StatusCode::INVALID_ARG;
    }
    const bool set_ret = setPropertyFromVehicle(*vSignalData);
    if(true != set_ret){
        ACLOGE("%s(%d):init wheel_tick setPropertyFromVehicle error",__FUNCTION__, __LINE__);
        ret = StatusCode::INVALID_ARG;
    }
    return ret;
}
//Listening to ACC status
void OemVehicleHalCar::MonitorAccStatus() {
    std::string last_status = "-1";
    while (running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        const std::string new_status = android::base::GetProperty(
            "vendor.com.panasonic.autopf_acc_status", "-1");
        if (new_status != last_status) {
            if (last_status != ACC_ON && new_status == ACC_ON) {
                ACLOGD("%s(%d):ACC status changed to ON",__FUNCTION__, __LINE__);
                const StatusCode ret = init_wheel_tick();
                if(StatusCode::OK != ret){
                    ACLOGE("[ERR] %s(%d):Failed to reset wheel_tick value",__FUNCTION__, __LINE__);
                }
            }
            last_status = new_status;
        }
    }
}

}  // namespace Car
}  // namespace impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor
